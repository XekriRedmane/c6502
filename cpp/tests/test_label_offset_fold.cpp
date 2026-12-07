#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/label_offset_fold.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

const std::string kRet = " Return(false false false)";

std::string run(const std::string& instrs) {
  return instructions(c6502::passes::apply_label_offset_fold(program(instrs)));
}

}  // namespace

TEST_CASE("label_offset_fold adds a constant to a label at link time") {
  SUBCASE("both bytes") {
    CHECK(run(R"(Mov(Imm(47) Reg(A) false) ClearCarry Add(ImmLabelLow("LOCS" 0) Reg(A))
                 Mov(Reg(A) Data("t" 0) false) Mov(Imm(1) Reg(A) false)
                 Add(ImmLabelHigh("LOCS" 0) Reg(A)) Mov(Reg(A) Data("t" 1) false))" +
              kRet) ==
          expect(R"(Mov(ImmLabelLow("LOCS" 303) Reg(A) false) Mov(Reg(A) Data("t" 0) false)
                    Mov(ImmLabelHigh("LOCS" 303) Reg(A) false) Mov(Reg(A) Data("t" 1) false))" +
                 kRet));
  }
  SUBCASE("the low byte alone") {
    // `(uint8_t)(uint16_t)&LOCS[1]` on records of 9 bytes.
    CHECK(run(R"(Mov(ImmLabelLow("LOCS" 0) Reg(A) false) ClearCarry Add(Imm(9) Reg(A))
                 Mov(Reg(A) Data("t" 0) false))" +
              kRet) ==
          expect(R"(Mov(ImmLabelLow("LOCS" 9) Reg(A) false) Mov(Reg(A) Data("t" 0) false))" +
                 kRet));
  }
  SUBCASE("the high byte into X") {
    // `return T + 7;` returns the high byte in X.
    CHECK(run(R"(Mov(ImmLabelLow("LOCS" 0) Reg(A) false) ClearCarry Add(Imm(7) Reg(A))
                 Mov(Reg(A) Data("t" 0) false) Mov(ImmLabelHigh("LOCS" 0) Reg(A) false)
                 Add(Imm(0) Reg(A)) Mov(Reg(A) Reg(X) false) Mov(Data("t" 0) Reg(A) false)
                 Return(true false false))") ==
          expect(R"(Mov(ImmLabelLow("LOCS" 7) Reg(A) false) Mov(Reg(A) Data("t" 0) false)
                    Mov(ImmLabelHigh("LOCS" 7) Reg(A) false) Mov(Reg(A) Reg(X) false)
                    Mov(Data("t" 0) Reg(A) false) Return(true false false))"));
  }
}

TEST_CASE("label_offset_fold subtracts a constant from a label at link time") {
  SUBCASE("both bytes") {
    // `A2 = load_end - 1;`
    CHECK(run(R"(Mov(ImmLabelLow("END" 0) Reg(A) false) SetCarry Sub(Imm(1) Reg(A))
                 Mov(Reg(A) ZP(62 0) false) Mov(ImmLabelHigh("END" 0) Reg(A) false)
                 Sub(Imm(0) Reg(A)) Mov(Reg(A) ZP(62 1) false))" +
              kRet) ==
          expect(R"(Mov(ImmLabelLow("END" -1) Reg(A) false) Mov(Reg(A) ZP(62 0) false)
                    Mov(ImmLabelHigh("END" -1) Reg(A) false) Mov(Reg(A) ZP(62 1) false))" +
                 kRet));
  }
  SUBCASE("a difference that wraps is a small offset") {
    // `arr - (-3)` on 2-byte elements subtracts $FFFA, which is adding 6.
    CHECK(run(R"(Mov(ImmLabelLow("END" 0) Reg(A) false) SetCarry Sub(Imm(250) Reg(A))
                 Mov(Reg(A) ZP(62 0) false) Mov(ImmLabelHigh("END" 0) Reg(A) false)
                 Sub(Imm(255) Reg(A)) Mov(Reg(A) ZP(62 1) false))" +
              kRet) ==
          expect(R"(Mov(ImmLabelLow("END" 6) Reg(A) false) Mov(Reg(A) ZP(62 0) false)
                    Mov(ImmLabelHigh("END" 6) Reg(A) false) Mov(Reg(A) ZP(62 1) false))" +
                 kRet));
  }
  SUBCASE("the low byte alone, from an offset label") {
    CHECK(run(R"(SetCarry Mov(ImmLabelLow("END" 300) Reg(A) false) Sub(Imm(2) Reg(A))
                 Mov(Reg(A) Data("t" 0) false))" +
              kRet) ==
          expect(R"(Mov(ImmLabelLow("END" 298) Reg(A) false) Mov(Reg(A) Data("t" 0) false))" +
                 kRet));
  }
  SUBCASE("a label subtracted from a constant stays") {
    // `k - r` isn't an offset of `r`.
    const std::string text =
        R"(Mov(Imm(1) Reg(A) false) SetCarry Sub(ImmLabelLow("END" 0) Reg(A))
           Mov(Reg(A) Data("t" 0) false))" +
        kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a subtract after CLC stays") {
    // The borrow in makes the difference one less than `r - k`.
    const std::string text =
        R"(Mov(ImmLabelLow("END" 0) Reg(A) false) ClearCarry Sub(Imm(1) Reg(A))
           Mov(Reg(A) Data("t" 0) false))" +
        kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("label_offset_fold keeps the low byte when its carry is read") {
  // The carry out goes into the high byte of another value.
  const std::string text =
      R"(Mov(ImmLabelLow("LOCS" 0) Reg(A) false) ClearCarry Add(Imm(9) Reg(A))
         Mov(Reg(A) Data("t" 0) false) Mov(Data("u" 0) Reg(A) false) Add(Imm(0) Reg(A))
         Mov(Reg(A) Data("t" 1) false))" +
      kRet;
  CHECK(run(text) == expect(text));
}
