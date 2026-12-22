// Asm-level SSA destruction.
//
// Lowers every `Phi` to `Mov`s on the edges into its block. After this
// pass no `Phi` is left, and the function is ordinary asm, ready for
// `replace_pseudoregisters`, which has no `Phi` handling.
//
// For each `Phi` in a block M,
//
//     Phi(dst, [(pred_label_1, src_1), ..., (pred_label_n, src_n)])
//
// one `Mov(src_k, dst)` goes on the edge from pred_k to M.
//
// Splitting critical edges. Asm SSA differs from TAC SSA here: a
// predecessor can end with a `Branch`, which reads the flags, and a
// `Mov` between the branch and the instruction that set its flags
// would change them (LDA sets N and Z). So every edge from a block that
// ends in a `Branch` to a block with `Phi`s gets a new block on it, and
// the moves go in the new block. An edge from a block that ends in a
// `Jump` takes the moves before the `Jump`, which reads no flag, so it
// isn't split.
//
// The order of a parallel copy. Several `Phi`s in one block give
// several moves on each edge, which `order_parallel_copies`
// (parallel_copies.cpp) orders as the TAC `from_ssa` does, breaking a
// cycle with a new temporary `.<funcname>@asm_cycle_tmp@<N>`. A move of
// a frame byte loads Y with the slot's offset, so `keep_y_through_copies`
// then puts the move into Y after it and the moves that read Y before
// it. When no move gives Y a value of its own and the code after the
// edge reads Y, the moves go between a push and a pull of Y
// (`keep_live_y`).
#include "passes/optimization_asm/ssa_destruction.h"

#include <algorithm>
#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

#include "ordered_map.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/optimization_asm/owned_cfg.h"
#include "passes/optimization_asm/parallel_copies.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_terminator(const ir::Type_instruction& instr) {
  return isa<ir::Jump, ir::Branch, ir::Return, ir::Ret>(instr);
}

// Returns the labels of the blocks that hold one `Phi` or more.
std::set<std::string, std::less<>> phi_bearing_labels(
    const std::vector<ir::Type_instruction>& instrs) {
  std::set<std::string, std::less<>> out;
  const std::string* current = nullptr;
  for (const auto& instr : instrs) {
    if (const auto* l = as<ir::Label>(instr)) {
      current = &l->name;
    } else if (isa<ir::Phi>(instr) && current != nullptr) {
      out.insert(*current);
    }
  }
  return out;
}

// Returns, for each index i, the name of the last `Label` at or before
// i, or nothing for an instruction before every label.
std::vector<std::optional<std::string>> block_leading_label_index(
    const std::vector<ir::Type_instruction>& instrs) {
  std::vector<std::optional<std::string>> out(instrs.size());
  std::optional<std::string> current;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (const auto* l = as<ir::Label>(instrs[i])) {
      current = l->name;
    }
    out[i] = current;
  }
  return out;
}

ir::Type_condition inverted(const ir::Type_condition& cond) {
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
  return cond;
}

// The most moves a split block put right after its branch may take,
// one for each `Phi` of its merge.
constexpr std::size_t kMaxInlineSplitMoves = 2;

// Returns the number of `Phi`s in the block whose leading label is
// `label`.
std::size_t phi_count(const std::vector<ir::Type_instruction>& instrs, const std::string& label) {
  std::size_t n = 0;
  bool in_block = false;
  for (const auto& instr : instrs) {
    if (const auto* l = as<ir::Label>(instr)) {
      if (in_block) {
        break;
      }
      in_block = l->name == label;
    } else if (in_block) {
      if (!isa<ir::Phi>(instr)) {
        break;
      }
      ++n;
    }
  }
  return n;
}

std::string mint_split_label(const std::string& fn_name, int n) {
  return "." + fn_name + "@asm_ssa_split@" + std::to_string(n);
}

// In every `Phi` of the block whose leading label is `merge_label`,
// renames the first argument from `old_pred_label` to `new_pred_label`.
// A `Phi` has one argument per edge, so it has two from P only when P
// ends in a `Branch` to the label right after it and both of P's edges
// go to the merge. `to_ssa` adds the taken edge's argument first, and
// the taken edge is split first, so each split takes one of the two.
void rewrite_phi_pred_label(std::vector<ir::Type_instruction>& instrs,
                            const std::string& merge_label, const std::string& old_pred_label,
                            const std::string& new_pred_label) {
  bool in_target_block = false;
  for (auto& instr : instrs) {
    if (const auto* l = as<ir::Label>(instr)) {
      in_target_block = l->name == merge_label;
      continue;
    }
    if (!in_target_block) {
      continue;
    }
    auto* phi = as<ir::Phi>(instr);
    if (phi == nullptr) {
      // The block's `Phi`s are behind it.
      in_target_block = false;
      continue;
    }
    for (auto& a : phi->args) {
      auto& arg = std::get<ir::AsmPhiArg>(a);
      if (arg.pred_label == old_pred_label) {
        arg.pred_label = new_pred_label;
        break;
      }
    }
  }
}

