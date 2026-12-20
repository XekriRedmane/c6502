#include <algorithm>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/bcd_in_place.h"
#include "sim_case.h"

using namespace c6502::passes;
using c6502::asm_text::dump;
using c6502::asm_text::function;

namespace {

const AsmContext kCtx;
const SymbolAddrs kNoSlots;

}  // namespace

TEST_CASE("bcd_in_place adds into an indexed byte in place") {
  const auto in = function(R"(
    Mov(IndexedData("cnt" 0 X) Reg(A) false) Mov(Reg(A) Data("__local_f__0" 0) false)
    DecimalArith(false [Data("__local_f__0" 0)] [Imm(1)] [Data("__local_f__0" 0)])
    Mov(Data("__local_f__0" 0) Reg(A) false) Mov(Reg(A) IndexedData("cnt" 0 X) false)
    Mov(IndexedData("cnt" 0 X) Reg(A) false) Branch(EQ ".z") Return(false false false false)
    Label(".z") Return(false false false false))");
  const auto want = function(R"(
    DecimalArith(false [IndexedData("cnt" 0 X)] [Imm(1)] [IndexedData("cnt" 0 X)])
    Mov(IndexedData("cnt" 0 X) Reg(A) false) Branch(EQ ".z") Return(false false false false)
    Label(".z") Return(false false false false))");
  CHECK(dump(apply_bcd_in_place(in, kCtx, kNoSlots)) == dump(want));
}

TEST_CASE("bcd_in_place moves the store of a checked add above the carry's capture") {
  const auto in = function(R"(
    DecimalArith(false [IndexedData("cnt" 0 X)] [Imm(1)] [Data("__local_f__1" 0)])
    Mov(Imm(0) Reg(A) false) RotateLeft(Reg(A)) Mov(Reg(A) ZP(144 0) false)
    Mov(Data("__local_f__1" 0) Reg(A) false) Mov(Reg(A) IndexedData("cnt" 0 X) false)
    Mov(ZP(144 0) Reg(A) false) Return(true false false false))");
  const auto want = function(R"(
    DecimalArith(false [IndexedData("cnt" 0 X)] [Imm(1)] [IndexedData("cnt" 0 X)])
    Mov(Imm(0) Reg(A) false) RotateLeft(Reg(A)) Mov(Reg(A) ZP(144 0) false)
    Mov(ZP(144 0) Reg(A) false) Return(true false false false))");
  // The slot's address keeps it apart from the byte at $90.
  const SymbolAddrs slots{{"__local_f__1", 0x91}};
  CHECK(dump(apply_bcd_in_place(in, kCtx, slots)) == dump(want));
}

TEST_CASE("bcd_in_place keeps a branch on the carry after the chain") {
  const auto in = function(R"(
    DecimalArith(false [Data("m" 0)] [Imm(1)] [Data("__local_f__1" 0)])
    Mov(Data("__local_f__1" 0) Reg(A) false) Mov(Reg(A) IndexedData("cnt" 0 X) false)
    Branch(CC ".e") Call("g" [] [] None) Label(".e") Return(false false false false))");
  const auto want = function(R"(
    DecimalArith(false [Data("m" 0)] [Imm(1)] [IndexedData("cnt" 0 X)])
    Branch(CC ".e") Call("g" [] [] None) Label(".e") Return(false false false false))");
  CHECK(dump(apply_bcd_in_place(in, kCtx, kNoSlots)) == dump(want));
}

TEST_CASE("bcd_in_place loads the memory again for a branch on Z") {
  // N and Z after a decimal ADC come from the binary sum on the NMOS
  // 6502, and the LDA of the slot set them from the decimal one, as the
  // LDA of cnt,X after the chain does.
  const auto in = function(R"(
    DecimalArith(false [Data("m" 0)] [Imm(1)] [Data("__local_f__1" 0)])
    Mov(Data("__local_f__1" 0) Reg(A) false) Mov(Reg(A) IndexedData("cnt" 0 X) false)
    Branch(EQ ".e") Call("g" [] [] None) Label(".e") Return(false false false false))");
  const auto want = function(R"(
    DecimalArith(false [Data("m" 0)] [Imm(1)] [IndexedData("cnt" 0 X)])
    Mov(IndexedData("cnt" 0 X) Reg(A) false)
    Branch(EQ ".e") Call("g" [] [] None) Label(".e") Return(false false false false))");
  CHECK(dump(apply_bcd_in_place(in, kCtx, kNoSlots)) == dump(want));
}

