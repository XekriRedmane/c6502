#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/eor_cancel.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(c6502::passes::apply_eor_cancel(program(instrs)));
}

void check_kept(const std::string& instrs) { CHECK(run(instrs) == expect(instrs)); }

const std::string kRol = "Mov(Imm(0) Reg(A) false) RotateLeft(Reg(A)) ";
const std::string kEor1 = "Xor(Reg(A) Imm(1) Reg(A)) ";
const std::string kStaT = R"(Mov(Reg(A) Data("T" 0) false) )";
const std::string kRts = "Return(false false false false) ";

// The moves between the two `EOR`s of `!ckd_sub(...)` when its other
// uses are stored first: `LDX q; STX zz; LDX t; STX ww`.
const std::string kXMoves =
    R"(Mov(Data("q" 0) Reg(X) false) Mov(Reg(X) Data("zz" 0) false) )"
    R"(Mov(Data("t" 0) Reg(X) false) Mov(Reg(X) Data("ww" 0) false) )";

}  // namespace

TEST_CASE("eor_cancel drops two equal EORs of A") {
  SUBCASE("next to each other") {
    CHECK(run(kRol + kEor1 + kEor1 + kStaT + kRts) == expect(kRol + kStaT + kRts));
  }
  SUBCASE("with moves through X between them") {
    CHECK(run(kRol + kEor1 + kXMoves + kEor1 + "Mov(Reg(A) Reg(Y) false) " + kRts) ==
          expect(kRol + kXMoves + "Mov(Reg(A) Reg(Y) false) " + kRts));
  }
  SUBCASE("with a carry set and a compare of X between them") {
    const std::string between = R"(SetCarry Compare(Reg(X) Data("q" 0)) )";
    CHECK(run(kRol + kEor1 + between + kEor1 + kStaT + kRts) ==
          expect(kRol + between + kStaT + kRts));
  }
}

TEST_CASE("eor_cancel merges the immediates of two EORs") {
  SUBCASE("different immediates") {
    CHECK(run(kRol + kEor1 + "Xor(Reg(A) Imm(3) Reg(A)) " + kStaT + kRts) ==
          expect(kRol + "Xor(Reg(A) Imm(2) Reg(A)) " + kStaT + kRts));
  }
  SUBCASE("an EOR #0 stays when a branch reads its Z") {
    CHECK(run(kRol + kEor1 + kEor1 + R"(Branch(EQ ".z") )" + kRts + R"(Label(".z") )" + kRts) ==
          expect(kRol + "Xor(Reg(A) Imm(0) Reg(A)) " + R"(Branch(EQ ".z") )" + kRts +
                 R"(Label(".z") )" + kRts));
  }
  SUBCASE("three in a row leave the one left over") {
    CHECK(run(kRol + kEor1 + kEor1 + kEor1 + kStaT + kRts) ==
          expect(kRol + kEor1 + kStaT + kRts));
  }
}

TEST_CASE("eor_cancel keeps the EORs") {
  SUBCASE("when A is stored between them") {
    check_kept(kRol + kEor1 + kStaT + kEor1 + kStaT + kRts);
  }
  SUBCASE("when A is loaded between them") {
    check_kept(kRol + kEor1 + R"(Mov(Data("q" 0) Reg(A) false) )" + kEor1 + kStaT + kRts);
  }
  SUBCASE("when a branch reads the first one's Z") {
    check_kept(kRol + kEor1 + R"(Branch(EQ ".z") )" + kEor1 + kStaT + R"(Label(".z") )" +
               kRts);
  }
  SUBCASE("when a label starts a block between them") {
    check_kept(kRol + kEor1 + R"(Label(".l") )" + kEor1 + kStaT + kRts);
  }
  SUBCASE("when a call comes between them") {
    check_kept(kRol + kEor1 + R"(Call("f" [] [] None) )" + kEor1 + kStaT + kRts);
  }
  SUBCASE("when a memory-to-memory move goes through A") {
    check_kept(kRol + kEor1 + R"(Mov(Data("q" 0) Data("zz" 0) false) )" + kEor1 + kStaT +
               kRts);
  }
}
