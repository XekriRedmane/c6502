// `apply_branch_known_a`, which uses what a branch on Z says of A.
#include <string>

#include "asm_text.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/branch_known_a.h"
#include "passes/nz_return.h"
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
const std::string kRet = "Return(false false false false) ";
const std::string kRetA = "Return(true false false false) ";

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

TEST_CASE("branch_known_a stores A where a register loaded with A's value is stored") {
  // `resurrect`'s `LDA #0; STA m; LDY #0; STY n` after a loop.
  const std::string head = kLda0 + kStaY;
  const std::string kStaZ = R"(Mov(Reg(A) Data("z" 0) false) )";
  SUBCASE("LDY #k; STY m") {
    CHECK(run(head + R"(Mov(Imm(0) Reg(Y) false) Mov(Reg(Y) Data("z" 0) false) )" + kRet) ==
          expect(head + kStaZ + kRet));
  }
  SUBCASE("LDX #k; STX m") {
    CHECK(run(head + R"(Mov(Imm(0) Reg(X) false) Mov(Reg(X) Data("z" 0) false) )" + kRet) ==
          expect(head + kStaZ + kRet));
  }
  SUBCASE("kept where Y is read after the store") {
    const std::string text = head + R"(Mov(Imm(0) Reg(Y) false) Mov(Reg(Y) Data("z" 0) false) )" +
                             R"(Mov(Reg(Y) Data("w" 0) false) )" + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept for another value") {
    const std::string text =
        head + R"(Mov(Imm(1) Reg(Y) false) Mov(Reg(Y) Data("z" 0) false) )" + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept where a promise reads the load's flags and A's are other") {
    // A holds 3 after `CMP #3; BNE`, but Z=1 comes from the compare.
    const std::string text = kLdaX + R"(Compare(Reg(A) Imm(3)) Branch(NE ".t") )" +
                             R"(Mov(Imm(3) Reg(Y) false) Mov(Reg(Y) Data("z" 0) false) )" +
                             R"(Label(".t") )" + kRetA;
    CHECK(run(text, {"f"}) == expect(text));
  }
}

TEST_CASE("branch_known_a sets the carry of a CMP #k of a known A whose N and Z are dead") {
  // `return --cnt != 0` in a function that returns in carry, as
  // `sfx_drain` does. With the CMP a CLC, the LDA after the DEC goes.
  const std::string kRetC = "Return(false false true false) ";
  const std::string dec = R"(Dec(Data("c" 0)) Mov(Data("c" 0) Reg(A) false) Branch(EQ ".z") )";
  SUBCASE("CLC where A < k, and the load after the DEC dropped") {
    CHECK(run(dec + "SetCarry " + kRetC + R"(Label(".z") Compare(Reg(A) Imm(1)) )" + kRetC) ==
          expect(R"(Dec(Data("c" 0)) Branch(EQ ".z") SetCarry )" + kRetC +
                 R"(Label(".z") ClearCarry )" + kRetC));
  }
  SUBCASE("SEC where A >= k") {
    CHECK(run(dec + "SetCarry " + kRetC + R"(Label(".z") Compare(Reg(A) Imm(0)) )" + kRetC) ==
          expect(R"(Dec(Data("c" 0)) Branch(EQ ".z") SetCarry )" + kRetC +
                 R"(Label(".z") SetCarry )" + kRetC));
  }
  SUBCASE("kept where a promise reads its Z") {
    const std::string text =
        dec + "SetCarry " + kRetC + R"(Label(".z") Compare(Reg(A) Imm(1)) )" + kRetC;
    CHECK(run(text, {"f"}) == expect(text));
  }
}

