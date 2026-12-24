#include <string>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/adc_commute.h"
#include "passes/asm_context.h"
#include "sim_case.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;
using std::string;

string run(const string& instrs) {
  return instructions(c6502::passes::apply_adc_commute(program(instrs),
                                                       c6502::passes::AsmContext{}));
}

string zp(int addr) { return "ZP(" + std::to_string(addr) + " 0)"; }
string data(const string& name) { return "Data(\"" + name + "\" 0)"; }
string ix(const string& name, const char* index) {
  return "IndexedData(\"" + name + "\" 0 " + index + ")";
}
string lda(const string& src) { return "Mov(" + src + " Reg(A) false) "; }
string sta(const string& dst) { return "Mov(Reg(A) " + dst + " false) "; }
string ldx(const string& src) { return "Mov(" + src + " Reg(X) false) "; }
string ldy(const string& src) { return "Mov(" + src + " Reg(Y) false) "; }
string adc(const string& src) { return "Add(" + src + " Reg(A)) "; }
string and_(const string& src) { return "And(" + src + " Reg(A)) "; }
string or_(const string& src) { return "Or(" + src + " Reg(A)) "; }
const string kClc = "ClearCarry ";
const string kSec = "SetCarry ";
const string kRtsA = "Return(true false false false) ";

}  // namespace

