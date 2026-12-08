// `bool` parameters that arrive in the carry flag (`[[c6502::in_carry]]`,
// docs/attributes.md).
#include <cstdint>
#include <string>
#include <string_view>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

std::string function_text(const std::string& asm_text, std::string_view name) {
  std::string out;
  for (const std::string& line : function_body(asm_text, name)) {
    out += line + "\n";
  }
  return out;
}

int run(const std::string& source, Pipeline pipeline) {
  sim::Simulation s = build_sim(source, pipeline);
  const sim::SimResult r = s.run(200000);
  REQUIRE_FALSE(r.timed_out);
  return static_cast<int>(r.return_int());
}

// `step` takes its flag in C, `framed` takes it beside a local whose
// address is taken, and `main` passes constants and a value read at run
// time.
const std::string kSteps = R"(
unsigned char step(unsigned char v, bool up [[c6502::in_carry]]) {
    return up ? v + 1 : v - 1;
}
void fill(unsigned char *p, unsigned char n) {
    for (unsigned char i = 0; i < n; ++i) p[i] = i;
}
unsigned char framed(bool twice [[c6502::in_carry]], unsigned char n) {
    unsigned char buf[8];
    fill(buf, n);
    return twice ? buf[n - 1] * 2 : buf[n - 1];
}
volatile bool flag = true;
volatile bool clear = false;
int main(void) {
    unsigned char a = step(10, true);
    unsigned char b = step(10, false);
    unsigned char c = step(a, flag);
    unsigned char d = step(a, clear);
    unsigned char e = framed(flag, 5);
    unsigned char f = framed(false, 6);
    return a + b + c + d + e + f;
}
)";

constexpr int kStepsExpected = 11 + 9 + 12 + 10 + 8 + 5;

}  // namespace

TEST_CASE("in_carry: a compiled function takes its flag in C") {
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    CHECK(run(kSteps, pipeline) == kStepsExpected);
  }
}

TEST_CASE("in_carry: the caller sets C last, and the callee reads it first") {
  const std::string text = codegen(R"(
unsigned char step(unsigned char v, bool up [[c6502::in_carry]]);
volatile bool flag;
unsigned char g;
void both(void) {
    g = step(g, true);
    g = step(g, false);
    g = step(g, flag);
}
)",
                                   Pipeline::kOptimized);
  const std::string both = function_text(text, "both");
  CHECK(search(R"(SEC\n\s*JSR step)", both));
  CHECK(search(R"(CLC\n\s*JSR step)", both));
  CHECK(contains(both, "LSR"));
}

TEST_CASE("in_carry: a routine at a fixed address") {
  // A routine at $D000 that returns A plus the carry: `ADC #0; RTS`.
  const std::string source = R"(
[[c6502::zp_abi, c6502::address(0xD000)]]
unsigned char rom(unsigned char a [[c6502::in_a]], bool c [[c6502::in_carry]]);
volatile bool flag = true;
int main(void) {
    return rom(40, true) + rom(50, false) + rom(60, flag);
}
)";
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    sim::Simulation s = build_sim(source, pipeline);
    s.cpu.memory[0xD000] = 0x69;
    s.cpu.memory[0xD001] = 0x00;
    s.cpu.memory[0xD002] = 0x60;
    const sim::SimResult r = s.run(200000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == 41 + 50 + 61);
  }
}

TEST_CASE("in_carry: units link when their declarations agree, and only then") {
  const std::string step =
      "unsigned char step(unsigned char v, bool up [[c6502::in_carry]]) {\n"
      "    return up ? v + 1 : v - 1;\n"
      "}\n";
  const suite::TempDir tmp;
  const std::string a = tmp.file("a.o");
  const std::string b = tmp.file("b.o");
  const std::string c = tmp.file("c.o");
  const std::string out = tmp.file("out");
  REQUIRE(compile_object(step, a) == 0);
  REQUIRE(compile_object("unsigned char step(unsigned char v, bool up [[c6502::in_carry]]);\n"
                         "volatile bool flag = true;\n"
                         "int main(void) { return step(step(40, flag), false) + step(9, true); }\n",
                         b) == 0);
  const auto linked = link({a, b}, out);
  REQUIRE_MESSAGE(linked.status == 0, linked.err());
  sim::Simulation s = build_linked_sim(out);
  const sim::SimResult r = s.run(200000);
  REQUIRE_FALSE(r.timed_out);
  CHECK(r.return_int() == 40 + 10);
  REQUIRE(compile_object("unsigned char step(unsigned char v, bool up);\n"
                         "int main(void) { return step(9, true); }\n",
                         c) == 0);
  const auto refused = link({a, c}, tmp.file("out2"));
  CHECK(refused.status == 1);
  CHECK(contains(refused.err(), "the units declare `step` with different parameters in registers"));
}

TEST_CASE("in_carry: the rules") {
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    const Error e = compile_error(Stage::kCodegen, "void f(unsigned char c [[c6502::in_carry]]) {}",
                                  {.optimize = optimized(pipeline)});
    CHECK(contains(e.message, "parameter 'c' of function 'f' has type unsigned char, but "
                              "`in_carry` passes a `bool` in the carry flag"));
  }
  // Without -O a compiled function takes every argument on the soft
  // stack, as with `in_a`, so these are checked with -O.
  struct Bad {
    std::string source;
    std::string message;
  };
  const Bad cases[] = {
      {"void f(bool a [[c6502::in_carry]], bool b [[c6502::in_carry]]) {}",
       "parameters `@0.a` and `@1.b` both arrive in the carry flag"},
      {"void f(bool a [[c6502::in_carry]], bool b [[c6502::in_carry]]);\n"
       "void g(void) { f(true, false); }",
       "extern function `f` declares an `in_carry` parameter but isn't eligible for the ZP-passing "
       "ABI, which that requires: function `f`: parameters `@0.a` and `@1.b` both arrive in the "
       "carry "
       "flag"},
      {"void f(bool a [[c6502::in_carry]]) {}\n"
       "void h(void (*q)(bool));\n"
       "void g(void) { h(f); }",
       "its address is taken"},
      {"void f(bool a [[c6502::in_carry]]);\n"
       "void f(bool a);\n"
       "void g(void) { f(true); }",
       "(`a in_carry` against `a`)"},
  };
  for (const Bad& bad : cases) {
    INFO(bad.source);
    const Error e = compile_error(Stage::kCodegen, bad.source, {.optimize = true});
    CHECK(contains(e.message, bad.message));
  }
}

}  // namespace c6502::suite
