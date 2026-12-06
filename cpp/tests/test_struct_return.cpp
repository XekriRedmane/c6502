// A function that returns a struct or union: one of 1 or 2 bytes comes
// back in A (and X) with no hidden pointer, the code of the callee and
// the caller, what the compiler rejects, and the runs of programs that
// return structs and unions of each size in both pipelines.
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

const std::string kCell =
    "#include <stdint.h>\n"
    "#include <stdbool.h>\n"
    "uint8_t cells[18][38];\n"
    "struct cell { uint8_t code; bool open; };\n"
    "struct cell probe(uint8_t col, uint8_t row) {\n"
    "    struct cell c = {0x60, false};\n"
    "    if (col >= 38 || row >= 18) return c;\n"
    "    c.code = cells[row][col];\n"
    "    c.open = c.code >= 0x60;\n"
    "    return c;\n"
    "}\n";

TEST_CASE("struct_return: a 2-byte struct has no hidden pointer") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    Options o;
    o.optimize = optimize;
    const std::string tac = run_source(Stage::kTac,
                                       kCell + "uint8_t use(uint8_t col) {\n"
                                               "    struct cell c = probe(col, 3);\n"
                                               "    return c.open ? c.code : 0;\n"
                                               "}\n",
                                       o);
    CHECK_FALSE(contains(tac, ".sret"));
  }
}

TEST_CASE("struct_return: the callee loads the second byte into X and the first into A") {
  const std::string asm_text = codegen(
      "struct p { unsigned char a, b; };\n"
      "struct p g;\n"
      "struct p f(void) { return g; }\n"
      "unsigned char h(void) { struct p r = f(); return r.a + r.b; }\n",
      true);
  CHECK(function_body(asm_text, "f") == std::vector<std::string>{"LDX g+1", "LDA g", "RTS"});
}

TEST_CASE("struct_return: a function returning a 2-byte struct and its caller get zp_abi") {
  // Before, both got soft-stack frames, which need the startup code to
  // set SSP.
  const std::string asm_text = codegen(kCell +
                                           "uint8_t use(uint8_t col) {\n"
                                           "    struct cell c = probe(col, 3);\n"
                                           "    return c.open ? c.code : 0;\n"
                                           "}\n",
                                       true);
  for (const char* fn : {"probe", "use"}) {
    INFO(fn);
    for (const std::string& line : function_body(asm_text, fn)) {
      CHECK_FALSE(contains(line, "SSP"));
      CHECK_FALSE(contains(line, "FP"));
    }
  }
}

TEST_CASE("struct_return: preserves_x on a routine returning a 2-byte struct is rejected") {
  const Error e = compile_error(Stage::kTac,
                                "struct p { unsigned char a, b; };\n"
                                "[[c6502::address(0xFD0C), c6502::preserves_x]] struct p rd(void);\n");
  CHECK(is_a(e.type, "TypeCheckError"));
  CHECK_MESSAGE(contains(e.message, "comes back in X"), e.message);
}

TEST_CASE("struct_return: preserves_x on a routine returning a 1-byte struct is accepted") {
  const std::string tac = run_source(Stage::kTac,
                                     "struct p { unsigned char a; };\n"
                                     "[[c6502::address(0xFD0C), c6502::preserves_x]] struct p rd(void);\n"
                                     "int main(void) { return rd().a; }\n");
  CHECK(contains(tac, "rd"));
}

// Each program runs in both pipelines and in the TAC interpreter.
void check_runs(const std::string& src, std::int64_t expected) {
  CHECK(both_paths(src) == PipelineReturns{expected, expected});
  const TacOutcome tac = tac_main(src);
  REQUIRE_MESSAGE(!tac.error, tac.error->message);
  CHECK(tac.value == expected);
}

TEST_CASE("struct_return: structs and unions of 1 and 2 bytes") {
  check_runs(
      "struct s1 { unsigned char a; };\n"
      "struct s2 { unsigned char a; signed char b; };\n"
      "struct s3 { int a; };\n"
      "union u2 { int a; unsigned char b; };\n"
      "struct s1 f1(unsigned char x) { struct s1 r = {x + 1}; return r; }\n"
      "struct s2 f2(unsigned char x) { return (struct s2){x * 2, -3}; }\n"
      "struct s3 f3(int x) { struct s3 r; r.a = x * 300; return r; }\n"
      "union u2 fu(int x) { union u2 r; r.a = x; return r; }\n"
      "int main(void) {\n"
      "    struct s2 b = f2(5);\n"
      "    union u2 u = fu(0x1234);\n"
      "    return f1(6).a + b.a + b.b + f3(2).a + u.b - 0x34 + (u.a == 0x1234);\n"
      "}\n",
      7 + 10 - 3 + 600 + 1);
}

TEST_CASE("struct_return: a call through a pointer of a 2-byte struct") {
  check_runs(
      "struct s2 { unsigned char a, b; };\n"
      "struct s2 f(unsigned char x) { return (struct s2){x, x + 1}; }\n"
      "struct s2 (*fp)(unsigned char) = f;\n"
      "int main(void) { struct s2 r = fp(20); return r.a * 100 + r.b; }\n",
      2021);
}

TEST_CASE("struct_return: the reproducer's probe") {
  check_runs(kCell +
                 "uint8_t use(uint8_t col) {\n"
                 "    struct cell c = probe(col, 3);\n"
                 "    return c.open ? c.code : 0;\n"
                 "}\n"
                 "int main(void) {\n"
                 "    cells[3][4] = 0x70;\n"
                 "    cells[3][5] = 0x10;\n"
                 "    return use(4) + use(5) + use(40) + probe(50, 2).code;\n"
                 "}\n",
             0x70 + 0x60);
}

}  // namespace
}  // namespace c6502::suite
