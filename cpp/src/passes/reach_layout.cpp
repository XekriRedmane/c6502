// Moves code out from between a branch and its target, so that the
// branch reaches and `expand_long_branches` doesn't turn it into a
// branch over a `JMP`, 5 bytes in place of 2.
//
// A run is a stretch of a function that starts at a label after an
// instruction that doesn't fall through (`JMP`, `RTS`, a `Ret`, or a
// jump table) and ends with one. Only branches and jumps enter it, and
// it leaves only by its branches and its last instruction, so it can
// sit anywhere that nothing falls into. A stretch that ends by falling
// into the code after it isn't a run, since moving it would need a
// `JMP` added at its end.
//
// The pass makes one of two moves wherever that makes the function
// smaller once its long branches are expanded, and repeats while a move
// does. It moves a run to the end of its function, out of the way of
// the branches across it. Or it moves the run that starts at a long
// branch's target to just after the branch, and the branch, now on the
// opposite condition, goes to the code that followed it.
//
//     BNE .far            BEQ .next
//     <code>              .far: <run>   ; ends in JMP or RTS
//     JMP ...             .next: <code>
//     .far: <run>         JMP ...
//
// The run is then entered by falling out of the branch, with the flags
// that taking the old branch gave it.
//
// Each candidate is measured on the whole function, which counts the
// branch it brings within reach, the branches into and out of the run
// that it puts out of reach, and a `JMP` to the label that the move
// puts right after it, which goes. The sizes are those that
// `expand_long_branches` measures, and so is the reach, so a function
// never grows.
//
// Apart from that `JMP`, a move changes no instruction that runs. The
// branches it brings within reach run as one instruction where they
// ran as two, a pulled-in run is reached by a branch not taken, and
// the code that moves may cross pages where it didn't. Every way into a
// run is a way that was there before, so each of its instructions sees
// the flags it saw before.
#include "passes/reach_layout.h"

#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <variant>
#include <vector>

#include "passes/asm_operands.h"
#include "passes/long_branches.h"
#include "sim/assembler.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

// The most runs that start at one label and are tried, counted by the
// instructions that don't fall through. A longer run is moved as
// several shorter ones when each move helps by itself.
constexpr std::size_t kMaxRunEnds = 8;

// What the measure needs of one instruction. `label` is the label's
// number for a `Label`, and `target` the number of the label that a
// branch or a jump in the function names, or -1. `tail_call` marks a
// `JMP` to another function with no register arguments, and
// `apply_short_jumps` turns each jump to the labels before one into a
// jump to that function. A label that an operand names is `pinned`.
struct Item {
  int size = 0;
  bool is_label = false;
  bool is_branch = false;
  bool is_jump = false;
  bool ends_flow = false;
  bool tail_call = false;
  bool pinned = false;
  int label = -1;
  int target = -1;
};

struct Layout {
  std::vector<Item> items;
  int labels = 0;
};

bool ends_flow(const ir::Type_instruction& ins) {
  return isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins);
}

// Returns the items of `instrs`, or none when a branch names a label
// outside the function, which `expand_long_branches` reports.
std::optional<Layout> describe(const Instructions& instrs) {
  Layout out;
  std::unordered_map<std::string, int> numbers;
  for (const auto& ins : instrs) {
    if (const auto* label = as<ir::Label>(ins)) {
      numbers.emplace(label->name, static_cast<int>(numbers.size()));
    }
  }
  out.labels = static_cast<int>(numbers.size());
  const auto number = [&](const std::string& name) {
    const auto it = numbers.find(name);
    return it == numbers.end() ? -1 : it->second;
  };
  std::unordered_set<std::string> named;
  for (const auto& ins : instrs) {
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      std::visit(
          [&](const auto& o) {
            if constexpr (requires { o.name; }) {
              named.insert(o.name);
            }
          },
          op);
    });
  }
  out.items.reserve(instrs.size());
  for (const auto& ins : instrs) {
    Item item;
    item.ends_flow = ends_flow(ins);
    if (const auto* label = as<ir::Label>(ins)) {
      item.is_label = true;
      item.label = numbers.at(label->name);
      item.pinned = named.contains(label->name);
    } else {
      item.size = sim::instruction_size(ins);
    }
    if (const auto* branch = as<ir::Branch>(ins)) {
      item.is_branch = true;
      item.target = number(branch->target);
      if (item.target < 0) {
        return std::nullopt;
      }
    } else if (const auto* jump = as<ir::Jump>(ins)) {
      item.is_jump = true;
      item.target = number(jump->target);
      item.tail_call = jump->reg_args.empty() && !jump->target.starts_with(".");
    }
    out.items.push_back(item);
  }
  return out;
}

