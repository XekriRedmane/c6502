// Expands branches that can't reach their targets into a branch on the
// opposite condition and a `JMP`.
//
// The 6502's `Bxx` instructions (`BCC`, `BCS`, `BEQ`, `BMI`, `BNE`,
// `BPL`, `BVC`, `BVS`) carry a signed 8-bit displacement, so a branch
// reaches only a target within -128 to +127 bytes of the instruction
// after it. A function large enough to put a label outside that window
// from a branch can't encode the branch as one instruction.
//
// This pass walks each function's instructions, computes the label
// addresses, finds the branches that are too long, and rewrites each
// one into a 5-byte sequence:
//
//     Branch(cond, target)
//         becomes
//     Branch(inverted_cond, .lb_skip@N)
//     Jump(target)
//     Label(.lb_skip@N)
//
// The inverted branch skips the 3-byte `JMP` when the original
// condition is false, so falling into the `JMP` is the case where the
// original branch was taken. `JMP` is absolute, 3 bytes, and reaches
// anywhere in the 64 KB.
//
// Iteration
//
// Each expansion grows the function by 3 bytes, which can push other
// branches out of their windows, so the pass repeats on each function
// until no branch needs expanding. A branch that has a `JMP` to its
// target in reach goes to that `JMP` instead, which costs nothing. That
// ends, because the function only grows, a branch once expanded stays
// expanded, and a round that sends branches to `JMP`s adds no byte and
// no `JMP`, so the round after it expands a branch or finds none out of
// reach.
//
// Per function
//
// Branches always target labels in their own function. The code
// generator never crosses a function's boundary with a `Bxx`, since a
// transfer to another function is a `JSR`, an `RTS`, or a `JMP`. The
// pass works on each `Function` by itself, and a branch to a name
// outside its function raises an error.
//
// Where it runs
//
// After `replace_pseudoregisters`, so every `Pseudo` operand has become
// a `Frame`, `Stack`, or `Data` and each instruction's size is known,
// and before `asm_emit.emit_program` or `sim.assembler.assemble`. Both
// see the same expanded program.
//
// The skip labels follow the dasm local-label convention used
// elsewhere, `.lb_skip@<N>`, where `N` counts across the program. The
// `@` keeps them apart from user labels (`.<funcname>@<orig>`) and from
// the other labels the translator makes (`.if_end@<N>` and so on).
#include "passes/long_branches.h"

#include <cstddef>
#include <cstdlib>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "errors.h"
#include "sim/assembler.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

std::unordered_map<std::string, long> label_addresses(
    const std::vector<ir::Type_instruction>& instrs) {
  std::unordered_map<std::string, long> addr_map;
  long addr = 0;
  for (const auto& instr : instrs) {
    if (const auto* label = as<ir::Label>(instr)) {
      addr_map[label->name] = addr;
    } else {
      addr += sim::instruction_size(instr);
    }
  }
  return addr_map;
}

// The 6502's PC has passed the 2-byte branch when the displacement is
// added, so the displacement is `target - (branch_addr + 2)`.
std::vector<std::size_t> find_too_far_branches(
    const std::vector<ir::Type_instruction>& instrs,
    const std::unordered_map<std::string, long>& label_addr) {
  std::vector<std::size_t> out;
  long addr = 0;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const auto& instr = instrs[i];
    if (const auto* br = as<ir::Branch>(instr)) {
      const auto it = label_addr.find(br->target);
      if (it == label_addr.end()) {
        throw InternalError(
            "Branch target '" + br->target +
            "' not found in this function — branches must stay within "
            "their containing function");
      }
      const long disp = it->second - (addr + 2);
      if (disp < -128 || disp > 127) {
        out.push_back(i);
      }
    }
    if (!isa<ir::Label>(instr)) {
      addr += sim::instruction_size(instr);
    }
  }
  return out;
}

std::vector<ir::Type_instruction> expand_indices(
    const std::vector<ir::Type_instruction>& instrs,
    const std::vector<std::size_t>& too_far, long& counter) {
  std::vector<std::size_t> expand_at(instrs.size(), 0);
  std::vector<std::string> skip_label(instrs.size());
  for (auto it = too_far.rbegin(); it != too_far.rend(); ++it) {
    expand_at[*it] = 1;
    skip_label[*it] = ".lb_skip@" + std::to_string(counter++);
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size() + 2 * too_far.size());
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (!expand_at[i]) {
      out.push_back(instrs[i]);
      continue;
    }
    const auto& br = std::get<ir::Branch>(instrs[i]);
    out.push_back(ir::Branch{.cond = long_branches::invert(br.cond),
                             .target = skip_label[i]});
    out.push_back(ir::Jump{.target = br.target});
    out.push_back(ir::Label{.name = skip_label[i]});
  }
  return out;
}