TEST_CASE("branch_known_a uses the k of a CMP #k only where N and Z are dead") {
  const std::string cmp = kLdaX + R"(Compare(Reg(A) Imm(3)) Branch(EQ ".t") )" + kRet +
                          R"(Label(".t") Mov(Imm(3) Reg(A) false) )" + kStaY;
  SUBCASE("dropped where the flags are dead") {
    CHECK(run(cmp + kRet) == expect(kLdaX + R"(Compare(Reg(A) Imm(3)) Branch(EQ ".t") )" + kRet +
                                    R"(Label(".t") )" + kStaY + kRet));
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
  SUBCASE("after a move of memory to itself, which emits nothing") {
    // Z comes from the `CMP w`, so A is 5 where the BNE falls through.
    const std::string text = R"(Mov(Imm(5) Reg(A) false) Compare(Reg(A) Data("w" 0))
        Mov(Data("m" 0) Data("m" 0) false) Branch(NE ".t") )" +
                             kLda0 + kStaY + R"(Label(".t") )" + kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("branch_known_a drops a load of the 0 that TYA; STA (zp),Y leaves") {
  // The `TYA` copies Y to A and sets Z from it.
  const std::string head = R"(Mov(Imm(5) Reg(A) false) Compare(Reg(A) Data("w" 0))
      Mov(Reg(Y) IndirectZpY(144) false) Branch(NE ".t") )";
  CHECK(run(head + kLda0 + kStaY + R"(Label(".t") )" + kRet) ==
        expect(head + kStaY + R"(Label(".t") )" + kRet));
}

// `bootstrap` in examples/ultima1/engine_boot.c stores `#>quit` and then
// loads it again to compute the power-up byte.
TEST_CASE("branch_known_a follows a symbol's byte in A") {
  const std::string hi = R"(Mov(ImmLabelHigh("quit" 0) Reg(A) false) )";
  const std::string sta_vec = R"(Mov(Reg(A) Data("vec" 1) false) )";
  const std::string eor = "Xor(Reg(A) Imm(165) Reg(A)) ";
  SUBCASE("a load of the byte A holds goes") {
    CHECK(run(hi + sta_vec + hi + eor + kStaY + kRet) == expect(hi + sta_vec + eor + kStaY + kRet));
  }
  SUBCASE("a store of the byte A holds goes through A") {
    CHECK(run(hi + sta_vec + R"(Mov(ImmLabelHigh("quit" 0) Data("vec" 2) false) )" + kRet) ==
          expect(hi + sta_vec + R"(Mov(Reg(A) Data("vec" 2) false) )" + kRet));
  }
  SUBCASE("a load of the low byte, another offset, or another symbol stays") {
    for (const char* other : {R"(Mov(ImmLabelLow("quit" 0) Reg(A) false) )",
                              R"(Mov(ImmLabelHigh("quit" 1) Reg(A) false) )",
                              R"(Mov(ImmLabelHigh("other" 0) Reg(A) false) )",
                              "Mov(Imm(0) Reg(A) false) "}) {
      const std::string text = hi + sta_vec + other + kStaY + kRet;
      CHECK(run(text) == expect(text));
    }
  }
  SUBCASE("a constant byte isn't taken for a symbol's") {
    const std::string text = kLda0 + kStaY + hi + kStaY + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a join where one way holds another byte keeps the load") {
    const std::string text = kLdaX + R"(Branch(EQ ".t") )" + hi + sta_vec + R"(Label(".t") )" +
                             hi + kStaY + kRet;
    CHECK(run(text) == expect(text));
  }
}

// `instr_sread` in examples/zork/input.c leaves `LDA char_count; BNE;
// TAX; TXA` once the `LDX #0` is a `TAX`.
TEST_CASE("branch_known_a drops a transfer between registers that hold the same value") {
  const std::string tax = "Mov(Reg(A) Reg(X) false) ";
  const std::string txa = "Mov(Reg(X) Reg(A) false) ";
  const std::string sta_x = R"(Mov(Reg(A) IndexedData("t" 0 X) false) )";
  SUBCASE("TXA after TAX") {
    CHECK(run(kLdaX + tax + txa + sta_x + kRetA, {"f"}) == expect(kLdaX + tax + sta_x + kRetA));
  }
  SUBCASE("kept where N and Z come from elsewhere and a promise reads them") {
    const std::string text = kLdaX + tax + "Inc(Reg(Y)) " + txa + kRetA;
    CHECK(run(text, {"f"}) == expect(text));
  }
  SUBCASE("dropped where N and Z are dead") {
    CHECK(run(kLdaX + tax + "Inc(Reg(Y)) " + txa + sta_x + kRet) ==
          expect(kLdaX + tax + "Inc(Reg(Y)) " + sta_x + kRet));
  }
  SUBCASE("kept where the registers may differ") {
    const std::string text = kLdaX + tax + "Inc(Reg(X)) " + txa + sta_x + kRet;
    CHECK(run(text) == expect(text));
  }
  // `0 >> n` in a function that promises N and Z from A. Both ways to the
  // return leave 0 in A and X and N and Z set from X, and the promise
  // takes the `TAX` that nz_returns put there to set them from A.
  SUBCASE("kept before a promised return where N and Z come from the other register") {
    const std::string text =
        kLdaX + "And(Imm(7) Reg(A)) " + tax + kLda0 +
        R"(Compare(Reg(X) Imm(0)) Branch(EQ ".done") Label(".loop") LogicalShiftRight(Reg(A)) Dec(Reg(X)) )"
        R"(Branch(NE ".loop") Label(".done") )" +
        tax + kRetA;
    CHECK(run(text, {"f"}) == expect(text));
  }
}

// Each program ends with two instructions that set N and Z from A after
// a `CPX #0` that sets them from X. Either of the two can go alone, but
// without both the return has N and Z from the `CPX #0`, which breaks
// the promise.
TEST_CASE("branch_known_a keeps the last of a run of N and Z setters that a promise reads") {
  const std::string tax = "Mov(Reg(A) Reg(X) false) ";
  const std::string txa = "Mov(Reg(X) Reg(A) false) ";
  const std::string cpx0 = "Compare(Reg(X) Imm(0)) ";
  for (const std::string& text : {
           kLda0 + tax + cpx0 + txa + kLda0 + kRetA,
           kLda0 + tax + cpx0 + tax + tax + kRetA,
           kLda0 + tax + cpx0 + kLda0 + kStaY + tax + kRetA,
       }) {
    INFO(text);
    const asm_ast::Program before = program(text);
    REQUIRE_FALSE(passes::broken_nz_return(before, {"f"}));
    CHECK_FALSE(passes::broken_nz_return(passes::apply_branch_known_a(before, {"f"}), {"f"}));
  }
  // Both can go here, since the `TAX` before them sets N and Z from A.
  CHECK(run(kLda0 + tax + txa + kLda0 + kRetA, {"f"}) == expect(kLda0 + tax + kRetA));
}

TEST_CASE("branch_known_a keeps a promise of N and Z on a shift of 0") {
  const std::string src = R"c(
unsigned long g0 = 170;
[[c6502::preserves_y]] signed char f1(void) {
    return ((!255)) >> ((g0) & 7);
}
int main(void) {
    return f1();
}
)c";
  for (const Pipeline pipeline : {Pipeline::kUnoptimized, Pipeline::kOptimized}) {
    auto s = build_sim(src, pipeline);
    const auto r = s.run(200'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0);
  }
}

TEST_CASE("branch_known_a settles a branch that the known flags decide") {
  const std::string lda_ff = "Mov(Imm(255) Reg(A) false) ";
  SUBCASE("a branch never taken goes, with the code only it reaches") {
    CHECK(run(lda_ff + R"(Branch(EQ ".z") )" + kStaY + kRet + R"(Label(".z") )" + kLda0 + kStaY +
              kRet) == expect(lda_ff + kStaY + kRet));
  }
  SUBCASE("a branch always taken drops the code after it") {
    CHECK(run(kLda0 + R"(Branch(EQ ".z") )" + kStaY + R"(Label(".z") )" + kRet) ==
          expect(kLda0 + R"(Label(".z") )" + kRet));
  }
  SUBCASE("the code at a label that only a jump table reaches stays") {
    const std::string text =
        kLdaX + R"(JumpTable(".jtab@0" "X" 0 [".z"] None) Label(".z") )" + kLda0 + kStaY + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a branch on what A may hold stays") {
    const std::string text = kLdaX + R"(Branch(EQ ".z") )" + kStaY + R"(Label(".z") )" + kRet;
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

// The `TAX` makes X dead after `STX m`, so `LDX #5; STX m` becomes `STA
// m`. The `TAX` then sets X to 5 for the store through X, and the states
// from before the rewrite still said that X held 5 there, so the walk
// dropped the `TAX` too.
TEST_CASE("branch_known_a keeps a transfer that a dropped load of X made needed") {
  const std::string lda5 = "Mov(Imm(5) Reg(A) false) ";
  const std::string tax_sta = R"(Mov(Reg(A) Reg(X) false) Mov(Reg(A) IndexedData("t" 0 X) false) )";
  CHECK(run(lda5 + R"(Mov(Imm(5) Reg(X) false) Mov(Reg(X) Data("m" 0) false) )" + tax_sta + kRet) ==
        expect(lda5 + R"(Mov(Reg(A) Data("m" 0) false) )" + tax_sta + kRet));
}

// A function that a promised function reaches by a tail call or a call
// returns the N and Z that the promised function returns, so the pass
// keeps them in it as in a promised function. In each program the
// second `LDA #0` sets N and Z from A after a `CPX #0` that sets them
// from X, and the promise breaks without it.
TEST_CASE("branch_known_a keeps the N and Z that a promised function returns through a call") {
  const std::string cpx = "Mov(Imm(0) Reg(A) false) Mov(Reg(A) Reg(X) false) Compare(Reg(X) Imm(0)) " + kLda0;
  for (const std::string& text : {
           // The promised `f` jumps to `g`, which sets N and Z.
           R"(Function("f" true [] [Jump("g" ["A"])]) Function("g" true [] [)" + cpx + kRetA + "])",
           // `f` sets N and Z before a jump to `g`, which keeps them.
           R"(Function("f" true [] [)" + cpx + R"(Jump("g" ["A"])]) Function("g" true [] [)" + kStaY +
               kRetA + "])",
           // `f` sets N and Z before a call of `g`, which keeps them.
           R"(Function("f" true [] [)" + cpx + R"(Call("g" ["A"] [] None) )" + kRetA +
               R"(]) Function("g" true [] [)" + kStaY + kRetA + "])",
       }) {
    INFO(text);
    const asm_ast::Program before = asm_text::top_level(text);
    REQUIRE_FALSE(passes::broken_nz_return(before, {"f"}));
    CHECK_FALSE(passes::broken_nz_return(passes::apply_branch_known_a(before, {"f"}), {"f"}));
  }
}

}  // namespace
}  // namespace c6502::suite