// Returns whether the jump at position `p` of `order` names a label
// that comes next, with only labels between.
bool jumps_to_next(const Layout& fn, const std::vector<int>& order, std::size_t p) {
  const Item& jump = fn.items[order[p]];
  if (!jump.is_jump || jump.target < 0) {
    return false;
  }
  for (std::size_t q = p + 1; q < order.size() && fn.items[order[q]].is_label; ++q) {
    if (fn.items[order[q]].label == jump.target) {
      return true;
    }
  }
  return false;
}

struct Measure {
  long size = 0;
  // The positions of the branches that `expand_long_branches` expands,
  // each with the position of its target.
  std::vector<std::pair<std::size_t, std::size_t>> long_branches;
};

// Returns the size of the function with its instructions in `order`,
// once each jump to the next label is dropped and each branch out of
// reach is expanded. The expansion repeats as `expand_long_branches`
// does, because each one moves the code after it 3 bytes further.
//
// The size leaves out each tail-call stub that `apply_short_jumps`
// drops later. That pass sends every jump to a stub's labels to the
// stub's function, so the stub goes when no branch within reach and no
// operand names its labels, and nothing falls into it.
Measure measure(const Layout& fn, const std::vector<int>& order) {
  const std::size_t m = order.size();
  std::vector<int> size(m);
  std::vector<std::size_t> label_at(static_cast<std::size_t>(fn.labels), 0);
  for (std::size_t p = 0; p < m; ++p) {
    const Item& item = fn.items[order[p]];
    size[p] = jumps_to_next(fn, order, p) ? 0 : item.size;
    if (item.is_label) {
      label_at[item.label] = p;
    }
  }
  std::vector<bool> expanded(m, false);
  std::vector<long> addr(m + 1);
  bool changed = true;
  while (changed) {
    changed = false;
    addr[0] = 0;
    for (std::size_t p = 0; p < m; ++p) {
      addr[p + 1] = addr[p] + size[p] + (expanded[p] ? 3 : 0);
    }
    for (std::size_t p = 0; p < m; ++p) {
      const Item& item = fn.items[order[p]];
      if (!item.is_branch || expanded[p]) {
        continue;
      }
      const long disp = addr[label_at[item.target]] - (addr[p] + 2);
      if (disp < -128 || disp > 127) {
        expanded[p] = true;
        changed = true;
      }
    }
  }
  Measure out;
  out.size = addr[m];
  std::vector<bool> reached(static_cast<std::size_t>(fn.labels), false);
  for (std::size_t p = 0; p < m; ++p) {
    const Item& item = fn.items[order[p]];
    if (expanded[p]) {
      out.long_branches.emplace_back(p, label_at[item.target]);
    } else if (item.is_branch) {
      reached[item.target] = true;
    }
  }
  for (std::size_t p = 1; p < m; ++p) {
    if (!fn.items[order[p]].tail_call || size[p] == 0) {
      continue;
    }
    std::size_t q = p;
    bool live = false;
    while (q > 0 && fn.items[order[q - 1]].is_label) {
      const Item& label = fn.items[order[q - 1]];
      live = live || label.pinned || reached[label.label];
      q -= 1;
    }
    if (q < p && q > 0 && !live && fn.items[order[q - 1]].ends_flow) {
      out.size -= size[p];
    }
  }
  return out;
}

// Returns the instructions in `order`, without the jumps to the next
// label.
Instructions arrange(const Instructions& instrs, const Layout& fn,
                     const std::vector<int>& order) {
  Instructions out;
  out.reserve(order.size());
  for (std::size_t p = 0; p < order.size(); ++p) {
    if (!jumps_to_next(fn, order, p)) {
      out.push_back(instrs[order[p]]);
    }
  }
  return out;
}

// Returns the order with the run from position `i` through `j` moved
// to the end.
std::vector<int> moved_to_end(const std::vector<int>& order, std::size_t i, std::size_t j) {
  std::vector<int> out;
  out.reserve(order.size());
  out.insert(out.end(), order.begin(), order.begin() + static_cast<long>(i));
  out.insert(out.end(), order.begin() + static_cast<long>(j + 1), order.end());
  out.insert(out.end(), order.begin() + static_cast<long>(i),
             order.begin() + static_cast<long>(j + 1));
  return out;
}

// Returns `instrs` with the run from position `s` through `j` moved to
// just after the branch at `b`, which goes to `label` instead and tests
// the opposite condition. When `label` names no label at `b + 1`, it is
// placed there.
Instructions pulled_in(const Instructions& instrs, std::size_t b, std::size_t s, std::size_t j,
                       const std::string& label) {
  Instructions out;
  out.reserve(instrs.size() + 1);
  for (std::size_t p = 0; p < instrs.size(); ++p) {
    if (p >= s && p <= j) {
      continue;
    }
    if (p != b) {
      out.push_back(instrs[p]);
      continue;
    }
    const auto& branch = std::get<ir::Branch>(instrs[p]);
    out.push_back(ir::Branch{.cond = long_branches::invert(branch.cond), .target = label});
    out.insert(out.end(), instrs.begin() + static_cast<long>(s),
               instrs.begin() + static_cast<long>(j + 1));
    const auto* next = as<ir::Label>(instrs[b + 1]);
    if (next == nullptr || next->name != label) {
      out.push_back(ir::Label{.name = label});
    }
  }
  return out;
}