// Puts a new block on every edge from a block that ends in a `Branch`
// to a block with `Phi`s, so that the moves of the destruction land
// where they can't change the branch's flags. There are two cases.
//   - `Branch(cond, M_label)` to M, the branch's taken target. A new
//     label `L_split` is made, the branch goes to it, and `Label(L_split);
//     Jump(M_label)` goes right before the labels in front of M when
//     the instruction before them doesn't fall through, so the block
//     falls into M and `branch_to_next_drop` drops its jump. Otherwise,
//     when a label follows the branch, the fall-through edge isn't
//     split too, and M has at most `kMaxInlineSplitMoves` `Phi`s, it
//     goes right after the branch, which is inverted to go to that
//     label. Failing both, it goes at the end of the function, where
//     the block often takes a long branch to reach it and a `JMP` back.
//     The moves go between the label and the jump later.
//   - `Branch(cond, _)` followed in source order by `Label(M)`, so that
//     M is the branch's fall-through. `Label(L_split)` goes between the
//     branch and `Label(M)`, and the branch falls through into the new
//     block, which falls through to M, with no new jump. The moves go
//     between `L_split` and `Label(M)`.
// In both cases each `Phi` argument of M that named the predecessor P
// is renamed to name `L_split`, so that the destruction finds the new
// block for it.
ir::Function split_critical_edges_for_phi_merges(const ir::Function& fn) {
  std::vector<ir::Type_instruction> instrs = fn.instructions;
  const auto phi_merges = phi_bearing_labels(instrs);
  if (phi_merges.empty()) {
    return fn;
  }
  int split_counter = 0;
  // Each is (insert position, new label, label of the merge).
  std::vector<std::tuple<std::size_t, std::string, std::string>> fall_through_inserts;
  // Each is (new label, label of the merge, label of the predecessor,
  // index of the branch).
  std::vector<std::tuple<std::string, std::string, std::string, std::size_t>> taken_appends;
  const auto pred_label_at = block_leading_label_index(instrs);
  std::unordered_map<std::string, std::size_t> label_at;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (const auto* l = as<ir::Label>(instrs[i])) {
      label_at.emplace(l->name, i);
    }
  }

  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const auto* branch = as<ir::Branch>(instrs[i]);
    if (branch == nullptr) {
      continue;
    }
    // The predecessor is the block that holds the branch, named by the
    // last label at or before it. After SSA construction every block
    // has one.
    const auto& p_label = pred_label_at[i];
    if (!p_label) {
      continue;
    }
    if (phi_merges.contains(branch->target)) {
      std::string split_label = mint_split_label(fn.name, split_counter++);
      taken_appends.emplace_back(split_label, branch->target, *p_label, i);
      instrs[i] = ir::Branch{.cond = branch->cond, .target = split_label};
    }
    const std::size_t next_idx = i + 1;
    if (next_idx < instrs.size()) {
      if (const auto* l = as<ir::Label>(instrs[next_idx]); l != nullptr && phi_merges.contains(l->name)) {
        fall_through_inserts.emplace_back(next_idx, mint_split_label(fn.name, split_counter++),
                                          l->name);
      }
    }
  }

  // Each is (insert position, instructions), applied from the last
  // position to the first, so that an insert doesn't move the positions
  // of those still to go. A fall-through insert and a taken block put
  // after its branch follow a `Branch`, each its own, and a taken block
  // put in front of its merge follows a `Jump`, `Return`, or `Ret`, so
  // no two kinds share a position. Taken blocks that share one keep
  // their order.
  std::set<std::size_t> split_fall_through;
  for (const auto& insert : fall_through_inserts) {
    split_fall_through.insert(std::get<0>(insert) - 1);
  }
  std::vector<std::pair<std::size_t, std::vector<ir::Type_instruction>>> inserts;
  for (const auto& [split_label, target_label, old_pred_label, branch_at] : taken_appends) {
    std::size_t at = label_at.at(target_label);
    while (at > 0 && isa<ir::Label>(instrs[at - 1])) {
      --at;
    }
    const auto* next = branch_at + 1 < instrs.size() ? as<ir::Label>(instrs[branch_at + 1])
                                                     : nullptr;
    if (at > 0 && isa<ir::Jump, ir::Return, ir::Ret>(instrs[at - 1])) {
    } else if (next != nullptr && !split_fall_through.contains(branch_at) &&
               phi_count(instrs, target_label) <= kMaxInlineSplitMoves) {
      // Next to the branch, both the inverted branch and the block's
      // jump back to M stay short. A block of many moves goes at the end
      // instead, where it doesn't push the code after the branch out of
      // other branches' reach.
      const auto& branch = std::get<ir::Branch>(instrs[branch_at]);
      instrs[branch_at] = ir::Branch{.cond = inverted(branch.cond), .target = next->name};
      at = branch_at + 1;
    } else {
      at = instrs.size();
    }
    inserts.emplace_back(at, std::vector<ir::Type_instruction>{
                                 ir::Label{.name = split_label}, ir::Jump{.target = target_label}});
    rewrite_phi_pred_label(instrs, target_label, old_pred_label, split_label);
  }
  for (const auto& [insert_pos, split_label, target_label] : fall_through_inserts) {
    // The merge's predecessor by the fall-through is the block that
    // holds the branch at `insert_pos - 1`.
    const auto& old_pred_label = pred_label_at[insert_pos - 1];
    if (old_pred_label) {
      rewrite_phi_pred_label(instrs, target_label, *old_pred_label, split_label);
    }
    inserts.emplace_back(insert_pos,
                         std::vector<ir::Type_instruction>{ir::Label{.name = split_label}});
  }
  std::stable_sort(inserts.begin(), inserts.end(),
                   [](const auto& a, const auto& b) { return a.first > b.first; });
  for (std::size_t k = 0; k < inserts.size();) {
    std::size_t end = k;
    std::vector<ir::Type_instruction> run;
    while (end < inserts.size() && inserts[end].first == inserts[k].first) {
      run.insert(run.end(), inserts[end].second.begin(), inserts[end].second.end());
      ++end;
    }
    instrs.insert(instrs.begin() + static_cast<std::ptrdiff_t>(inserts[k].first), run.begin(),
                  run.end());
    k = end;
  }
  return ir::Function{.name = fn.name,
                      .is_global = fn.is_global,
                      .params = fn.params,
                      .instructions = std::move(instrs)};
}

