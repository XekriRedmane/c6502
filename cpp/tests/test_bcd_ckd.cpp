// `__c6502_bcd_ckd_add` and `__c6502_bcd_ckd_sub` (docs/builtins.md,
// "Packed BCD arithmetic").
#include <string>
#include <string_view>

#include "compile_case.h"
#include "doctest.h"
#include "sim/runtime.h"
#include "sim_case.h"
#include "tac_sim.h"

namespace c6502::suite {

namespace {

std::string function_text(const std::string& asm_text, std::string_view name) {
  std::string out;
  for (const std::string& line : function_body(asm_text, name)) {
    out += line + "\n";
  }
  return out;
}

// The operands are volatile, so that no pipeline folds a call. Each bit
// of the result is a carry or borrow that should be set, and each bit
// from 0x100 up a sum or difference that came out wrong. `lone` keeps
// only the carry, so its sum is computed into a local of its own.
const std::string kValues = R"(
volatile unsigned char x8 = 0x99, y8 = 0x01, z8 = 0x50;
volatile unsigned int x16 = 0x9999, y16 = 0x0001;
unsigned char r8;
unsigned int r16;
struct counters { unsigned char food; unsigned int moves; } g;
bool lone(unsigned char a, unsigned char b) {
    unsigned char sum;
    return __c6502_bcd_ckd_add(&sum, a, b);
}
int main(void) {
    int out = 0;
    if (__c6502_bcd_ckd_add(&r8, x8, y8)) out |= 1;
    if (r8 != 0x00) out |= 0x100;
    if (__c6502_bcd_ckd_add(&r8, z8, y8)) out |= 2;
    if (r8 != 0x51) out |= 0x200;
    if (__c6502_bcd_ckd_sub(&r8, y8, z8)) out |= 4;
    if (r8 != 0x51) out |= 0x400;
    if (__c6502_bcd_ckd_sub(&r8, z8, y8)) out |= 8;
    if (r8 != 0x49) out |= 0x800;
    if (__c6502_bcd_ckd_add(&r16, x16, y16)) out |= 16;
    if (r16 != 0) out |= 0x1000;
    bool borrow = __c6502_bcd_ckd_sub(&r16, y16, x16);
    out |= borrow << 5;
    if (r16 != 0x0002) out |= 0x2000;
    g.moves = x16;
    if (__c6502_bcd_ckd_add(&g.moves, g.moves, 1u)) out |= 64;
    if (g.moves != 0) out |= 0x4000;
    if (lone(x8, y8) && !lone(z8, y8)) out |= 128;
    return out;
}
)";

constexpr int kExpected = 1 | 4 | 16 | 32 | 64 | 128;

}  // namespace

TEST_CASE("bcd ckd: the sum and the carry, and the difference and the borrow") {
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    sim::Simulation s = build_sim(kValues, pipeline);
    const sim::SimResult r = s.run(200000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == kExpected);
  }
  for (const bool optimize : {false, true}) {
    INFO(optimize);
    const Tac t = tac_program(kValues, {.optimize = optimize});
    tac_sim::Simulator sim(t.program, t.symbols, &t.types);
    CHECK(sim.call("main", {}) == asdl::Int(kExpected));
  }
}

TEST_CASE("bcd ckd: constant operands fold in both pipelines") {
  const std::string source = R"(
unsigned char r8;
unsigned int r16;
int main(void) {
    int out = __c6502_bcd_ckd_add(&r8, 0x99, 0x01);
    out += __c6502_bcd_ckd_sub(&r16, 0x0001u, 0x9999u) << 1;
    out += __c6502_bcd_ckd_sub(&r8, 0x50, 0x01) << 2;
    return out + (r8 << 4) + (r16 << 12);
}
)";
  const int expected = 1 + 2 + (0x49 << 4) + (0x0002 << 12);
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    CHECK_FALSE(contains(codegen(source, pipeline), "SED"));
    sim::Simulation s = build_sim(source, pipeline);
    const sim::SimResult r = s.run(200000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == expected);
  }
}

TEST_CASE("bcd ckd: a test of the carry branches on the flag") {
  // The chain leaves the carry or borrow in C, and `-O` branches on it
  // with no 0 or 1 in between.
  const std::string text = function_text(codegen(R"(
unsigned char food;
unsigned int moves;
void starve(void);
void bump(void);
void tick(unsigned char cost) {
    if (__c6502_bcd_ckd_sub(&food, food, cost))
        starve();
    if (__c6502_bcd_ckd_add(&moves, moves, 1u))
        bump();
}
)",
                                                 Pipeline::kOptimized),
                                         "tick");
  CHECK_FALSE(contains(text, "ROL"));
  CHECK_FALSE(contains(text, "EOR"));
  CHECK(count(text, "CLD") == 2);
  CHECK(search(R"(CLD\n(BCC|BCS))", text));
}

TEST_CASE("bcd ckd: the type checker's rules") {
  struct Bad {
    std::string source;
    std::string message;
  };
  const Bad cases[] = {
      {"unsigned char r; bool f(unsigned char a) { return __c6502_bcd_ckd_add(r, a, 1); }",
       "argument 1 of __c6502_bcd_ckd_add has type unsigned char; it points to the object that "
       "receives the packed BCD result"},
      {"const unsigned char r; bool f(unsigned char a) { return __c6502_bcd_ckd_add(&r, a, 1); }",
       "argument 1 of __c6502_bcd_ckd_add points to a const object"},
      {"signed char r; bool f(unsigned char a) { return __c6502_bcd_ckd_sub(&r, a, 1); }",
       "argument 1 of __c6502_bcd_ckd_sub points to signed char"},
      {"unsigned char r; bool f(unsigned int a) { return __c6502_bcd_ckd_add(&r, a, 1); }",
       "argument 2 of __c6502_bcd_ckd_add has type unsigned int, wider than unsigned char, the "
       "type the first argument points to"},
  };
  for (const Bad& bad : cases) {
    INFO(bad.source);
    const Error e = compile_error(Stage::kCodegen, bad.source);
    CHECK(contains(e.message, bad.message));
  }
}

}  // namespace c6502::suite
