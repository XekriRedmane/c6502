// Tests that run the carry-feed pass on asm.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/carry_feed.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

const std::string kM = R"(Data("m" 0))";
const std::string kY = R"(Data("y" 0))";
const std::string kR = R"(Data("r" 0))";
const std::string kT = R"(Data("__local_f__t" 0))";
const std::string kLo = R"(Data("__local_f__lo" 0))";
const std::string kHi = R"(Data("__local_f__hi" 0))";
const std::string kA = "Reg(A)";
const std::string kRet = "Return(false false false false)";
const std::string kRol = "RotateLeft(Reg(A)) ";
const std::string kEor1 = "Xor(Reg(A) Imm(1) Reg(A)) ";
const std::string kClc = "ClearCarry ";
const std::string kSec = "SetCarry ";

std::string mov(const std::string& src, const std::string& dst) {
  return "Mov(" + src + " " + dst + " false) ";
}
std::string adc(const std::string& src) { return "Add(" + src + " Reg(A)) "; }
std::string sbc(const std::string& src) { return "Sub(" + src + " Reg(A)) "; }
std::string cmp(const std::string& src) { return "Compare(Reg(A) " + src + ") "; }

// `LDA #0; ROL`, the carry as a byte in A.
const std::string kCarryByte = mov("Imm(0)", kA) + kRol;
// `LDA #0; ADC #0`, the same for the carry out of an add.
const std::string kCarryByteAdc = mov("Imm(0)", kA) + adc("Imm(0)");

std::string run(const std::string& instrs) {
  return instructions(
      c6502::passes::apply_carry_feed(program(instrs), c6502::passes::AsmContext{}));
}

}  // namespace

TEST_CASE("carry_feed adds the carry where the byte was added") {
  SUBCASE("a compare added to a byte, with A holding the byte") {
    CHECK(run(mov(kM, kA) + kSec + sbc("Imm(10)") + kCarryByte + kClc + adc(kM) + mov(kA, kR) +
              kRet) == expect(mov(kM, kA) + kSec + sbc("Imm(10)") + mov(kM, kA) + adc("Imm(0)") +
                              mov(kA, kR) + kRet));
  }
  SUBCASE("the byte through a slot") {
    CHECK(run(kCarryByteAdc + mov(kA, kT) + mov(kY, kA) + kClc + adc(kT) + mov(kA, kR) + kRet) ==
          expect(mov(kY, kA) + adc("Imm(0)") + mov(kA, kR) + kRet));
  }
  SUBCASE("the complement subtracted") {
    CHECK(run(kCarryByte + kEor1 + mov(kA, kT) + mov(kY, kA) + kSec + sbc(kT) + mov(kA, kR) +
              kRet) == expect(mov(kY, kA) + sbc("Imm(0)") + mov(kA, kR) + kRet));
  }
  SUBCASE("a load of the slot that nothing reads goes too") {
    CHECK(run(kCarryByte + mov(kA, kT) + mov(kT, kA) + mov(kY, kA) + kClc + adc(kT) + mov(kA, kR) +
              kRet) == expect(mov(kY, kA) + adc("Imm(0)") + mov(kA, kR) + kRet));
  }
  SUBCASE("an add just before the consumer, when the carry is dead after") {
    CHECK(run(kCarryByte + mov(kA, kT) + mov(kY, kA) + kClc + adc(kM) + kClc + adc(kT) +
              mov(kA, kR) + kRet) == expect(mov(kY, kA) + adc(kM) + mov(kA, kR) + kRet));
  }
  SUBCASE("a subtract just before the consumer of the complement") {
    CHECK(run(kCarryByte + kEor1 + mov(kA, kT) + mov(kY, kA) + kSec + sbc("Imm(4)") + kSec +
              sbc(kT) + mov(kA, kR) + kRet) ==
          expect(mov(kY, kA) + sbc("Imm(4)") + mov(kA, kR) + kRet));
  }
  SUBCASE("the 16-bit > 255 test of the byte sets the carry again") {
    CHECK(run(kCarryByte + mov(kA, kHi) + mov(kM, kA) + kClc + sbc("Imm(255)") + mov(kHi, kA) +
              sbc("Imm(0)") + kCarryByte + kEor1 + mov(kA, kT) + mov(kY, kA) + kSec + sbc(kT) +
              mov(kA, kR) + kRet) ==
          expect(mov(kM, kA) + mov(kY, kA) + sbc("Imm(0)") + mov(kA, kR) + kRet));
  }
  SUBCASE("the 16-bit >= 256 test of the byte sets the carry again") {
    CHECK(run(kCarryByte + mov(kA, kHi) + mov(kM, kA) + kSec + sbc("Imm(0)") + mov(kHi, kA) +
              sbc("Imm(1)") + kCarryByte + mov(kA, kT) + mov(kY, kA) + kClc + adc(kT) +
              mov(kA, kR) + kRet) ==
          expect(mov(kM, kA) + mov(kY, kA) + adc("Imm(0)") + mov(kA, kR) + kRet));
    // `SBC #2` leaves C = (t >= 2), which is 0 for a carry byte.
    const std::string two = kCarryByte + mov(kA, kHi) + mov(kM, kA) + kSec + sbc("Imm(0)") +
                            mov(kHi, kA) + sbc("Imm(2)") + kCarryByte + mov(kA, kR) + kRet;
    CHECK(run(two) == expect(two));
  }
  SUBCASE("LDA t; LSR sets the carry again") {
    const std::string inc = R"(Inc(Data("k" 0)) )";
    CHECK(run(kCarryByte + mov(kA, kT) + inc + mov(kT, kA) + "LogicalShiftRight(Reg(A)) " +
              mov(kY, kA) + adc(kM) + mov(kA, kR) + kRet) ==
          expect(inc + mov(kY, kA) + adc(kM) + mov(kA, kR) + kRet));
  }
}

