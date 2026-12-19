#include <memory>
#include <string>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/const_arith_fold.h"
#include "sim_case.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

const std::string kM = R"(Data("m" 0))";
const std::string kLdaM = "Mov(" + kM + " Reg(A) false) ";
const std::string kRet = "Return(false false false false)";
const std::string kRetA = "Return(true false false false)";

std::string imm(int k) { return "Imm(" + std::to_string(k) + ")"; }
std::string lda(int k) { return "Mov(" + imm(k) + " Reg(A) false) "; }

std::string run(const std::string& text) {
  return instructions(c6502::passes::apply_const_arith_fold(program(text)));
}

// Checks that the pass leaves `text` as it is.
void check_kept(const std::string& text) { CHECK(run(text) == expect(text)); }

}  // namespace

TEST_CASE("const_arith_fold folds a bitwise operation of two constants") {
  CHECK(run(lda(0x80) + "And(" + imm(0x0F) + " Reg(A))") == expect(lda(0)));
  CHECK(run(lda(0x80) + "Or(" + imm(0x0F) + " Reg(A))") == expect(lda(0x8F)));
  CHECK(run(lda(0) + "Xor(Reg(A) " + imm(0xFF) + " Reg(A))") == expect(lda(0xFF)));
  CHECK(run(lda(0x0F) + "Xor(" + imm(0xFF) + " Reg(A) Reg(A))") == expect(lda(0xF0)));
}

TEST_CASE("const_arith_fold drops an identity operation after a write of A") {
  CHECK(run(kLdaM + "Or(" + imm(0) + " Reg(A))") == expect(kLdaM));
  CHECK(run(kLdaM + "And(" + imm(0xFF) + " Reg(A))") == expect(kLdaM));
  // ORA #$01 isn't an identity.
  check_kept(kLdaM + "Or(" + imm(1) + " Reg(A))");
  // A compare doesn't write A.
  check_kept("Compare(Reg(A) " + imm(5) + ") Or(" + imm(0) + " Reg(A))");
}

TEST_CASE("const_arith_fold drops an identity operation whose N and Z are dead") {
  // `lo[s] | hi[s] << 8`, with the high byte loaded into Y between.
  const std::string head = kLdaM + R"(Mov(Data("h" 0) Reg(Y) false) )";
  const std::string add = R"(ClearCarry Add(Data("n" 0) Reg(A)) )";
  CHECK(run(head + "Or(" + imm(0) + " Reg(A)) " + add + kRetA) == expect(head + add + kRetA));
  CHECK(run(head + "And(" + imm(0xFF) + " Reg(A)) " + add + kRetA) ==
        expect(head + add + kRetA));
  // A branch on Z reads them.
  check_kept(head + "Or(" + imm(0) + R"( Reg(A)) Branch(EQ ".t") Label(".t") )" + kRetA);
}

TEST_CASE("const_arith_fold absorbs a load of the operation's identity") {
  CHECK(run(lda(0) + "Or(" + kM + " Reg(A))") == expect(kLdaM));
  CHECK(run(lda(0xFF) + "And(" + kM + " Reg(A))") == expect(kLdaM));
}

TEST_CASE("const_arith_fold makes AND #0 a load of 0") {
  // `(w & 0xFF00) | b` keeps nothing of `w`'s low byte.
  CHECK(run(kLdaM + "And(" + imm(0) + " Reg(A)) Mov(Reg(A) " + kM + " false) " + kRet) ==
        expect(kLdaM + lda(0) + "Mov(Reg(A) " + kM + " false) " + kRet));
}

TEST_CASE("const_arith_fold adds two constants when C and V are dead") {
  const std::string head = lda(0) + "ClearCarry Add(" + imm(1) + " Reg(A)) Mov(Reg(A) " + kM +
                           " false) ";
  CHECK(run(head + "ClearCarry " + kRet) ==
        expect(lda(1) + "Mov(Reg(A) " + kM + " false) ClearCarry " + kRet));
  check_kept(head + lda(0) + "Add(" + imm(0) + " Reg(A)) " + kRet);
}

