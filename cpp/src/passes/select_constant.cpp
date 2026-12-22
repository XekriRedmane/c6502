// The load that ends the fall-through arm of a branch moves above the
// branch, and the arm's jump becomes the branch, inverted.
//
//   CMP #4                CMP #4
//   BCS .else             LDX #0
//   LDX #0        ->      BCC .end
//   JMP .end            .else:
// .else:                  ...
//   ...
//
// The way into `.else` then carries the constant in X, which X being
// dead at `.else` allows. A load changes N and Z and leaves C and V. A
// branch on C or V takes the load right before it, so C and V reach
// `.end` as before, and `.else` sees the load's N and Z, which have to
// be dead there. A branch on N or Z takes the load above the `CMP` it
// reads, which mustn't touch X, so `.else` sees the compare's flags as
// before, and `.end` sees them in place of the load's. N and Z have to
// be dead at `.end` in both cases, in the second for correctness, and
// in the first because branch_value_thread decides a test of the
// constant at `.end` on each arm only while the arms keep their loads
// and the jump.
#include "passes/select_constant.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/long_branches.h"
#include "passes/redundant_compare.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using Instructions = std::vector<ir::Type_instruction>;

// Returns the register `instr` loads with a constant, or null.
const ir::Type_reg* constant_load(const ir::Type_instruction& instr) {
  const auto* m = as<ir::Mov>(instr);
  if (m == nullptr || m->is_volatile || !isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(m->src)) {
    return nullptr;
  }
  const auto* r = as<ir::Reg>(m->dst);
  return r != nullptr ? &r->reg : nullptr;
}

bool dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx, const ir::Type_reg& reg) {
  if (isa<ir::A>(reg)) {
    return a_dead_at(instrs, labels, idx);
  }
  if (isa<ir::X>(reg)) {
    return x_dead_at(instrs, labels, idx);
  }
  return y_dead_at(instrs, labels, idx);
}

// Returns whether `instr` reads or writes `reg`.
bool touches(const ir::Type_instruction& instr, const ir::Type_reg& reg) {
  const Effects e = effects(instr);
  return ((e.reads | e.writes) & loc_of(reg)) != 0;
}

bool reads_n_or_z(const ir::Type_condition& cond) {
  return isa<ir::EQ, ir::NE, ir::MI, ir::PL>(cond);
}

// Returns whether the run of labels that starts at `instrs[at]` holds
// one named `name`.
bool label_at(const Instructions& instrs, std::size_t at, const std::string& name) {
  for (std::size_t k = at; k < instrs.size(); ++k) {
    const auto* label = as<ir::Label>(instrs[k]);
    if (label == nullptr) {
      return false;
    }
    if (label->name == name) {
      return true;
    }
  }
  return false;
}

bool rewrite_one(Instructions& instrs) {
  const LabelMap labels(instrs);
  for (std::size_t b = 0; b + 3 < instrs.size(); ++b) {
    const auto* br = as<ir::Branch>(instrs[b]);
    if (br == nullptr) {
      continue;
    }
    const ir::Type_reg* reg = constant_load(instrs[b + 1]);
    const auto* jump = as<ir::Jump>(instrs[b + 2]);
    if (reg == nullptr || jump == nullptr || !jump->target.starts_with(".") ||
        !label_at(instrs, b + 3, br->target)) {
      continue;
    }
    const long end = labels.find(jump->target);
    if (end < 0 || !dead_at(instrs, labels, b + 3, *reg) ||
        !flags_dead_at(instrs, labels, static_cast<std::size_t>(end))) {
      continue;
    }
    std::size_t at = b;
    if (reads_n_or_z(br->cond)) {
      if (b == 0 || !isa<ir::Compare>(instrs[b - 1]) || touches(instrs[b - 1], *reg)) {
        continue;
      }
      at = b - 1;
    } else if (!flags_dead_at(instrs, labels, b + 3)) {
      continue;
    }
    ir::Type_instruction load = instrs[b + 1];
    instrs[b] = ir::Branch{.cond = long_branches::invert(br->cond), .target = jump->target};
    instrs.erase(instrs.begin() + static_cast<long>(b) + 1,
                 instrs.begin() + static_cast<long>(b) + 3);
    instrs.insert(instrs.begin() + static_cast<long>(at), std::move(load));
    return true;
  }
  return false;
}

// Returns the index of the first label of the run that holds `instrs[i]`.
std::size_t run_start(const Instructions& instrs, std::size_t i) {
  while (i > 0 && isa<ir::Label>(instrs[i - 1])) {
    --i;
  }
  return i;
}

