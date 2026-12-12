// `memory_value_propagation` on moves that `asm_emit` writes through A,
// which change what A holds though A appears in neither operand, and on
// a move of a byte to itself, which `asm_emit` writes nothing for.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/memory_value_propagation.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(c6502::passes::apply_memory_value_propagation(
      program(instrs), c6502::passes::AsmContext{}, nullptr, {}));
}

// Stores A to $82, loads something else, and loads $82 again.
const std::string kTail = R"(Mov(Reg(A) ZP(130 0) false) Mov(Data("w" 0) Reg(A) false)
    Mov(ZP(130 0) Reg(A) false) Mov(Reg(A) Data("o" 0) false) Return(false false false false) )";

}  // namespace

TEST_CASE("memory_value_propagation keeps a reload after a move that goes through A") {
  for (const std::string middle : {
           // `TXA; STA ($90),Y`
           std::string("Mov(Reg(X) IndirectZpY(144) false) "),
           // `TXA; LDY #2; STA (FP),Y`
           std::string("Mov(Reg(X) Frame(2) false) "),
           // `TXA; TAY`
           std::string("Mov(Reg(X) Reg(Y) false) "),
           // `LDY #2; LDA (FP),Y; ASL A; STA (FP),Y`
           std::string("ArithmeticShiftLeft(Frame(2)) "),
       }) {
    CAPTURE(middle);
    const std::string text = "Mov(Imm(5) Reg(A) false) " + middle + kTail;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("memory_value_propagation takes a move of a byte to itself to leave A") {
  // A still holds 5 after `Mov($83, $83)`, so $82 holds 5 and not $83's
  // byte.
  const std::string head = "Mov(Imm(5) Reg(A) false) Mov(ZP(131 0) ZP(131 0) false) ";
  CHECK(run(head + kTail) ==
        expect(head + R"(Mov(Reg(A) ZP(130 0) false) Mov(Data("w" 0) Reg(A) false)
            Mov(Imm(5) Reg(A) false) Mov(Reg(A) Data("o" 0) false) Return(false false false false))"));
}
