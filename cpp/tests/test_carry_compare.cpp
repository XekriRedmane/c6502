// Tests that run the carry-compare pass on asm.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/carry_compare.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

const std::string kM = R"(Data("m" 0))";
const std::string kY = R"(Data("y" 0))";
const std::string kR = R"(Data("r" 0))";
const std::string kA = "Reg(A)";
const std::string kRet = "Return(false false false false)";
const std::string kClc = "ClearCarry ";
const std::string kSec = "SetCarry ";

std::string mov(const std::string& src, const std::string& dst) {
  return "Mov(" + src + " " + dst + " false) ";
}
std::string adc(const std::string& src) { return "Add(" + src + " Reg(A)) "; }
std::string sbc(const std::string& src) { return "Sub(" + src + " Reg(A)) "; }
std::string cmp(const std::string& src) { return "Compare(Reg(A) " + src + ") "; }

std::string run_compare(const std::string& instrs) {
  return instructions(c6502::passes::apply_carry_compare(program(instrs)));
}

}  // namespace

TEST_CASE("carry_compare turns an add or subtract whose result is dead into CMP") {
  CHECK(run_compare(mov(kY, kA) + kClc + adc("Imm(9)") + mov(kM, kA) + adc("Imm(0)") + mov(kA, kR) +
                    kRet) ==
        expect(mov(kY, kA) + cmp("Imm(247)") + mov(kM, kA) + adc("Imm(0)") + mov(kA, kR) + kRet));
  CHECK(run_compare(mov(kY, kA) + kSec + sbc(kM) + mov(kM, kA) + adc("Imm(0)") + mov(kA, kR) +
                    kRet) ==
        expect(mov(kY, kA) + cmp(kM) + mov(kM, kA) + adc("Imm(0)") + mov(kA, kR) + kRet));
  const std::string live = mov(kY, kA) + kSec + sbc(kM) + mov(kA, kR) + kRet;
  CHECK(run_compare(live) == expect(live));
  // With the carry dead too, `dead_a_arith` drops the add.
  const std::string dead = mov(kY, kA) + kClc + adc("Imm(9)") + mov(kM, kA) + mov(kA, kR) + kRet;
  CHECK(run_compare(dead) == expect(dead));
  // `carry_known` drops the `SBC #0` of `SEC; SBC #0`, which leaves A
  // unchanged and C set.
  const std::string sbc0 = mov(kY, kA) + kSec + sbc("Imm(0)") + mov(kM, kA) + sbc("Imm(1)") +
                           R"(Branch(CS ".l") Label(".l") )" + kRet;
  CHECK(run_compare(sbc0) == expect(sbc0));
}
