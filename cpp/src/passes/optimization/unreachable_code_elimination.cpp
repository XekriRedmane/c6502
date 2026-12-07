/* TAC unreachable-code elimination.

Five steps, run in order on the function's CFG.

1. Drop the unreachable blocks. A walk forward from ENTRY visits every
   block a path of control flow reaches, and every other block goes.
   The code after a `Ret` or a `Jump` up to the next label that a jump
   targets is such a block: the terminator stops the fall-through, and
   the next block is reachable only when some jump names its label. The
   SSA cleanup goes with it: a `PhiArg` in a surviving block whose
   `pred_label` named a dropped block is dropped too.

2. Prune the Phi arguments of dead edges. Constant folding can drop a
   conditional jump (`JumpIfFalse(true)` or `JumpIfTrue(false)` folds
   to nothing), which takes an edge out of the CFG without taking out
   either block. A Phi at the jump's old target with an argument from
   the block that lost its edge has to lose the argument. Each block's
   Phis drop the arguments whose `pred_label` isn't the label of one of
   the block's present predecessors.

3. Fold the Phis with one argument. After steps 1 and 2 (and after the
   driver's earlier passes propagate constants into the arguments), a
   `Phi` left with one argument means `Copy(args[0].source, dst)`, and
   becomes that. A Phi with no arguments, all of whose predecessors
   went, is dropped.

4. Drop the jumps that go to the next block. A block other than the
   last whose terminator has the next block in source order as its only
   successor doesn't need the terminator, since falling through gets
   there. That covers `Jump(L)` when L's block is next, and a
   conditional jump to L when L is next, where the taken edge and the
   fall-through coincide. The same holds when the blocks between hold
   only labels, as the arms of an `&&` whose value went unread leave
   them, as long as no Phi where the jump lands names its edge. A
   `Ret` stays, since its successor is EXIT.

5. Drop the labels nothing names. A `Label(L)` at a block's start goes
   when no remaining jump targets L and no `PhiArg.pred_label` is L. The
   block stays reachable by falling through, so control flow doesn't
   change. The Phi labels have to count in SSA form, or dropping a
   label a Phi names would leave SSA destruction unable to find the
   predecessor block.

The order matters. Step 1 comes before step 2, which uses the
predecessor lists after the cleanup. Steps 1 and 2 come before step 3,
which folds the pruned argument lists. Steps 1 and 2 come before steps
4 and 5, since dropping a dead block takes out the jumps in it, and
step 4 comes before step 5, since dropping a jump can leave its
target's label unused.

The pass doesn't iterate to a fixed point of its own. The driver runs
the whole pipeline again until the function stops changing, so a later
pass's opening is taken in a later sweep.

The blocks left empty by steps 3 and 4 aren't removed. Flattening walks
`block_order` and writes each block's instructions, so an empty block
writes nothing. The edges of the CFG go stale in the process, which
nothing outside the pass sees, since every later pass builds its own
CFG. */
#include "passes/optimization/unreachable_code_elimination.h"

#include <algorithm>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/optimization/cfg.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
using framework::PassContext;
using tac_cfg::BasicBlock;
using tac_cfg::Cfg;
using K = ir::Kind_instruction;
using Labels = std::set<std::string, std::less<>>;

// Returns the target of a jump of any kind, or null.
const std::string* jump_target(const ir::Type_instruction& instr) {
  switch (ir::kind(instr)) {
    case K::Jump:
      return &std::get<ir::Jump>(instr).target;
    case K::JumpIfTrue:
      return &std::get<ir::JumpIfTrue>(instr).target;
    case K::JumpIfFalse:
      return &std::get<ir::JumpIfFalse>(instr).target;
    case K::JumpIfCmp:
      return &std::get<ir::JumpIfCmp>(instr).target;
    case K::JumpIfMasked:
      return &std::get<ir::JumpIfMasked>(instr).target;
    default:
      return nullptr;
  }
}

// Returns the name of the label `blk` starts with, or null.
const std::string* leading_label(const BasicBlock& blk) {
  if (blk.instructions.empty()) {
    return nullptr;
  }
  const auto* label = std::get_if<ir::Label>(&blk.instructions.front());
  return label != nullptr ? &label->name : nullptr;
}

template <class Keep>
void filter_phi_args(BasicBlock& blk, Keep keep) {
  for (auto& instr : blk.instructions) {
    if (auto* phi = std::get_if<ir::Phi>(&instr)) {
      std::erase_if(phi->args, [&](const ir::Type_phi_arg& a) {
        return !keep(std::get<ir::PhiArg>(a));
      });
    }
  }
}

void remove_unreachable_blocks(Cfg& cfg) {
  std::set<int> reachable;
  std::vector<int> stack{tac_cfg::kEntryId};
  while (!stack.empty()) {
    const int bid = stack.back();
    stack.pop_back();
    if (!reachable.insert(bid).second) {
      continue;
    }
    for (const int s : cfg.blocks.at(bid).successors) {
      stack.push_back(s);
    }
  }

  Labels dropped_labels;
  std::vector<int> dropped;
  for (const auto& [bid, blk] : cfg.blocks) {
    if (reachable.contains(bid)) {
      continue;
    }
    dropped.push_back(bid);
    if (const std::string* label = leading_label(blk)) {
      dropped_labels.insert(*label);
    }
  }
  for (const int bid : dropped) {
    cfg.blocks.erase(bid);
  }
  std::erase_if(cfg.block_order, [&](int b) { return !reachable.contains(b); });
  for (auto& [bid, blk] : cfg.blocks) {
    std::erase_if(blk.predecessors, [&](int p) { return !reachable.contains(p); });
    std::erase_if(blk.successors, [&](int s) { return !reachable.contains(s); });
    if (dropped_labels.empty()) {
      continue;
    }
    filter_phi_args(blk, [&](const ir::PhiArg& a) { return !dropped_labels.contains(a.pred_label); });
  }
}

