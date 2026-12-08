// `__c6502_sei()`, `__c6502_cli()`, `__c6502_php()`, and `__c6502_plp()`
// (docs/builtins.md, "Interrupts and the status register").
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

// `play` keeps `effect` and `n` across the PHP and the calls inside the
// pair, and `main` checks the values that come back and that the
// hardware stack is where it started.
const std::string kPaired = R"(
unsigned char log[4];
unsigned char at;
void note(unsigned char v) {
    log[at++] = v;
}
unsigned char play(unsigned char effect, unsigned char n) {
    __c6502_php();
    __c6502_sei();
    switch (effect) {
    case 1:
        note(n);
        break;
    case 2:
        note(n + 1);
        note(effect);
        break;
    }
    __c6502_plp();
    return effect + n;
}
int main(void) {
    unsigned char a = play(1, 10);
    unsigned char b = play(2, 20);
    return a + b + log[0] + log[1] + log[2];
}
)";

}  // namespace

TEST_CASE("status builtins: each compiles to its one instruction") {
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    const std::string text = codegen(R"(
volatile unsigned char shared;
unsigned char take(void) {
    __c6502_sei();
    unsigned char c = shared;
    shared = 0;
    __c6502_cli();
    return c;
}
void quiet(void) {
    __c6502_php();
    __c6502_sei();
    shared = 1;
    __c6502_plp();
}
)",
                                     pipeline);
    CHECK_FALSE(contains(text, "__c6502"));
    const std::string take = function_text(text, "take");
    CHECK(contains(take, "SEI\n"));
    CHECK(contains(take, "CLI\n"));
    CHECK(take.find("SEI\n") < take.find("shared"));
    CHECK(take.rfind("STA shared") < take.find("CLI\n"));
    const std::string quiet = function_text(text, "quiet");
    CHECK(contains(quiet, "PHP\nSEI\n"));
    CHECK(quiet.find("STA shared") < quiet.find("PLP\n"));
    CHECK_FALSE(contains(quiet, "JMP"));
  }
}

TEST_CASE("status builtins: values live across a pair and the hardware stack comes back") {
  const int expected = (1 + 10) + (2 + 20) + 10 + 21 + 2;
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    sim::Simulation s = build_sim(kPaired, pipeline);
    const sim::SimResult r = s.run(200000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == expected);
    CHECK(r.sp == 0xFF);
  }
  const Tac t = tac_program(kPaired);
  tac_sim::Simulator sim(t.program, t.symbols, &t.types);
  CHECK(sim.call("main", {}) == asdl::Int(expected));
}

TEST_CASE("status builtins: no other code moves across them") {
  // The two loads of `flag` are of an object that isn't volatile, and
  // each is on its own side of the SEI, so neither can stand in for the
  // other.
  const std::string text = function_text(codegen(R"(
unsigned char flag;
unsigned char seen[2];
void watch(void) {
    seen[0] = flag;
    __c6502_sei();
    seen[1] = flag;
    flag = 0;
    __c6502_cli();
}
)",
                                                 Pipeline::kOptimized),
                                         "watch");
  const std::size_t sei = text.find("SEI\n");
  const std::size_t cli = text.find("CLI\n");
  REQUIRE(sei != std::string::npos);
  REQUIRE(cli != std::string::npos);
  CHECK(text.find("LDA flag") < sei);
  CHECK(text.find("LDA flag", sei) < cli);
  CHECK(text.find("STA seen+1") > sei);
  CHECK(text.find("STA seen+1") < cli);
  CHECK(text.find("STA flag") < cli);
}

TEST_CASE("status builtins: a call isn't an edge of the call graph") {
  // A call that the call graph counted would name a function no unit
  // defines in the link metadata, and would take `mix`'s locals out of
  // zero page as a call of a soft-stack function does.
  const std::string text = codegen(R"(
unsigned char out[4];
void put(unsigned char i, unsigned char v) { out[i] = v; }
unsigned char mix(unsigned char a, unsigned char b) {
    unsigned char s = a + b;
    unsigned char d = a - b;
    __c6502_sei();
    put(0, s);
    put(1, d);
    __c6502_cli();
    return s ^ d;
}
)",
                                   Pipeline::kOptimized);
  CHECK(contains(text, "; call mix -> put\n"));
  CHECK_FALSE(contains(text, "-> __c6502"));
  CHECK(contains(text, "; def mix params=__zpabi_mix__a,__zpabi_mix__b locals=__local_mix"));
}

TEST_CASE("status builtins: a call takes no arguments and gives no value") {
  const Error args = compile_error(Stage::kTac, R"(
void f(void) {
    __c6502_sei(1);
}
)");
  CHECK(contains(args.message, "__c6502_sei takes 0 arguments, got 1"));
  const Error value = compile_error(Stage::kTac, R"(
int f(void) {
    return __c6502_php();
}
)");
  CHECK(is_source_error(value.type));
  const Error declared = compile_error(Stage::kTac, R"(
void __c6502_cli(void);
)");
  CHECK(is_source_error(declared.type));
}

TEST_CASE("status builtins: every PHP is pulled by a PLP of the same function on every path") {
  const auto status_error = [](const std::string& source) {
    const Error e = compile_error(Stage::kTac, source);
    CHECK(e.type == "StatusStackError");
    return e.message;
  };
  CHECK(contains(status_error(R"(
unsigned char g;
void f(void) {
    __c6502_php();
    if (g)
        return;
    __c6502_plp();
}
)"),
                 "in 'f', a path returns with 1 byte(s) that __c6502_php() pushed"));
  CHECK(contains(status_error(R"(
void f(void) {
    __c6502_php();
}
)"),
                 "the end of the body is reached with 1 byte(s)"));
  CHECK(contains(status_error(R"(
void f(void) {
    __c6502_plp();
}
)"),
                 "a path reaches __c6502_plp() with no byte that __c6502_php() pushed"));
  CHECK(contains(status_error(R"(
unsigned char g;
void f(void) {
    if (g)
        __c6502_php();
    g = 0;
}
)"),
                 "paths that have pushed different numbers of bytes with __c6502_php() meet"));
  CHECK(contains(status_error(R"(
unsigned char g;
void f(void) {
    while (g--)
        __c6502_php();
}
)"),
                 "paths that have pushed different numbers of bytes"));
  // Pairs on each path, nested pairs, a pair in a loop, and a path that
  // ends in a call of a `[[noreturn]]` function with a byte still pushed.
  CHECK_NOTHROW(codegen(R"(
unsigned char g;
[[noreturn]] void stop(void);
void f(void) {
    __c6502_php();
    if (g) {
        __c6502_plp();
        return;
    }
    __c6502_php();
    while (g--) {
        __c6502_php();
        __c6502_plp();
    }
    __c6502_plp();
    if (g == 7)
        stop();
    __c6502_plp();
}
)",
                        Pipeline::kOptimized));
}

}  // namespace c6502::suite