// Returns the index of the first instruction after the run of labels
// that starts at `i`.
std::size_t run_end(const Instructions& instrs, std::size_t i) {
  while (i < instrs.size() && isa<ir::Label>(instrs[i])) {
    ++i;
  }
  return i;
}

// Returns the branches and jumps into the run of labels [s, e), or none
// when a label operand names one of them.
std::optional<std::vector<long>> ways_into(const redundant_compare::LabelRefs& refs,
                                           const Instructions& instrs, std::size_t s,
                                           std::size_t e) {
  std::vector<long> ways;
  for (std::size_t k = s; k < e; ++k) {
    const std::vector<long>* r = refs.get(std::get<ir::Label>(instrs[k]).name);
    if (r == nullptr) {
      continue;
    }
    if (std::find(r->begin(), r->end(), -1) != r->end()) {
      return std::nullopt;
    }
    ways.insert(ways.end(), r->begin(), r->end());
  }
  return ways;
}

bool falls_through(const ir::Type_instruction& instr) {
  return !isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(instr);
}

// Rewrites a branch to an arm that nothing else enters,
//
//   CMP #c               LDX #k
//   BEQ .arm             CMP #c
//   ...          ->      BEQ .end
// .arm:                  ...
//   LDX #k
//   JMP .end
//
// with the arm gone. The way past the branch sees X, and the flags when
// the branch reads C or V, as the load leaves them, so they have to be
// dead there. A branch on N or Z takes the load above its compare, and
// then `.end` sees the compare's N and Z, which have to be dead there.
bool rewrite_taken(Instructions& instrs) {
  const LabelMap labels(instrs);
  const redundant_compare::LabelRefs refs = redundant_compare::label_refs(instrs);
  for (std::size_t b = 0; b + 1 < instrs.size(); ++b) {
    const auto* br = as<ir::Branch>(instrs[b]);
    if (br == nullptr) {
      continue;
    }
    const long target = labels.find(br->target);
    if (target <= static_cast<long>(b) + 1) {
      continue;
    }
    const std::size_t s = run_start(instrs, static_cast<std::size_t>(target));
    const std::size_t e = run_end(instrs, s);
    if (s <= b + 1 || falls_through(instrs[s - 1]) || e + 1 >= instrs.size()) {
      continue;
    }
    const ir::Type_reg* reg = constant_load(instrs[e]);
    const auto* jump = as<ir::Jump>(instrs[e + 1]);
    if (reg == nullptr || jump == nullptr || !jump->target.starts_with(".") ||
        !jump->reg_args.empty()) {
      continue;
    }
    const long end = labels.find(jump->target);
    const auto ways = ways_into(refs, instrs, s, e);
    if (end < 0 || (static_cast<std::size_t>(end) >= s && static_cast<std::size_t>(end) < e) ||
        !ways || ways->size() != 1 || !dead_at(instrs, labels, b + 1, *reg)) {
      continue;
    }
    std::size_t at = b;
    if (reads_n_or_z(br->cond)) {
      if (b == 0 || !isa<ir::Compare>(instrs[b - 1]) || touches(instrs[b - 1], *reg) ||
          !flags_dead_at(instrs, labels, static_cast<std::size_t>(end))) {
        continue;
      }
      at = b - 1;
    } else if (!flags_dead_at(instrs, labels, b + 1)) {
      continue;
    }
    ir::Type_instruction load = instrs[e];
    std::get<ir::Branch>(instrs[b]).target = jump->target;
    instrs.erase(instrs.begin() + static_cast<long>(s), instrs.begin() + static_cast<long>(e) + 2);
    // A jump over the arm now jumps to the next instruction.
    if (const auto* over = as<ir::Jump>(instrs[s - 1]);
        over != nullptr && over->reg_args.empty() && label_at(instrs, s, over->target)) {
      instrs.erase(instrs.begin() + static_cast<long>(s) - 1);
    }
    instrs.insert(instrs.begin() + static_cast<long>(at), std::move(load));
    return true;
  }
  return false;
}

void rewrite_arms(Instructions& instrs, bool late) {
  while (rewrite_one(instrs) || (late && rewrite_taken(instrs))) {
  }
}

