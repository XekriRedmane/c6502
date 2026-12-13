#include <string>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/park_slot.h"
#include "sim_case.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(std::string_view instrs) {
  const c6502::passes::SymbolAddrs slots{
      {"__local_f__0", 0x80}, {"__local_f__1", 0x81}, {"__local_g__0", 0x82}};
  return instructions(
      c6502::passes::apply_park_slot(program(instrs), c6502::passes::AsmContext{}, slots));
}

void check_kept(std::string_view instrs) { CHECK(run(instrs) == expect(instrs)); }

constexpr const char* kStore0 = R"(Mov(Reg(A) Data("__local_f__0" 0) false) )";
constexpr const char* kLoad0 = R"(Mov(Data("__local_f__0" 0) Reg(A) false) )";
constexpr const char* kStore1 = R"(Mov(Reg(A) Data("__local_f__1" 0) false) )";
constexpr const char* kLoad1 = R"(Mov(Data("__local_f__1" 0) Reg(A) false) )";
constexpr const char* kCall = R"(Call("g" [] [] None) )";
constexpr const char* kPush = "Push(Reg(A)) ";
constexpr const char* kPop = "Pop(Reg(A)) ";
constexpr const char* kRet = "Return(false false false false)";

std::string cat(std::initializer_list<std::string_view> parts) {
  std::string out;
  for (const auto p : parts) {
    out += p;
  }
  return out;
}

}  // namespace

TEST_CASE("park_slot pushes a byte kept across calls") {
  SUBCASE("across one call") {
    CHECK(run(cat({kCall, kStore0, "Mov(Imm(15) Reg(A) false) ", kCall, kLoad0, kRet})) ==
          expect(cat({kCall, kPush, "Mov(Imm(15) Reg(A) false) ", kCall, kPop, kRet})));
  }
  SUBCASE("nested pairs") {
    CHECK(run(cat({kStore0, "Mov(Imm(1) Reg(A) false) ", kStore1, kCall, kLoad1,
                   "Mov(Reg(A) Data(\"out\" 0) false) ", kLoad0, kRet})) ==
          expect(cat({kPush, "Mov(Imm(1) Reg(A) false) ", kPush, kCall, kPop,
                      "Mov(Reg(A) Data(\"out\" 0) false) ", kPop, kRet})));
  }
  SUBCASE("crossing pairs, of which only the first can go on the stack") {
    CHECK(run(cat({kStore0, "Mov(Imm(1) Reg(A) false) ", kStore1, kCall, kLoad0,
                   "Mov(Reg(A) Data(\"out\" 0) false) ", kLoad1, kRet})) ==
          expect(cat({kPush, "Mov(Imm(1) Reg(A) false) ", kStore1, kCall, kPop,
                      "Mov(Reg(A) Data(\"out\" 0) false) ", kLoad1, kRet})));
  }
  SUBCASE("around a balanced pair of the caller's own") {
    CHECK(run(cat({kStore0, kCall, kPush, kCall, kPop, kLoad0, kRet})) ==
          expect(cat({kPush, kCall, kPush, kCall, kPop, kPop, kRet})));
  }
}

TEST_CASE("park_slot keeps a byte in a free index register") {
  constexpr const char* kTay = "Mov(Reg(A) Reg(Y) false) ";
  constexpr const char* kTya = "Mov(Reg(Y) Reg(A) false) ";
  constexpr const char* kTax = "Mov(Reg(A) Reg(X) false) ";
  constexpr const char* kTxa = "Mov(Reg(X) Reg(A) false) ";
  constexpr const char* kIndexX = "Mov(Imm(3) Reg(X) false) ";
  constexpr const char* kUseX = R"(Mov(IndexedData("t" 0 X) Reg(A) false) )";
  constexpr const char* kUseY = R"(Mov(IndexedData("t" 0 Y) Reg(A) false) )";
  SUBCASE("in Y, when nothing between uses Y") {
    CHECK(run(cat({kCall, kStore0, kIndexX, kUseX, kLoad0, kRet})) ==
          expect(cat({kCall, kTay, kIndexX, kUseX, kTya, kRet})));
  }
  SUBCASE("in X, when Y is in use between") {
    CHECK(run(cat({kCall, kStore0, kUseY, kLoad0, kRet})) ==
          expect(cat({kCall, kTax, kUseY, kTxa, kRet})));
  }
  SUBCASE("in X, when Y's value at the store is read after the load") {
    CHECK(run(cat({kStore0, kLoad0, kUseY, kRet})) == expect(cat({kTax, kTxa, kUseY, kRet})));
  }
  SUBCASE("in Y across a call that preserves Y") {
    CHECK(run(cat({kStore0, R"(Call("cout" [] ["Y"] None) )", kLoad0, kRet})) ==
          expect(cat({kTay, R"(Call("cout" [] ["Y"] None) )", kTya, kRet})));
  }
  SUBCASE("on the stack, when both are in use between") {
    CHECK(run(cat({kStore0, kIndexX, kUseX, kUseY, kLoad0, kRet})) ==
          expect(cat({kPush, kIndexX, kUseX, kUseY, kPop, kRet})));
  }
  SUBCASE("on the stack, when a call between clobbers both") {
    CHECK(run(cat({kStore0, kCall, kLoad0, kRet})) == expect(cat({kPush, kCall, kPop, kRet})));
  }
}

