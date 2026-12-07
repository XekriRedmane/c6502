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
constexpr const char* kRet = "Return(false false false)";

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