TEST_CASE("adc_commute reads mem in the operation and drops the load") {
  SUBCASE("ADC of a ZP spill, the instructions adjacent") {
    CHECK(run(sta(zp(0x80)) + lda(data("M")) + kClc + adc(zp(0x80)) + sta(data("M"))) ==
          expect(sta(zp(0x80)) + kClc + adc(data("M")) + sta(data("M"))));
  }
  SUBCASE("AND") {
    CHECK(run(sta(zp(0x80)) + lda(data("M")) + and_(zp(0x80)) + sta(data("M"))) ==
          expect(sta(zp(0x80)) + and_(data("M")) + sta(data("M"))));
  }
  SUBCASE("ORA") {
    CHECK(run(sta(zp(0x80)) + lda(data("M")) + or_(zp(0x80)) + sta(data("M"))) ==
          expect(sta(zp(0x80)) + or_(data("M")) + sta(data("M"))));
  }
  SUBCASE("SEC in place of CLC") {
    // The pass leaves C alone, so either sets it.
    CHECK(run(sta(zp(0x80)) + lda(data("M")) + kSec + adc(zp(0x80)) + sta(data("M"))) ==
          expect(sta(zp(0x80)) + kSec + adc(data("M")) + sta(data("M"))));
  }
  SUBCASE("no CLC or SEC, with the carry from before") {
    CHECK(run(sta(zp(0x80)) + lda(data("M")) + adc(zp(0x80)) + sta(data("M"))) ==
          expect(sta(zp(0x80)) + adc(data("M")) + sta(data("M"))));
  }
  SUBCASE("an element indexed by X, with its LDX in the band") {
    CHECK(run(sta(zp(0x82)) + ldx(data("slot")) + lda(ix("arr", "X")) + kClc +
              adc(zp(0x82)) + sta(ix("arr", "X"))) ==
          expect(sta(zp(0x82)) + ldx(data("slot")) + kClc + adc(ix("arr", "X")) +
                 sta(ix("arr", "X"))));
  }
  SUBCASE("an element indexed by Y") {
    CHECK(run(sta(zp(0x82)) + ldy(data("slot")) + lda(ix("arr", "Y")) + kClc +
              adc(zp(0x82)) + sta(ix("arr", "Y"))) ==
          expect(sta(zp(0x82)) + ldy(data("slot")) + kClc + adc(ix("arr", "Y")) +
                 sta(ix("arr", "Y"))));
  }
  SUBCASE("a second STA of the spill anchors the match") {
    // The second STA writes the spill, so the match from the first
    // ends there, and the match from the second fires.
    CHECK(run(sta(zp(0x80)) + sta(zp(0x80)) + lda(data("M")) + adc(zp(0x80)) +
              sta(data("M"))) ==
          expect(sta(zp(0x80)) + sta(zp(0x80)) + adc(data("M")) + sta(data("M"))));
  }
  SUBCASE("the result stored elsewhere") {
    // `ADC M` reads the byte the load did, so the sum is the same.
    CHECK(run(sta(zp(0x80)) + lda(data("M")) + adc(zp(0x80)) + sta(data("N"))) ==
          expect(sta(zp(0x80)) + adc(data("M")) + sta(data("N"))));
  }
  SUBCASE("two windows apart") {
    CHECK(run(sta(zp(0x80)) + lda(data("M")) + kClc + adc(zp(0x80)) + sta(data("M")) +
              "Label(\".mid\") " + sta(zp(0x82)) + lda(data("N")) + kClc +
              adc(zp(0x82)) + sta(data("N"))) ==
          expect(sta(zp(0x80)) + kClc + adc(data("M")) + sta(data("M")) +
                 "Label(\".mid\") " + sta(zp(0x82)) + kClc + adc(data("N")) +
                 sta(data("N"))));
  }
  SUBCASE("without a store of the result") {
    // `print_zstring`'s `get_alphabet() + z`.
    CHECK(run(sta(zp(0x80)) + lda(data("z")) + kClc + adc(zp(0x80)) + kRtsA) ==
          expect(sta(zp(0x80)) + kClc + adc(data("z")) + kRtsA));
  }
  SUBCASE("a constant on the left, as in `16 + 2 * k`") {
    CHECK(run(sta(zp(0x80)) + lda("Imm(16)") + kClc + adc(zp(0x80)) + sta(data("r"))) ==
          expect(sta(zp(0x80)) + kClc + adc("Imm(16)") + sta(data("r"))));
  }
  SUBCASE("a load of the byte in place of the spill, with a compare between") {
    // `ckd_add(&r, x, 9 + (x >= 10))`, whose compare leaves A alone.
    const string cmp = "Compare(Reg(A) Imm(10)) ";
    CHECK(run(lda(data("x")) + cmp + lda("Imm(9)") + adc(data("x")) + sta(data("r"))) ==
          expect(lda(data("x")) + cmp + adc("Imm(9)") + sta(data("r"))));
  }
  SUBCASE("a constant on the left of ORA") {
    CHECK(run(sta(zp(0x80)) + lda("Imm(128)") + or_(zp(0x80)) + sta(data("r"))) ==
          expect(sta(zp(0x80)) + or_("Imm(128)") + sta(data("r"))));
  }
  SUBCASE("a label's high byte, with the CLC before its load") {
    CHECK(run(sta(zp(0x80)) + kClc + lda("ImmLabelHigh(\"HGR\" 0)") + adc(zp(0x80)) +
              sta(data("r"))) ==
          expect(sta(zp(0x80)) + kClc + adc("ImmLabelHigh(\"HGR\" 0)") + sta(data("r"))));
  }
}

TEST_CASE("adc_commute adds mem to the complement where it subtracts the spill") {
  // `0x7F - x`, whose SBC is an ADC of the complement of x.
  const string eor = "Xor(Reg(A) Imm(255) Reg(A)) ";
  SUBCASE("SEC between the load and the SBC") {
    CHECK(run(sta(zp(0x80)) + lda("Imm(127)") + kSec + "Sub(ZP(128 0) Reg(A)) " + kRtsA) ==
          expect(sta(zp(0x80)) + eor + kSec + adc("Imm(127)") + kRtsA));
  }
  SUBCASE("SEC in the band, and mem in memory") {
    CHECK(run(sta(zp(0x80)) + kSec + lda(data("M")) + "Sub(ZP(128 0) Reg(A)) " + kRtsA) ==
          expect(sta(zp(0x80)) + kSec + eor + adc(data("M")) + kRtsA));
  }
}

