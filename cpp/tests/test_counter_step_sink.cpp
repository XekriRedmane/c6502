// Each loop's target label starts the function with an instruction that
// writes A, so that A is dead at the branch back, and the function ends
// in a return that reads no register or flag.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/counter_step_sink.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;
using std::string;

string run(const string& instrs) {
  return instructions(
      c6502::passes::apply_counter_step_sink(program(instrs), c6502::passes::AsmContext{}));
}

void check_kept(const string& instrs) { CHECK(run(instrs) == expect(instrs)); }

const string kRet = "Return(false false false false) ";
const string kTop = R"(Label(".loop") Mov(Imm(1) Reg(A) false) )";
const string kDecN = R"(Dec(Data("n" 0)) )";
const string kIncN = R"(Inc(Data("n" 0)) )";
const string kLdaN = R"(Mov(Data("n" 0) Reg(A) false) )";
const string kBack = R"(Branch(NE ".loop") )";
// A pointer's step, whose `INC` sets N and Z from the pointer's low
// byte, and whose label only its own branch reaches.
const string kStepP =
    R"(Inc(Data("p" 0)) Branch(NE ".s") Inc(Data("p" 1)) Label(".s") )";

}  // namespace

TEST_CASE("counter_step_sink moves the step to the test and drops the test") {
  SUBCASE("DEC n before a pointer's step, tested with LDA n") {
    // tm_render.c's byte loop, `for (n = width; n != 0; n--, x++, src++)`.
    CHECK(run(kTop + kDecN + "Inc(Reg(X)) " + kStepP + kLdaN + kBack + kRet) ==
          expect(kTop + "Inc(Reg(X)) " + kStepP + kDecN + kBack + kRet));
  }
  SUBCASE("INC n, tested with LDX n") {
    CHECK(run(kTop + kIncN + kStepP + R"(Mov(Data("n" 0) Reg(X) false) )" + kBack + kRet) ==
          expect(kTop + kStepP + kIncN + kBack + kRet));
  }
  SUBCASE("DEX before a 16-bit add, tested with CPX #0") {
    // stuph_draw.c's font_draw, whose counter is in X.
    const string add = R"(Mov(Data("p" 0) Reg(A) false) ClearCarry Add(Imm(128) Reg(A)) )"
                       R"(Mov(Reg(A) Data("p" 0) false) Branch(CC ".s") Inc(Data("p" 1)) )"
                       R"(Label(".s") )";
    CHECK(run(kTop + "Dec(Reg(X)) " + add + "Compare(Reg(X) Imm(0)) " + kBack + kRet) ==
          expect(kTop + add + "Dec(Reg(X)) " + kBack + kRet));
  }
  SUBCASE("DEY, tested with TYA") {
    CHECK(run(kTop + "Dec(Reg(Y)) " + kStepP + "Mov(Reg(Y) Reg(A) false) " + kBack + kRet) ==
          expect(kTop + kStepP + "Dec(Reg(Y)) " + kBack + kRet));
  }
  SUBCASE("in front of a label that the loop's entry jumps to with N and Z set from n") {
    const string entry = R"(Mov(Data("a" 0) Reg(A) false) Mov(Reg(A) Data("n" 0) false) )"
                         R"(Jump(".t" []) )";
    CHECK(run(entry + kTop + kDecN + kStepP + R"(Label(".t") )" + kLdaN + kBack + kRet) ==
          expect(entry + kTop + kStepP + kDecN + R"(Label(".t") )" + kBack + kRet));
  }
}

TEST_CASE("counter_step_sink gives the region's branch a label in front of the moved step") {
  // tm_render.c's loop, whose entry jumps to the label that the
  // pointer's step branches to. The branch goes to the new label, so
  // that it doesn't skip the step.
  const string entry = R"(Mov(Data("a" 0) Reg(A) false) Mov(Reg(A) Data("n" 0) false) )"
                       R"(Jump(".s" []) )";
  CHECK(run(entry + kTop + kDecN + kStepP + kLdaN + kBack + kRet) ==
        expect(entry + kTop +
               R"(Inc(Data("p" 0)) Branch(NE ".cstep@0") Inc(Data("p" 1)) Label(".cstep@0") )" +
               kDecN + R"(Label(".s") )" + kBack + kRet));
}