void prune_dead_phi_edges(Cfg& cfg) {
  std::map<int, std::string> leading;
  for (const auto& [bid, blk] : cfg.blocks) {
    if (const std::string* label = leading_label(blk)) {
      leading.emplace(bid, *label);
    }
  }
  for (auto& [bid, blk] : cfg.blocks) {
    const bool has_phi = std::any_of(blk.instructions.begin(), blk.instructions.end(),
                                     [](const ir::Type_instruction& i) { return std::holds_alternative<ir::Phi>(i); });
    if (!has_phi) {
      continue;
    }
    Labels valid;
    for (const int p : blk.predecessors) {
      const auto it = leading.find(p);
      if (it != leading.end()) {
        valid.insert(it->second);
      }
    }
    filter_phi_args(blk, [&](const ir::PhiArg& a) { return valid.contains(a.pred_label); });
  }
}

void fold_singleton_phis(Cfg& cfg) {
  for (auto& [bid, blk] : cfg.blocks) {
    std::vector<ir::Type_instruction> out;
    out.reserve(blk.instructions.size());
    for (auto& instr : blk.instructions) {
      auto* phi = std::get_if<ir::Phi>(&instr);
      if (phi == nullptr) {
        out.push_back(std::move(instr));
        continue;
      }
      if (phi->args.empty()) {
        continue;
      }
      if (phi->args.size() == 1) {
        out.push_back(ir::Copy{.src = std::get<ir::PhiArg>(phi->args.front()).source, .dst = phi->dst});
        continue;
      }
      out.push_back(std::move(instr));
    }
    blk.instructions = std::move(out);
  }
}

// Returns whether `blk` holds nothing but a label, or nothing at all,
// so that control falls through it.
bool passes_through(const BasicBlock& blk) {
  return blk.instructions.empty() ||
         (blk.instructions.size() == 1 && std::holds_alternative<ir::Label>(blk.instructions[0]));
}

// The blocks go last to first, so that a jump dropped from a block lets
// the jumps before it pass through the emptied block.
void remove_useless_jumps(Cfg& cfg) {
  for (std::size_t n = cfg.block_order.size(); n >= 2; --n) {
    const std::size_t i = n - 2;
    const int bid = cfg.block_order[i];
    const int next_bid = cfg.block_order[i + 1];
    BasicBlock& blk = *cfg.blocks.find(bid);
    if (blk.instructions.empty() || jump_target(blk.instructions.back()) == nullptr) {
      continue;
    }
    // The blocks falling through reaches from `blk` before it meets an
    // instruction: the next block, the ones after it that only pass
    // control on, and the first that doesn't.
    std::vector<int> reached{next_bid};
    for (std::size_t k = i + 1;
         k + 1 < cfg.block_order.size() && passes_through(cfg.blocks.at(cfg.block_order[k])); ++k) {
      reached.push_back(cfg.block_order[k + 1]);
    }
    if (std::any_of(blk.successors.begin(), blk.successors.end(), [&](int s) {
          return std::find(reached.begin(), reached.end(), s) == reached.end();
        })) {
      continue;
    }
    // A jump past the next block changes which block enters the one it
    // lands on, which a Phi there names.
    const bool past_next = std::any_of(blk.successors.begin(), blk.successors.end(),
                                       [&](int s) { return s != next_bid; });
    if (past_next &&
        std::ranges::any_of(cfg.blocks.at(reached.back()).instructions,
                            [](const auto& ins) { return std::holds_alternative<ir::Phi>(ins); })) {
      continue;
    }
    blk.instructions.pop_back();
    for (const int s : blk.successors) {
      std::erase(cfg.blocks.find(s)->predecessors, bid);
    }
    blk.successors = {next_bid};
    cfg.blocks.find(next_bid)->predecessors.push_back(bid);
  }
}

void remove_useless_labels(Cfg& cfg) {
  Labels targets;
  for (const auto& [bid, blk] : cfg.blocks) {
    for (const auto& instr : blk.instructions) {
      if (const std::string* t = jump_target(instr)) {
        targets.insert(*t);
      } else if (const auto* phi = std::get_if<ir::Phi>(&instr)) {
        for (const auto& a : phi->args) {
          targets.insert(std::get<ir::PhiArg>(a).pred_label);
        }
      }
    }
  }
  for (auto& [bid, blk] : cfg.blocks) {
    const std::string* label = leading_label(blk);
    if (label != nullptr && !targets.contains(*label)) {
      blk.instructions.erase(blk.instructions.begin());
    }
  }
}

}  // namespace

tac_ast::Function eliminate_unreachable_code(tac_ast::Function fn, const PassContext&) {
  Cfg cfg = tac_cfg::build_cfg(fn);
  remove_unreachable_blocks(cfg);
  prune_dead_phi_edges(cfg);
  fold_singleton_phis(cfg);
  remove_useless_jumps(cfg);
  remove_useless_labels(cfg);
  return tac_cfg::cfg_to_function(fn, cfg);
}

}  // namespace c6502::passes