TEST_CASE("adc_commute reloads a parked byte from where it came when A changes between") {
  // `&MAP[lo[i] | hi[i] << 8]`, with the high byte parked in a slot.
  const string t = data("__local_f__t");
  const c6502::passes::SymbolAddrs slots{{"__local_f__t", 0x90}};
  auto run_slots = [&](const string& text) {
    return instructions(c6502::passes::apply_adc_commute(
        program(text), c6502::passes::AsmContext{}, &slots));
  };
  const string head =
      lda(ix("hi", "X")) + sta(t) + lda(ix("lo", "X")) + sta(data("__local_f__p"));
  SUBCASE("rewritten where the slot is dead after") {
    CHECK(run_slots(head + lda("Imm(169)") + kClc + adc(t) + sta("Data(\"p\" 1)") + kRtsA) ==
          expect(head + lda(ix("hi", "X")) + kClc + adc("Imm(169)") + sta("Data(\"p\" 1)") +
                 kRtsA));
  }
  SUBCASE("kept where the slot is read after") {
    const string text =
        head + lda("Imm(169)") + kClc + adc(t) + sta("Data(\"p\" 1)") + lda(t) + kRtsA;
    CHECK(run_slots(text) == expect(text));
  }
  SUBCASE("kept where X changes between") {
    const string text = lda(ix("hi", "X")) + sta(t) + ldx(data("j")) +
                        lda(ix("lo", "X")) + sta(data("__local_f__p")) + lda("Imm(169)") + kClc +
                        adc(t) + kRtsA;
    CHECK(run_slots(text) == expect(text));
  }
  SUBCASE("kept where the source is written between") {
    const string text = lda(ix("hi", "X")) + sta(t) + lda(data("q")) +
                        sta(ix("hi", "Y")) + lda("Imm(169)") + kClc + adc(t) + kRtsA;
    CHECK(run_slots(text) == expect(text));
  }
  SUBCASE("kept where a store through a pointer may write the source") {
    const string text = lda(ix("hi", "X")) + sta(t) + lda(data("q")) +
                        sta("IndirectZpY(144)") + lda("Imm(169)") + kClc + adc(t) + kRtsA;
    CHECK(run_slots(text) == expect(text));
  }
  SUBCASE("kept where the source is at a fixed address") {
    const string text = lda(data("q")) + sta(t) + lda(data("r")) + sta(data("__local_f__p")) +
                        lda("Imm(169)") + kClc + adc(t) + kRtsA;
    CHECK(run_slots(text) == expect(text));
  }
}

TEST_CASE("adc_commute leaves other shapes alone") {
  const string shapes[] = {
      // A load of A between: the first load is taken as the window's,
      // and the second isn't an operation.
      sta(zp(0x80)) + lda(data("X")) + lda(data("M")) + adc(zp(0x80)) + sta(data("M")),
      // A volatile load.
      sta(zp(0x80)) + "Mov(Data(\"M\" 0) Reg(A) true) " + adc(zp(0x80)) + sta(data("M")),
      // A volatile spill.
      "Mov(Reg(A) ZP(128 0) true) " + lda(data("M")) + adc(zp(0x80)) + sta(data("M")),
      // A volatile load in place of the spill.
      "Mov(ZP(128 0) Reg(A) true) " + lda("Imm(9)") + adc(zp(0x80)) + sta(data("M")),
      // A load in place of the spill that nothing reads, which a later
      // pass drops, as before `-dy`'s `LDA #0; SEC; SBC dy`.
      lda(data("dy")) + lda("Imm(0)") + kSec + "Sub(Data(\"dy\" 0) Reg(A)) " + sta(data("dy")),
      // An SBC of a byte other than the spill.
      sta(zp(0x80)) + lda(data("M")) + kSec + "Sub(ZP(129 0) Reg(A)) " + sta(data("M")),
      // A label in the band would need an analysis across blocks.
      sta(zp(0x80)) + "Label(\".L1\") " + lda(data("M")) + adc(zp(0x80)) + sta(data("M")),
      // A call in the band.
      sta(zp(0x80)) + "Call(\"helper\" [] [] None) " + lda(data("M")) + adc(zp(0x80)) +
          sta(data("M")),
  };
  for (const auto& text : shapes) {
    CAPTURE(text);
    CHECK(run(text) == expect(text));
  }
}

