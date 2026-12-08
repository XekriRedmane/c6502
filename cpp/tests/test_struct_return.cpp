// Tests of a function that returns a struct or union. They check that
// one of 1 to 3 bytes comes back in A, X, and Y with no hidden pointer,
// the code of the callee and the caller, what the compiler rejects, and
// the runs of programs that return structs and unions of each size in
// both pipelines.
#include <algorithm>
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

TEST_CASE("struct_return: the callee loads a 3-byte struct into A, X, and Y") {
  const std::string asm_text = codegen(
      "struct p { unsigned char a, b, c; };\n"
      "struct p g;\n"
      "struct p f(void) { return g; }\n"
      "unsigned char h(void) { struct p r = f(); return r.a + r.b + r.c; }\n",
      true);
  CHECK(function_body(asm_text, "f") ==
        std::vector<std::string>{"LDA g", "LDX g+1", "LDY g+2", "RTS"});
  const std::vector<std::string> h = function_body(asm_text, "h");
  CHECK(std::none_of(h.begin(), h.end(),
                     [](const std::string& line) { return contains(line, "PHA"); }));
}

TEST_CASE("struct_return: a 3-byte struct has no hidden pointer") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    Options o;
    o.optimize = optimize;
    const std::string tac =
        run_source(Stage::kTac,
                   "struct p { unsigned char a, b, c; };\n"
                   "struct p f(unsigned char x) { return (struct p){x, x, x}; }\n"
                   "unsigned char h(void) { return f(3).c; }\n",
                   o);
    CHECK_FALSE(contains(tac, ".sret"));
  }
}

TEST_CASE("struct_return: preserves_y on a routine returning a 3-byte struct is rejected") {
  const Error e = compile_error(
      Stage::kTac,
      "struct p { unsigned char a, b, c; };\n"
      "[[c6502::address(0xFD0C), c6502::preserves_y]] struct p rd(void);\n");
  CHECK(is_a(e.type, "TypeCheckError"));
  CHECK_MESSAGE(contains(e.message, "comes back in Y"), e.message);
}