TEST_CASE("const_arith_fold drops an add of 0 with the carry known") {
  auto zero_add = [](const std::string& flag, const std::string& op, const std::string& after) {
    return kLdaM + flag + " " + op + "(" + imm(0) + R"( Reg(A)) Mov(Reg(A) Data("d" 0) false) )" +
           after + " " + kRet;
  };
  SUBCASE("ADC #0 after CLC") {
    // `p + (n << 8)`'s low byte: the add of the shift's 0 leaves A and C
    // as they were, and the high byte's ADC reads the C.
    const std::string high = R"(Mov(Data("m" 1) Reg(A) false) Add(Data("n" 0) Reg(A)))";
    CHECK(run(zero_add("ClearCarry", "Add", high)) ==
          expect(kLdaM + R"(ClearCarry Mov(Reg(A) Data("d" 0) false) )" + high + " " + kRet));
  }
  SUBCASE("SBC #0 after SEC") {
    CHECK(run(zero_add("SetCarry", "Sub", "")) ==
          expect(kLdaM + R"(SetCarry Mov(Reg(A) Data("d" 0) false) )" + kRet));
  }
  SUBCASE("kept when V is read, since the ADC clears it") {
    check_kept(zero_add("ClearCarry", "Add", R"(Branch(VC ".t") Label(".t"))"));
  }
  SUBCASE("kept with the other carry, since SEC; ADC #0 adds 1") {
    check_kept(zero_add("SetCarry", "Add", ""));
  }
}

TEST_CASE("const_arith_fold takes the low byte of a fixed address at $xx00 as 0") {
  c6502::passes::AsmContext ctx;
  ctx.fixed = std::make_shared<const c6502::passes::SymbolAddrs>(
      c6502::passes::SymbolAddrs{{"HGR", 0x2000}, {"ROW", 0x2028}});
  auto fixed_run = [&](const std::string& text) {
    return instructions(c6502::passes::apply_const_arith_fold(program(text), ctx));
  };
  // `HGR + t`, a 16-bit add whose low half adds 0 and carries nothing.
  auto add = [](const std::string& name) {
    return kLdaM + R"(ClearCarry Add(ImmLabelLow(")" + name +
           R"(" 0) Reg(A)) Mov(Reg(A) Data("d" 0) false) Mov(ImmLabelHigh(")" + name +
           R"(" 0) Reg(A) false) Add(Data("n" 0) Reg(A)) Mov(Reg(A) Data("d" 1) false) )" +
           kRet;
  };
  CHECK(fixed_run(add("HGR")) ==
        expect(kLdaM + R"(ClearCarry Mov(Reg(A) Data("d" 0) false) )"
                       R"(Mov(ImmLabelHigh("HGR" 0) Reg(A) false) Add(Data("n" 0) Reg(A)) )"
                       R"(Mov(Reg(A) Data("d" 1) false) )" +
               kRet));
  // ROW's low byte is $28.
  CHECK(fixed_run(add("ROW")) == expect(add("ROW")));
  // Without the address, the label's byte is unknown.
  check_kept(add("HGR"));
  // The low half of `HGR + $88` stays whole for `label_offset_fold`.
  const std::string sum = lda(0x88) + R"(ClearCarry Add(ImmLabelLow("HGR" 0) Reg(A)) )"
                                      R"(Mov(Reg(A) Data("d" 0) false) )" +
                          kRet;
  CHECK(fixed_run(sum) == expect(sum));
  // `HGR | b` loads b.
  CHECK(fixed_run(R"(Mov(ImmLabelLow("HGR" 0) Reg(A) false) Or()" + kM + " Reg(A)) " + kRet) ==
        expect(kLdaM + kRet));
}

TEST_CASE("const_arith_fold adds a constant to a label's high byte") {
  auto high_add = [](const std::string& flag, const std::string& op, int offset) {
    return R"(Mov(ImmLabelHigh("t" )" + std::to_string(offset) + ") Reg(A) false) " + flag +
           " " + op + "(" + imm(1) + R"( Reg(A)) Mov(Reg(A) Data("d" 0) false) )" + kRet;
  };
  // `t + 0x100` on a pointer whose low byte is `t`'s.
  CHECK(run(high_add("ClearCarry", "Add", 128)) ==
        expect(R"(Mov(ImmLabelHigh("t" 384) Reg(A) false) Mov(Reg(A) Data("d" 0) false) )" +
               kRet));
  // `t - 0x100` would be written `t+-256`.
  check_kept(high_add("SetCarry", "Sub", 0));
}

TEST_CASE("const_arith_fold rotates a 1 in for a shift and an add of 1") {
  const std::string head = kLdaM + "ArithmeticShiftLeft(Reg(A)) ClearCarry Add(" + imm(1) +
                           " Reg(A)) ";
  CHECK(run(head + kRetA) == expect(kLdaM + "SetCarry RotateLeft(Reg(A)) " + kRetA));
  // The add leaves C clear, and the rotate leaves the old bit 7.
  check_kept(head + R"(Branch(CS ".t") Label(".t") )" + kRetA);
}