namespace {

// STX t, the instructions `between`, a load of `load`, CLC, and ADC t.
string register_copy(const string& between, const string& load = "Imm(17)") {
  const string t = data("__local_f__t");
  return "Mov(Reg(X) " + t + " false) " + between + lda(load) + kClc + adc(t) + kRtsA;
}

}  // namespace

TEST_CASE("adc_commute leaves a volatile byte stored to the temporary for late_volatile_fold") {
  // `x + v` and `x - v` with a volatile `v`. late_volatile_fold reads `v`
  // in the operation and drops the load and the store, which this
  // rewrite would keep.
  const string lda_v = "Mov(Data(\"v\" 0) Reg(A) true) ";
  const string tmp = data("__local_f__0");
  const string add = sta(data("x")) + lda_v + sta(tmp) + lda(data("x")) + kClc + adc(tmp) + kRtsA;
  CHECK(run(add) == expect(add));
  const string sub = sta(data("x")) + lda_v + sta(tmp) + lda(data("x")) + kSec + "Sub(" + tmp +
                     " Reg(A)) " + kRtsA;
  CHECK(run(sub) == expect(sub));
  // The fold leaves a volatile load from a byte the compiler owns, such
  // as a volatile local, so the rewrite goes ahead.
  const string own = sta(data("x")) + "Mov(Data(\"__local_f__v\" 0) Reg(A) true) " + sta(tmp) +
                     lda(data("x")) + kClc + adc(tmp) + kRtsA;
  CHECK(run(own) != expect(own));
  // The fold doesn't move a volatile read past an `LDY` and a load
  // through a pointer, as in `vb + gp[1]`, so the rewrite goes ahead.
  const string ptr = sta(data("x")) + lda_v + sta(tmp) + ldy("Imm(1)") +
                     lda("IndirectZpY(128)") + kClc + adc(tmp) + kRtsA;
  CHECK(run(ptr) != expect(ptr));
  // With an immediate in place of `x`, as in `v & 0` from `(long)255 &
  // v` on the high byte, the rewrite leaves `AND #0`, which later passes
  // fold, so the rewrite goes ahead.
  const string imm = sta(data("x")) + lda_v + sta(tmp) + lda("Imm(0)") + and_(tmp) + kRtsA;
  CHECK(run(imm) != expect(imm));
  // `0 - v` is left for the fold, since the rewrite of a subtraction
  // negates `v` with an `EOR #$FF` and takes more bytes than `SBC v`.
  const string neg = sta(data("x")) + lda_v + sta(tmp) + lda("Imm(0)") + kSec + "Sub(" + tmp +
                     " Reg(A)) " + kRtsA;
  CHECK(run(neg) == expect(neg));
}

