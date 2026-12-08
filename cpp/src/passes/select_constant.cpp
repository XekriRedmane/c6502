// The load that ends the taken arm of a branch moves above the branch,
// and the arm's jump becomes the branch, inverted:
//
//   CMP #4                LDX #0
//   BCS .else             CMP #4
//   LDX #0        ->      BCC .end
//   JMP .end            .else:
// .else:                  ...
//   ...
//
// The way into `.else` then carries the constant in X, which X being
// dead at `.else` allows. A load changes N and Z and leaves C and V. A
// branch on C or V takes the load right before it, so the flags reach
// `.end` as before, and `.else` sees the load's N and Z, which have to
// be dead there. A branch on N or Z takes the load above the `CMP` it
// reads, which mustn't touch X, so `.else` sees the compare's flags as
// before, and `.end` sees them in place of the load's. N and Z have to
// be dead at `.end` in both cases. In the second case the reason is
// correctness. In the first it's size, since a test of the constant at
// `.end` is one that branch_value_thread decides on each arm, and
// the rewritten arms leave it a `LDA #0; BEQ` it can't remove.
#include "passes/select_constant.h"

#include <cstddef>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/long_branches.h"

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
  if (isa<ir::A>(reg)) {
    return reads_a(instr) || kills_a(instr);
  }
  if (isa<ir::X>(reg)) {
    return reads_x(instr) || kills_x(instr);
  }
  return reads_y(instr) || kills_y(instr) || sets_up_y(instr);
}

bool reads_n_or_z(const ir::Type_condition& cond) {
  return isa<ir::EQ, ir::NE, ir::MI, ir::PL>(cond);
}

// Returns whether `instrs[at]` is a `Label` named `name`, after any
// other labels from `at` on.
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

}  // namespace

asm_ast::Program apply_select_constant(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      while (rewrite_one(fn->instructions)) {
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
