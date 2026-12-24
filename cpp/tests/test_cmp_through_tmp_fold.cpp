#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/cmp_through_tmp_fold.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(
      c6502::passes::apply_cmp_through_tmp_fold(program(instrs), c6502::passes::AsmContext{}));
}

std::string lda(const std::string& src) { return "Mov(" + src + " Reg(A) false) "; }
std::string sta(const std::string& dst) { return "Mov(Reg(A) " + dst + " false) "; }
std::string cmp(const std::string& right) { return "Compare(Reg(A) " + right + ") "; }
std::string data(const char* name, int offset = 0) {
  return std::string("Data(\"") + name + "\" " + std::to_string(offset) + ")";
}

const std::string kS = data("S");
const std::string kT = data("T");
const std::string kO = data("O");
const std::string kRetA = "Return(true false false false) ";
const std::string kRet = "Return(false false false false) ";

}  // namespace

TEST_CASE("late_volatile_fold folds only a volatile load of a byte the program owns") {
  const auto late = [](const std::string& instrs) {
    return instructions(c6502::passes::apply_late_volatile_fold(program(instrs),
                                                                c6502::passes::AsmContext{}));
  };
  const auto lda_v = [](const std::string& src) { return "Mov(" + src + " Reg(A) true) "; };
  SUBCASE("a volatile device byte") {
    // `++CURR_LINE >= WNDBTM`, with the Monitor's volatile WNDBTM. The
    // `CMP WNDBTM` reads the byte once, as the load did.
    const std::string tmp = data("tmp");
    CHECK(late(lda_v(data("WNDBTM")) + sta(tmp) + lda(data("line")) + cmp(tmp)) ==
          expect(lda(data("line")) + cmp(data("WNDBTM"))));
  }
  SUBCASE("a plain load is left to the sweep") {
    const std::string text = lda(kS) + sta(kT) + lda(kO) + cmp(kT);
    CHECK(late(text) == expect(text));
  }
  SUBCASE("a volatile local") {
    // known_state would take the compare's operand for the value stored
    // last.
    const std::string text =
        lda_v(data("__local_f__v")) + sta(kT) + lda(kO) + cmp(kT);
    CHECK(late(text) == expect(text));
  }
  SUBCASE("two volatile loads into a compare") {
    // Folding would read the second volatile byte first.
    const std::string text = lda_v(data("WNDBTM")) + sta(kT) + lda_v(data("KBD")) + cmp(kT);
    CHECK(late(text) == expect(text));
  }
  SUBCASE("two volatile loads into an operation whose operands commute") {
    // `PADDL[0] | PADDL[1]` in Lode Runner's read_paddles: the second
    // load folds, so the reads keep their order.
    const std::string lo = data("PADDL");
    const std::string hi = data("PADDL", 1);
    CHECK(late(lda_v(lo) + sta(kT) + lda_v(hi) + "Or(" + kT + " Reg(A)) ") ==
          expect(lda_v(lo) + "Or(" + hi + " Reg(A)) "));
    // A subtract's operands don't commute.
    const std::string sub = lda_v(lo) + sta(kT) + lda_v(hi) + "SetCarry Sub(" + kT + " Reg(A)) ";
    CHECK(late(sub) == expect(sub));
  }
  SUBCASE("a store into the pointer of the second load") {
    // The second load read through the pointer that the store changed.
    const std::string ptr = "ZP(128 0)";
    const std::string text = lda_v(data("PADDL")) + sta(ptr) + lda_v("IndirectZpY(128)") +
                             "Or(" + ptr + " Reg(A)) ";
    CHECK(late(text) == expect(text));
  }
  SUBCASE("a pull of A as the other load") {
    // `PLA; CMP WNDWDTH` in Zork's dump_buffer_with_more.
    const std::string tmp = data("tmp");
    CHECK(late(lda_v(data("WNDWDTH")) + sta(tmp) + "Pop(Reg(A)) " + cmp(tmp)) ==
          expect("Pop(Reg(A)) " + cmp(data("WNDWDTH"))));
  }
  SUBCASE("a volatile byte copied through X or Y into a temporary") {
    // copy_through_index's `LDX v; STX tmp`, which leaves `x` in A, in
    // `if (x < v)` and in `x - v`.
    const std::string tmp = data("__local_f__0");
    const std::string v = data("v");
    const auto copy = [&](const char* reg) {
      return "Mov(" + v + " Reg(" + reg + ") true) Mov(Reg(" + reg + ") " + tmp + " false) ";
    };
    CHECK(late(copy("X") + cmp(tmp) + kRet) == expect(cmp(v) + kRet));
    CHECK(late(copy("Y") + "SetCarry Sub(" + tmp + " Reg(A)) " + kRetA) ==
          expect("SetCarry Sub(" + v + " Reg(A)) " + kRetA));
    CHECK(late(copy("X") + "ClearCarry Add(" + tmp + " Reg(A)) " + kRetA) ==
          expect("ClearCarry Add(" + v + " Reg(A)) " + kRetA));
    // X is read after the compare, or the temporary is.
    const std::string ret_x = "Return(false true false false) ";
    const std::string keeps_x = copy("X") + cmp(tmp) + ret_x;
    CHECK(late(keeps_x) == expect(keeps_x));
    const std::string reads_tmp = copy("X") + cmp(tmp) + lda(tmp) + kRetA;
    CHECK(late(reads_tmp) == expect(reads_tmp));
    // A plain load and a volatile local stay.
    const std::string plain = "Mov(" + v + " Reg(X) false) Mov(Reg(X) " + tmp + " false) " +
                              cmp(tmp) + kRet;
    CHECK(late(plain) == expect(plain));
    const std::string local = "Mov(" + data("__local_f__v") + " Reg(X) true) Mov(Reg(X) " +
                              tmp + " false) " + cmp(tmp) + kRet;
    CHECK(late(local) == expect(local));
  }
  SUBCASE("a volatile byte compared with X or Y through a temporary") {
    // `i < v` with the counter i in X, which cpx_cpy leaves to this run.
    const std::string tmp = data("__local_f__0");
    const std::string v = data("v");
    const auto cpx = [&](const char* reg) { return "Compare(Reg(" + std::string(reg) + ") "; };
    const std::string tail = "Branch(CS \".l\") Label(\".l\") " + kRet;
    CHECK(late(lda_v(v) + sta(tmp) + cpx("X") + tmp + ") " + tail) ==
          expect(cpx("X") + v + ") " + tail));
    CHECK(late("Mov(" + v + " Reg(Y) true) Mov(Reg(Y) " + tmp + " false) " + cpx("X") + tmp +
               ") " + tail) == expect(cpx("X") + v + ") " + tail));
    CHECK(late(lda_v(v) + sta(tmp) + cpx("Y") + tmp + ") " + tail) ==
          expect(cpx("Y") + v + ") " + tail));
    // A is read after the compare, X compares the byte it was loaded
    // with, or the byte is a volatile local.
    const std::string keeps_a = lda_v(v) + sta(tmp) + cpx("X") + tmp + ") " + kRetA;
    CHECK(late(keeps_a) == expect(keeps_a));
    const std::string same = "Mov(" + v + " Reg(X) true) Mov(Reg(X) " + tmp + " false) " +
                             cpx("X") + tmp + ") " + tail;
    CHECK(late(same) == expect(same));
    const std::string local =
        lda_v(data("__local_f__v")) + sta(tmp) + cpx("X") + tmp + ") " + tail;
    CHECK(late(local) == expect(local));
  }
  SUBCASE("a copy of A in X as the other load") {
    // `TAX; STA o; LDA v; STA tmp; TXA; CMP tmp` keeps A from the copy, so
    // with X dead after the compare the copy goes with the `TXA`.
    const std::string tax = "Mov(Reg(A) Reg(X) false) ";
    const std::string txa = "Mov(Reg(X) Reg(A) false) ";
    // A byte of the function's own, dead at its return.
    const std::string tmp = data("__local_f__0");
    const std::string head = tax + sta(kO) + lda_v(data("WNDBTM")) + sta(tmp) + txa + cmp(tmp);
    CHECK(late(head + kRet) == expect(sta(kO) + cmp(data("WNDBTM")) + kRet));
    // X is live at a return that gives it back.
    const std::string ret_x = "Return(false true false false) ";
    CHECK(late(head + ret_x) == expect(tax + sta(kO) + txa + cmp(data("WNDBTM")) + ret_x));
  }
}

