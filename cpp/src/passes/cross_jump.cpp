#include "passes/cross_jump.h"

#include <cstddef>
#include <exception>
#include <optional>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/label_numbers.h"
#include "passes/long_branches.h"
#include "sim/assembler.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_stop(const ir::Type_instruction& ins) {
  return isa<ir::Label, ir::Branch, ir::Jump, ir::Return, ir::Ret>(ins);
}

// The fewest bytes that sharing a run before two returns has to save,
// and the fewest instructions in the run. The block that loses its copy
// takes a `JMP` in place of its run and its `RTS`, 3 bytes and 3
// cycles, which `apply_short_jumps` can make a 2-byte branch. The sizes
// come from `sim::instruction_size`, which counts an instruction on a
// slot as 3 bytes even when the slot ends up in zero page. A run of two
// instructions, such as `LDY slot; STA (p),Y` in Lode Runner's
// `draw_wipe_block`, then looks like 3 bytes saved and saves 2, for 3
// more cycles in a routine that runs for every block of a wipe.
// Requiring 3 instructions as well leaves out those runs. A run of 3
// that passes the size test and still saves only 2 bytes holds two
// one-byte instructions and one instruction on a slot in zero page.
constexpr long kMinReturnSaving = 3;
constexpr std::size_t kMinReturnRun = 3;

struct Destination {
  bool here = false;
  std::size_t at = 0;
  std::string name;
  std::vector<std::string> reg_args;
  // For a `Return`, the registers and the carry it leaves live, as the
  // bits A = 4, X = 2, and C = 1, and -1 for a jump.
  int ret = -1;
  bool operator==(const Destination&) const = default;
};

Destination return_destination(const ir::Return& r) {
  return Destination{.ret = (r.save_a ? 4 : 0) | (r.save_x ? 2 : 0) | (r.save_c ? 1 : 0)};
}

// Returns the size in bytes of `instrs[from, to)`, or none when one of
// them has no size the simulator's assembler knows.
std::optional<long> run_bytes(const std::vector<ir::Type_instruction>& instrs, std::size_t from,
                              std::size_t to) {
  long bytes = 0;
  try {
    for (std::size_t k = from; k < to; ++k) {
      bytes += sim::instruction_size(instrs[k]);
    }
  } catch (const std::exception&) {
    return std::nullopt;
  }
  return bytes;
}

Destination destination(const std::vector<ir::Type_instruction>& instrs,
                        const LabelMap& labels, const ir::Jump& jump) {
  const long found = labels.find(jump.target);
  if (found < 0) {
    return Destination{.here = false, .name = jump.target,
                       .reg_args = jump.reg_args};
  }
  std::size_t at = static_cast<std::size_t>(found);
  while (at < instrs.size() && isa<ir::Label>(instrs[at])) {
    at += 1;
  }
  return Destination{.here = true, .at = at};
}

// Returns whether the run of `n` instructions before the jump or return
// at `instrs[at]` sits right after a branch to the label after it, so
// that only a run of the branch's fall-through reaches the copy.
bool skipped(const std::vector<ir::Type_instruction>& instrs, const LabelMap& labels,
             std::size_t at, std::size_t n) {
  if (at < n + 1) {
    return false;
  }
  const auto* br = as<ir::Branch>(instrs[at - n - 1]);
  if (br == nullptr) {
    return false;
  }
  const long found = labels.find(br->target);
  if (found <= static_cast<long>(at)) {
    return false;
  }
  for (std::size_t k = at + 1; k <= static_cast<std::size_t>(found); ++k) {
    if (!isa<ir::Label>(instrs[k])) {
      return false;
    }
  }
  return true;
}

// The most bytes the skip form puts between its branch and the copy the
// branch goes to. A branch reaches 127 bytes forward and 128 back, and
// the margin covers what later passes add, such as a `Ret`'s expansion.
// A branch out of reach becomes `B!cc +3; JMP`, 3 bytes more, which
// costs more than one instruction and its jump save.
constexpr long kMaxSkipReach = 100;

// Returns whether the branch at `instrs[from]` reaches `instrs[to]`
// with the copy `[drop - n, drop]` gone, by the sizes the simulator's
// assembler gives.
bool within_reach(const std::vector<ir::Type_instruction>& instrs, std::size_t from,
                  std::size_t to, std::size_t drop, std::size_t n) {
  std::optional<long> bytes;
  if (to > from) {
    bytes = run_bytes(instrs, from + 1, to);
    const std::optional<long> dropped = run_bytes(instrs, drop - n, drop + 1);
    if (bytes && dropped && drop < to) {
      *bytes -= *dropped;
    }
  } else {
    bytes = run_bytes(instrs, to, from + 1);
  }
  return bytes && *bytes <= kMaxSkipReach;
}

