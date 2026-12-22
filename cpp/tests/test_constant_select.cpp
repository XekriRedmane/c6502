// A `?:` that picks one of several integer constants, and `c ? 1 : 0`
// of a condition that is 0 or 1 (src/passes/select_constant.h and
// src/c99_to_tac_exp.cpp).
#include <string>
#include <vector>

#include "asdl/runtime.h"
#include "asm_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "pass_case.h"
#include "passes/select_constant.h"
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
  // Each constant is loaded before the branch past the rest, so no arm
  // jumps over another.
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
         "    Return(false false false false)\n"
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
                  "    Return(false false false false)\n"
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
                  "    Return(false false false false)\n"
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
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n";
  check_pass_case("select_constant", kArgs, kContext, tested, tested);
}

namespace c6502::suite {

namespace {

const char* const kLateSource = R"c(
#include <stdint.h>
uint8_t choice;
uint8_t need;
uint8_t keep;
uint8_t step;
void pick(uint8_t c) {
    uint8_t v;
    switch (c) {
    case 'P': v = 1; break;
    case 'W': v = 2; break;
    case 'A': v = 3; break;
    default: v = 0; break;
    }
    choice = v;
}
void unlock(uint8_t t) {
    if (t == 0x6A) need = 1;
    else if (t == 0x6B) need = 2;
    else need = 0;
}
uint8_t cls(uint8_t t) {
    uint8_t c;
    if (t < 0x30) c = 0;
    else if (t == 0x38 || t == 0x40) c = 2;
    else c = 1;
    keep = c;
    return t;
}
void walk(int8_t x, int8_t t) {
    step = x < 0 || x < t ? 0xFF : x != t;
}
int main(void) {
    uint16_t sum = 0;
    for (uint8_t k = 0x28; k < 0x70; k++) {
        pick(k);
        unlock(k);
        sum = (uint16_t)(sum * 3 + choice + need * 5 + cls(k) + keep * 7);
        walk((int8_t)(k - 0x40), 9);
        sum = (uint16_t)(sum + step);
    }
    return sum & 0x7FFF;
}
)c";

int late_expected() {
  std::uint16_t sum = 0;
  for (int k = 0x28; k < 0x70; ++k) {
    const int choice = k == 'P' ? 1 : k == 'W' ? 2 : k == 'A' ? 3 : 0;
    const int need = k == 0x6A ? 1 : k == 0x6B ? 2 : 0;
    const int keep = k < 0x30 ? 0 : k == 0x38 || k == 0x40 ? 2 : 1;
    sum = static_cast<std::uint16_t>(sum * 3 + choice + need * 5 + k + keep * 7);
    const int x = static_cast<std::int8_t>(k - 0x40);
    const int step = x < 0 || x < 9 ? 0xFF : x != 9;
    sum = static_cast<std::uint16_t>(sum + step);
  }
  return sum & 0x7FFF;
}

}  // namespace

TEST_CASE("constant select sim: the arms that late_select_constant takes give each constant") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kLateSource, optimize).run().return_int() == late_expected());
  }
}

TEST_CASE("constant select: a switch of constants loads each before its compare") {
  const std::string text = codegen(kLateSource, Pipeline::kOptimized);
  for (const std::string& line : function_body(text, "pick")) {
    CHECK_FALSE(line.starts_with("JMP"));
    CHECK_FALSE(line.starts_with("BNE"));
  }
}

}  // namespace c6502::suite

namespace {

namespace ir = ::c6502::asm_ast;

// Runs `apply_late_select_constant` on `input`, a program in the dump
// format, and compares its result with `expected`.
void check_late(const std::string& input, const std::string& expected,
                const c6502::passes::NameSet& promised = {},
                const c6502::passes::NameSet& no_x = {},
                const c6502::passes::NameSet& no_y = {}) {
  const auto prog = c6502::asdl::load<ir::Program>(input);
  CHECK(c6502::asdl::dump(c6502::passes::apply_late_select_constant(prog, promised, no_x,
                                                                    no_y)) ==
        c6502::asdl::dump(c6502::asdl::load<ir::Program>(expected)));
}

// Returns a `switch` of constants on A into `reg`, which is stored to
// `t`, with `after` after the store.
std::string chain(const std::string& reg, const std::string& after = "") {
  return "Program([\n"
         "  Function(\"f\" false [] [\n"
         "    Compare(Reg(A) Imm(80))\n"
         "    Branch(EQ \".c1\")\n"
         "    Compare(Reg(A) Imm(87))\n"
         "    Branch(EQ \".c2\")\n"
         "    Mov(Imm(0) Reg(" + reg + ") false)\n"
         "    Jump(\".end\" [])\n"
         "    Label(\".c1\")\n"
         "    Mov(Imm(1) Reg(" + reg + ") false)\n"
         "    Jump(\".end\" [])\n"
         "    Label(\".c2\")\n"
         "    Mov(Imm(2) Reg(" + reg + ") false)\n"
         "    Label(\".end\")\n"
         "    Mov(Reg(" + reg + ") Data(\"t\" 0) false)\n" + after +
         "    Return(false false false false)\n"
         "  ])\n"
         "])\n";
}

// Returns `chain(reg, after)` as `apply_late_select_constant` leaves it
// when `reg` is X or Y.
std::string chain_loaded(const std::string& reg, const std::string& after = "") {
  return "Program([\n"
         "  Function(\"f\" false [] [\n"
         "    Mov(Imm(1) Reg(" + reg + ") false)\n"
         "    Compare(Reg(A) Imm(80))\n"
         "    Branch(EQ \".end\")\n"
         "    Mov(Imm(0) Reg(" + reg + ") false)\n"
         "    Compare(Reg(A) Imm(87))\n"
         "    Branch(NE \".end\")\n"
         "    Label(\".c2\")\n"
         "    Mov(Imm(2) Reg(" + reg + ") false)\n"
         "    Label(\".end\")\n"
         "    Mov(Reg(" + reg + ") Data(\"t\" 0) false)\n" + after +
         "    Return(false false false false)\n"
         "  ])\n"
         "])\n";
}

}  // namespace

TEST_CASE("late_select_constant: a case's arm goes, with its load before the compare") {
  check_late(chain("X"), chain_loaded("X"));
}

TEST_CASE("late_select_constant: a join of A that the compares read takes X") {
  check_late(chain("A"), chain_loaded("X"));
  // X is read after the store, so the join takes Y.
  const std::string reads_x = "    Mov(Reg(X) Data(\"u\" 0) false)\n";
  check_late(chain("A", reads_x), chain_loaded("Y", reads_x));
}

TEST_CASE("late_select_constant: a join doesn't take a register its function may not write") {
  // The saves are already in place on the count of which functions
  // write X and Y, so a new write of either would reach a caller.
  check_late(chain("A"), chain_loaded("Y"), {}, {"f"});
  check_late(chain("A"), chain("A"), {}, {"f"}, {"f"});
}

TEST_CASE("late_select_constant: an arm stays where its rewrite isn't allowed") {
  // X and Y are both read after the store, and A by the compares.
  const std::string both = chain("A",
                                 "    Mov(Reg(X) Data(\"u\" 0) false)\n"
                                 "    Mov(Reg(Y) Data(\"v\" 0) false)\n");
  check_late(both, both);
  // The function sets N and Z at its returns (nz_return.h).
  check_late(chain("X"), chain("X"), {"f"});
  // `BEQ` after the store reads the loads' Z.
  const std::string tested = chain("X", "    Branch(EQ \".z\")\n    Label(\".z\")\n");
  check_late(tested, tested);
}
