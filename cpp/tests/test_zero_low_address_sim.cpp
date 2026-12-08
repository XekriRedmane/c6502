// The add of an index to the address of an object at a fixed address
// whose low byte is 0. `translate_get_address` gives that byte as
// `Imm(0)`, and `absorb_zero_load` folds the add into a copy of the
// index's low byte.
#include <string>
#include <utility>
#include <variant>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/optimization_asm/or_zero_absorb.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

namespace ir = c6502::asm_ast;
using c6502::asm_text::expect;
using c6502::asm_text::program;

std::string absorb(const std::string& instrs) {
  ir::Program prog = program(instrs);
  auto& fn = std::get<ir::Function>(prog.top_level[0]);
  fn = c6502::passes::absorb_zero_load(std::move(fn));
  return c6502::asm_text::instructions(prog);
}

const std::string kStoreLow = R"(Mov(Reg(A) Pseudo("d" 0) false) )";
const std::string kHigh =
    R"(Mov(Pseudo("h" 0) Reg(A) false) Add(Pseudo("x" 1) Reg(A)) Mov(Reg(A) Pseudo("d" 1) false) )";

TEST_CASE("absorb_zero_load folds the low byte of an add of 0") {
  SUBCASE("the zero first") {
    CHECK(absorb(R"(Mov(Imm(0) Reg(A) false) ClearCarry Add(Pseudo("x" 0) Reg(A)) )" + kStoreLow +
                 kHigh) ==
          expect(R"(Mov(Pseudo("x" 0) Reg(A) false) )" + kStoreLow +
                 R"(Mov(Pseudo("h" 0) Reg(A) false) ClearCarry Add(Pseudo("x" 1) Reg(A))
                    Mov(Reg(A) Pseudo("d" 1) false) )"));
  }
  SUBCASE("the zero second") {
    CHECK(absorb(R"(Mov(Pseudo("x" 0) Reg(A) false) ClearCarry Add(Imm(0) Reg(A)) )" + kStoreLow +
                 kHigh) ==
          expect(R"(Mov(Pseudo("x" 0) Reg(A) false) )" + kStoreLow +
                 R"(Mov(Pseudo("h" 0) Reg(A) false) ClearCarry Add(Pseudo("x" 1) Reg(A))
                    Mov(Reg(A) Pseudo("d" 1) false) )"));
  }
  SUBCASE("kept with no add after it") {
    // Something may read the carry or V that the add leaves.
    const std::string text =
        R"(Mov(Imm(0) Reg(A) false) ClearCarry Add(Pseudo("x" 0) Reg(A)) )" + kStoreLow +
        "Return(false false false false) ";
    CHECK(absorb(text) == expect(text));
  }
  SUBCASE("kept when something other than a move comes before the next add") {
    const std::string text =
        R"(Mov(Imm(0) Reg(A) false) ClearCarry Add(Pseudo("x" 0) Reg(A)) )" + kStoreLow +
        R"(Inc(Pseudo("y" 0)) )" + kHigh;
    CHECK(absorb(text) == expect(text));
  }
}

const std::string kClearBit = R"c(
#include <stdint.h>
extern uint8_t HGR [[c6502::address(0x6000)]][0x2000];
const uint8_t mask_tbl[8] = {0xFE, 0xFD, 0xFB, 0xF7, 0xEF, 0xDF, 0xBF, 0x7F};
void clear_bit(uint16_t v) { HGR[v & 0x1FFF] &= mask_tbl[v >> 13]; }
int main(void) {
    HGR[0x123] = 0xFF;
    HGR[0x1F00] = 0xFF;
    clear_bit(0x2123);
    clear_bit(0xFF00);
    return HGR[0x123] | HGR[0x1F00] << 8;
}
)c";

TEST_CASE("zero_low_address: the low byte of the address is the index's") {
  Options options;
  options.optimize = true;
  options.inline_calls = false;
  const std::string text = codegen(kClearBit, options);
  const std::size_t start = text.find("\nclear_bit:");
  const std::size_t end = text.find("\nmain:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  const std::string body = text.substr(start, end > start ? end - start : 0);
  CHECK_FALSE(contains(body, "#<HGR"));
  // Only the high byte is added.
  CHECK(count(body, "ADC") == 1);
}

TEST_CASE("zero_low_address: the program runs as before") {
  for (const Pipeline pipeline : {Pipeline::kUnoptimized, Pipeline::kOptimized}) {
    auto s = build_sim(kClearBit, pipeline);
    const auto r = s.run(200'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0x7FFD);
  }
}

}  // namespace
}  // namespace c6502::suite
