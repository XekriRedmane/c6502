// A copy before a jump that only the fall-through of a branch over it
// reaches goes with its jump, and the inverted branch goes to the other
// copy (src/passes/cross_jump.h).
#include <algorithm>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "pass_case.h"
#include "sim_case.h"

using c6502::testing::check_pass_case;

namespace {

constexpr const char* kArgs = "{\"args\": [], \"kwargs\": {}}";
constexpr const char* kContext =
    "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}";

}  // namespace

TEST_CASE("cross_jump: a load skipped by a branch goes, and the branch goes to the other") {
  // The second `LDA t` sits right after `BNE .e2`, which branches over
  // it, so the copy and its jump go, and `BEQ` goes to the first copy.
  check_pass_case("cross_jump", kArgs, kContext,
                  "Program([\n"
                  "  Function(\"f\" false [] [\n"
                  "    Compare(Reg(A) Imm(3))\n"
                  "    Branch(NE \".e1\")\n"
                  "    Mov(Data(\"t\" 0) Reg(A) false)\n"
                  "    Jump(\"roam\" [\"A\"])\n"
                  "    Label(\".e1\")\n"
                  "    Compare(Reg(A) Imm(5))\n"
                  "    Branch(NE \".e2\")\n"
                  "    Mov(Data(\"t\" 0) Reg(A) false)\n"
                  "    Jump(\"roam\" [\"A\"])\n"
                  "    Label(\".e2\")\n"
                  "    Return(false false false false)\n"
                  "  ])\n"
                  "])\n",
                  "Program([\n"
                  "  Function(\"f\" false [] [\n"
                  "    Compare(Reg(A) Imm(3))\n"
                  "    Branch(NE \".e1\")\n"
                  "    Label(\".xjump@0\")\n"
                  "    Mov(Data(\"t\" 0) Reg(A) false)\n"
                  "    Jump(\"roam\" [\"A\"])\n"
                  "    Label(\".e1\")\n"
                  "    Compare(Reg(A) Imm(5))\n"
                  "    Branch(EQ \".xjump@0\")\n"
                  "    Label(\".e2\")\n"
                  "    Return(false false false false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("cross_jump: the first copy goes when only it is skipped") {
  // The `INC` falls into the second copy, so only the first copy follows
  // a branch over it, and the first copy goes. A single instruction
  // before a return is shared only this way.
  check_pass_case("cross_jump", kArgs, kContext,
                  "Program([\n"
                  "  Function(\"f\" false [] [\n"
                  "    Branch(CS \".e1\")\n"
                  "    Mov(Imm(7) Reg(A) false)\n"
                  "    Return(true false false false)\n"
                  "    Label(\".e1\")\n"
                  "    Inc(Data(\"n\" 0))\n"
                  "    Mov(Imm(7) Reg(A) false)\n"
                  "    Return(true false false false)\n"
                  "  ])\n"
                  "])\n",
                  "Program([\n"
                  "  Function(\"f\" false [] [\n"
                  "    Branch(CC \".xjump@0\")\n"
                  "    Label(\".e1\")\n"
                  "    Inc(Data(\"n\" 0))\n"
                  "    Label(\".xjump@0\")\n"
                  "    Mov(Imm(7) Reg(A) false)\n"
                  "    Return(true false false false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("cross_jump: a copy after a branch elsewhere stays") {
  // `BNE .e2` goes past the `INC` after `.e1` as well as the first copy,
  // and a single instruction is too short to share by a `JMP`.
  const char* program =
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Branch(NE \".e2\")\n"
      "    Mov(Data(\"t\" 0) Reg(A) false)\n"
      "    Jump(\"roam\" [\"A\"])\n"
      "    Label(\".e1\")\n"
      "    Inc(Data(\"n\" 0))\n"
      "    Label(\".e2\")\n"
      "    Mov(Data(\"t\" 0) Reg(A) false)\n"
      "    Jump(\"roam\" [\"A\"])\n"
      "  ])\n"
      "])\n";
  check_pass_case("cross_jump", kArgs, kContext, program, program);
}

namespace c6502::suite {

TEST_CASE("cross_jump sim: a call after two tests shares its argument load") {
  const char* src = R"c(
#include <stdint.h>
uint8_t seen[8];
uint8_t nseen;
uint8_t last;
void roam(uint8_t r) {
    seen[nseen] = r;
    nseen = (uint8_t)((nseen + 1) & 7);
}
static uint8_t rec_of(uint8_t i) { return (uint8_t)(i * 3 + 1); }
void act(uint8_t i, uint8_t c) {
    uint8_t rec = rec_of(i);
    if (c == 3) {
        roam(rec);
        return;
    }
    if (c == 5) {
        roam(rec);
        return;
    }
    last = c;
}
int main(void) {
    act(1, 3);
    act(2, 5);
    act(3, 7);
    act(4, 3);
    return seen[0] + 10 * seen[1] + 100 * seen[2] + 1000 * nseen + last;
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 4 + 70 + 1300 + 3000 + 7);
  }
}

}  // namespace c6502::suite