TEST_CASE("counter_step_sink drops a test that needs no move") {
  SUBCASE("after a label that the entry jumps to with N and Z set from n") {
    // spa_draw.c's blit_shape_at, whose loop is entered at its test.
    const string entry = R"(Mov(Data("a" 0) Reg(A) false) Mov(Reg(A) Data("n" 0) false) )"
                         R"(Jump(".t" []) )";
    CHECK(run(entry + kTop + kStepP + kDecN + R"(Label(".t") )" + kLdaN + kBack + kRet) ==
          expect(entry + kTop + kStepP + kDecN + R"(Label(".t") )" + kBack + kRet));
  }
}

TEST_CASE("counter_step_sink keeps the test") {
  SUBCASE("when the region reads the counter") {
    check_kept(kTop + kDecN + R"(Mov(Data("n" 0) Reg(X) false) )" + kStepP + kLdaN + kBack +
               kRet);
  }
  SUBCASE("when the region writes the counter") {
    check_kept(kTop + kDecN + R"(Mov(Reg(X) Data("n" 0) false) )" + kStepP + kLdaN + kBack +
               kRet);
  }
  SUBCASE("when the region uses X, the counter") {
    check_kept(kTop + "Dec(Reg(X)) " + R"(Mov(IndexedData("t" 0 X) Reg(A) false) )" + kStepP +
               "Compare(Reg(X) Imm(0)) " + kBack + kRet);
  }
  SUBCASE("when the region sets Y up for an operand, and Y is the counter") {
    check_kept(kTop + "Dec(Reg(Y)) " + R"(Mov(Reg(A) IndirectZp(144 0) false) )" + kStepP +
               "Mov(Reg(Y) Reg(A) false) " + kBack + kRet);
  }
  SUBCASE("when a branch reads the N that the step set") {
    check_kept(kTop + kDecN + R"(Branch(MI ".m") Inc(Data("q" 0)) Label(".m") )" + kStepP +
               kLdaN + kBack + kRet);
  }
  SUBCASE("when A is read after the test") {
    check_kept(kTop + kDecN + kStepP + kLdaN + kBack + R"(Mov(Reg(A) Data("out" 0) false) )" +
               kRet);
  }
  SUBCASE("when C is read after a CPX #0") {
    check_kept(kTop + "Dec(Reg(X)) " + kStepP + "Compare(Reg(X) Imm(0)) " + kBack +
               R"(Branch(CS ".loop") )" + kRet);
  }
  SUBCASE("when a branch leaves the region") {
    check_kept(kTop + kDecN + R"(Inc(Data("p" 0)) Branch(EQ ".out") )" + kLdaN + kBack + kRet +
               R"(Label(".out") )" + kRet);
  }
  SUBCASE("when a way from outside reaches a label in the region") {
    check_kept(R"(Jump(".m" []) )" + kTop + kDecN + kStepP + R"(Label(".m") Inc(Data("q" 0)) )" +
               kLdaN + kBack + kRet);
  }
  SUBCASE("when a way into the test doesn't set N and Z from the counter") {
    // The step would go in front of `.t`, and the entry's `LDX #0` sets
    // N and Z.
    const string entry = R"(Mov(Imm(5) Data("n" 0) false) Mov(Imm(0) Reg(X) false) )"
                         R"(Jump(".t" []) )";
    check_kept(entry + kTop + kDecN + kStepP + R"(Label(".t") )" + kLdaN + kBack + kRet);
  }
  SUBCASE("when a volatile access may reach the counter") {
    check_kept(R"(Mov(Data("n" 0) Reg(A) true) )" + kTop + kDecN + kStepP + kLdaN + kBack +
               kRet);
  }
  SUBCASE("when the load is volatile") {
    check_kept(kTop + kDecN + kStepP + R"(Mov(Data("n" 0) Reg(A) true) )" + kBack + kRet);
  }
  SUBCASE("when the region calls a function") {
    check_kept(kTop + kDecN + R"(Call("g" [] [] None) )" + kLdaN + kBack + kRet);
  }
}
