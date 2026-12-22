#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/index_move_scratch.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;
using std::string;

// The slots' addresses, which keep them apart from the pointers at $90
// and $92 that the cases store through.
const c6502::passes::SymbolAddrs kSlots = {{"__local_f__0", 0x80}, {"__local_f__t", 0x81}};

string run(const string& instrs) {
  return instructions(c6502::passes::apply_index_move_scratch(
      program(instrs), c6502::passes::AsmContext{}, &kSlots));
}

void check_kept(const string& instrs) { CHECK(run(instrs) == expect(instrs)); }

string mov(const string& src, const string& dst, bool is_volatile = false) {
  return "Mov(" + src + " " + dst + (is_volatile ? " true) " : " false) ");
}
const string kA = "Reg(A)";
const string kX = "Reg(X)";
const string kY = "Reg(Y)";
const string kRts = "Return(false false false false) ";
const string kDptr = R"(Data("DPTR" 0))";
const string kDptr1 = R"(Data("DPTR" 1))";
const string kSrc = "IndirectZpY(144)";
const string kDst = "IndirectZpY(146)";

string stacked(const string& from, const string& to) {
  return "Push(Reg(A)) " + mov(from, to) + "Pop(Reg(A)) ";
}

}  // namespace

TEST_CASE("index_move_scratch moves an index without the stack") {
  SUBCASE("X into Y through DPTR, between a load and a store through pointers") {
    // `dst[i] = plane[codes[i]]` with i in X. The code is the index of
    // the load, and i the index of the store.
    CHECK(run(mov(kSrc, kA) + stacked(kX, kY) + mov(kA, kDst) + kRts) ==
          expect(mov(kSrc, kA) + mov(kX, kDptr) + mov(kDptr, kY) + mov(kA, kDst) + kRts));
  }
  SUBCASE("A parked in a slot, through DPTR, which leaves the slot unused") {
    // The form before `park_slot` turns the slot into PHA and PLA.
    const string slot = R"(Data("__local_f__0" 0))";
    CHECK(run(mov(kSrc, kA) + mov(kA, slot) + mov(kX, kY) + mov(slot, kA) + mov(kA, kDst) +
              kRts) ==
          expect(mov(kSrc, kA) + mov(kX, kDptr) + mov(kDptr, kY) + mov(kA, kDst) + kRts));
  }
  SUBCASE("a move written as TXA; TAY, through the slot that A was parked in") {
    // The store through DPTR reads both of its bytes.
    const string slot = R"(Data("__local_f__0" 0))";
    CHECK(run(mov(kSrc, kA) + mov(kA, slot) + mov(kX, kA) + mov(kA, kY) + mov(slot, kA) +
              mov(kA, "IndirectY") + kRts) ==
          expect(mov(kSrc, kA) + mov(kX, slot) + mov(slot, kY) + mov(kA, "IndirectY") + kRts));
  }
  SUBCASE("a move written as TYA; TAX, through DPTR") {
    CHECK(run(mov(kSrc, kA) + "Push(Reg(A)) " + mov(kY, kA) + mov(kA, kX) + "Pop(Reg(A)) " +
              mov(kA, R"(IndexedData("tbl" 0 X))") + kRts) ==
          expect(mov(kSrc, kA) + mov(kY, kDptr) + mov(kDptr, kX) +
                 mov(kA, R"(IndexedData("tbl" 0 X))") + kRts));
  }
  SUBCASE("A holding a constant, loaded again after the transfers") {
    // stuph_input.c's `codes[i] = 0`, where copied_y_index then stores
    // with `STA codes,X` and drops the transfers.
    const string slot = R"(Data("__local_f__0" 0))";
    const string tbl = R"(IndexedData("codes" 0 Y))";
    CHECK(run(mov("Imm(0)", kA) + mov(kA, slot) + mov(kX, kA) + mov(kA, kY) + mov(slot, kA) +
              mov(kA, tbl) + kRts) ==
          expect(mov("Imm(0)", kA) + mov(kX, kA) + mov(kA, kY) + mov("Imm(0)", kA) +
                 mov(kA, tbl) + kRts));
  }
  SUBCASE("A holding a copy of a byte, while a branch reads N and Z") {
    // The load of A sets N and Z from A as the PLA did.
    const string m = "ZP(130 0)";
    const string n = R"(Data("n" 0))";
    CHECK(run(mov(m, kA) + mov(kA, n) + stacked(kX, kY) + R"(Branch(NE ".l") )" +
              mov(kA, kDst) + R"(Label(".l") )" + kRts) ==
          expect(mov(m, kA) + mov(kA, n) + mov(kX, kY) + mov(m, kA) + R"(Branch(NE ".l") )" +
                 mov(kA, kDst) + R"(Label(".l") )" + kRts));
  }
  SUBCASE("Y into X through DPTR") {
    CHECK(run(mov(kSrc, kA) + stacked(kY, kX) + mov(kA, R"(IndexedData("tbl" 0 X))") +
              kRts) == expect(mov(kSrc, kA) + mov(kY, kDptr) + mov(kDptr, kX) +
                              mov(kA, R"(IndexedData("tbl" 0 X))") + kRts));
  }
  SUBCASE("through DPTR's high byte when its low byte is read later") {
    CHECK(run(mov(kSrc, kA) + stacked(kX, kY) + mov(kA, kDst) + mov(kDptr, kA) +
              mov(kA, R"(Data("out" 0))") + kRts) ==
          expect(mov(kSrc, kA) + mov(kX, kDptr1) + mov(kDptr1, kY) + mov(kA, kDst) +
                 mov(kDptr, kA) + mov(kA, R"(Data("out" 0))") + kRts));
  }
  SUBCASE("through a slot of the function's own when DPTR is read later") {
    // The store through DPTR reads both of its bytes. The slot is dead
    // at the return.
    const string slot = R"(Data("__local_f__t" 0))";
    CHECK(run(mov("Imm(3)", slot) + mov(kSrc, kA) + stacked(kX, kY) + mov(kA, "IndirectY") +
              kRts) == expect(mov("Imm(3)", slot) + mov(kSrc, kA) + mov(kX, slot) +
                              mov(slot, kY) + mov(kA, "IndirectY") + kRts));
  }
  SUBCASE("as LDY #k when X holds a constant") {
    CHECK(run(mov("Imm(5)", kX) + mov(kSrc, kA) + stacked(kX, kY) + mov(kA, kDst) + kRts) ==
          expect(mov("Imm(5)", kX) + mov(kSrc, kA) + mov("Imm(5)", kY) + mov(kA, kDst) +
                 kRts));
  }
  SUBCASE("as LDY m when X holds the value of the byte m") {
    const string m = R"(Data("m" 0))";
    CHECK(run(mov(m, kX) + mov(kSrc, kA) + stacked(kX, kY) + mov(kA, kDst) + kRts) ==
          expect(mov(m, kX) + mov(kSrc, kA) + mov(m, kY) + mov(kA, kDst) + kRts));
  }
  SUBCASE("through DPTR when A was loaded from an absolute byte before the PHA") {
    // dead_pha_pla leaves this window to this pass, since it rewrites
    // only a window whose body writes A, and the Mov writes Y.
    const string v = R"(Data("v" 0))";
    CHECK(run(mov(v, kA) + stacked(kX, kY) + mov(kA, kDst) + kRts) ==
          expect(mov(v, kA) + mov(kX, kDptr) + mov(kDptr, kY) + mov(kA, kDst) + kRts));
  }
  SUBCASE("dropped when Y already holds X") {
    CHECK(run(mov(kX, kY) + mov(kSrc, kA) + stacked(kX, kY) + mov(kA, kDst) + kRts) ==
          expect(mov(kX, kY) + mov(kSrc, kA) + mov(kA, kDst) + kRts));
  }
}