// Returns the move of a constant into A at `i`, or null.
const ir::Mov* constant_into_a(const Instructions& instrs, long i) {
  if (i < 0) {
    return nullptr;
  }
  const ir::Type_reg* reg = constant_load(instrs[static_cast<std::size_t>(i)]);
  return reg != nullptr && isa<ir::A>(*reg) ? &std::get<ir::Mov>(instrs[static_cast<std::size_t>(i)])
                                            : nullptr;
}

// Returns `instrs` with the join whose labels start at `s` taking its
// value in `reg` in place of A: each way in that loads A with a constant
// loads `reg`, and the join's `STA m` becomes a store of `reg`. Returns
// none when a way in doesn't load A with a constant right before it,
// a branch enters, fewer than two ways enter, or `reg` or A is live
// after the store.
std::optional<Instructions> renamed_join(const Instructions& instrs, const LabelMap& labels,
                                         const redundant_compare::LabelRefs& refs, std::size_t s,
                                         const ir::Type_reg& reg) {
  const std::size_t e = run_end(instrs, s);
  if (e >= instrs.size()) {
    return std::nullopt;
  }
  const auto* store = as<ir::Mov>(instrs[e]);
  if (store == nullptr || store->is_volatile || !is_reg_a(store->src) ||
      !isa<ir::Data, ir::ZP>(store->dst) || !a_dead_at(instrs, labels, e + 1) ||
      !dead_at(instrs, labels, e + 1, reg)) {
    return std::nullopt;
  }
  const auto ways = ways_into(refs, instrs, s, e);
  if (!ways) {
    return std::nullopt;
  }
  std::vector<long> loads;
  for (const long w : *ways) {
    if (!isa<ir::Jump>(instrs[static_cast<std::size_t>(w)]) ||
        constant_into_a(instrs, w - 1) == nullptr) {
      return std::nullopt;
    }
    loads.push_back(w - 1);
  }
  if (s > 0 && falls_through(instrs[s - 1])) {
    if (constant_into_a(instrs, static_cast<long>(s) - 1) == nullptr) {
      return std::nullopt;
    }
    loads.push_back(static_cast<long>(s) - 1);
  }
  if (loads.size() < 2) {
    return std::nullopt;
  }
  Instructions out = instrs;
  for (const long i : loads) {
    std::get<ir::Mov>(out[static_cast<std::size_t>(i)]).dst = ir::Reg{.reg = reg};
  }
  std::get<ir::Mov>(out[e]).src = ir::Reg{.reg = reg};
  return out;
}

// Changes the register of a join to X or Y, of those in `regs`, where
// that lets `rewrite_arms` take more arms, which it measures by the
// instructions left.
bool rename_one(Instructions& instrs, const std::vector<ir::Type_reg>& regs) {
  const LabelMap labels(instrs);
  const redundant_compare::LabelRefs refs = redundant_compare::label_refs(instrs);
  for (std::size_t s = 0; s < instrs.size(); ++s) {
    if (!isa<ir::Label>(instrs[s]) || (s > 0 && isa<ir::Label>(instrs[s - 1]))) {
      continue;
    }
    for (const ir::Type_reg& reg : regs) {
      auto renamed = renamed_join(instrs, labels, refs, s, reg);
      if (!renamed) {
        continue;
      }
      rewrite_arms(*renamed, /*late=*/true);
      if (renamed->size() < instrs.size()) {
        instrs = std::move(*renamed);
        return true;
      }
    }
  }
  return false;
}

}  // namespace

asm_ast::Program apply_select_constant(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_arms(fn->instructions, /*late=*/false);
    }
  }
  return prog;
}

asm_ast::Program apply_late_select_constant(asm_ast::Program prog, const NameSet& promised,
                                            const NameSet& keeps_x, const NameSet& keeps_y) {
  for (auto& tl : prog.top_level) {
    // The liveness walks take a return for the end of every path. A
    // promised function's returns read N and Z, and an `RTS` that
    // `apply_jump_table_returns` puts in a case goes on at the table's
    // `return_to`.
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr || promised.contains(fn->name) ||
        std::any_of(fn->instructions.begin(), fn->instructions.end(),
                    [](const auto& i) { return isa<ir::JumpTable>(i); })) {
      continue;
    }
    rewrite_arms(fn->instructions, /*late=*/true);
    std::vector<ir::Type_reg> regs;
    if (!keeps_x.contains(fn->name)) {
      regs.push_back(ir::X{});
    }
    if (!keeps_y.contains(fn->name)) {
      regs.push_back(ir::Y{});
    }
    while (rename_one(fn->instructions, regs)) {
    }
  }
  return prog;
}

}  // namespace c6502::passes
