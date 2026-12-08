#include "asm_ast.h"
#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/index_swap.h"

using namespace c6502::passes;
using c6502::asm_text::dump;
using c6502::asm_text::function;

TEST_CASE("index_swap indexes with Y when the value loaded through the index goes to X") {
  // The code is window_row's (examples/ultima1/stuph_draw.c). The high
  // byte of the result goes to X, so the index goes in Y and the high
  // byte is loaded straight into X.
  const auto in = function(R"(
    Mov(Reg(A) Reg(X) false) Mov(IndexedData("lo" 0 X) Reg(A) false)
    Mov(IndexedData("hi" 0 X) Reg(Y) false) ClearCarry Add(Data("w" 0) Reg(A))
    Mov(Reg(A) Data("t" 0) false) Branch(CC ".c") Inc(Reg(Y)) Label(".c")
    Mov(Reg(Y) Reg(A) false) Mov(Reg(A) Reg(X) false) Mov(Data("t" 0) Reg(A) false)
    Return(true true false false))");
  const auto want = function(R"(
    Mov(Reg(A) Reg(Y) false) Mov(IndexedData("lo" 0 Y) Reg(A) false)
    Mov(IndexedData("hi" 0 Y) Reg(X) false) ClearCarry Add(Data("w" 0) Reg(A))
    Mov(Reg(A) Data("t" 0) false) Branch(CC ".c") Inc(Reg(X)) Label(".c")
    Mov(Data("t" 0) Reg(A) false) Return(true true false false))");
  CHECK(dump(apply_index_swap(in, nullptr)) == dump(want));
}

TEST_CASE("index_swap leaves TXA in place of the copy when A is read after it") {
  const auto in = function(R"(
    Mov(Data("t" 0) Reg(X) false) Mov(IndexedData("hi" 0 X) Reg(Y) false)
    Mov(Reg(Y) Reg(X) false) Mov(Reg(A) Data("s" 0) false) Return(false true false false))");
  const auto want = function(R"(
    Mov(Data("t" 0) Reg(Y) false) Mov(IndexedData("hi" 0 Y) Reg(X) false)
    Mov(Reg(X) Reg(A) false) Mov(Reg(A) Data("s" 0) false) Return(false true false false))");
  CHECK(dump(apply_index_swap(in, nullptr)) == dump(want));
}

TEST_CASE("index_swap leaves a stretch it can't exchange the registers in") {
  SUBCASE("Y's old value is read in it") {
    const auto in = function(R"(
      Mov(Data("t" 0) Reg(X) false) Mov(IndexedData("a" 0 Y) Reg(A) false)
      Mov(IndexedData("hi" 0 X) Reg(Y) false) Mov(Reg(Y) Reg(X) false)
      Mov(Data("s" 0) Reg(A) false) Return(true true false false))");
    CHECK(dump(apply_index_swap(in, nullptr)) == dump(in));
  }
  SUBCASE("Y is read after the copy") {
    const auto in = function(R"(
      Mov(Data("t" 0) Reg(X) false) Mov(IndexedData("hi" 0 X) Reg(Y) false)
      Mov(Reg(Y) Reg(X) false) Mov(Reg(Y) Data("s" 0) false) Return(false true false false))");
    CHECK(dump(apply_index_swap(in, nullptr)) == dump(in));
  }
  SUBCASE("an INC of an indexed byte, which has no abs,Y form") {
    const auto in = function(R"(
      Mov(Data("t" 0) Reg(X) false) Inc(IndexedData("n" 0 X))
      Mov(IndexedData("hi" 0 X) Reg(Y) false) Mov(Reg(Y) Reg(X) false)
      Mov(Data("s" 0) Reg(A) false) Return(true true false false))");
    CHECK(dump(apply_index_swap(in, nullptr)) == dump(in));
  }
  SUBCASE("an indexed array in zero page, which has no zp,Y form for LDA") {
    const auto in = function(R"(
      Mov(Data("t" 0) Reg(X) false) Mov(IndexedData("z" 0 X) Reg(A) false)
      Mov(IndexedData("hi" 0 X) Reg(Y) false) Mov(Reg(Y) Reg(X) false)
      Mov(Data("s" 0) Reg(A) false) Return(true true false false))");
    const SymbolAddrs zp{{"z", 0x40}};
    CHECK(dump(apply_index_swap(in, &zp)) == dump(in));
  }
  SUBCASE("a branch leaves the stretch") {
    const auto in = function(R"(
      Mov(Data("t" 0) Reg(X) false) Mov(IndexedData("hi" 0 X) Reg(Y) false)
      Branch(EQ ".out") Mov(Reg(Y) Reg(X) false) Mov(Data("s" 0) Reg(A) false)
      Label(".out") Return(true true false false))");
    CHECK(dump(apply_index_swap(in, nullptr)) == dump(in));
  }
  SUBCASE("a call in the stretch") {
    const auto in = function(R"(
      Mov(Data("t" 0) Reg(X) false) Mov(IndexedData("hi" 0 X) Reg(Y) false)
      Call("f" [] [] None) Mov(Reg(Y) Reg(X) false) Mov(Data("s" 0) Reg(A) false)
      Return(true true false false))");
    CHECK(dump(apply_index_swap(in, nullptr)) == dump(in));
  }
}
