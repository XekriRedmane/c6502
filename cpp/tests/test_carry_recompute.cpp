// Tests that run the carry-recompute pass on asm.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/carry_recompute.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

const std::string kHead =
    R"(Mov(Data("S" 0) Reg(A) false) ArithmeticShiftLeft(Reg(A)) Mov(Reg(A) Data("L" 0) false) )";
const std::string kRecompute = R"(Mov(Data("S" 0) Reg(A) false) ArithmeticShiftLeft(Reg(A)) )";
const std::string kTail =
    R"(Mov(Data("S" 1) Reg(A) false) RotateLeft(Reg(A)) Mov(Reg(A) Data("H" 0) false)
       Return(false false false false))";

// Returns `LDA S; ASL; STA L; <between>; LDA S; ASL; LDA S+1; ROL; STA
// H`.
std::string chain(const std::string& between = "") {
  return kHead + between + " " + kRecompute + kTail;
}

std::string run(const std::string& instrs) {
  return instructions(
      c6502::passes::apply_carry_recompute_drop(program(instrs), c6502::passes::AsmContext{}));
}

}  // namespace

TEST_CASE("carry_recompute_drop drops a shift that sets C to what it holds") {
  CHECK(run(chain()) == expect(kHead + kTail));
}

TEST_CASE("carry_recompute_drop drops the shift after a label that only the code before it reaches") {
  CHECK(run(chain(R"(Label(".l"))")) == expect(kHead + R"(Label(".l") )" + kTail));
}

TEST_CASE("carry_recompute_drop keeps the shift") {
  SUBCASE("the byte changes") {
    CHECK(run(chain(R"(Inc(Data("S" 0)))")) == expect(chain(R"(Inc(Data("S" 0)))")));
  }
  SUBCASE("a store through a pointer") {
    const std::string text = chain("Mov(Reg(A) IndirectZpY(128) false)");
    CHECK(run(text) == expect(text));
  }
  SUBCASE("C changes") {
    CHECK(run(chain("ClearCarry")) == expect(chain("ClearCarry")));
  }
  SUBCASE("a label that a branch reaches") {
    const std::string text = R"(Branch(NE ".l") )" + chain(R"(Label(".l"))");
    CHECK(run(text) == expect(text));
  }
  SUBCASE("A is read") {
    // The shifted value is stored, so the shift has to stay.
    const std::string text = kHead + kRecompute +
                             R"(Mov(Reg(A) Data("H" 0) false) Return(false false false false))";
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("carry_recompute_drop keeps the shift when C came from something else") {
  SUBCASE("A changed before the first shift") {
    // The `TXA; TAY` between the load and the shift puts X in A, so C
    // holds bit 7 of X.
    const std::string text = R"(Mov(Data("S" 0) Reg(A) false) Mov(Reg(X) Reg(Y) false)
        ArithmeticShiftLeft(Reg(A)) Mov(Reg(A) Data("L" 0) false) )" +
                             kRecompute + kTail;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a write of the byte under another name") {
    // ZP($80)+1 and ZP($81) are the same byte.
    const std::string load = "Mov(ZP(129 0) Reg(A) false) ArithmeticShiftLeft(Reg(A)) ";
    const std::string text =
        load + "Mov(Reg(A) ZP(144 0) false) Mov(Reg(X) ZP(128 1) false) " + load + kTail;
    CHECK(run(text) == expect(text));
  }
}
