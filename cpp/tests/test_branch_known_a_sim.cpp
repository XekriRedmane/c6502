// `apply_branch_known_a`, which uses what a branch on Z says of A.
#include <string>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/branch_known_a.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs, const passes::NameSet& promised = {}) {
  return instructions(passes::apply_branch_known_a(program(instrs), promised));
}

const std::string kLdaX = R"(Mov(Data("x" 0) Reg(A) false) )";
const std::string kLda0 = "Mov(Imm(0) Reg(A) false) ";
const std::string kStaY = R"(Mov(Reg(A) Data("y" 0) false) )";
const std::string kRet = "Return(false false false) ";
const std::string kRetA = "Return(true false false) ";

TEST_CASE("branch_known_a drops a load of the 0 that Z=1 says A holds") {
  SUBCASE("on the way a BNE falls through") {
    CHECK(run(kLdaX + R"(Branch(NE ".t") )" + kLda0 + kStaY + R"(Label(".t") )" + kRet) ==
          expect(kLdaX + R"(Branch(NE ".t") )" + kStaY + R"(Label(".t") )" + kRet));
  }
  SUBCASE("on the way a BEQ goes, with the jump past it gone") {
    CHECK(run(kLdaX + R"(Branch(EQ ".z") Mov(Imm(255) Reg(A) false) Jump(".j" []) Label(".z") )" +
              kLda0 + R"(Label(".j") )" + kStaY + kRet) ==
          expect(kLdaX + R"(Branch(EQ ".z") Mov(Imm(255) Reg(A) false) Label(".z") Label(".j") )" +
                 kStaY + kRet));
  }
  SUBCASE("after a call that promises N and Z from A") {
    const std::string call = R"(Call("g" [] [] None) )";
    CHECK(run(call + R"(Branch(NE ".t") )" + kLda0 + kRetA + R"(Label(".t") )" +
                  "Mov(Imm(1) Reg(A) false) " + kRetA,
              {"f", "g"}) ==
          expect(call + R"(Branch(NE ".t") )" + kRetA + R"(Label(".t") )" +
                 "Mov(Imm(1) Reg(A) false) " + kRetA));
  }
  SUBCASE("a load of 0 into X becomes TAX") {
    CHECK(run(kLdaX + R"(Branch(NE ".t") Mov(Imm(0) Reg(X) false) )" + kRet + R"(Label(".t") )" +
              kRet) ==
          expect(kLdaX + R"(Branch(NE ".t") Mov(Reg(A) Reg(X) false) )" + kRet +
                 R"(Label(".t") )" + kRet));
  }
  SUBCASE("a load of 0 into Y stays") {
    // `apply_y_peephole` may drop the `LDY #0`, and not a `TAY`.
    const std::string text = kLdaX + R"(Branch(NE ".t") Mov(Imm(0) Reg(Y) false) )" + kRet +
                             R"(Label(".t") )" + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a store of 0 becomes a store of A") {
    CHECK(run(kLdaX + R"(Branch(NE ".t") Mov(Imm(0) Data("z" 0) false) )" + kRet +
              R"(Label(".t") )" + kRet) ==
          expect(kLdaX + R"(Branch(NE ".t") Mov(Reg(A) Data("z" 0) false) )" + kRet +
                 R"(Label(".t") )" + kRet));
  }
}

TEST_CASE("branch_known_a uses the k of a CMP #k only where N and Z are dead") {
  const std::string cmp = kLdaX + R"(Compare(Reg(A) Imm(3)) Branch(EQ ".t") )" + kRet +
                          R"(Label(".t") Mov(Imm(3) Reg(A) false) )" + kStaY;
  SUBCASE("dropped where the flags are dead") {
    CHECK(run(cmp + kRet) == expect(kLdaX + R"(Compare(Reg(A) Imm(3)) Branch(EQ ".t") )" + kRet +
                                    R"(Label(".t") )" + kStaY + kRet));
  }
  SUBCASE("kept where a branch reads the flags of the load") {
    const std::string text = cmp + R"(Branch(NE ".u") )" + kRet + R"(Label(".u") )" + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept in a function that promises N and Z") {
    const std::string text = cmp + kRetA;
    CHECK(run(text, {"f"}) == expect(text));
  }
}

TEST_CASE("branch_known_a leaves a load whose value isn't known") {
  SUBCASE("on the way where Z=0") {
    const std::string text =
        kLdaX + R"(Branch(EQ ".t") )" + kLda0 + kStaY + R"(Label(".t") )" + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("at a label another way reaches with A unknown") {
    const std::string text = kLdaX + R"(Branch(EQ ".t") Mov(Data("w" 0) Reg(A) false) Label(".t") )" +
                             kLda0 + kStaY + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("after a load of X, which sets Z from X") {
    const std::string text = kLdaX + R"(Mov(Data("w" 0) Reg(X) false) Branch(NE ".t") )" + kLda0 +
                             kStaY + R"(Label(".t") )" + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("after a call that promises nothing") {
    const std::string text =
        R"(Call("g" [] [] None) Branch(NE ".t") )" + kLda0 + kStaY + R"(Label(".t") )" + kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("branch_known_a: the programs run as before") {
  const std::string src = R"c(
#include <stdint.h>
volatile uint8_t pending;
uint8_t sound;
uint8_t key_pending(void) { return pending; }
uint8_t poll(void) {
    if (key_pending() == 0)
        return 0;
    return 1;
}
void sound_set(uint8_t on) { sound = on ? 0xFF : 0; }
int main(void) {
    int r = poll();
    pending = 7;
    r = r * 2 + poll();
    sound_set(3);
    r = r * 2 + (sound == 0xFF);
    sound_set(0);
    r = r * 2 + (sound == 0);
    return r;
}
)c";
  for (const Pipeline pipeline : {Pipeline::kUnoptimized, Pipeline::kOptimized}) {
    auto s = build_sim(src, pipeline);
    const auto r = s.run(200'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0b0111);
  }
  Options options;
  options.optimize = true;
  options.inline_calls = false;
  const std::string text = codegen(src, options);
  const std::size_t start = text.find("\npoll:");
  const std::size_t end = text.find("\nsound_set:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  CHECK_FALSE(contains(text.substr(start, end - start), "LDA   #$00"));
}

}  // namespace
}  // namespace c6502::suite