TEST_CASE("const_arith_fold folds two adds of constants into one") {
  auto two_adds = [](const std::string& first, const std::string& flag,
                     const std::string& second, const std::string& after) {
    return kLdaM + first + "(" + imm(0x15) + " Reg(A)) " + flag + " " + second + "(" + imm(1) +
           " Reg(A)) " + after + " " + kRetA;
  };
  SUBCASE("ADC; CLC; ADC") {
    // `a % 21 + 1` after the division loop: ADC #$15; CLC; ADC #$01.
    CHECK(run(two_adds("Add", "ClearCarry", "Add", "")) ==
          expect(kLdaM + "Add(" + imm(0x16) + " Reg(A)) " + kRetA));
  }
  SUBCASE("SBC; CLC; ADC") {
    CHECK(run(two_adds("Sub", "ClearCarry", "Add", "")) ==
          expect(kLdaM + "Sub(" + imm(0x14) + " Reg(A)) " + kRetA));
  }
  SUBCASE("ADC; SEC; SBC") {
    CHECK(run(two_adds("Add", "SetCarry", "Sub", "")) ==
          expect(kLdaM + "Add(" + imm(0x14) + " Reg(A)) " + kRetA));
  }
  SUBCASE("kept when C is read") {
    check_kept(two_adds("Add", "ClearCarry", "Add", R"(Branch(CS ".t") Label(".t"))"));
  }
  SUBCASE("kept with the wrong carry, since SEC; ADC #1 adds 2") {
    check_kept(two_adds("Add", "SetCarry", "Add", ""));
  }
}

TEST_CASE("const_arith_fold makes an add of $80 with C and V dead an EOR") {
  // `player.str + 128` compared after a call.
  auto half = [](const std::string& flag, const std::string& op, int k,
                 const std::string& after) {
    return kLdaM + flag + " " + op + "(" + imm(k) + R"( Reg(A)) Mov(Reg(A) Data("d" 0) false) )" +
           after + " " + kRet;
  };
  const std::string eor = kLdaM + "Xor(Reg(A) " + imm(0x80) + R"( Reg(A)) Mov(Reg(A) Data("d" 0) false) )";
  SUBCASE("CLC; ADC #$80") {
    CHECK(run(half("ClearCarry", "Add", 0x80, "")) == expect(eor + " " + kRet));
  }
  SUBCASE("SEC; SBC #$80") {
    CHECK(run(half("SetCarry", "Sub", 0x80, "")) == expect(eor + " " + kRet));
  }
  SUBCASE("kept when C is read") {
    check_kept(half("ClearCarry", "Add", 0x80, R"(Branch(CS ".t") Label(".t"))"));
  }
  SUBCASE("kept when V is read") {
    check_kept(half("ClearCarry", "Add", 0x80, R"(Branch(VS ".t") Label(".t"))"));
  }
  SUBCASE("kept with the carry that adds one more") {
    check_kept(half("SetCarry", "Add", 0x80, ""));
  }
  SUBCASE("kept for another constant") {
    check_kept(half("ClearCarry", "Add", 0x40, ""));
  }
}

TEST_CASE("const_arith_fold: an add of $80 as EOR gives every byte's sum") {
  using namespace c6502::suite;
  const std::string src = R"c(
#include <stdint.h>
uint8_t bias(uint8_t x) { return x + 0x80; }
int main(void) {
    int bad = 0;
    for (uint16_t i = 0; i < 256; i++) {
        uint8_t r = bias((uint8_t)i);
        if ((uint8_t)(r - 0x40) != (uint8_t)(i + 0x40))
            bad++;
    }
    return bad;
}
)c";
  // Without inlining, so that the loop calls the function.
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    auto s = build_sim(src, SimOptions{.optimize = optimize, .inline_calls = false});
    const auto r = s.run(2'000'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0);
  }
  Options options;
  options.optimize = true;
  options.inline_calls = false;
  const std::string text = codegen(src, options);
  const std::size_t start = text.find("\nbias:");
  const std::size_t end = text.find("\nmain:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  CHECK(contains(text.substr(start, end - start), "EOR   #$80"));
  CHECK_FALSE(contains(text.substr(start, end - start), "ADC"));
}