// Returns a label name that `instrs` doesn't use, made from the
// function's name as the other passes make theirs.
std::string fresh_label(const Instructions& instrs, const std::string& fn_name) {
  std::unordered_set<std::string> names;
  for (const auto& ins : instrs) {
    if (const auto* label = as<ir::Label>(ins)) {
      names.insert(label->name);
    }
  }
  for (int n = 0;; ++n) {
    std::string name = "." + fn_name + "@reach@" + std::to_string(n);
    if (!names.contains(name)) {
      return name;
    }
  }
}

// Returns the instructions that the smallest single move makes, or none
// when no move makes the function smaller. A move takes a run to the
// end of the function, or pulls the run that starts at a branch's target
// in after the branch, which then tests the opposite condition and goes
// to the code that followed it. The pulled run is reached by falling
// out of the branch with the flags that the taken branch gave it.
std::optional<Instructions> best_move(const Instructions& instrs, const Layout& fn,
                                      const std::string& fn_name) {
  const std::size_t m = fn.items.size();
  if (m == 0 || !fn.items[m - 1].ends_flow) {
    return std::nullopt;
  }
  std::vector<int> order(m);
  for (std::size_t p = 0; p < m; ++p) {
    order[p] = static_cast<int>(p);
  }
  const Measure now = measure(fn, order);
  if (now.long_branches.empty()) {
    return std::nullopt;
  }
  // A run can only help a branch whose span it overlaps.
  const auto overlaps = [&](std::size_t i, std::size_t j) {
    for (const auto& [b, t] : now.long_branches) {
      const std::size_t lo = b < t ? b : t;
      const std::size_t hi = b < t ? t : b;
      if (i <= hi && j >= lo) {
        return true;
      }
    }
    return false;
  };
  const auto starts_run = [&](std::size_t i) {
    return i > 0 && fn.items[i].is_label && !fn.items[i - 1].is_label &&
           fn.items[i - 1].ends_flow;
  };
  std::optional<std::vector<int>> best_order;
  std::optional<Instructions> best_pull;
  long best_size = now.size;
  for (std::size_t i = 1; i < m; ++i) {
    if (!starts_run(i)) {
      continue;
    }
    std::size_t ends = 0;
    for (std::size_t j = i; j + 1 < m && ends < kMaxRunEnds; ++j) {
      if (!fn.items[j].ends_flow) {
        continue;
      }
      ends += 1;
      if (!overlaps(i, j)) {
        continue;
      }
      std::vector<int> candidate = moved_to_end(order, i, j);
      const long size = measure(fn, candidate).size;
      if (size < best_size) {
        best_size = size;
        best_order = std::move(candidate);
      }
    }
  }
  for (const auto& [b, t] : now.long_branches) {
    std::size_t s = t;
    while (s > 0 && fn.items[s - 1].is_label) {
      s -= 1;
    }
    if (!starts_run(s) || s == b + 1) {
      continue;
    }
    const auto* next = as<ir::Label>(instrs[b + 1]);
    const std::string label = next != nullptr ? next->name : fresh_label(instrs, fn_name);
    std::size_t ends = 0;
    for (std::size_t j = s; j < m && ends < kMaxRunEnds; ++j) {
      if (!fn.items[j].ends_flow) {
        continue;
      }
      ends += 1;
      if (b >= s && b <= j) {
        break;
      }
      Instructions candidate = pulled_in(instrs, b, s, j, label);
      const std::optional<Layout> pulled = describe(candidate);
      std::vector<int> identity(pulled->items.size());
      for (std::size_t p = 0; p < identity.size(); ++p) {
        identity[p] = static_cast<int>(p);
      }
      const long size = measure(*pulled, identity).size;
      if (size < best_size) {
        best_size = size;
        best_order.reset();
        best_pull = arrange(candidate, *pulled, identity);
      }
    }
  }
  if (best_order) {
    return arrange(instrs, fn, *best_order);
  }
  return best_pull;
}

Instructions lay_out(Instructions instrs, const std::string& fn_name) {
  // Each move makes the function smaller, so the loop ends.
  while (true) {
    const std::optional<Layout> fn = describe(instrs);
    if (!fn) {
      return instrs;
    }
    std::optional<Instructions> moved = best_move(instrs, *fn, fn_name);
    if (!moved) {
      return instrs;
    }
    instrs = std::move(*moved);
  }
}

}  // namespace

asm_ast::Program apply_reach_layout(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      fn->instructions = lay_out(std::move(fn->instructions), fn->name);
    }
  }
  return prog;
}

}  // namespace c6502::passes