TEST_CASE("cmp_through_tmp_fold folds a compare through a temporary") {
  SUBCASE("an element indexed by X") {
    // The beam_target_tick shape: LDA floor_y_table,X; STA tmp; LDA
    // beam_y; CMP tmp.
    const std::string src = R"(IndexedData("floor_y_table" 0 X))";
    const std::string tmp = data("tmp");
    const std::string other = data("beam_y");
    CHECK(run(lda(src) + sta(tmp) + lda(other) + cmp(tmp)) == expect(lda(other) + cmp(src)));
  }
  SUBCASE("a volatile source stays a load") {
    // `++CURR_LINE >= WNDBTM`, with the Monitor's volatile WNDBTM. A
    // Compare has no volatile bit, so a pass after the fold could drop
    // the read with the Compare when its flags are dead.
    const std::string text = "Mov(" + data("WNDBTM") + " Reg(A) true) " + sta(data("tmp")) +
                             lda(data("line")) + cmp(data("tmp"));
    CHECK(run(text) == expect(text));
  }
  SUBCASE("two volatile loads stay") {
    // Folding would read the second volatile byte first.
    const std::string tmp = data("tmp");
    const std::string text = "Mov(" + data("WNDBTM") + " Reg(A) true) " + sta(tmp) + "Mov(" +
                             data("KBD") + " Reg(A) true) " + cmp(tmp);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("Data, ZP, and immediate sources") {
    CHECK(run(lda(kS) + sta(kT) + lda(kO) + cmp(kT)) == expect(lda(kO) + cmp(kS)));
    CHECK(run(lda("ZP(144 0)") + sta("ZP(132 0)") + lda(kO) + cmp("ZP(132 0)")) ==
          expect(lda(kO) + cmp("ZP(144 0)")));
    CHECK(run(lda("Imm(66)") + sta("ZP(132 0)") + lda(kO) + cmp("ZP(132 0)")) ==
          expect(lda(kO) + cmp("Imm(66)")));
  }
  SUBCASE("an element of a named table as other") {
    // `SCENE_TEXT_DATA[i] != DISK_SIGNATURE[i]` in Ali Baba's
    // verify_disk_signature (examples/ali_baba/input.c), once remat has
    // loaded the left side again from its table.
    const std::string src = R"(IndexedData("DISK_SIGNATURE" 0 X))";
    const std::string tmp = data("__local_f__0");
    const std::string other = R"(IndexedData("SCENE_TEXT_DATA" 0 X))";
    CHECK(run(lda(src) + sta(tmp) + lda(other) + cmp(tmp) + kRet) ==
          expect(lda(other) + cmp(src) + kRet));
  }
  SUBCASE("an element indexed by Y with a Data other") {
    // Safe, because a load of Data doesn't write Y.
    const std::string src = R"(IndexedData("tbl" 0 Y))";
    CHECK(run(lda(src) + sta(kT) + lda(kO) + cmp(kT)) == expect(lda(kO) + cmp(src)));
  }
}

TEST_CASE("cmp_through_tmp_fold folds the arithmetic and logic forms") {
  SUBCASE("SBC after SEC") {
    // do_rwts_on_sector's `sector - SECTORS_PER_TRACK`, staged through
    // one of the function's own slots.
    const std::string src = data("SECTORS_PER_TRACK");
    const std::string tmp = data("__local_f__T");
    const std::string other = data("sector");
    CHECK(run(lda(src) + sta(tmp) + lda(other) + "SetCarry Sub(" + tmp + " Reg(A)) " + kRetA) ==
          expect(lda(other) + "SetCarry Sub(" + src + " Reg(A)) " + kRetA));
  }
  SUBCASE("a global temporary stays when it may be read elsewhere") {
    // `T` is a global, which other functions may read, so its store
    // stays although nothing else in this function reads it.
    const std::string text =
        lda(kS) + sta(kT) + lda(kO) + "SetCarry Sub(" + kT + " Reg(A)) " + kRetA;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("AND, ORA, EOR, and ADC") {
    const std::string src = R"(IndexedData("tab" 0 X))";
    const std::string head = lda(src) + sta(kT) + lda(kO);
    CHECK(run(head + "And(" + kT + " Reg(A))") == expect(lda(kO) + "And(" + src + " Reg(A))"));
    CHECK(run(head + "Or(" + kT + " Reg(A))") == expect(lda(kO) + "Or(" + src + " Reg(A))"));
    CHECK(run(head + "Xor(Reg(A) " + kT + " Reg(A))") ==
          expect(lda(kO) + "Xor(Reg(A) " + src + " Reg(A))"));
    CHECK(run(head + "ClearCarry Add(" + kT + " Reg(A))") ==
          expect(lda(kO) + "ClearCarry Add(" + src + " Reg(A))"));
  }
  SUBCASE("the ALU needs a source it can address") {
    // SBC has no `(zp)` form without Y, which IndirectZp loads.
    const std::string text =
        lda("IndirectZp(144 0)") + sta(kT) + lda(kO) + "SetCarry Sub(" + kT + " Reg(A))";
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a later read of the temporary") {
    const std::string text =
        lda(kS) + sta(kT) + lda(kO) + "SetCarry Sub(" + kT + " Reg(A)) " + lda(kT) + kRetA;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("cmp_through_tmp_fold leaves the unsafe shapes alone") {
  SUBCASE("an element indexed by Y with a Frame other") {
    // A Frame other is written with an LDY #off that changes Y.
    const std::string text = lda(R"(IndexedData("tbl" 0 Y))") + sta(kT) + lda("Frame(4)") +
                             cmp(kT);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("the store and the compare name different temporaries") {
    const std::string text = lda(kS) + sta(data("T1")) + lda(kO) + cmp(data("T2"));
    CHECK(run(text) == expect(text));
  }
  SUBCASE("other is the temporary") {
    // The LDA other reads the value the STA wrote (src), and the
    // rewrite would read the value from before it.
    const std::string text = lda(kS) + sta(kT) + lda(kT) + cmp(kT);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("an indirect other") {
    // The byte it reads at run time could be the temporary.
    const std::string text = lda(kS) + sta(kT) + lda("Indirect(0)") + cmp(kT);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("an element of the temporary's own table, or of a table with no name") {
    for (const char* other : {R"(IndexedData("T" 1 X))", R"(IndexedData("" 4096 X))"}) {
      const std::string text = lda(kS) + sta(kT) + lda(other) + cmp(kT) + kRet;
      CHECK(run(text) == expect(text));
    }
  }
  SUBCASE("an element indexed by the Y that the source's pointer read sets") {
    // The load of the `IndirectZp` source sets Y to its offset, and the
    // element is indexed by that Y, so the element can't be read first.
    const std::string text = lda("IndirectZp(144 2)") + sta(kT) +
                             lda(R"(IndexedData("tbl" 0 Y))") + cmp(kT) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a volatile store") {
    // A volatile store to the temporary has to happen. A volatile first
    // load alone folds.
    const std::string text = lda(kS) + "Mov(Reg(A) " + kT + " true) " + lda(kO) + cmp(kT);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a second compare with the temporary") {
    // `LDA src; STA tmp; LDA o1; CMP tmp; LDA o2; CMP tmp`. Folding the
    // first would drop the only STA tmp and leave the second CMP reading
    // a stale slot, as in the back-to-back column-band test in
    // beam_target_draw (`screen_col > 0x25` and then `screen_col <=
    // 0x23`).
    const std::string text = lda(R"(IndexedData("proj_screen_col" 0 X))") + sta(kT) +
                             lda("Imm(37)") + cmp(kT) + lda("Imm(35)") + cmp(kT);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a later load of the temporary") {
    // Any later read of tmp blocks the fold.
    const std::string text =
        lda(kS) + sta(kT) + lda(kO) + cmp(kT) + lda(kT) + sta(data("dst"));
    CHECK(run(text) == expect(text));
  }
  SUBCASE("an EOR that reads the temporary after the candidate") {
    // The scan of the reads of tmp once read `src` on an Xor, which has
    // `src1` / `src2`. The Xor reads tmp, so the fold must not fire.
    const std::string text =
        lda(kS) + sta(kT) + lda(kO) + cmp(kT) + "Xor(Reg(A) " + kT + " Reg(A))";
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("cmp_through_tmp_fold compares with a byte read through a pointer") {
  // The `LDA (p),Y; STA tmp; LDA key; CMP tmp` shape of comparing a key
  // with a byte read through a pointer.
  const std::string src = "IndirectZpY(144)";
  const std::string tmp = "ZP(132 0)";
  const std::string key = data("key", 1);
  SUBCASE("it folds") {
    CHECK(run(lda(src) + sta(tmp) + lda(key) + cmp(tmp) + kRet) ==
          expect(lda(key) + cmp(src) + kRet));
  }
  SUBCASE("the slot is used again for another value") {
    // The slot is written again for an unrelated value and read after
    // that, but the value this CMP read is dead after it.
    const std::string tail = lda("Imm(3)") + sta(tmp) + lda(tmp) + kRetA;
    CHECK(run(lda(src) + sta(tmp) + lda(key) + cmp(tmp) + tail) ==
          expect(lda(key) + cmp(src) + tail));
  }
  SUBCASE("kept when the temporary is read after") {
    const std::string text = lda(src) + sta(tmp) + lda(key) + cmp(tmp) + lda(tmp) + kRetA;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("SBC through a pointer") {
    // `40 - s[0]`: `LDA (s),Y; STA t; LDA #$28; SEC; SBC t` is `LDA #$28;
    // SEC; SBC (s),Y`, with Y loaded before as it was.
    CHECK(run(lda(src) + sta(tmp) + lda("Imm(40)") + "SetCarry Sub(" + tmp + " Reg(A)) " +
              kRetA) == expect(lda("Imm(40)") + "SetCarry Sub(" + src + " Reg(A)) " + kRetA));
  }
  SUBCASE("SBC through a pointer after a load from the frame") {
    // Loading `other` from the soft stack loads Y first.
    const std::string text =
        lda(src) + sta(tmp) + lda("Frame(3)") + "SetCarry Sub(" + tmp + " Reg(A)) " + kRetA;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("an other with a Y setup") {
    // Loading `other` through an operand with an LDY setup would change
    // the Y that `(p),Y` reads.
    const std::string text = lda(src) + sta(tmp) + lda("Frame(3)") + cmp(tmp) + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("an other read through a pointer or by Y") {
    // These load no Y, but each could read the temporary.
    for (const char* other : {"IndirectZpY(150)", "IndirectY", R"(IndexedData("t" 0 Y))"}) {
      const std::string text = lda(src) + sta(tmp) + lda(other) + cmp(tmp) + kRet;
      CHECK(run(text) == expect(text));
    }
  }
  SUBCASE("a BIT of the temporary") {
    // `BIT tmp` after the compare reads the staged byte, so the store
    // stays.
    const std::string text =
        lda(kS) + sta(kT) + lda(kO) + cmp(kT) + "BitTest(" + kT + ") " + kRet;
    CHECK(run(text) == expect(text));
  }
}