// Sends each move of a non-register, non-immediate source into X or Y
// through A, so that the result can be assembled after
// `replace_pseudoregisters`. A `Phi` whose destination the coloring put
// in X or Y can have arguments whose source is still a Pseudo (a
// parameter, an address-taken local, a static, which stay symbolic
// until `replace_pseudoregisters`). The 6502 has no `LDX (zp),Y` or
// `LDY (zp),Y`, so a direct move from a frame, stack, or indirect byte
// into X or Y can't be assembled. Which Pseudos become zero-page or
// `Data` bytes, which could be, isn't known here, so every source but
// an immediate or a register goes through A.
std::vector<ir::Mov> safe_dst_xy_split(std::vector<ir::Mov> movs) {
  if (movs.empty()) {
    return movs;
  }
  std::vector<ir::Mov> out;
  out.reserve(movs.size());
  const ir::Reg reg_a{.reg = ir::A{}};
  for (auto& m : movs) {
    const auto* dst = as<ir::Reg>(m.dst);
    if (dst != nullptr && isa<ir::X, ir::Y>(dst->reg) && !isa<ir::Imm, ir::Reg>(m.src)) {
      out.push_back(ir::Mov{.src = m.src, .dst = reg_a});
      out.push_back(ir::Mov{.src = reg_a, .dst = m.dst});
    } else {
      out.push_back(std::move(m));
    }
  }
  return out;
}

// Returns the moves of one edge, with Y saved on the hardware stack
// around them when Y holds a value that the code after the edge reads
// and a move writes Y. The allocator sees a `Phi` as its moves, so it
// keeps a value out of Y across one whose moves load Y with a slot's
// offset, but a cycle's temporary is made after the allocation and
// takes a frame byte, whose `LDY #off` would overwrite that value. A
// move into Y from another place gives Y the value the code after the
// edge reads, and `keep_y_through_copies` has ordered the moves around
// it. A move of Y to itself emits nothing, so it gives Y no value. No
// `Phi` writes A, and every move of memory goes through A, so A is free.
std::vector<ir::Type_instruction> keep_live_y(const std::vector<ir::Mov>& movs, bool y_live_after,
                                              PseudoHomes homes) {
  std::vector<ir::Type_instruction> out(movs.begin(), movs.end());
  if (!y_live_after) {
    return out;
  }
  bool writes_y = false;
  for (const ir::Mov& m : movs) {
    if (is_reg_y(m.dst) && !is_reg_y(m.src)) {
      return out;
    }
    for (const ir::Type_operand* op : {&m.src, &m.dst}) {
      const auto* p = as<ir::Pseudo>(*op);
      if (p != nullptr && p->name.find("@asm_cycle_tmp@") != std::string::npos) {
        homes.named.insert_or_assign(p->name, kHomeFrame);
      }
    }
    writes_y = writes_y || (effects(m, homes).writes & kLocY) != 0;
  }
  if (!writes_y) {
    return out;
  }
  const ir::Reg a{.reg = ir::A{}};
  const ir::Reg y{.reg = ir::Y{}};
  out.insert(out.begin(), {ir::Mov{.src = y, .dst = a}, ir::Push{.src = a}});
  out.push_back(ir::Pop{.dst = a});
  out.push_back(ir::Mov{.src = a, .dst = y});
  return out;
}

}  // namespace