TEST_CASE("struct_return: structs and unions of 3 bytes") {
  // `deep` recurses, so it keeps the soft stack, whose epilogue keeps Y
  // across the frame's teardown, and `fp` calls through a pointer.
  check_runs(
      "struct c3 { unsigned char a; int b; };\n"
      "struct t3 { unsigned char x, y, z; };\n"
      "union u3 { struct t3 s; unsigned char b[3]; };\n"
      "struct c3 make(unsigned char i) { return (struct c3){i + 1, i * 300}; }\n"
      "union u3 mix(unsigned char i) {\n"
      "    union u3 r;\n"
      "    r.b[0] = i; r.b[1] = i + 1; r.b[2] = i + 2;\n"
      "    return r;\n"
      "}\n"
      "struct c3 deep(unsigned char n) {\n"
      "    if (n == 0) return make(4);\n"
      "    struct c3 r = deep(n - 1);\n"
      "    r.b += n;\n"
      "    return r;\n"
      "}\n"
      "struct c3 (*fp)(unsigned char) = make;\n"
      "int main(void) {\n"
      "    struct c3 m = make(2);\n"
      "    union u3 u = mix(10);\n"
      "    struct c3 d = deep(3);\n"
      "    struct c3 p = fp(1);\n"
      "    return m.a + m.b + u.s.x + u.s.z + d.a + d.b + p.a * 1000 + p.b;\n"
      "}\n",
      3 + 600 + 10 + 12 + 5 + 1200 + 6 + 2000 + 300);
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

TEST_CASE("struct_return: a function returning a wide struct and its caller get zp_abi") {
  // The hidden pointer to the result arrives in A and X, as a leading
  // pointer parameter does, and the caller's temporary is in its zero
  // page, so the address is a pair of immediates.
  const std::string asm_text = codegen(
      "struct big { unsigned char a; unsigned int b; unsigned char c; };\n"
      "unsigned char tab[16];\n"
      "struct big make(unsigned char i) {\n"
      "    struct big r;\n"
      "    r.a = tab[i];\n"
      "    r.b = tab[i + 1] * 3u;\n"
      "    r.c = i;\n"
      "    return r;\n"
      "}\n"
      "unsigned char use(unsigned char i) { struct big x = make(i); return x.a + x.c; }\n",
      true);
  for (const char* fn : {"make", "use"}) {
    INFO(fn);
    for (const std::string& line : function_body(asm_text, fn)) {
      CHECK_FALSE(contains(line, "SSP"));
      CHECK_FALSE(contains(line, "FP"));
    }
  }
  const std::vector<std::string> use = function_body(asm_text, "use");
  CHECK(std::any_of(use.begin(), use.end(), [](const std::string& line) {
    return line.rfind("LDA #<__local_use__", 0) == 0;
  }));
}

TEST_CASE("struct_return: each return writes through the hidden pointer itself") {
  // The pointer holds the address of the caller's temporary, which the
  // stores can't overlap, so no return copies it into DPTR first.
  const std::string asm_text = codegen(
      "struct cell { unsigned char code, slot, kind; _Bool open; };\n"
      "unsigned char map[64];\n"
      "struct cell at(unsigned char i) {\n"
      "    struct cell c = {0x60, 0, 0, 0};\n"
      "    if (i >= 64) return c;\n"
      "    c.code = map[i];\n"
      "    c.open = c.code >= 0x60;\n"
      "    return c;\n"
      "}\n"
      "unsigned char use(unsigned char i) { return at(i).open; }\n",
      true);
  for (const std::string& line : function_body(asm_text, "at")) {
    CHECK_FALSE(contains(line, "DPTR"));
  }
}

TEST_CASE("struct_return: the hidden pointer takes position 0 in the slot names") {
  // With a parameter that names a register, the pointer gets bytes of
  // its own, named after position 0. The unnamed second parameter is
  // then named by position 2, since `k` takes position 1.
  const std::string asm_text = codegen(
      "struct big { long a; unsigned char b; };\n"
      "struct big make(unsigned char k [[c6502::in_y]], unsigned char);\n"
      "unsigned char use(void) { return make(3, 4).b; }\n",
      true);
  CHECK(contains(asm_text, "__zpabi_make__0_0"));
  CHECK(contains(asm_text, "__zpabi_make__0_1"));
  CHECK(contains(asm_text, "__zpabi_make__2"));
}

TEST_CASE("struct_return: a zp_abi routine with an address can't return a wide struct") {
  const Error e = compile_error(Stage::kCodegen,
                                "struct big { long a; unsigned char b; };\n"
                                "[[c6502::zp_abi, c6502::address(0x6000)]] struct big rd(void);\n"
                                "int main(void) { return rd().b; }\n",
                                Options{});
  CHECK_MESSAGE(contains(e.message, "hidden pointer"), e.message);
}

TEST_CASE("struct_return: wide structs, a recursive caller, and a call through a pointer") {
  check_runs(
      "struct big { unsigned char a; unsigned int b; unsigned char c; };\n"
      "struct s5 { long a; unsigned char b; int c; };\n"
      "unsigned char tab[16];\n"
      "struct big make(unsigned char i, unsigned char j) {\n"
      "    struct big r;\n"
      "    r.a = tab[i];\n"
      "    r.b = tab[j] * 3u;\n"
      "    r.c = i ^ j;\n"
      "    return r;\n"
      "}\n"
      "struct s5 five(int x) { return (struct s5){x * 1000L, 7, -x}; }\n"
      "struct s5 (*fp)(int) = five;\n"
      "int depth(int n) { return n == 0 ? make(1, 2).a : depth(n - 1) + five(n).b; }\n"
      "int main(void) {\n"
      "    for (unsigned char i = 0; i < 16; i++) tab[i] = i * 7;\n"
      "    struct big x = make(5, 2);\n"
      "    struct big y = make(3, 5);\n"
      "    struct s5 f = fp(3);\n"
      "    return x.a + y.c + x.b + (int)(f.a / 1000) + f.b + f.c + depth(2);\n"
      "}\n",
      35 + (3 ^ 5) + 42 + 3 + 7 - 3 + 7 + 14);
}

// `d` makes the struct 4 bytes, so that it comes back through the
// hidden pointer.
const std::string kPermute =
    "struct s { unsigned char a, b, c, d; };\n"
    "struct s rot(struct s v) { return (struct s){v.c, v.a, v.b}; }\n";

TEST_CASE("struct_return: s = f(s) writes s while the callee reads its own copy") {
  // `s` is passed by value and is also where the result goes, so the
  // callee writes `s` through the hidden pointer while it reads its
  // parameter, which holds a copy of `s` made before the call.
  check_runs(kPermute +
                 "int main(void) {\n"
                 "    struct s v = {1, 2, 3};\n"
                 "    v = rot(v);\n"
                 "    v = rot(v);\n"
                 "    return v.a * 100 + v.b * 10 + v.c;\n"
                 "}\n",
             231);
}

TEST_CASE("struct_return: a member stored before the call is replaced by the result") {
  // The call writes `v` through the hidden pointer, so the 7 stored in
  // `v.a` before it can't be read back after it.
  check_runs(kPermute +
                 "int main(void) {\n"
                 "    struct s v;\n"
                 "    v.a = 7;\n"
                 "    v.b = 8;\n"
                 "    unsigned char t = v.a;\n"
                 "    v = rot((struct s){t, t + 1, t + 2});\n"
                 "    return v.a * 100 + v.b * 10 + v.c + t * 1000;\n"
                 "}\n",
             7000 + 900 + 70 + 8);
}

TEST_CASE("struct_return: the result goes straight into a local whose address isn't taken") {
  const std::string asm_text = codegen(kPermute +
                                           "unsigned char use(struct s v) {\n"
                                           "    struct s r = rot(v);\n"
                                           "    return r.a + r.c;\n"
                                           "}\n",
                                       true);
  const std::vector<std::string> use = function_body(asm_text, "use");
  CHECK(std::none_of(use.begin(), use.end(),
                     [](const std::string& line) { return contains(line, "addr_%"); }));
}

TEST_CASE("struct_return: a local whose address is taken still gets the temporary") {
  // `g` may keep the pointer in `keep`, so `rot` could read `r` through
  // it while it writes the result there.
  const std::string asm_text = codegen(kPermute +
                                           "struct s *keep;\n"
                                           "void g(struct s *p);\n"
                                           "unsigned char use(struct s v) {\n"
                                           "    struct s r;\n"
                                           "    g(&r);\n"
                                           "    r = rot(v);\n"
                                           "    return r.a + keep->c;\n"
                                           "}\n",
                                       true);
  const std::vector<std::string> use = function_body(asm_text, "use");
  CHECK(std::any_of(use.begin(), use.end(),
                    [](const std::string& line) { return contains(line, "addr_%"); }));
}

// `kind` makes the struct 4 bytes, so that it comes back through the
// hidden pointer.
const std::string kProbe =
    "struct cell { unsigned char code, slot, kind; _Bool open; };\n"
    "unsigned char map[16];\n"
    "unsigned char px;\n"
    "struct cell at(unsigned char i) {\n"
    "    if (i >= 16) return (struct cell){.code = 0x60};\n"
    "    unsigned char code = map[i];\n"
    "    if (code < 0x40) return (struct cell){.code = code};\n"
    "    return (struct cell){.code = code, .open = true};\n"
    "}\n"
    "struct cell probe(unsigned char i) {\n"
    "    struct cell c = at(i);\n"
    "    if (c.open && i == px) return (struct cell){.code = 0x2F};\n"
    "    return c;\n"
    "}\n";

TEST_CASE("struct_return: a returned local lives in the caller's storage") {
  // `probe` hands its own hidden pointer to `at`, reads `c.open`
  // through it, and copies nothing at `return c`.
  const std::string asm_text = codegen(kProbe, true);
  const std::vector<std::string> probe = function_body(asm_text, "probe");
  CHECK(std::none_of(probe.begin(), probe.end(), [](const std::string& line) {
    return line.rfind("LDA #<", 0) == 0 || line.rfind("LDX #>", 0) == 0;
  }));
  CHECK(std::count_if(probe.begin(), probe.end(), [](const std::string& line) {
          return line.rfind("STA (", 0) == 0;
        }) == 4);
  check_runs(kProbe +
                 "int main(void) {\n"
                 "    map[3] = 0x50; map[4] = 0x10; px = 3;\n"
                 "    struct cell a = probe(3), b = probe(4), c = probe(20);\n"
                 "    map[3] = 0x45; px = 9;\n"
                 "    struct cell d = probe(3);\n"
                 "    return a.code + b.code + c.code + d.code + d.open * 1000 + a.open * 2000;\n"
                 "}\n",
             0x2F + 0x10 + 0x60 + 0x45 + 1000);
}

TEST_CASE("struct_return: a returned local that is also the argument") {
  // `main` passes the address of `v` itself to `twice` and to `step`,
  // and `twice` passes the address of its own `r` to `step` for
  // `r = step(r)`, so each callee writes the result into the storage
  // that its parameter `p` was copied from.
  check_runs(
      "struct s { unsigned char a, b, c, d; };\n"
      "struct s step(struct s p) {\n"
      "    struct s r;\n"
      "    r.a = p.b + p.c;\n"
      "    r.b = p.a + p.c;\n"
      "    r.c = p.a + p.b;\n"
      "    return r;\n"
      "}\n"
      "struct s twice(struct s p) {\n"
      "    struct s r = step(p);\n"
      "    r = step(r);\n"
      "    return r;\n"
      "}\n"
      "int main(void) {\n"
      "    struct s v = {1, 2, 3};\n"
      "    v = twice(v);\n"
      "    v = step(v);\n"
      "    return v.a * 1000 + v.b * 10 + v.c;\n"
      "}\n",
      // `twice` gives {5, 4, 3} and then {7, 8, 9}, and `step` gives
      // {17, 16, 15}.
      17000 + 160 + 15);
}

}  // namespace
}  // namespace c6502::suite
