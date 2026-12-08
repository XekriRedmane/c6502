#include "asm_text.h"
#include "doctest.h"
#include "passes/copied_y_index.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

// `codes` is a zero-page object at $8D, and `table` isn't in zero page.
std::string run(std::string_view instrs) {
  const c6502::passes::SymbolAddrs zp{{"codes", 0x8D}};
  return instructions(c6502::passes::apply_copied_y_index(program(instrs), &zp));
}

void check_kept(std::string_view instrs) { CHECK(run(instrs) == expect(instrs)); }

}  // namespace

TEST_CASE("copied_y_index indexes with X where Y is a copy of X") {
  SUBCASE("a load") {
    CHECK(run(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false)
                 Mov(IndexedData("table" 0 Y) Reg(A) false) Return(true false false false))") ==
          expect(R"(Mov(IndexedData("table" 0 X) Reg(A) false) Return(true false false false))"));
  }
  SUBCASE("a store that keeps A on the stack across the copy") {
    CHECK(run(R"(Mov(Imm(0) Reg(A) false) Push(Reg(A)) Mov(Reg(X) Reg(A) false)
                 Mov(Reg(A) Reg(Y) false) Pop(Reg(A)) Mov(Reg(A) IndexedData("codes" 0 Y) false)
                 Return(false false false false))") ==
          expect(R"(Mov(Imm(0) Reg(A) false) Push(Reg(A)) Pop(Reg(A))
                    Mov(Reg(A) IndexedData("codes" 0 X) false) Return(false false false false))"));
  }
  SUBCASE("an INY folded into the offset of an object in zero page") {
    CHECK(run(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false) Inc(Reg(Y))
                 Mov(Imm(1) Reg(A) false) Mov(Reg(A) IndexedData("codes" 0 Y) false)
                 Return(false false false false))") ==
          expect(R"(Mov(Imm(1) Reg(A) false) Mov(Reg(A) IndexedData("codes" 1 X) false)
                    Return(false false false false))"));
  }
  SUBCASE("an add and a compare before Y is written again") {
    CHECK(run(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false)
                 Mov(Imm(1) Reg(A) false) Add(IndexedData("table" 2 Y) Reg(A))
                 Compare(Reg(A) IndexedData("table" 3 Y)) Mov(Imm(0) Reg(Y) false)
                 Branch(EQ "L") Label("L") Return(false false false false))") ==
          expect(R"(Mov(Imm(1) Reg(A) false) Add(IndexedData("table" 2 X) Reg(A))
                    Compare(Reg(A) IndexedData("table" 3 X)) Mov(Imm(0) Reg(Y) false)
                    Branch(EQ "L") Label("L") Return(false false false false))"));
  }
}

TEST_CASE("copied_y_index keeps the copy when X can't stand in for Y") {
  SUBCASE("an INY before an object that isn't in zero page") {
    // `table+1,X` would read past `table+255` where `table,Y` wraps to
    // `table+0` for X = 255.
    check_kept(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false) Inc(Reg(Y))
                  Mov(IndexedData("table" 0 Y) Reg(A) false) Return(true false false false))");
  }
  SUBCASE("Y read after the accesses") {
    check_kept(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false)
                  Mov(IndexedData("table" 0 Y) Reg(A) false) Mov(Reg(Y) ZP(144 0) false)
                  Return(true false false false))");
  }
  SUBCASE("a load into X, which has no abs,X form") {
    check_kept(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false)
                  Mov(IndexedData("table" 0 Y) Reg(X) false) Return(false true false false))");
  }
  SUBCASE("a (zp),Y access") {
    check_kept(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false)
                  Mov(IndirectY Reg(A) false) Return(true false false false))");
  }
  SUBCASE("A read after the copy") {
    check_kept(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false)
                  Mov(Reg(A) IndexedData("table" 0 Y) false) Return(false false false false))");
  }
  SUBCASE("X written before the access") {
    check_kept(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false) Inc(Reg(X))
                  Mov(IndexedData("table" 0 Y) Reg(A) false) Return(true false false false))");
  }
  SUBCASE("a numeric base in zero page, which zp,X would wrap") {
    check_kept(R"(Mov(Reg(X) Reg(A) false) Mov(Reg(A) Reg(Y) false)
                  Mov(IndexedData("" 128 Y) Reg(A) false) Return(true false false false))");
  }
}