TEST_CASE("bcd_in_place leaves the slots it can't fold") {
  SUBCASE("the loaded slot is read again") {
    const auto in = function(R"(
      Mov(IndexedData("cnt" 0 X) Reg(A) false) Mov(Reg(A) Data("__local_f__0" 0) false)
      DecimalArith(false [Data("__local_f__0" 0)] [Imm(1)] [Data("m" 0)])
      Mov(Data("__local_f__0" 0) Reg(A) false) Return(true false false false))");
    CHECK(dump(apply_bcd_in_place(in, kCtx, kNoSlots)) == dump(in));
  }
  SUBCASE("an index in Y beside a soft-stack operand, whose LDY #off changes Y") {
    const auto in = function(R"(
      Mov(IndexedData("cnt" 0 Y) Reg(A) false) Mov(Reg(A) Data("__local_f__0" 0) false)
      DecimalArith(false [Data("__local_f__0" 0)] [Frame(3)] [Data("m" 0)])
      Return(false false false false))");
    CHECK(dump(apply_bcd_in_place(in, kCtx, kNoSlots)) == dump(in));
  }
  SUBCASE("a store through a pointer between the chain and the store") {
    // The pointer may point at `m`, which the chain would then write
    // before the store through the pointer, where the store to `m` came
    // after it.
    const auto in = function(R"(
      DecimalArith(false [Data("n" 0)] [Imm(1)] [Data("__local_f__1" 0)])
      Mov(Imm(0) IndirectZpY(144) false) Mov(Data("__local_f__1" 0) Reg(A) false)
      Mov(Reg(A) Data("m" 0) false) Return(false false false false))");
    CHECK(dump(apply_bcd_in_place(in, kCtx, kNoSlots)) == dump(in));
  }
  SUBCASE("the code between the chain and the store changes the index") {
    const auto in = function(R"(
      DecimalArith(false [Data("m" 0)] [Imm(1)] [Data("__local_f__1" 0)])
      Mov(Data("n" 0) Reg(X) false) Mov(Data("__local_f__1" 0) Reg(A) false)
      Mov(Reg(A) IndexedData("cnt" 0 X) false) Return(false false false false))");
    CHECK(dump(apply_bcd_in_place(in, kCtx, kNoSlots)) == dump(in));
  }
}

namespace c6502::suite {

TEST_CASE("bcd_in_place sim: decimal adds and subtracts on array elements") {
  const char* src = R"c(
#include <stdint.h>
#include <stdbool.h>
uint8_t cnt[10] = {0, 0x99, 0x99, 0x42, 0, 0, 0, 0, 0, 0};
uint8_t out[2];
void count_inc(void) {
    for (uint8_t i = 1; i < 10; i++) {
        cnt[i] = __c6502_bcd_add(cnt[i], (uint8_t)1);
        if (cnt[i] != 0)
            return;
    }
}
void move_inc(void) {
    for (uint8_t i = 1; i < 10; i++) {
        if (!__c6502_bcd_ckd_add(&cnt[i], cnt[i], (uint8_t)1))
            return;
    }
}
bool sub_at(uint8_t i, uint8_t k) {
    bool b = __c6502_bcd_ckd_sub(&cnt[i], cnt[i], k);
    return b;
}
int main(void) {
    count_inc();
    move_inc();
    out[0] = sub_at(3, 0x50);
    out[1] = sub_at(1, 1);
    return 0;
}
)c";
  // count_inc carries out of cnt[1] and cnt[2] and stops at 0x43.
  // move_inc makes cnt[1] 0x01, which sub_at(1, 1) takes back to 0x00
  // with no borrow, and 0x43 - 0x50 borrows to leave 0x93.
  const std::vector<std::uint64_t> want = {0x00, 0x00, 0x00, 0x93, 1, 0};
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(src, optimize);
    const sim::SimResult r = s.run();
    std::vector<std::uint64_t> got;
    for (int k = 0; k < 4; ++k) got.push_back(r.word(s.symbol("cnt") + k, 1));
    for (int k = 0; k < 2; ++k) got.push_back(r.word(s.symbol("out") + k, 1));
    CHECK(got == want);
  }
  const std::string text = codegen(src, true);
  for (const char* fn : {"count_inc", "move_inc"}) {
    INFO(fn);
    const std::vector<std::string> body = function_body(text, fn);
    CHECK(std::none_of(body.begin(), body.end(), [](const std::string& line) {
      return line.find("__local") != std::string::npos;
    }));
  }
}

}  // namespace c6502::suite
