// A `ckd_sub` lowers its borrow as the carry inverted (`LDA #0; ROL;
// EOR #1`), and `!` of a 0 or 1 lowers as another `EOR #1`, so
// `!ckd_sub(...)` gives two `EOR #1`s, often with other moves between
// them. The value of A after the second `EOR` is A before the first one
// XORed with both immediates, so one `EOR` of the two XORed together at
// the second one's place gives A the same value. What lies between
// can't read A, since A no longer holds the first `EOR`'s result there.
// It can't branch or be a label either, since a path that leaves or
// enters between the two `EOR`s would get a different A, and a branch
// could read the first `EOR`'s N and Z. EOR leaves C and V alone, and
// the second `EOR` sets N and Z as before. An `EOR #0` changes only N
// and Z, so it goes when they're dead after it.
#include "passes/eor_cancel.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

// Returns the immediate of an `EOR #imm` into A.
std::optional<asdl::Int> eor_imm(const ir::Type_instruction& instr) {
  const auto* x = as<ir::Xor>(instr);
  if (x == nullptr || !is_reg_a(x->dst)) {
    return std::nullopt;
  }
  const ir::Type_operand* other = nullptr;
  if (is_reg_a(x->src1)) {
    other = &x->src2;
  } else if (is_reg_a(x->src2)) {
    other = &x->src1;
  }
  const auto* imm = other != nullptr ? as<ir::Imm>(*other) : nullptr;
  if (imm == nullptr) {
    return std::nullopt;
  }
  return imm->value & 0xFF;
}

// Returns whether `instr` can come between the two `EOR`s: it neither
// reads nor writes A, and it falls through to the next instruction.
bool passes_over(const ir::Type_instruction& instr) {
  if (reads_a(instr) || kills_a(instr)) {
    return false;
  }
  switch (ir::kind(instr)) {
    case ir::Kind_instruction::Mov:
    case ir::Kind_instruction::Compare:
    case ir::Kind_instruction::ClearCarry:
    case ir::Kind_instruction::SetCarry:
    case ir::Kind_instruction::Inc:
    case ir::Kind_instruction::Dec:
      return true;
    // A shift of a soft-stack byte goes through A.
    case ir::Kind_instruction::ArithmeticShiftLeft:
      return isa<ir::ZP, ir::Data>(std::get<ir::ArithmeticShiftLeft>(instr).dst);
    case ir::Kind_instruction::LogicalShiftRight:
      return isa<ir::ZP, ir::Data>(std::get<ir::LogicalShiftRight>(instr).dst);
    case ir::Kind_instruction::RotateLeft:
      return isa<ir::ZP, ir::Data>(std::get<ir::RotateLeft>(instr).dst);
    case ir::Kind_instruction::RotateRight:
      return isa<ir::ZP, ir::Data>(std::get<ir::RotateRight>(instr).dst);
    default:
      return false;
  }
}

void rewrite_function(ir::Function& fn) {
  std::vector<ir::Type_instruction>& instrs = fn.instructions;
  std::vector<bool> drop(instrs.size(), false);
  bool changed = false;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const std::optional<asdl::Int> first = eor_imm(instrs[i]);
    if (!first || drop[i]) {
      continue;
    }
    std::size_t j = i + 1;
    while (j < instrs.size() && !eor_imm(instrs[j]) && passes_over(instrs[j])) {
      ++j;
    }
    if (j == instrs.size() || !eor_imm(instrs[j])) {
      continue;
    }
    const asdl::Int merged = *first ^ *eor_imm(instrs[j]);
    drop[i] = true;
    changed = true;
    if (merged == 0 && flags_dead_at(instrs, j + 1)) {
      drop[j] = true;
    } else {
      auto& x = std::get<ir::Xor>(instrs[j]);
      x = ir::Xor{.src1 = x.dst, .src2 = ir::Imm{.value = merged}, .dst = x.dst};
    }
  }
  if (!changed) {
    return;
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size());
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (!drop[i]) {
      out.push_back(std::move(instrs[i]));
    }
  }
  instrs = std::move(out);
}

}  // namespace

asm_ast::Program apply_eor_cancel(asm_ast::Program prog) {
  for (auto& top : prog.top_level) {
    if (auto* fn = as<ir::Function>(top)) {
      rewrite_function(*fn);
    }
  }
  return prog;
}

}  // namespace c6502::passes
