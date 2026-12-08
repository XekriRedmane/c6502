// A `?:` that picks one of several integer constants, and `c ? 1 : 0`
// of a condition that is 0 or 1 (src/c99_to_tac_exp.cpp).
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "pass_case.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

const char* const kSource = R"c(
#include <stdint.h>
uint8_t out_t;
uint8_t g;
int16_t w;
uint8_t calls;
static uint8_t next(void) { return ++calls; }
void sel3(uint8_t kind) {
    uint8_t terrain = kind < 4 ? 0 : kind < 9 ? 2 : 1;
    g = kind;
    out_t = terrain;
}
uint8_t ge10(uint8_t s) { return s >= 10 ? 1 : 0; }
uint8_t lt10(uint8_t s) { return s < 10 ? 0 : 1; }
uint8_t not_eq(uint8_t s) { return s == 3 ? 0 : 1; }
int16_t wide(int16_t x) { return x < -5 ? -300 : x > 5 ? 300 : 7; }
// The condition calls, so it keeps its branches.
uint8_t called(void) { return next() < 3 ? 5 : 6; }
int main(void) {
    uint16_t sum = 0;
    for (uint8_t k = 0; k < 12; k++) {
        sel3(k);
        sum = (uint16_t)(sum * 3 + out_t + ge10(k) * 5 + lt10(k) * 7 + not_eq(k) * 11);
    }
    w = wide(-6) + wide(6) + wide(0) + wide(-5) + wide(5);
    sum = (uint16_t)(sum + w);
    sum = (uint16_t)(sum + called() * 2);
    sum = (uint16_t)(sum + called());
    sum = (uint16_t)(sum + called() * 3);
    return sum & 0x7FFF;
}
)c";

int expected() {
  std::uint16_t sum = 0;
  for (int k = 0; k < 12; ++k) {
    const int terrain = k < 4 ? 0 : k < 9 ? 2 : 1;
    sum = static_cast<std::uint16_t>(sum * 3 + terrain + (k >= 10) * 5 + (k >= 10) * 7 +
                                     (k != 3) * 11);
  }
  const auto wide = [](int x) { return x < -5 ? -300 : x > 5 ? 300 : 7; };
  const int w = wide(-6) + wide(6) + wide(0) + wide(-5) + wide(5);
  sum = static_cast<std::uint16_t>(sum + w + 5 * 2 + 5 + 6 * 3);
  return sum & 0x7FFF;
}

}  // namespace

TEST_CASE("constant select sim: a choice among constants gives each constant") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kSource, optimize).run().return_int() == expected());
  }
}

TEST_CASE("constant select: `c ? 1 : 0` of a compare takes no branch") {
  // `lt10` and `not_eq` keep theirs, since `!c` of a compare's value takes
  // two branches.
  const std::string text = codegen(kSource, Pipeline::kOptimized);
  for (const std::string& line : function_body(text, "ge10")) {
    CHECK_FALSE(line.starts_with("B"));
  }
}

TEST_CASE("constant select: the arms of a choice among constants end in no jump") {
  // Each constant is stored before its compare, which branches past the
  // rest, so neither arm jumps over the other.
  const std::string text = codegen(kSource, Pipeline::kOptimized);
  for (const std::string& line : function_body(text, "sel3")) {
    CHECK_FALSE(line.starts_with("JMP"));
    CHECK_FALSE(line.starts_with("BNE"));
    CHECK_FALSE(line.starts_with("BEQ"));
  }
}

}  // namespace c6502::suite

