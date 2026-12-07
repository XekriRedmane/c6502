// Tests the byte read through a pointer before stepping the pointer.
//
// `c = *p++; if (c == 0) ...` reads the byte, steps the pointer, and
// then tests the byte again with `ORA #0`, since the INC of the step set
// N and Z from the pointer. The pass moves the step past the test.
//
//     LDA (p),Y                  LDA (p),Y
//     INC p                      BEQ .t
//     BNE .done        ->        INC p
//     INC p+1                    BNE .done
//     .done:                     INC p+1
//     ORA #0                     .done:
//     BEQ .t
//
// On the path the branch takes, the step is no longer made, so the
// pointer must be dead at the branch's target.
#include "passes/test_before_step.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_licm.h"
#include "passes/asm_liveness.h"
#include "passes/walking_y.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using walking_y::is_slot_byte;
using walking_y::pointer_dead_at;
using walking_y::zp_byte;

using InstrVec = std::vector<ir::Type_instruction>;

// Returns whether `ins` leaves N and Z set from the value it puts in A.
bool sets_nz_from_a(const ir::Type_instruction& ins) {
  if (const auto* mov = as<ir::Mov>(ins)) {
    return is_reg_a(mov->dst);
  }
  if (const auto* op = as<ir::And>(ins)) {
    return is_reg_a(op->dst);
  }
  if (const auto* op = as<ir::Or>(ins)) {
    return is_reg_a(op->dst);
  }
  if (const auto* op = as<ir::Xor>(ins)) {
    return is_reg_a(op->dst);
  }
  return false;
}

bool is_or_zero(const ir::Type_instruction& ins) {
  const auto* op = as<ir::Or>(ins);
  if (op == nullptr || !is_reg_a(op->dst)) {
    return false;
  }
  const auto* imm = as<ir::Imm>(op->src);
  return imm != nullptr && imm->value == 0;
}

// Returns the instructions with the step at `i` moved past the test
// after it, or nothing when that doesn't apply. See
// `apply_test_before_step`.
std::optional<InstrVec> test_before_step(const InstrVec& instrs, const LabelMap& labels,
                                         std::size_t i, const SymbolAddrs* zp_symbols) {
  if (i + 5 >= instrs.size()) {
    return std::nullopt;
  }
  // The `ORA #0` is redundant when the last instruction before the step
  // that sets N and Z set them from A. A store of a register to a byte
  // in between changes neither.
  std::size_t setter = i;
  while (setter > 0) {
    const auto* mov = as<ir::Mov>(instrs[setter - 1]);
    if (mov == nullptr || !isa<ir::Reg>(mov->src) || !isa<ir::Data, ir::ZP>(mov->dst)) {
      break;
    }
    --setter;
  }
  if (setter == 0 || !sets_nz_from_a(instrs[setter - 1])) {
    return std::nullopt;
  }
  const auto* inc = as<ir::Inc>(instrs[i]);
  const auto* branch = as<ir::Branch>(instrs[i + 1]);
  const auto* inc_hi = as<ir::Inc>(instrs[i + 2]);
  const auto* label = as<ir::Label>(instrs[i + 3]);
  const auto* test = as<ir::Branch>(instrs[i + 5]);
  if (inc == nullptr || branch == nullptr || !isa<ir::NE>(branch->cond) || inc_hi == nullptr ||
      label == nullptr || label->name != branch->target || !is_or_zero(instrs[i + 4]) ||
      test == nullptr || !isa<ir::EQ, ir::NE, ir::MI, ir::PL>(test->cond)) {
    return std::nullopt;
  }
  const auto hi = zp_byte(inc_hi->dst, zp_symbols);
  if (!hi || !is_slot_byte(inc_hi->dst)) {
    return std::nullopt;
  }
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto target = asm_licm::branch_or_jump_target(instrs[k]);
    if (k != i + 1 && target && *target == label->name) {
      return std::nullopt;
    }
  }
  const long t = labels.find(test->target);
  if (t < 0 || !flags_dead_at(instrs, labels, i + 6)) {
    return std::nullopt;
  }
  const auto target = static_cast<std::size_t>(t);
  if (is_reg_y(inc->dst)) {
    if (!y_dead_at(instrs, labels, target) ||
        !pointer_dead_at(instrs, labels, target, *hi - 1, zp_symbols, true)) {
      return std::nullopt;
    }
  } else {
    const auto lo = zp_byte(inc->dst, zp_symbols);
    if (!lo || *lo + 1 != *hi || !is_slot_byte(inc->dst) ||
        !pointer_dead_at(instrs, labels, target, *lo, zp_symbols)) {
      return std::nullopt;
    }
  }
  InstrVec out;
  out.reserve(instrs.size() - 1);
  out.insert(out.end(), instrs.begin(), instrs.begin() + static_cast<std::ptrdiff_t>(i));
  out.push_back(instrs[i + 5]);
  out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(i),
             instrs.begin() + static_cast<std::ptrdiff_t>(i + 4));
  out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(i + 6), instrs.end());
  return out;
}

}  // namespace

asm_ast::Program apply_test_before_step(asm_ast::Program prog, const SymbolAddrs* zp_symbols) {
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    for (std::size_t i = 0; i + 4 < fn->instructions.size(); ++i) {
      if (!isa<ir::Inc>(fn->instructions[i]) || !is_or_zero(fn->instructions[i + 4])) {
        continue;
      }
      const LabelMap labels(fn->instructions);
      if (auto changed = test_before_step(fn->instructions, labels, i, zp_symbols)) {
        fn->instructions = std::move(*changed);
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