TEST_CASE("carry_feed keeps the byte") {
  SUBCASE("SBC of the carry itself, from no compare, when the borrow is read") {
    const std::string text = kCarryByte + mov(kA, kT) + mov(kY, kA) + kSec + sbc(kT) +
                             mov(kA, kR) + mov("Imm(0)", kA) + kRol + mov(kA, kM) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("ADC of the complement") {
    const std::string text =
        kCarryByte + kEor1 + mov(kA, kT) + mov(kY, kA) + kClc + adc(kT) + mov(kA, kR) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a shift between clobbers the carry") {
    const std::string text = kCarryByte + mov(kA, kT) + mov(kY, kA) +
                             "ArithmeticShiftLeft(Reg(A)) " + kClc + adc(kT) + mov(kA, kR) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a compare between clobbers the carry") {
    const std::string text = kCarryByte + mov(kA, kT) + mov(kY, kA) + cmp("Imm(3)") + kClc +
                             adc(kT) + mov(kA, kR) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a call between clobbers the carry") {
    const std::string text = kCarryByte + mov(kA, kT) + R"(Call("g" [] [] None) )" + mov(kY, kA) +
                             kClc + adc(kT) + mov(kA, kR) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("an add of another byte between, with the carry read after") {
    const std::string text = kCarryByte + mov(kA, kT) + mov(kY, kA) + kClc + adc(kM) + kClc +
                             adc(kT) + mov(kA, kR) + R"(Branch(CS ".l") Label(".l") )" + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("the slot is read after the consumer") {
    const std::string text = kCarryByte + mov(kA, kT) + mov(kY, kA) + kClc + adc(kT) + mov(kA, kR) +
                             mov(kT, kA) + mov(kA, kM) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a label between, which other paths reach") {
    const std::string text = kCarryByte + mov(kA, kT) + R"(Label(".l") )" + mov(kY, kA) + kClc +
                             adc(kT) + mov(kA, kR) + kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("carry_feed adds a byte to a byte plus the carry in one ADC") {
  const std::string head =
      adc("Imm(0)") + mov(kA, kLo) + kCarryByteAdc + mov(kA, kHi) + mov(kLo, kA) + kClc + adc(kM);
  SUBCASE("the high byte's add") {
    CHECK(
        run(head + mov(kA, kR) + mov(kHi, kA) + adc("Imm(0)") + mov(kA, R"(Data("r" 1))") + kRet) ==
        expect(adc(kM) + mov(kA, kR) + kCarryByte + mov(kA, R"(Data("r" 1))") + kRet));
  }
  SUBCASE("the high byte's add as BCC and INC") {
    CHECK(run(head + R"(Branch(CC ".c") Inc()" + kHi + R"() Label(".c") )" + mov(kA, kR) +
              mov(kHi, kA) + mov(kA, R"(Data("r" 1))") + kRet) ==
          expect(adc(kM) + mov(kA, kLo) + kCarryByte + mov(kA, kHi) + mov(kLo, kA) + mov(kA, kR) +
                 mov(kHi, kA) + mov(kA, R"(Data("r" 1))") + kRet));
  }
  SUBCASE("not when the low byte is read later") {
    const std::string text = head + mov(kA, kR) + mov(kHi, kA) + adc("Imm(0)") +
                             mov(kA, R"(Data("r" 1))") + mov(kLo, kA) + mov(kA, kM) + kRet;
    CHECK(run(text) == expect(text));
  }
}

namespace {

const std::string kC = R"(Data("__local_f__c" 0))";
const std::string kT0 = R"(Data("__local_f__t0" 0))";
const std::string kT1 = R"(Data("__local_f__t1" 0))";

// `y + m + c` as two 16-bit adds, its low byte to `lo` and its high
// byte to `c`.
std::string three_term(const std::string& lo) {
  return mov(kY, kA) + kClc + adc(kM) + mov(kA, kT1) + kCarryByteAdc + mov(kA, kT0) + mov(kT1, kA) +
         kClc + adc(kC) + mov(kA, lo) + mov(kT0, kA) + adc("Imm(0)") + mov(kA, kC);
}

// The same with the carry in from `c` and out to `c`.
std::string three_term_rewritten(const std::string& lo) {
  return mov(kY, kA) + "LogicalShiftRight(" + kC + ") " + adc(kM) + mov(kA, lo) + kCarryByte +
         mov(kA, kC);
}

const std::string kTop = R"(Label(".top") )";
const std::string kBack = R"(Dec(Reg(X)) Branch(PL ".top") )";
const std::string kRetA = R"(Mov(Reg(Y) Reg(A) false) Return(true false false false))";

}  // namespace

TEST_CASE("carry_feed adds a slot that holds 0 or 1 as the carry") {
  SUBCASE("in straight-line code") {
    CHECK(run(mov("Imm(0)", kC) + three_term(kR) + kRet) ==
          expect(mov("Imm(0)", kC) + three_term_rewritten(kR) + kRet));
  }
  SUBCASE("not when the slot may hold another value") {
    const std::string text = mov(kM, kC) + three_term(kR) + kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("carry_feed keeps a loop's carry in the flag") {
  const std::string start = mov("Imm(0)", kC) + mov("Imm(14)", "Reg(X)") + kTop;
  SUBCASE("from one pass to the next") {
    CHECK(run(start + three_term("Reg(Y)") + kBack + kRetA) ==
          expect(kClc + mov("Imm(14)", "Reg(X)") + kTop + mov(kY, kA) + adc(kM) +
                 mov(kA, "Reg(Y)") + kBack + kRetA));
  }
  SUBCASE("not when a compare before the branch clobbers it") {
    const std::string cpx = "Compare(Reg(X) Imm(3)) ";
    CHECK(run(start + three_term("Reg(Y)") + cpx + kBack + kRetA) ==
          expect(start + three_term_rewritten("Reg(Y)") + cpx + kBack + kRetA));
  }
}

TEST_CASE("carry_feed folds ADC #0 into the next add") {
  CHECK(run(mov(kY, kA) + adc("Imm(0)") + kClc + adc("Imm(7)") + mov(kA, kR) + kRet) ==
        expect(mov(kY, kA) + adc("Imm(7)") + mov(kA, kR) + kRet));
  const std::string live = mov(kY, kA) + adc("Imm(0)") + kClc + adc("Imm(7)") + mov(kA, kR) +
                           mov("Imm(0)", kA) + kRol + mov(kA, kM) + kRet;
  CHECK(run(live) == expect(live));
}

// `ckd_add(&r, y, 9 + c)`, with the carry out of the add read. `LDA #9;
// ADC #0` can't carry, so one `ADC y` leaves the same carry.
TEST_CASE("carry_feed folds ADC #0 after a constant into an add whose carry is read") {
  const std::string tail = mov(kA, kR) + mov("Imm(0)", kA) + kRol + mov(kA, kM) + kRet;
  SUBCASE("an add") {
    CHECK(run(mov("Imm(9)", kA) + adc("Imm(0)") + kClc + adc(kY) + tail) ==
          expect(mov("Imm(9)", kA) + adc(kY) + tail));
  }
  SUBCASE("a subtract") {
    CHECK(run(mov("Imm(9)", kA) + sbc("Imm(0)") + kSec + sbc(kY) + tail) ==
          expect(mov("Imm(9)", kA) + sbc(kY) + tail));
  }
  SUBCASE("a constant that the first ADC or SBC can carry out of stays") {
    for (const std::string& k : {"Imm(255)", "Imm(0)"}) {
      const std::string op = k == "Imm(255)" ? adc("Imm(0)") + kClc + adc(kY)
                                             : sbc("Imm(0)") + kSec + sbc(kY);
      CHECK(run(mov(k, kA) + op + tail) == expect(mov(k, kA) + op + tail));
    }
  }
  SUBCASE("the overflow stays unless the first add can't overflow") {
    const std::string bvc = "Branch(VC \"L\") " + mov("Imm(1)", kM) + "Label(\"L\") " + kRet;
    for (const std::string& k : {"Imm(127)", "Imm(9)"}) {
      const std::string in = mov(k, kA) + adc("Imm(0)") + kClc + adc(kY) + mov(kA, kR) + bvc;
      const std::string out = k == "Imm(9)" ? mov(k, kA) + adc(kY) + mov(kA, kR) + bvc : in;
      CHECK(run(in) == expect(out));
    }
  }
}

// `m = m + y` and `(m + y) >= d` as 9 bits: the carry out of the add
// is the sum's high byte, kept in t.
TEST_CASE("carry_feed compares a 9-bit sum with a byte by its carry") {
  const std::string kD = R"(Data("d" 0))";
  const std::string add = mov(kM, kA) + kClc + adc(kY) + mov(kA, kM);
  const std::string compare = kCarryByteAdc + mov(kA, kT) + mov(kM, kA) + cmp(kD) +
                              mov(kT, kA) + sbc("Imm(0)");
  const std::string ge = mov("Imm(1)", kR);
  const std::string no = R"(Label(".no") )";
  SUBCASE("a branch past the rest when the sum is below") {
    CHECK(run(add + compare + R"(Branch(CC ".no") )" + ge + no + kRet) ==
          expect(add + R"(Branch(CS ".ninebit@0") )" + cmp(kD) + R"(Branch(CC ".no") )" +
                 R"(Label(".ninebit@0") )" + ge + no + kRet));
  }
  SUBCASE("a branch when the sum is at least d") {
    CHECK(run(add + compare + R"(Branch(CS ".no") )" + ge + no + kRet) ==
          expect(add + R"(Branch(CS ".no") )" + cmp(kD) + R"(Branch(CS ".no") )" + ge + no +
                 kRet));
  }
  SUBCASE("the low byte in Y and the high byte in X, with a store before the compare") {
    const std::string in_regs = mov(kM, kA) + kClc + adc(kY) + mov(kA, "Reg(Y)");
    const std::string tail = R"(Branch(CC ".no") )" + ge + no + kRet;
    CHECK(run(in_regs + kCarryByteAdc + mov(kA, "Reg(X)") + mov("Reg(Y)", kA) + mov(kA, kM) +
              cmp(kD) + mov("Reg(X)", kA) + sbc("Imm(0)") + tail) ==
          expect(in_regs + mov(kA, kM) + R"(Branch(CS ".ninebit@0") )" + cmp(kD) +
                 R"(Branch(CC ".no") )" + R"(Label(".ninebit@0") )" + ge + no + kRet));
  }
  SUBCASE("not when t is read later") {
    const std::string text =
        add + compare + R"(Branch(CC ".no") )" + ge + no + mov(kT, "Reg(X)") + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("not when A is read past the branch") {
    const std::string text = add + compare + R"(Branch(CC ".no") )" + mov(kA, kR) + no + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("not when the high byte's subtract isn't of 0") {
    const std::string one = kCarryByteAdc + mov(kA, kT) + mov(kM, kA) + cmp(kD) + mov(kT, kA) +
                            sbc("Imm(1)");
    const std::string text = add + one + R"(Branch(CC ".no") )" + ge + no + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("not when the branch reads Z") {
    const std::string text = add + compare + R"(Branch(EQ ".no") )" + ge + no + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("not when the compare is indexed by the register that holds t") {
    const std::string indexed = R"(IndexedData("d" 0 X))";
    const std::string text = add + kCarryByteAdc + mov(kA, "Reg(X)") + mov(kM, kA) +
                             cmp(indexed) + mov("Reg(X)", kA) + sbc("Imm(0)") +
                             R"(Branch(CC ".no") )" + ge + no + kRet;
    CHECK(run(text) == expect(text));
  }
}

// `y - (k + !c)`, as `ckd_sub(&top, py, 4 + !carry)` in Ultima I's
// mon_spawn, is one `SBC #k` with c in the carry.
TEST_CASE("carry_feed subtracts a constant plus the complement as SBC #k") {
  const std::string folded = mov(kY, kA) + sbc("Imm(4)");
  SUBCASE("with the sum through slots") {
    CHECK(run(kCarryByte + kEor1 + mov(kA, kT) + mov("Imm(4)", kA) + kClc + adc(kT) +
              mov(kA, kLo) + mov(kY, kA) + kSec + sbc(kLo) + mov(kA, kR) + kRet) ==
          expect(folded + mov(kA, kR) + kRet));
  }
  SUBCASE("with the sum in A") {
    CHECK(run(kCarryByte + kEor1 + kClc + adc("Imm(4)") + mov(kA, kT) + mov(kY, kA) + kSec +
              sbc(kT) + mov(kA, kR) + kRet) == expect(folded + mov(kA, kR) + kRet));
  }
  const auto sub = [](const std::string& k) {
    return kCarryByte + kEor1 + kClc + adc(k) + mov(kA, kT) + mov(kY, kA) + kSec + sbc(kT) +
           mov(kA, kR);
  };
  SUBCASE("the borrow out stays unless k + !c can wrap to 0") {
    const std::string borrow = mov("Imm(0)", kA) + kRol + mov(kA, kM) + kRet;
    CHECK(run(sub("Imm(4)") + borrow) == expect(folded + mov(kA, kR) + borrow));
    CHECK(run(sub("Imm(255)") + borrow) == expect(sub("Imm(255)") + borrow));
    CHECK(run(sub("Imm(255)") + kRet) ==
          expect(mov(kY, kA) + sbc("Imm(255)") + mov(kA, kR) + kRet));
  }
  SUBCASE("the overflow stays unless k + !c can't wrap from $7F to $80") {
    const std::string bvc = R"(Branch(VC ".l") )" + mov("Imm(1)", kM) + R"(Label(".l") )" + kRet;
    CHECK(run(sub("Imm(126)") + bvc) ==
          expect(mov(kY, kA) + sbc("Imm(126)") + mov(kA, kR) + bvc));
    CHECK(run(sub("Imm(127)") + bvc) == expect(sub("Imm(127)") + bvc));
  }
  SUBCASE("not a constant plus the complement added") {
    const std::string text = kCarryByte + kEor1 + kClc + adc("Imm(4)") + mov(kA, kT) +
                             mov(kY, kA) + kClc + adc(kT) + mov(kA, kR) + kRet;
    CHECK(run(text) == expect(text));
  }
}

// `y - (k + c)` with c the carry of `m >= n` or a compare like it.
TEST_CASE("carry_feed turns a compare around to subtract a constant plus its carry as SBC #k") {
  const auto sub = [](const std::string& k) {
    return kCarryByte + kClc + adc(k) + mov(kA, kT) + mov(kY, kA) + kSec + sbc(kT) + mov(kA, kR);
  };
  const std::string borrow = mov("Imm(0)", kA) + kRol + mov(kA, kM) + kRet;
  const std::string folded = mov(kY, kA) + sbc("Imm(9)") + mov(kA, kR);
  SUBCASE("m >= n becomes n-1 >= m") {
    CHECK(run(mov(kM, kA) + kSec + sbc("Imm(10)") + sub("Imm(9)") + borrow) ==
          expect(mov("Imm(9)", kA) + kSec + sbc(kM) + folded + borrow));
  }
  SUBCASE("m > n becomes n >= m") {
    CHECK(run(mov(kM, kA) + kClc + sbc("Imm(10)") + sub("Imm(9)") + kRet) ==
          expect(mov("Imm(10)", kA) + kSec + sbc(kM) + folded + kRet));
  }
  SUBCASE("n >= m becomes m >= n+1") {
    CHECK(run(mov("Imm(10)", kA) + kSec + sbc(kM) + sub("Imm(9)") + kRet) ==
          expect(mov(kM, kA) + kSec + sbc("Imm(11)") + folded + kRet));
  }
  SUBCASE("n > m becomes m >= n") {
    CHECK(run(mov("Imm(10)", kA) + kClc + sbc(kM) + sub("Imm(9)") + kRet) ==
          expect(mov(kM, kA) + kSec + sbc("Imm(10)") + folded + kRet));
  }
  SUBCASE("a CMP stays a CMP") {
    CHECK(run(mov(kM, kA) + cmp("Imm(10)") + sub("Imm(9)") + kRet) ==
          expect(mov("Imm(9)", kA) + cmp(kM) + folded + kRet));
  }
  // Only the add of k to the carry is folded then.
  const auto partial = [](const std::string& k) {
    return mov(k, kA) + adc("Imm(0)") + mov(kA, kT) + mov(kY, kA) + kSec + sbc(kT) + mov(kA, kR);
  };
  SUBCASE("not when n-1 or n+1 leaves the byte, and the borrow is read") {
    const std::string ge0 = mov(kM, kA) + kSec + sbc("Imm(0)");
    CHECK(run(ge0 + sub("Imm(9)") + borrow) == expect(ge0 + partial("Imm(9)") + borrow));
    const std::string le255 = mov("Imm(255)", kA) + kSec + sbc(kM);
    CHECK(run(le255 + sub("Imm(9)") + borrow) == expect(le255 + partial("Imm(9)") + borrow));
  }
  SUBCASE("not when k + c can wrap to 0, and the borrow is read") {
    const std::string ge = mov(kM, kA) + kSec + sbc("Imm(10)");
    CHECK(run(ge + sub("Imm(255)") + borrow) == expect(ge + partial("Imm(255)") + borrow));
  }
}

// `y - (k + c)` when c's compare loads a copy of X, which later passes
// make a `CPX` that leaves A alone.
TEST_CASE("carry_feed subtracts a constant plus the carry with EOR #$FF around ADC #k") {
  const std::string eor = "Xor(Reg(A) Imm(255) Reg(A)) ";
  const std::string compare = mov("Reg(X)", kM) + mov(kM, kA) + kSec + sbc("Imm(10)");
  const std::string sub = kCarryByte + kClc + adc("Imm(9)") + mov(kA, kT) + mov(kY, kA) + kSec +
                          sbc(kT) + mov(kA, kR);
  SUBCASE("when the borrow is dead") {
    CHECK(run(compare + sub + kRet) ==
          expect(compare + mov(kY, kA) + eor + adc("Imm(9)") + eor + mov(kA, kR) + kRet));
  }
  SUBCASE("with the compare turned around when the borrow is read") {
    const std::string borrow = mov("Imm(0)", kA) + kRol + mov(kA, kM) + kRet;
    CHECK(run(compare + sub + borrow) ==
          expect(mov("Reg(X)", kM) + mov("Imm(9)", kA) + kSec + sbc(kM) + mov(kY, kA) +
                 sbc("Imm(9)") + mov(kA, kR) + borrow));
  }
  SUBCASE("for a compare that can't be turned around") {
    const std::string other = mov(kM, kA) + kClc + adc("Imm(1)") + kSec + sbc("Imm(10)");
    CHECK(run(other + sub + kRet) ==
          expect(other + mov(kY, kA) + eor + adc("Imm(9)") + eor + mov(kA, kR) + kRet));
  }
}

TEST_CASE("carry_feed adds a constant plus the carry as ADC #k") {
  const std::string folded = mov(kY, kA) + adc("Imm(4)") + mov(kA, kR) + kRet;
  SUBCASE("with the sum in A") {
    CHECK(run(kCarryByte + kClc + adc("Imm(4)") + mov(kA, kT) + mov(kY, kA) + kClc + adc(kT) +
              mov(kA, kR) + kRet) == expect(folded));
  }
  SUBCASE("with the sum through slots") {
    CHECK(run(kCarryByte + mov(kA, kT) + mov("Imm(4)", kA) + kClc + adc(kT) + mov(kA, kLo) +
              mov(kY, kA) + kClc + adc(kLo) + mov(kA, kR) + kRet) == expect(folded));
  }
}

// These cases start from `(y - c) - n` and its kin, which reassoc_offset
// makes from `y - n - c`.
TEST_CASE("carry_feed folds a constant added or subtracted after the consumer into its operand") {
  const auto then = [](const std::string& consumer, const std::string& constant) {
    return mov(kA, kT) + mov(kY, kA) + consumer + constant + mov(kA, kR);
  };
  const auto folded = [](const std::string& op) { return mov(kY, kA) + op + mov(kA, kR) + kRet; };
  const std::string sbc_t = kSec + sbc(kT);
  const std::string adc_t = kClc + adc(kT);
  const std::string sbc9 = kSec + sbc("Imm(9)");
  const std::string adc9 = kClc + adc("Imm(9)");
  SUBCASE("SBC of the complement, then SBC #n") {
    CHECK(run(kCarryByte + kEor1 + then(sbc_t, sbc9) + kRet) == expect(folded(sbc("Imm(9)"))));
  }
  SUBCASE("SBC of the complement, then ADC #n") {
    CHECK(run(kCarryByte + kEor1 + then(sbc_t, adc9) + kRet) == expect(folded(sbc("Imm(247)"))));
  }
  SUBCASE("ADC of the carry, then ADC #n") {
    CHECK(run(kCarryByte + then(adc_t, adc9) + kRet) == expect(folded(adc("Imm(9)"))));
  }
  SUBCASE("ADC of the carry, then SBC #n") {
    CHECK(run(kCarryByte + then(adc_t, sbc9) + kRet) == expect(folded(adc("Imm(247)"))));
  }
  SUBCASE("SBC of the carry, with its compare turned around") {
    CHECK(run(mov(kM, kA) + kSec + sbc("Imm(10)") + kCarryByte + then(sbc_t, sbc9) + kRet) ==
          expect(mov("Imm(9)", kA) + kSec + sbc(kM) + folded(sbc("Imm(9)"))));
  }
  SUBCASE("SBC of the carry of a compare on a copy of X, with EOR #$FF around ADC #k") {
    const std::string eor = "Xor(Reg(A) Imm(255) Reg(A)) ";
    const std::string compare = mov("Reg(X)", kM) + mov(kM, kA) + kSec + sbc("Imm(10)");
    CHECK(run(compare + kCarryByte + then(sbc_t, sbc9) + kRet) ==
          expect(compare + folded(eor + adc("Imm(9)") + eor)));
  }
  SUBCASE("two constants with the carry in") {
    CHECK(run(mov(kM, kA) + adc("Imm(3)") + adc9 + mov(kA, kR) + kRet) ==
          expect(mov(kM, kA) + adc("Imm(12)") + mov(kA, kR) + kRet));
    CHECK(run(mov(kM, kA) + sbc("Imm(3)") + adc9 + mov(kA, kR) + kRet) ==
          expect(mov(kM, kA) + sbc("Imm(250)") + mov(kA, kR) + kRet));
  }
  SUBCASE("not when the carry the constant leaves is read") {
    const std::string borrow = mov("Imm(0)", kA) + kRol + mov(kA, kM) + kRet;
    CHECK(run(kCarryByte + kEor1 + then(sbc_t, sbc9) + borrow) ==
          expect(mov(kY, kA) + sbc("Imm(0)") + sbc9 + mov(kA, kR) + borrow));
  }
}

// `if (top < 0) top = 0;` between the carry and its consumer, as in
// mon_spawn, where the carry out of the `SBC` is added after the clamp.
TEST_CASE("carry_feed follows the carry over a forward branch") {
  const std::string skipped = mov("Imm(0)", kA) + mov(kA, kM) + R"(Label(".l") )";
  const std::string bpl = R"(Branch(PL ".l") )";
  const std::string use = mov(kT, kA) + kClc + adc(kY) + mov(kA, kR) + kRet;
  SUBCASE("when the code it skips keeps the carry") {
    CHECK(run(kCarryByte + mov(kA, kT) + mov(kM, kA) + bpl + skipped + use) ==
          expect(mov(kM, kA) + bpl + skipped + mov(kY, kA) + adc("Imm(0)") + mov(kA, kR) + kRet));
  }
  SUBCASE("not when the branch reads the carry") {
    const std::string text =
        kCarryByte + mov(kA, kT) + mov(kM, kA) + R"(Branch(CC ".l") )" + skipped + use;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("not when another branch reaches the label") {
    const std::string text = mov(kM, kA) + R"(Branch(NE ".l") )" + kCarryByte + mov(kA, kT) +
                             mov(kM, kA) + bpl + skipped + use;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("not when the skipped code stores another byte into the slot") {
    const std::string text = kCarryByte + mov(kA, kT) + mov(kM, kA) + bpl + mov("Imm(1)", kA) +
                             mov(kA, kT) + R"(Label(".l") )" + use;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("not when the branch tests a load that the rewrite drops") {
    const std::string text = kCarryByte + mov(kA, kT) + mov(kT, kA) + bpl + skipped + use;
    CHECK(run(text) == expect(text));
  }
}
