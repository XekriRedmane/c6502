#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/branch_invert.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(c6502::passes::apply_branch_invert(program(instrs)));
}

}  // namespace

TEST_CASE("branch_invert drops a branch past a branch on the opposite condition") {
  // `BPL L; BMI T; L:` reaches `T` exactly when the `BMI` alone does.
  const std::string tail = R"(Label(".l") Mov(Imm(0) Reg(A) false) Label(".t")
                              Return(false false false))";
  CHECK(run(R"(Mov(ZP(128 0) Reg(A) false) Branch(PL ".l") Branch(MI ".t") )" + tail) ==
        expect(R"(Mov(ZP(128 0) Reg(A) false) Branch(MI ".t") )" + tail));
  SUBCASE("kept when the conditions aren't opposite") {
    const std::string text = R"(Mov(ZP(128 0) Reg(A) false) Branch(PL ".l") Branch(CC ".t") )" + tail;
    CHECK(run(text) == expect(text));
  }
}