TEST_CASE("park_slot keeps a slot it can't move to the stack") {
  SUBCASE("the slot is read again after the load") {
    check_kept(cat({kStore0, kCall, kLoad0, kCall, kLoad0, kRet}));
  }
  SUBCASE("a label between") {
    check_kept(cat({kStore0, kCall, "Label(\".l\") ", kLoad0, kRet}));
  }
  SUBCASE("a branch between") {
    check_kept(cat({kStore0, kCall, "Branch(EQ \".l\") ", kLoad0, "Label(\".l\") ", kRet}));
  }
  SUBCASE("a PLA between that the pair would unbalance") {
    check_kept(cat({kPush, kStore0, kCall, kPop, kLoad0, kRet}));
  }
  SUBCASE("a helper between that reads its caller's return address") {
    check_kept(cat({kStore0, R"(Call("inline_str_ret" [] [] None) )", kLoad0, kRet}));
  }
  SUBCASE("the function takes the slot's address") {
    check_kept(cat({R"(Mov(ImmLabelLow("__local_f__0" 0) Reg(X) false) )", kStore0, kCall,
                    kLoad0, kRet}));
  }
  SUBCASE("the slot is another function's") {
    check_kept(cat({R"(Mov(Reg(A) Data("__local_g__0" 0) false) )", kCall,
                    R"(Mov(Data("__local_g__0" 0) Reg(A) false) )", kRet}));
  }
  SUBCASE("the slot is written between") {
    check_kept(cat({kStore0, R"(Inc(Data("__local_f__0" 0)) )", kLoad0, kRet}));
  }
  SUBCASE("the slot is written through its address in zero page") {
    check_kept(cat({kStore0, "Mov(Reg(X) ZP(128 0) false) ", kLoad0, kRet}));
  }
  SUBCASE("the slot is loaded into X") {
    check_kept(cat({kStore0, kCall, R"(Mov(Data("__local_f__0" 0) Reg(X) false) )", kRet}));
  }
  // The walk counts a `Push` and a `Pop` for the stack's depth, and
  // reads and writes of the slot by them count too.
  SUBCASE("a Push between reads the slot") {
    check_kept(cat({kStore0, R"(Push(Data("__local_f__0" 0)) )", kPop, kLoad0, kRet}));
  }
  SUBCASE("a Pop between writes the slot") {
    check_kept(cat({kStore0, kPush, R"(Pop(Data("__local_f__0" 0)) )", kLoad0, kRet}));
  }
}

TEST_CASE("park_slot: a byte on the stack across calls runs") {
  const std::string src = R"c(#include <stdint.h>
uint8_t seen[3];
uint8_t n;
uint8_t run(void) { return 5 + n; }
void tab(uint8_t row) { seen[n++] = row; }
void put(uint8_t b) { seen[n++] = b; }
int main(void) {
    uint8_t err = run();
    tab(15);
    put(err);
    return seen[0] * 256 + seen[1];
}
)c";
  CHECK(c6502::suite::codegen(src, true).find("PHA") != std::string::npos);
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(c6502::suite::build_sim(src, optimize).run().return_int() == 15 * 256 + 5);
  }
}

TEST_CASE("park_slot: a call's result kept in Y across an index runs") {
  const std::string src = R"c(#include <stdint.h>
uint8_t map[11][11];
uint8_t k;
uint8_t pick(void) { return k += 7; }
void put2(uint8_t y, uint8_t x) { map[y][x] = pick(); }
int main(void) {
    put2(3, 4);
    put2(10, 9);
    return map[3][4] * 256 + map[10][9];
}
)c";
  const std::string text = c6502::suite::codegen(src, true);
  CHECK(text.find("TAY") != std::string::npos);
  CHECK(text.find("TYA") != std::string::npos);
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(c6502::suite::build_sim(src, optimize).run().return_int() == 7 * 256 + 14);
  }
}
