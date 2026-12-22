// Tests of `apply_branch_value_thread` on a branch that the facts show is
// always taken.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/branch_value_thread.h"

namespace {

using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(
      c6502::passes::apply_branch_value_thread(program(instrs), c6502::passes::AsmContext{}));
}

}  // namespace

TEST_CASE("branch_value_thread turns a branch that is always taken into a JMP") {
  // `LDA #0` sets Z, so the `BEQ` is always taken.
  const std::string out = run(R"(Mov(Imm(0) Reg(A) false) Branch(EQ ".t")
      Mov(Reg(A) Data("x" 0) false) Label(".t") Return(false false false false))");
  CHECK(out.find(R"(Jump(".t" []))") != std::string::npos);
  CHECK(out.find("Branch") == std::string::npos);
}

TEST_CASE("branch_value_thread leaves an always-taken branch that a label follows") {
  // The `JMP` would make no code unreachable and would only add a byte.
  const std::string out = run(R"(Mov(Imm(0) Reg(A) false) Branch(EQ ".t") Label(".u")
      Mov(Reg(A) Data("x" 0) false) Label(".t") Return(false false false false))");
  CHECK(out.find(R"(Branch(EQ ".t"))") != std::string::npos);
  CHECK(out.find("Jump") == std::string::npos);
}

TEST_CASE("branch_value_thread keeps the carry that a JMP it retargets meets") {
  // The `BNE .j` leaves C unknown, and the walk from `.j` sends it to the
  // `JMP .d`, where C is dead, since `CMP #1` sets it again. The facts
  // before the rewrite give C = 1 on every way into the `JMP .d`, so the
  // `JMP` itself was sent past the `CMP #1` to the `Return`, and the
  // way from the `BNE` returned the carry of `CMP #$7F` (fuzz program
  // loops7742, whose `return 1` from a bool function returned 0).
  const std::string out = run(R"(Label(".top") Mov(Data("g" 0) Reg(A) false)
      Compare(Reg(A) Imm(127)) Branch(NE ".j")
      SetCarry Return(false false true false)
      Label(".j") Mov(Imm(7) Reg(A) false) Compare(Reg(A) Imm(5)) Branch(EQ ".x")
      Jump(".d" [])
      Label(".x") Mov(Imm(5) Data("y" 0) false)
      Label(".d") Mov(Imm(0) Reg(A) false) Branch(NE ".top")
      Mov(Imm(1) Reg(A) false) Compare(Reg(A) Imm(1))
      Return(false false true false))");
  // Every way to the last `Return` passes the `CMP #1`.
  const std::size_t ret = out.rfind("Return");
  const std::size_t cmp = out.find("Compare(Reg(A) Imm(1))");
  REQUIRE(cmp != std::string::npos);
  CHECK(out.rfind("Label(", ret) < cmp);
}

TEST_CASE("branch_value_thread ends in a loop whose tests the facts all decide") {
  // X is $81 from `.e` on, so `.e` loops forever through `.l2` and `.e`.
  // The `BNE` after the `CPX #2` was sent to `.e`, then to the `BNE` at
  // `.l2`'s end, then to `.l2`, and then to `.e` again, until the pass
  // threw (`f1` of the review's e1_branch_value_thread_cycles.c, from
  // 25 of 4,000 programs of gen3.py).
  const char* loop = R"(Mov(Imm(128) Reg(X) false) Label(".l0") Inc(Reg(X))
      Compare(Reg(X) Imm(2)) Branch(NE ".e") Jump(".l0" [])
      Label(".l2") Compare(Reg(X) Imm(128)) Branch(NE ".e")
      Label(".s") Jump(".s" [])
      Label(".e") Mov(Reg(X) Reg(A) false) Branch(NE ".l2") Jump(".l2" []))";
  CHECK_NOTHROW(run(loop));
}

TEST_CASE("branch_value_thread leaves a branch to the next instruction") {
  // A is 2 or 130 at `.l0`, so the `BEQ` after `CMP #128` is never
  // taken, and it was sent to `.n`, the instruction after it. Sent
  // there, its edge was reachable to the analysis, and the walk sent it
  // past the decided tests to `.l4` again, until the pass threw (gen3.py
  // seed 6100833).
  const char* loop = R"(Mov(Imm(2) Reg(A) false) Label(".l0")
      Compare(Reg(A) Imm(128)) Branch(EQ ".l4")
      Label(".n") Compare(Reg(A) Imm(1)) Branch(EQ ".l4")
      Compare(Reg(A) Imm(2)) Branch(CC ".l0")
      Label(".l4") Mov(Imm(130) Reg(A) false) Jump(".l0" []))";
  CHECK_NOTHROW(run(loop));
}

TEST_CASE("branch_value_thread keeps the function's own slots across a call") {
  // A loop that runs once, `for (i = 0; i == 0; i++) g();`, with the
  // test at the bottom and no load of i. The call can't reach the
  // function's slot, so i is 0 at the top and 1 after the INC, and the
  // `BEQ` is never taken.
  const auto loop = [](const std::string& slot) {
    return R"(Mov(Imm(0) Data(")" + slot + R"(" 0) false) Label(".top") Call("g" [] [] None) )" +
           R"(Inc(Data(")" + slot + R"(" 0)) Branch(EQ ".top") Return(false false false false))";
  };
  CHECK(run(loop("__local_f__i")).find(R"(Branch(EQ ".top"))") == std::string::npos);
  SUBCASE("but not another function's slot, which the call may write") {
    CHECK(run(loop("__local_g__i")).find(R"(Branch(EQ ".top"))") != std::string::npos);
  }
}