ir::Function from_ssa(const ir::Function& input, const NameSet* frame) {
  const ir::Function fn = split_critical_edges_for_phi_merges(input);
  OwnedCfg cfg = build_owned_cfg(fn);
  std::unordered_map<std::string, int> label_to_block;
  for (std::size_t id = 0; id < cfg.code.size(); ++id) {
    const auto& code = cfg.code[id];
    if (!code.empty()) {
      if (const auto* l = as<ir::Label>(code[0])) {
        label_to_block[l->name] = static_cast<int>(id);
      }
    }
  }
  int cycle_counter = 0;
  // The homes the allocator gave: a frame byte for each name in
  // `frame`, and an absolute address or a register for the others.
  PseudoHomes homes{.others = kHomeAbsolute};
  if (frame != nullptr) {
    for (const std::string& name : *frame) {
      homes.named.insert_or_assign(name, kHomeFrame);
    }
  }
  const LabelMap labels(fn.instructions);
  // Returns whether Y is live after the `Phi`s of the block that starts
  // at the label `name`.
  const auto y_live_after_phis = [&](const std::string& name) {
    std::size_t at = static_cast<std::size_t>(labels.find(name)) + 1;
    while (at < fn.instructions.size() && isa<ir::Phi>(fn.instructions[at])) {
      ++at;
    }
    return at < fn.instructions.size() && !y_dead_at(fn.instructions, labels, at, homes);
  };

  for (const int id : cfg.graph.block_order) {
    std::vector<ir::Phi> phis;
    for (const auto& instr : cfg.code[id]) {
      if (const auto* phi = as<ir::Phi>(instr)) {
        phis.push_back(*phi);
      }
    }
    if (phis.empty()) {
      continue;
    }
    const auto* head = as<ir::Label>(cfg.code[id][0]);
    const bool y_live = frame != nullptr && (head == nullptr || y_live_after_phis(head->name));
    OrderedMap<std::string, std::vector<ir::Mov>> per_pred;
    for (const auto& phi : phis) {
      for (const auto& a : phi.args) {
        const auto& arg = std::get<ir::AsmPhiArg>(a);
        std::vector<ir::Mov>* movs = per_pred.find(arg.pred_label);
        if (movs == nullptr) {
          movs = &per_pred.insert_or_assign(arg.pred_label, {});
        }
        movs->push_back(ir::Mov{.src = arg.source, .dst = phi.dst});
      }
    }
    for (auto& [pred_label, movs] : per_pred) {
      const auto it = label_to_block.find(pred_label);
      if (it == label_to_block.end()) {
        // The predecessor was dropped, so the argument is dead.
        continue;
      }
      std::vector<ir::Mov> ordered = order_parallel_copies(std::move(movs), fn.name, cycle_counter);
      if (frame != nullptr) {
        ordered = keep_y_through_copies(std::move(ordered), *frame, fn.name, cycle_counter);
      }
      ordered = safe_dst_xy_split(std::move(ordered));
      const std::vector<ir::Type_instruction> copies = keep_live_y(ordered, y_live, homes);
      auto& pred_code = cfg.code[it->second];
      std::size_t insert_pos = pred_code.size();
      if (!pred_code.empty() && is_terminator(pred_code.back())) {
        // The predecessors that weren't split end with a `Jump`,
        // `Return`, or `Ret`, since those that end in a `Branch` now go
        // through a split block. The moves go before a `Jump`, which
        // reads no flag. A `Return` or `Ret` would mean a `Phi` at EXIT,
        // which can't be.
        --insert_pos;
      }
      pred_code.insert(pred_code.begin() + static_cast<std::ptrdiff_t>(insert_pos),
                       copies.begin(), copies.end());
    }
    auto& code = cfg.code[id];
    std::erase_if(code, [](const ir::Type_instruction& i) { return isa<ir::Phi>(i); });
  }
  return owned_cfg_to_function(fn, cfg);
}

}  // namespace c6502::passes