// Returns the address of each instruction from the function's start,
// and the function's size last.
std::vector<long> addresses(const std::vector<ir::Type_instruction>& instrs) {
  std::vector<long> addr(instrs.size() + 1, 0);
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    addr[i + 1] = addr[i] + (isa<ir::Label>(instrs[i]) ? 0 : sim::instruction_size(instrs[i]));
  }
  return addr;
}

// Points each branch in `too_far` that has a `JMP` to its target in
// reach at that `JMP`, through the label in front of it or a new one,
// which costs no bytes. Returns whether it pointed any.
bool branch_to_jumps(std::vector<ir::Type_instruction>& instrs,
                     const std::vector<std::size_t>& too_far, long& counter) {
  const std::vector<long> addr = addresses(instrs);
  // The `JMP` that each branch goes to.
  std::vector<std::pair<std::size_t, std::size_t>> moves;
  for (const std::size_t i : too_far) {
    const auto& br = std::get<ir::Branch>(instrs[i]);
    std::optional<std::size_t> best;
    for (std::size_t j = 0; j < instrs.size(); ++j) {
      const auto* jump = as<ir::Jump>(instrs[j]);
      const long disp = addr[j] - (addr[i] + 2);
      if (jump != nullptr && jump->target == br.target && jump->reg_args.empty() &&
          -128 <= disp && disp <= 127 &&
          (!best || std::labs(disp) < std::labs(addr[*best] - (addr[i] + 2)))) {
        best = j;
      }
    }
    if (best) {
      moves.emplace_back(i, *best);
    }
  }
  if (moves.empty()) {
    return false;
  }
  std::vector<std::string> label_at(instrs.size());
  std::vector<bool> new_label(instrs.size(), false);
  for (const auto& [i, j] : moves) {
    if (!label_at[j].empty()) {
      continue;
    }
    if (const auto* label = j > 0 ? as<ir::Label>(instrs[j - 1]) : nullptr) {
      label_at[j] = label->name;
    } else {
      label_at[j] = ".lb_skip@" + std::to_string(counter++);
      new_label[j] = true;
    }
  }
  for (const auto& [i, j] : moves) {
    std::get<ir::Branch>(instrs[i]).target = label_at[j];
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size() + moves.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (new_label[k]) {
      out.push_back(ir::Label{.name = label_at[k]});
    }
    out.push_back(std::move(instrs[k]));
  }
  instrs = std::move(out);
  return true;
}

// The bytes after an expanded branch within which a branch to the same
// target is left for the next round, where the `JMP` of the expansion
// is likely to be in its reach.
constexpr long kWaitBehind = 64;

// When any branch out of reach has a `JMP` to its target in reach, a
// round only sends branches to `JMP`s. Otherwise it expands each branch
// out of reach, except one less than `kWaitBehind` bytes after a branch
// to the same target that it expands. The bounds checks of a jump
// table's dispatch, which go to one default, share one `JMP` that way.
std::vector<ir::Type_instruction> expand_function(
    std::vector<ir::Type_instruction> instrs, long& counter) {
  while (true) {
    const auto label_addr = label_addresses(instrs);
    const auto too_far = find_too_far_branches(instrs, label_addr);
    if (too_far.empty()) {
      return instrs;
    }
    if (branch_to_jumps(instrs, too_far, counter)) {
      continue;
    }
    const std::vector<long> addr = addresses(instrs);
    std::vector<std::size_t> now;
    std::unordered_map<std::string, long> expanded_at;
    for (const std::size_t i : too_far) {
      const std::string& target = std::get<ir::Branch>(instrs[i]).target;
      if (const auto it = expanded_at.find(target);
          it != expanded_at.end() && addr[i] - it->second < kWaitBehind) {
        continue;
      }
      expanded_at[target] = addr[i];
      now.push_back(i);
    }
    instrs = expand_indices(instrs, now, counter);
  }
}

}  // namespace

namespace long_branches {

asm_ast::Type_condition invert(const asm_ast::Type_condition& cond) {
  switch (ir::kind(cond)) {
    case ir::Kind_condition::CC:
      return ir::CS{};
    case ir::Kind_condition::CS:
      return ir::CC{};
    case ir::Kind_condition::EQ:
      return ir::NE{};
    case ir::Kind_condition::NE:
      return ir::EQ{};
    case ir::Kind_condition::MI:
      return ir::PL{};
    case ir::Kind_condition::PL:
      return ir::MI{};
    case ir::Kind_condition::VC:
      return ir::VS{};
    case ir::Kind_condition::VS:
      return ir::VC{};
  }
  throw InternalError("unknown condition");
}

}  // namespace long_branches

asm_ast::Program expand_long_branches(asm_ast::Program prog) {
  long counter = 0;
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      fn->instructions = expand_function(std::move(fn->instructions), counter);
    }
  }
  return prog;
}

}  // namespace c6502::passes
