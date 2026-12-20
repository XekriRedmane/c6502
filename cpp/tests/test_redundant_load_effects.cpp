// `redundant_load` on moves whose code reads or writes more than their
// operands show, such as the moves that `asm_emit` writes through A,
// which change what A holds though A appears in neither operand.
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
  // `STX c` leaves A alone.
  CHECK(run(kLda5 + R"(Mov(Reg(X) Data("c" 0) false) )" + kLda5 + kStaB + kRet) ==
        expect(kLda5 + R"(Mov(Reg(X) Data("c" 0) false) )" + kStaB + kRet));
}

TEST_CASE("redundant_load keeps a move from X to Y that changes A") {
  // `Mov(X, Y)` is `TXA; TAY`. Y already holds X's value, but A holds 1
  // and the return reads it.
  const std::string text = std::string("Mov(Imm(1) Reg(A) false) Mov(Imm(5) Reg(X) false) ") +
                           "Mov(Imm(5) Reg(Y) false) Mov(Reg(X) Reg(Y) false) " +
                           "Return(true false false false) ";
  CHECK(run(text) == expect(text));
}

TEST_CASE("redundant_load keeps a frame load whose Y a later read takes") {
  // The second load is `LDY #2; LDA (FP),Y`, and `LDX tab,Y` reads the 2
  // it leaves in Y, where Y would hold 7 without it.
  const std::string text = std::string("Mov(Frame(2) Reg(A) false) Mov(Imm(7) Reg(Y) false) ") +
                           "Mov(Frame(2) Reg(A) false) " +
                           "Mov(IndexedData(\"tab\" 0 Y) Reg(X) false) " +
                           "Return(true true false false) ";
  CHECK(run(text) == expect(text));
}

TEST_CASE("redundant_load keeps a store through a pointer before a store into the pointer") {
  // A holds $82 at `LDA $84`. Running `LDA $82; STA $90` first would
  // make `STA ($90),Y` store through the new pointer.
  const std::string text =
      std::string("Mov(ZP(130 0) Reg(A) false) Mov(Reg(A) Data(\"c\" 0) false) ") +
      "Mov(ZP(132 0) Reg(A) false) Mov(Reg(A) IndirectZpY(144) false) " +
      "Mov(ZP(130 0) Reg(A) false) Mov(Reg(A) ZP(144 0) false) " +
      "Mov(Imm(0) Reg(A) false) Return(true false false false) ";
  CHECK(run(text) == expect(text));
}
