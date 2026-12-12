// `redundant_load` on moves that `asm_emit` writes through A, which
// change what A holds though A appears in neither operand.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/redundant_load.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(
      c6502::passes::apply_redundant_load_elimination(program(instrs), c6502::passes::AsmContext{}));
}

const std::string kLda5 = "Mov(Imm(5) Reg(A) false) ";
const std::string kStaB = R"(Mov(Reg(A) Data("b" 0) false) )";
const std::string kRet = "Return(false false false false) ";

}  // namespace

TEST_CASE("redundant_load keeps a load of A after a move that goes through A") {
  for (const std::string middle : {
           // `TXA; STA ($90),Y`
           std::string("Mov(Reg(X) IndirectZpY(144) false) "),
           // `TXA; LDY #2; STA (FP),Y`
           std::string("Mov(Reg(X) Frame(2) false) "),
           // `TYA; LDY #1; STA (SSP),Y`
           std::string("Mov(Reg(Y) Stack(1) false) "),
           // `TXA; TAY`
           std::string("Mov(Reg(X) Reg(Y) false) "),
           // `LDY #2; LDA (FP),Y; ASL A; STA (FP),Y`
           std::string("ArithmeticShiftLeft(Frame(2)) "),
       }) {
    CAPTURE(middle);
    const std::string text = kLda5 + R"(Mov(Reg(A) Data("a" 0) false) )" + middle + kLda5 +
                             kStaB + kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_load still drops a load of A after a move that leaves A") {
  // `STX b` leaves A alone.
  CHECK(run(kLda5 + R"(Mov(Reg(X) Data("c" 0) false) )" + kLda5 + kStaB + kRet) ==
        expect(kLda5 + R"(Mov(Reg(X) Data("c" 0) false) )" + kStaB + kRet));
}