// A pair of copies to share: `keep` and `drop` index the jumps or
// returns that end them, and `n` counts the instructions before each.
// When `skip` is set, the copy before `drop` sits right after a branch
// over it, which then goes to the other copy on the inverted condition,
// so the copy and its jump both go. Otherwise the copy before `drop`
// becomes a `JMP` to the other.
struct Pick {
  std::size_t keep = 0;
  std::size_t drop = 0;
  std::size_t n = 0;
  bool skip = false;
};

bool share_one(ir::Function& fn, asdl::Int& counter) {
  std::vector<ir::Type_instruction>& instrs = fn.instructions;
  const LabelMap labels(instrs);
  std::vector<std::pair<std::size_t, Destination>> jumps;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (const auto* jump = as<ir::Jump>(instrs[k])) {
      jumps.emplace_back(k, destination(instrs, labels, *jump));
    } else if (const auto* ret = as<ir::Return>(instrs[k])) {
      jumps.emplace_back(k, return_destination(*ret));
    }
  }
  std::optional<Pick> best;
  for (std::size_t a = 0; a < jumps.size(); ++a) {
    const std::size_t i = jumps[a].first;
    for (std::size_t b = a + 1; b < jumps.size(); ++b) {
      const std::size_t j = jumps[b].first;
      if (!(jumps[a].second == jumps[b].second)) {
        continue;
      }
      std::size_t n = 0;
      while (n + 1 <= i && j > i + 1 + n && !is_stop(instrs[i - 1 - n]) &&
             instrs[i - 1 - n] == instrs[j - 1 - n]) {
        n += 1;
      }
      if (n == 0) {
        continue;
      }
      // A copy skipped by a branch goes with its jump, which saves bytes
      // and adds no `JMP`, whatever the run's length.
      std::optional<Pick> pick;
      if (skipped(instrs, labels, j, n) && within_reach(instrs, j - n - 1, i - n, j, n)) {
        pick = Pick{.keep = i, .drop = j, .n = n, .skip = true};
      } else if (skipped(instrs, labels, i, n) &&
                 within_reach(instrs, i - n - 1, j - n, i, n)) {
        pick = Pick{.keep = j, .drop = i, .n = n, .skip = true};
      } else if (n >= 2) {
        if (jumps[a].second.ret >= 0) {
          const std::optional<long> bytes = run_bytes(instrs, j - n, j);
          if (n < kMinReturnRun || !bytes || *bytes + 1 - 3 < kMinReturnSaving) {
            continue;
          }
        }
        pick = Pick{.keep = i, .drop = j, .n = n};
      }
      if (pick && (!best || std::tie(pick->n, pick->skip) > std::tie(best->n, best->skip))) {
        best = pick;
      }
    }
  }
  if (!best) {
    return false;
  }
  const auto [keep, drop, n, skip] = *best;
  const std::size_t start = keep - n;
  std::string name;
  std::optional<std::size_t> new_label;
  if (start > 0 && isa<ir::Label>(instrs[start - 1])) {
    name = std::get<ir::Label>(instrs[start - 1]).name;
  } else {
    name = ".xjump@" + asdl::int_to_string(counter);
    counter += 1;
    new_label = start;
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size() + 1);
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (new_label && k == *new_label) {
      out.push_back(ir::Label{.name = name});
    }
    if (skip && k == drop - n - 1) {
      const auto& br = std::get<ir::Branch>(instrs[k]);
      out.push_back(ir::Branch{.cond = long_branches::invert(br.cond), .target = name});
      continue;
    }
    if (drop - n <= k && k < drop) {
      continue;
    }
    if (k == drop) {
      if (!skip) {
        out.push_back(ir::Jump{.target = name});
      }
      continue;
    }
    out.push_back(std::move(instrs[k]));
  }
  instrs = std::move(out);
  return true;
}

}  // namespace

asm_ast::Program apply_cross_jump(asm_ast::Program prog) {
  asdl::Int counter = next_label_number(prog, {".xjump@"});
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      while (share_one(*fn, counter)) {
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