TEST_CASE("adc_commute reads X when X holds the byte added") {
  SUBCASE("a constant plus the stored X") {
    const string t = data("__local_f__t");
    CHECK(run(register_copy(ldy("Imm(5)"))) ==
          expect("Mov(Reg(X) " + t + " false) " + ldy("Imm(5)") +
                 "Mov(Reg(X) Reg(A) false) " + kClc + adc("Imm(17)") + kRtsA));
  }
  SUBCASE("a byte in memory plus the stored X") {
    const string t = data("__local_f__t");
    CHECK(run(register_copy("", data("g"))) ==
          expect("Mov(Reg(X) " + t + " false) Mov(Reg(X) Reg(A) false) " + kClc +
                 adc(data("g")) + kRtsA));
  }
  SUBCASE("but not when X changes") {
    const string text = register_copy("Inc(Reg(X)) ");
    CHECK(run(text) == expect(text));
  }
  SUBCASE("but not when the byte is written") {
    // The byte is written with INC, because an STA there would make the
    // window `STA t; LDA #17; CLC; ADC t`, which the first rewrite takes.
    const string text = register_copy("Inc(" + data("__local_f__t") + ") ");
    CHECK(run(text) == expect(text));
  }
  SUBCASE("but not across a label") {
    const string text = register_copy("Label(\".l\") ");
    CHECK(run(text) == expect(text));
  }
  SUBCASE("but not across a call") {
    const string text = register_copy("Call(\"g\" [] [] None) ");
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("adc_commute reads mem in an EOR") {
  const string eor_t = "Xor(Reg(A) " + zp(0x80) + " Reg(A)) ";
  CHECK(run(sta(zp(0x80)) + lda(data("M")) + eor_t + sta(data("r"))) ==
        expect(sta(zp(0x80)) + "Xor(Reg(A) " + data("M") + " Reg(A)) " + sta(data("r"))));
}

TEST_CASE("adc_commute reads mem when A comes from X between") {
  // `LDA M; STA t; TXA; CLC; ADC t` adds M to X, so `ADC M` does too.
  const string txa = "Mov(Reg(X) Reg(A) false) ";
  CHECK(run(lda(data("M")) + sta(zp(0x80)) + txa + kClc + adc(zp(0x80)) + sta(data("r"))) ==
        expect(lda(data("M")) + sta(zp(0x80)) + txa + kClc + adc(data("M")) + sta(data("r"))));
  SUBCASE("but not when M is the temporary") {
    const string text =
        lda(zp(0x80)) + sta(zp(0x80)) + txa + kClc + adc(zp(0x80)) + sta(data("r"));
    CHECK(run(text) == expect(text));
  }
  SUBCASE("but not when the store changes the pointer M is read through") {
    // `STA $80` writes the low byte of the pointer of `($80),Y`, so
    // `ADC ($80),Y` after it would read another byte.
    const string text = lda("IndirectZpY(128)") + sta(zp(0x80)) + txa + kClc + adc(zp(0x80)) +
                        sta(data("r"));
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("adc_commute reads mem at a join that every way stores to the temporary") {
  // `slot + (drive == 2 ? 8 : 0)`, with each arm's result stored to t.
  const string t = data("__local_f__t");
  const string head = lda(data("drive")) + "Compare(Reg(A) Imm(2)) Branch(NE \".e\") ";
  const string tail = sta(data("out")) + "Return(false false false false) ";
  SUBCASE("an immediate on each way becomes a load of A") {
    CHECK(run(head + "Mov(Imm(8) " + t + " false) Jump(\".j\" []) Label(\".e\") Mov(Imm(0) " +
              t + " false) Label(\".j\") " + lda(data("slot")) + kClc + adc(t) + tail) ==
          expect(head + lda("Imm(8)") + sta(t) + "Jump(\".j\" []) Label(\".e\") " +
                 lda("Imm(0)") + sta(t) + "Label(\".j\") " + kClc + adc(data("slot")) + tail));
  }
  SUBCASE("A stored on a branch to the join") {
    CHECK(run(lda(data("d")) + sta(t) + "Branch(EQ \".j\") " + lda(data("e")) + sta(t) +
              "Label(\".j\") " + lda(data("slot")) + kClc + adc(t) + tail) ==
          expect(lda(data("d")) + sta(t) + "Branch(EQ \".j\") " + lda(data("e")) + sta(t) +
                 "Label(\".j\") " + kClc + adc(data("slot")) + tail));
  }
  SUBCASE("A stored and compared before a branch to the join") {
    // `exp = x; if (exp >= 2) exp = f() + 1; sum += exp;`
    const string cmp = "Compare(Reg(A) Imm(2)) Branch(CC \".j\") ";
    CHECK(run(lda(data("d")) + sta(t) + cmp + lda(data("e")) + sta(t) + "Label(\".j\") " +
              lda(data("slot")) + kClc + adc(t) + tail) ==
          expect(lda(data("d")) + sta(t) + cmp + lda(data("e")) + sta(t) + "Label(\".j\") " +
                 kClc + adc(data("slot")) + tail));
  }
  SUBCASE("but not when a load comes between the store and the branch") {
    const string text = lda(data("d")) + sta(t) + lda(data("f")) +
                        "Compare(Reg(A) Imm(2)) Branch(CC \".j\") " + lda(data("e")) + sta(t) +
                        "Label(\".j\") " + lda(data("slot")) + kClc + adc(t) + tail;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("but not an immediate stored before a branch, whose flags the load would change") {
    const string text = lda(data("d")) + "Mov(Imm(8) " + t + " false) Branch(EQ \".j\") " +
                        lda(data("e")) + sta(t) + "Label(\".j\") " + lda(data("slot")) + kClc +
                        adc(t) + tail;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("but not when one way doesn't store to the temporary") {
    const string text = lda(data("d")) + sta(t) + "Branch(EQ \".j\") " + lda(data("e")) +
                        "Label(\".j\") " + lda(data("slot")) + kClc + adc(t) + tail;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("adc_commute: a constant minus a byte, as an add of its complement") {
  using namespace c6502::suite;
  const std::string src = R"c(
#include <stdint.h>
uint8_t rev(uint8_t x) { return 0x7F - x; }
uint16_t rev16(uint16_t x) { return 0x1234 - x; }
int main(void) {
    int bad = 0;
    for (uint16_t i = 0; i < 256; i++) {
        if ((uint8_t)(rev((uint8_t)i) + i) != 0x7F)
            bad++;
        uint16_t w = i * 257u;
        if ((uint16_t)(rev16(w) + w) != 0x1234)
            bad++;
    }
    return bad;
}
)c";
  // Without inlining, so that the loop calls the function.
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    auto s = build_sim(src, SimOptions{.optimize = optimize, .inline_calls = false});
    const auto r = s.run(4'000'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0);
  }
  Options options;
  options.optimize = true;
  options.inline_calls = false;
  const std::string text = codegen(src, options);
  const std::size_t start = text.find("\nrev:");
  const std::size_t end = text.find("\nrev16:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  CHECK(contains(text.substr(start, end - start), "EOR   #$FF"));
  CHECK_FALSE(contains(text.substr(start, end - start), "SBC"));
}

TEST_CASE("adc_commute: a constant base plus a table's 16-bit entry") {
  using namespace c6502::suite;
  const std::string src = R"c(
#include <stdint.h>
uint8_t lo[4] = {0x02, 0xFF, 0x80, 0x34};
uint8_t hi[4] = {0x01, 0xFF, 0x7F, 0x12};
uint16_t at(uint8_t i) { return 0x5678 + (lo[i] | hi[i] << 8); }
int main(void) {
    uint16_t want[4] = {0x577A, 0x5677, 0xD5F8, 0x68AC};
    int bad = 0;
    for (uint8_t i = 0; i < 4; i++)
        if (at(i) != want[i])
            bad++;
    return bad;
}
)c";
  for (const bool optimize : {false, true}) {
    CAPTURE(optimize);
    auto s = build_sim(src, SimOptions{.optimize = optimize, .inline_calls = false});
    const auto r = s.run(400'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0);
  }
}

// The row pointer `r` lives in $80, and the code of `(*r)[j] ^= j +
// a.k` holds `LDA ($80),Y; STA $80; TXA; CLC; ADC $80`. An
// `ADC ($80),Y` in its place reads through the overwritten low byte.
TEST_CASE("adc_commute: a store to a pointer's own byte before the reread") {
  using namespace c6502::suite;
  const std::string src = R"c(
struct T { unsigned char k, s, v[2]; };
struct T tt = {1, 2};
unsigned char m[4][4], g;
void f(unsigned char d, struct T a) {
  if (d) f(0, a);
  for (unsigned char (*r)[4] = m; r < m + 4; r++)
    for (unsigned char j = 0; j < 4; j++) (*r)[j] ^= j + a.k;
}
int main(void) { f(g, tt); return m[0][1]; }
)c";
  CHECK(both_paths(src) == PipelineReturns{2, 2});
}