TEST_CASE("index_move_scratch keeps the stack's move where a rewrite isn't sound") {
  SUBCASE("a branch reads the N and Z that PLA sets from A") {
    check_kept(mov(kSrc, kA) + stacked(kX, kY) + R"(Branch(NE ".l") )" + mov(kA, kDst) +
               R"(Label(".l") )" + kRts);
  }
  SUBCASE("no byte is dead, with DPTR read later and no slot named") {
    check_kept(mov(kSrc, kA) + stacked(kX, kY) + mov(kA, "IndirectY") + kRts);
  }
  SUBCASE("a slot whose value is read later") {
    const string slot = R"(Data("__local_f__t" 0))";
    check_kept(mov("Imm(3)", slot) + mov(kSrc, kA) + stacked(kX, kY) +
               mov(kA, "IndirectY") + mov(slot, kA) + mov(kA, R"(Data("out" 0))") + kRts);
  }
  SUBCASE("A parked in a slot that is read again after the move") {
    const string slot = R"(Data("__local_f__0" 0))";
    check_kept(mov(kSrc, kA) + mov(kA, slot) + mov(kX, kY) + mov(slot, kA) + mov(kA, kDst) +
               mov(slot, kA) + mov(kA, R"(Data("out" 0))") + kRts);
  }
  SUBCASE("A holding a copy of an absolute byte, whose load would take a byte more than PLA") {
    const string m = R"(Data("m" 0))";
    check_kept(mov(m, kA) + mov(kA, R"(Data("n" 0))") + stacked(kX, kY) +
               R"(Branch(NE ".l") )" + mov(kA, kDst) + R"(Label(".l") )" + kRts);
  }
  SUBCASE("A parked in a global, which a caller may read") {
    const string g = R"(Data("g" 0))";
    check_kept(mov(kSrc, kA) + mov(kA, g) + mov(kX, kY) + mov(g, kA) + mov(kA, kDst) + kRts);
  }
  SUBCASE("a slot a volatile access names") {
    const string slot = R"(Data("__local_f__t" 0))";
    check_kept(mov("Imm(3)", slot, true) + mov(kSrc, kA) + stacked(kX, kY) +
               mov(kA, "IndirectY") + kRts);
  }
  SUBCASE("a slot of another function") {
    const string slot = R"(Data("__local_g__t" 0))";
    check_kept(mov("Imm(3)", slot) + mov(kSrc, kA) + stacked(kX, kY) +
               mov(kA, "IndirectY") + kRts);
  }
  SUBCASE("a volatile move between the registers") {
    check_kept(mov(kSrc, kA) + "Push(Reg(A)) " + mov(kX, kY, true) + "Pop(Reg(A)) " +
               mov(kA, kDst) + kRts);
  }
  SUBCASE("a tail call, at which DPTR isn't dead") {
    check_kept(mov(kSrc, kA) + stacked(kX, kY) + mov(kA, kDst) + R"(Jump("g" []) )");
  }
}

// The first move parks A in one slot and the second in another, and the
// store through DPTR at the end keeps DPTR live. The first move becomes
// `STX s1; LDY s1`, which leaves X in s1 where the move left A. The
// facts from before that rewrite said that s1 still held A, so the
// second move would have restored A with `LDA s1` and loaded X. The walk
// ends at a rewrite that writes other memory than the move did, and the
// next sweep rewrites the second move.
TEST_CASE("index_move_scratch stops at a rewrite that changes a byte of memory") {
  const string s1 = R"(Data("__local_f__0" 0))";
  const string s2 = R"(Data("__local_f__t" 0))";
  const string after = R"(Mov(Reg(Y) Data("q" 0) false) Inc(Reg(X)) )" + mov(kA, s2) +
                       mov(kX, kY) + mov(s2, kA) + R"(Mov(Reg(Y) Data("r" 0) false) )" +
                       mov(kA, "IndirectY") + kRts;
  CHECK(run(mov(kSrc, kA) + mov(kA, s1) + mov(kX, kY) + mov(s1, kA) + after) ==
        expect(mov(kSrc, kA) + mov(kX, s1) + mov(s1, kY) + after));
}