namespace {

using c6502::testing::check_pass_case;

constexpr const char* kArgs = "{\"args\": [], \"kwargs\": {}}";
constexpr const char* kContext =
    "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}";

// `{compare}; B{cond} .else; LD{reg} #7; JMP .end; .else: {other}; LD{reg}
// #9; .end: ST{reg} t`.
std::string diamond(const std::string& compare, const std::string& cond,
                    const std::string& reg, const std::string& other = "") {
  return "Program([\n"
         "  Function(\"f\" false [] [\n"
         "    " + compare + "\n"
         "    Branch(" + cond + " \".else\")\n"
         "    Mov(Imm(7) Reg(" + reg + ") false)\n"
         "    Jump(\".end\" [])\n"
         "    Label(\".else\")\n" + other +
         "    Mov(Imm(9) Reg(" + reg + ") false)\n"
         "    Label(\".end\")\n"
         "    Mov(Reg(" + reg + ") Data(\"t\" 0) false)\n"
         "    Return(false false false)\n"
         "  ])\n"
         "])\n";
}

}  // namespace

TEST_CASE("select_constant: a load before a branch on the carry goes right before it") {
  check_pass_case("select_constant", kArgs, kContext,
                  diamond("Compare(Reg(A) Imm(4))", "CS", "X"),
                  "Program([\n"
                  "  Function(\"f\" false [] [\n"
                  "    Compare(Reg(A) Imm(4))\n"
                  "    Mov(Imm(7) Reg(X) false)\n"
                  "    Branch(CC \".end\")\n"
                  "    Label(\".else\")\n"
                  "    Mov(Imm(9) Reg(X) false)\n"
                  "    Label(\".end\")\n"
                  "    Mov(Reg(X) Data(\"t\" 0) false)\n"
                  "    Return(false false false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("select_constant: a load before a branch on Z goes above the compare") {
  check_pass_case("select_constant", kArgs, kContext,
                  diamond("Compare(Reg(A) Imm(3))", "NE", "Y"),
                  "Program([\n"
                  "  Function(\"f\" false [] [\n"
                  "    Mov(Imm(7) Reg(Y) false)\n"
                  "    Compare(Reg(A) Imm(3))\n"
                  "    Branch(EQ \".end\")\n"
                  "    Label(\".else\")\n"
                  "    Mov(Imm(9) Reg(Y) false)\n"
                  "    Label(\".end\")\n"
                  "    Mov(Reg(Y) Data(\"t\" 0) false)\n"
                  "    Return(false false false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("select_constant: a load stays where the other arm reads the register") {
  // `.else` stores X before loading it, so X is live there.
  const std::string reads = diamond("Compare(Reg(A) Imm(4))", "CS", "X",
                                    "    Mov(Reg(X) Data(\"u\" 0) false)\n");
  check_pass_case("select_constant", kArgs, kContext, reads, reads);
  // `CPX` reads X, so the load can't go above it, and `BNE` reads its Z.
  const std::string cpx = diamond("Compare(Reg(X) Imm(3))", "NE", "X");
  check_pass_case("select_constant", kArgs, kContext, cpx, cpx);
  // `.else` reads Z from the load when it goes right before `BCS`.
  const std::string z = diamond("Compare(Reg(A) Imm(4))", "CS", "X",
                                "    Branch(EQ \".z\")\n    Label(\".z\")\n");
  check_pass_case("select_constant", kArgs, kContext, z, z);
}

// `BEQ` after `.end` tests the constant, which branch_value_thread
// decides on each arm when the arms keep their loads and the jump.
TEST_CASE("select_constant: a choice tested at its join is left to branch_value_thread") {
  const std::string tested =
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Compare(Reg(A) Imm(4))\n"
      "    Branch(CS \".else\")\n"
      "    Mov(Imm(1) Reg(A) false)\n"
      "    Jump(\".end\" [])\n"
      "    Label(\".else\")\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Label(\".end\")\n"
      "    Branch(EQ \".zero\")\n"
      "    Mov(Reg(A) Data(\"t\" 0) false)\n"
      "    Label(\".zero\")\n"
      "    Return(false false false)\n"
      "  ])\n"
      "])\n";
  check_pass_case("select_constant", kArgs, kContext, tested, tested);
}
