// Tests of C23's `alignas` (§6.7.6) and `alignof` (§6.5.4.4) that run
// no simulator: the values `alignof` gives, the layouts of structs and
// unions with aligned members against clang's, the rules for where an
// alignment specifier goes and what it may give, and each message.
#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "compile_case.h"
#include "doctest.h"

namespace {

namespace suite = c6502::suite;

// Returns the message of the error that rejects `source` in the
// pipeline `pipeline`.
std::string message(const std::string& source, suite::Pipeline pipeline) {
  suite::Options options;
  options.optimize = suite::optimized(pipeline);
  return suite::compile_error(suite::Stage::kCodegen, source, options).message;
}

// Checks that `source` compiles in both pipelines.
void compiles(const std::string& source) {
  for (const suite::Pipeline pipeline : suite::kBothPipelines) {
    INFO(pipeline);
    suite::Options options;
    options.optimize = suite::optimized(pipeline);
    const suite::Compiled c = suite::compile(suite::Stage::kCodegen, source, options);
    CHECK_MESSAGE(!c.error.has_value(), (c.error ? c.error->message : ""));
  }
}

// Checks that `source` fails in both pipelines with `expected`.
void rejects(const std::string& source, const std::string& expected) {
  for (const suite::Pipeline pipeline : suite::kBothPipelines) {
    INFO(pipeline);
    CHECK(message(source, pipeline) == expected);
  }
}

}  // namespace

TEST_CASE("alignas: alignof gives 1 for every type without a specifier") {
  // cppreference's _Alignof example, with its printf calls made checks
  // and the 6502's values. Every type c6502 has is aligned to 1 byte,
  // max_align_t included.
  const auto value = suite::run_program(R"(#include <stdalign.h>
#include <stddef.h>
static_assert(alignof(char) == 1);
static_assert(alignof(max_align_t) == 1);
static_assert(alignof(float[10]) == 1);
static_assert(_Alignof(long long) == 1 && alignof(double) == 1 && alignof(int *) == 1);
static_assert(alignof(_BitInt(24)) == 1 && alignof(const volatile int) == 1);
struct plain { char c; int n; };
static_assert(alignof(struct plain) == 1 && sizeof(struct plain) == 3);
static_assert(alignof(char) - 2 > 0);
int main(void) {
    return (int)alignof(int (*)[3]) - 1;
}
)");
  REQUIRE(value.has_value());
  CHECK(static_cast<long long>(*value) == 0);
}

TEST_CASE("alignas: aligned members lay out as clang lays them out") {
  // The sizes, alignments, and offsets are those clang -std=c23 gives
  // the same types on x86-64, where char is also aligned to 1 byte.
  const auto value = suite::run_program(R"(#include <stddef.h>
struct a1 { char x; alignas(4) char y; };
struct a2 { char x; alignas(2) char y[3]; char z; };
struct a3 { alignas(8) char x; char y; };
struct a4 { char x; struct a1 inner; char z; };
struct a5 { char x[5]; alignas(16) char y; alignas(4) char z; };
struct a6 { char x; alignas(2) alignas(8) char y; };
struct a7 { struct a3 m[2]; char t; };
struct a8 { char c; alignas(128) char cacheline[128]; };
struct a9 { alignas(16) unsigned char sse_data[16]; };
struct a10 { char x; alignas(0) char y; alignas(1) char z; };
union u1 { char c; alignas(8) char d; };
union u2 { char c[9]; alignas(4) char d; };
struct a11 { char x; union u1 u; char y; };
struct a12 { char x; alignas(32) char y[33]; };
struct a13 { char x; alignas(struct a1) char y; };
#define ROW(T, M, S, A, O) \
    static_assert(sizeof(T) == S && alignof(T) == A && offsetof(T, M) == O)
ROW(struct a1, y, 8, 4, 4);
ROW(struct a2, y, 6, 2, 2);
ROW(struct a2, z, 6, 2, 5);
ROW(struct a3, y, 8, 8, 1);
ROW(struct a4, inner, 16, 4, 4);
ROW(struct a4, z, 16, 4, 12);
ROW(struct a5, y, 32, 16, 16);
ROW(struct a5, z, 32, 16, 20);
ROW(struct a6, y, 16, 8, 8);
ROW(struct a7, t, 24, 8, 16);
ROW(struct a8, cacheline, 256, 128, 128);
ROW(struct a9, sse_data, 16, 16, 0);
ROW(struct a10, z, 3, 1, 2);
ROW(union u1, d, 8, 8, 0);
ROW(union u2, d, 12, 4, 0);
ROW(struct a11, u, 24, 8, 8);
ROW(struct a11, y, 24, 8, 16);
ROW(struct a12, y, 96, 32, 32);
ROW(struct a13, y, 8, 4, 4);
int main(void) { return 0; }
)");
  REQUIRE(value.has_value());
  CHECK(static_cast<long long>(*value) == 0);
}

TEST_CASE("alignas: cppreference's _Alignas example") {
  // With its printf calls made checks. `d` is static, since the
  // simulator's stack has too few addresses that are a multiple of 2048.
  const auto value = suite::run_program(R"(#include <stdalign.h>
struct sse_t { alignas(16) float sse_data[4]; };
struct data { char x; alignas(128) char cacheline[128]; };
int main(void) {
    if (sizeof(struct data) != 256) return 1;
    if (alignof(struct sse_t) != 16) return 2;
    alignas(2048) struct data d;
    if ((unsigned)&d % 2048) return 3;
    return 0;
}
)");
  REQUIRE(value.has_value());
  CHECK(static_cast<long long>(*value) == 0);
}

TEST_CASE("alignas: <stdalign.h> defines nothing") {
  // C23 §7.15 gives the header no content, and C11's macros
  // `__alignas_is_defined` and `__alignof_is_defined` are gone.
  compiles(R"(#include <stdalign.h>
#if defined(alignas) || defined(alignof) || defined(__alignas_is_defined) || defined(__alignof_is_defined)
#error
#endif
alignas(4) char a;
_Alignas(2) char b;
int n = alignof(int) + _Alignof(char);
)");
}

TEST_CASE("alignas: a keyword can name an attribute or its prefix") {
  // C23 §6.4.1p2 reserves the keywords everywhere but in an attribute
  // token, and c6502 ignores an attribute of a prefix other than its own.
  compiles(R"([[foo::alignas]] char a;
[[alignas::foo]] char b;
[[foo::const, static_assert::_Alignof]] int c;
[[int::int]] [[const]] int d;
int main(void) { [[foo::return]] int e = 0; return e; }
)");
}

TEST_CASE("alignas: the specifiers c6502 takes") {
  compiles("alignas(256) unsigned char table[256];\n");
  compiles("alignas(32768) char big;\n");
  compiles("alignas(0) char a;\n");
  compiles("alignas(int) char a;\n");
  compiles("alignas(2) alignas(8) alignas(4) char a;\nstatic_assert(1);\n");
  compiles("static alignas(16) int s = 3;\n");
  compiles("int f(void) { static alignas(16) int s = 3; return s; }\n");
  compiles("int f(void) { alignas(1) char c = 1; alignas(0) char d = 2; return c + d; }\n");
  compiles("int f(void) { extern alignas(4) char e; return e; }\n");
  compiles("struct w { alignas(4) char c; };\nalignas(8) struct w g;\n");
  compiles("struct w { alignas(4) char c; };\nstruct w *p(struct w *q) { return q; }\n");
  compiles("int f(void) { char *p = (alignas(1) char[2]){1, 2}; return p[0]; }\n");
  compiles("int f(void) { char *p = (alignas(2) char[2]){1, 2}; return p[0]; }\n");
  compiles("int f(void) { alignas(2) char a = 0; return a; }\n");
  compiles("struct s { alignas(2) char c; };\nstruct s f(struct s p) { return p; }\n");
  compiles("int f(void) { for (alignas(16) char i[3] = {0}; i[0] < 3; i[0]++) {} return 0; }\n");
  compiles("[[c6502::zeropage(0x80)]] alignas(16) char z;\n");
  compiles("[[c6502::address(0x2000)]] extern alignas(256) char screen[256];\n");
  compiles("[[c6502::section(\".page\")]] alignas(256) char page[256];\n");
}

TEST_CASE("alignas: a declaration of the same object gives the same alignment") {
  // As clang -std=c23 takes them. The definition's alignment counts,
  // and another declaration may leave its specifier out (§6.7.6p8).
  compiles("int b;\nalignas(4) int b;\n");
  compiles("alignas(4) int c;\nextern int c;\n");
  compiles("alignas(4) int m = 3;\nextern int m;\n");
  compiles("extern alignas(4) int k;\nalignas(4) int k = 3;\n");
  rejects("alignas(4) char a;\nchar a;\n",
          "the definition of 'a' has no alignment specifier, and another declaration gives it "
          "the alignment 4, which C23 §6.7.6p8 makes the definition give too");
  rejects("extern alignas(4) char a;\nchar a = 1;\n",
          "the definition of 'a' has no alignment specifier, and another declaration gives it "
          "the alignment 4, which C23 §6.7.6p8 makes the definition give too");
  rejects("alignas(4) char a = 1;\nextern alignas(2) char a;\n",
          "two declarations of 'a' give it the alignments 4 and 2, and C23 §6.7.6p8 makes "
          "them give the same one");
  rejects("extern alignas(4) char a;\nextern alignas(8) char a;\n",
          "two declarations of 'a' give it the alignments 4 and 8, and C23 §6.7.6p8 makes "
          "them give the same one");
}

TEST_CASE("alignas: an alignment that isn't valid is an error") {
  rejects("alignas(3) char a;\n",
          "`alignas(3)` gives the alignment 3, and an alignment is 0, which has no effect, or a "
          "power of two (C23 §6.2.8p4, §6.7.6p3)");
  rejects("_Alignas(65536) char a;\n",
          "`_Alignas(65536)` gives the alignment 65536, and c6502 takes alignments up to 32768, "
          "the largest that more than one address in the 6502's 64K meets (C23 §6.2.8p3 leaves "
          "the extended alignments to the implementation)");
  rejects("int n;\nalignas(n) char a;\n",
          "the operand of `alignas` must be a type name or an integer constant expression (C23 "
          "§6.7.6p3): 'n' is an object, and c6502 takes an object in an integer constant "
          "expression only in the operand of `sizeof`, or as a `constexpr` object of "
          "arithmetic type");
  rejects("struct w { alignas(4) char c; };\nalignas(2) struct w g;\n",
          "'g' has the alignment specifier 2, which is weaker than the alignment 4 of its type "
          "struct w (C23 §6.7.6p5)");
  rejects("struct w { alignas(4) char c; };\nalignas(2) struct w g[2][3];\n",
          "'g' has the alignment specifier 2, which is weaker than the alignment 4 of its type "
          "struct w[2][3] (C23 §6.7.6p5)");
}

TEST_CASE("alignas: a specifier weaker than the type is an error on an automatic object") {
  const std::string type = "struct w { alignas(4) char c; };\n";
  const auto weaker = [](const std::string& name, const std::string& of = "struct w") {
    return "'" + name + "' has the alignment specifier 2, which is weaker than the alignment 4 of " +
           "its type " + of + " (C23 §6.7.6p5)";
  };
  rejects(type + "int f(void) { alignas(2) struct w l = {}; return l.c; }\n", weaker("l"));
  rejects(type + "int f(void) { alignas(2) struct w l[3] = {}; return l[1].c; }\n",
          weaker("l", "struct w[3]"));
  rejects(type + "int f(void) { for (alignas(2) struct w l = {}; l.c < 3; l.c++) {} return 0; }\n",
          weaker("l"));
  // The second declarator of the clause.
  rejects(type + "int f(void) { for (alignas(2) struct w *p = 0, l = {}; l.c < 3; l.c++) p = &l; "
                 "return 0; }\n",
          weaker("l"));
  rejects(type + "int f(void) { return ((alignas(2) struct w){3}).c; }\n",
          weaker("(compound literal)"));
  rejects(type + "void g(struct w *);\nvoid f(void) { g(&(alignas(2) struct w){3}); }\n",
          weaker("(compound literal)"));
  // An equal or a stricter one is fine, and 0 has no effect.
  for (const char* align : {"0", "4", "8"}) {
    CAPTURE(align);
    const std::string spec = "alignas(" + std::string(align) + ") struct w";
    compiles(type + "int f(void) { " + spec + " l = {}; return l.c; }\n");
    compiles(type + "int f(void) { for (" + spec + " l = {}; l.c < 3; l.c++) {} return 0; }\n");
    compiles(type + "int f(void) { return ((" + spec + "){3}).c; }\n");
  }
}

TEST_CASE("alignas: a specifier where C23 forbids one is an error") {
  rejects("alignas(1) int f(void);\n",
          "`alignas` can't go on function declaration 'f', since an alignment specifier doesn't "
          "go in the declaration of a function (C23 §6.7.6p2)");
  rejects("void f(alignas(2) char c);\n",
          "`alignas` can't go on parameter 'c', since a parameter declaration isn't a "
          "declaration that an alignment specifier goes in (C23 §6.7.6p2)");
  rejects("typedef alignas(2) char T;\n", "`alignas` can't go with `typedef` (C23 §6.7.6p2)");
  rejects("int f(void) { register alignas(1) char a = 0; return a; }\n",
          "`alignas` can't go with `register` (C23 §6.7.6p2)");
  rejects("alignas(2);\n",
          "`alignas` aligns the object or member a declaration declares, and this declaration "
          "declares neither");
  const std::string type_name =
      "`alignas` goes only in a declaration, a member declaration, or a compound literal's type "
      "name (C23 §6.7.6p2), and this type name is none of them";
  rejects("int x = sizeof(alignas(2) int);\n", type_name);
  rejects("int x = (alignas(2) int)3;\n", type_name);
  rejects("int x = alignof(alignas(2) int);\n", type_name);
}

TEST_CASE("alignas: a struct or union of more than 65535 bytes is an error") {
  const std::string limit =
      " bytes, more than SIZE_MAX (65535), the most `sizeof` can give and the most the 6502's "
      "address space holds";
  // The padding that rounds the size up to the alignment passes the limit.
  rejects("struct m { char a; alignas(32768) char b; };\n", "struct m is 65536" + limit);
  rejects("union u { char c[32769]; alignas(32768) char d; };\n", "union u is 65536" + limit);
  // The members alone pass it.
  rejects("struct big { char a[40000]; char b[30000]; };\n", "struct big is 70000" + limit);
  // The parser's fold of `sizeof` reports the size too.
  rejects("struct big { char a[40000]; char b[30000]; };\n"
          "static_assert(sizeof(struct big) == 70000l);\n",
          "struct big is 70000" + limit);
  rejects("struct a { char a[70000]; };\nenum { N = sizeof(struct a) };\n",
          "member 'a' of struct/union 'a': the array type is 70000" + limit);
  compiles("struct m { char a; alignas(16384) char b; char c[32767]; };\n"
           "static_assert(sizeof(struct m) == 49152);\n");
}

TEST_CASE("alignas: alignof of a type it can't measure is an error") {
  rejects("int x = alignof(void);\n",
          "`alignof` can't be applied to an incomplete type, and `void` is one (C23 §6.5.4.4p1)");
  rejects("int x = alignof(int[]);\n",
          "`alignof` can't be applied to an incomplete type, and `int[]` is one (C23 §6.5.4.4p1)");
  rejects(
      "int x = alignof(int[][3]);\n",
      "`alignof` can't be applied to an incomplete type, and `int[][3]` is one (C23 §6.5.4.4p1)");
  rejects("int x = alignof(struct u);\n",
          "`alignof` can't be applied to an incomplete type, and `struct u` is one (C23 "
          "§6.5.4.4p1)");
  rejects("int x = alignof(void(void));\n",
          "`alignof` can't be applied to a function type (C23 §6.5.4.4p1)");
  rejects("int y;\nint x = alignof(y);\n",
          "`alignof` takes a type name in parentheses (C23 §6.5.4.4), and an expression as its "
          "operand is a GNU extension that c6502 doesn't take, so write `alignof(typeof(e))` "
          "for an expression e");
  // cppreference's _Alignof example ends with this line.
  rejects("int x = alignof(struct {char c; int n;});\n",
          "a struct or union definition can't go in a type name, such as that of a cast, "
          "`sizeof`, `alignof`, or `typeof`, because c6502 can't place a definition inside an "
          "expression, so define the type in a declaration of its own first");
}

TEST_CASE("alignas: an object that can't have its alignment is an error") {
  rejects("[[c6502::zeropage]] alignas(4) char a;\n",
          "'a' has the alignment 4, and c6502 doesn't align the zero-page objects the linker "
          "places, so give `[[c6502::zeropage(addr)]]` an address that's a multiple of 4");
  rejects("[[c6502::zeropage(0x81)]] alignas(2) char a;\n",
          "'a' has the alignment 2, and its address $81 isn't a multiple of it");
  rejects("[[c6502::address(0x2001)]] extern alignas(4) char a;\nint main(void) { return a; }\n",
          "'a' has the alignment 4, and its address $2001 isn't a multiple of it");
  rejects(
      "struct w { alignas(4) char c; };\n[[c6502::address(0x2002)]] extern struct w a;\n"
      "int main(void) { return a.c; }\n",
      "'a' has the alignment 4, and its address $2002 isn't a multiple of it");
  // The type is completed after the declaration.
  rejects(
      "[[c6502::address(0x2002)]] extern struct w a;\nstruct w { alignas(4) char c; };\n"
      "int main(void) { return a.c; }\n",
      "'a' has the alignment 4, and its address $2002 isn't a multiple of it");
}

TEST_CASE("alignas: the code that makes an aligned area") {
  // docs/calling_conventions.md gives this code and its cost.
  const auto body = [](const std::string& align, const std::string& use) {
    std::string out;
    for (const std::string& line : suite::function_body(
             suite::codegen("void fill(unsigned char *p);\n"
                            "unsigned char f(unsigned char i) {\n    alignas(" + align +
                                ") unsigned char a[16];\n    " + use + "\n    return a[i];\n}\n",
                            suite::Pipeline::kOptimized),
             "f")) {
      out += line + "\n";
    }
    return out;
  };
  const std::string calls = body("16", "fill(a);");
  CHECK(suite::contains(calls, "SEC\nLDA SSP\nSBC #$0F\nAND #$F0\n"));
  CHECK(suite::count(calls, "STA SSP\n") + suite::count(calls, "STX SSP\n") == 2);
  // The low byte of a page's address is 0, so only its borrow counts.
  const std::string page = body("256", "fill(a);");
  CHECK(suite::contains(page, "LDA SSP\nCMP #$0F\nLDA SSP+1\nSBC #$00\n"));
  CHECK_FALSE(suite::contains(page, "AND"));
  CHECK(suite::contains(body("1024", "fill(a);"), "SBC #$00\nAND #$FC\n"));
  // Nothing else uses the soft stack while a function that calls nothing
  // runs, so SSP keeps its value.
  for (const char* align : {"2", "256", "512"}) {
    const std::string leaf = body(align, "a[i] = 5;");
    CHECK(suite::contains(leaf, "LDA SSP\n"));
    CHECK_FALSE(suite::contains(leaf, "STA SSP"));
    CHECK_FALSE(suite::contains(leaf, "STX SSP"));
  }
}

TEST_CASE("alignas: a function with a frame doesn't save SSP around its aligned area") {
  // Returns how many times `f` reads and writes SSP's low byte.
  const auto uses = [](const std::string& f) {
    std::string body;
    for (const std::string& line : suite::function_body(
             suite::codegen("void fill(unsigned char *p);\nextern unsigned char g;\n" + f,
                            suite::Pipeline::kOptimized),
             "f")) {
      body += line + "\n";
    }
    std::size_t writes = 0;
    for (const char* reg : {"STA", "STX", "STY"}) {
      writes += suite::count(body, std::string(reg) + " SSP\n");
    }
    return std::pair{suite::count(body, "LDA SSP\n"), writes};
  };
  using Uses = std::pair<std::size_t, std::size_t>;
  // The save and the allocation read SSP, and the allocation and the
  // restore write it.
  CHECK(uses("void f(void) { alignas(16) unsigned char a[4] = {g}; fill(a); }\n") == Uses{2, 2});
  // The prologue reads SSP twice and the allocation once, and each of
  // them and the epilogue write it. The saved SSP would be the only
  // value in the frame of the first function.
  const Uses framed{3, 3};
  CHECK(uses("void f(void) { alignas(16) unsigned char a[4] = {g}; fill(a); if (--g) f(); }\n") ==
        framed);
  CHECK(uses("void f(void) { alignas(16) unsigned char a[4] = {g}; unsigned char b[4]; fill(a); "
             "fill(b); if (--g) f(); g = b[1]; }\n") == framed);
  // The call's argument lowers SSP once more.
  CHECK(uses("void f(unsigned char n) { alignas(16) unsigned char a[4] = {n}; fill(a); "
             "if (n) f(n - 1); }\n") == Uses{4, 4});
  // A framed function that calls nothing doesn't lower SSP for the area.
  CHECK(uses("static unsigned char f(unsigned char n) { alignas(16) unsigned char a[4] = {n}; "
             "a[n & 3]++; return a[1]; }\nunsigned char (*p)(unsigned char) = f;\n") == Uses{3, 2});
}

TEST_CASE("alignas: automatic objects that no memory can hold are an error") {
  // The area is above zero page and the hardware stack, at a multiple of
  // the strictest alignment.
  const auto taken = [](const std::string& bytes, const std::string& align) {
    return "the automatic objects of 'f' that have an alignment above 1 take " + bytes +
           " bytes, and the strictest alignment among them is " + align +
           ". No address in the 6502's 64K that is a multiple of it, and above the zero page and "
           "the hardware stack, has that many bytes from it to the end of memory. Make the "
           "objects smaller or their alignments weaker";
  };
  const auto local = [](const std::string& align, const std::string& bytes) {
    return "int f(void) { alignas(" + align + ") char a[" + bytes + "]; a[0] = 1; return a[0]; }\n";
  };
  compiles(local("32768", "32768"));
  rejects(local("32768", "32769"), taken("32769", "32768"));
  compiles(local("2", "65024"));
  rejects(local("2", "65025"), taken("65025", "2"));
  // Two objects that each fit don't fit together.
  rejects("int f(void) {\n"
          "    alignas(16384) char a[30000];\n    alignas(16384) char b[20000];\n"
          "    a[0] = b[0] = 1;\n    return a[0] + b[0];\n}\n",
          taken("52768", "16384"));
}

TEST_CASE("alignas: the operand of sizeof or typeof makes no automatic object") {
  // C23 §6.5.4.4p2 leaves the operand of `sizeof` unevaluated, so its
  // compound literal and its call take no aligned storage.
  compiles(R"(struct s { char c; alignas(4) char a[5]; };
struct s (*fp)(void);
static typeof((struct s){1}) g;
int main(void) {
    typeof((struct s){1}) *p = &g;
    typeof(fp()) *q = &g;
    return sizeof((struct s){1}) - 12 + sizeof(fp()) - 12 + sizeof(sizeof((struct s){1})) - 2 +
           (p != q);
}
)");
}

TEST_CASE("alignas: -O leaves an aligned object in its place and whole") {
  // `warm` moves to zero page and `plain` splits into a table of low
  // bytes and one of high bytes, while their aligned twins stay where
  // the linker aligns them.
  const std::string text = suite::codegen(R"(#include <stdint.h>
alignas(2) uint8_t hot;
uint8_t warm;
alignas(256) const uint16_t wide[4] = {0x1234, 0x5678, 0x9ABC, 0xDEF0};
const uint16_t plain[4] = {0x1234, 0x5678, 0x9ABC, 0xDEF0};
uint16_t f(uint8_t i) {
    for (uint8_t k = 0; k < 10; k++) {
        hot++;
        warm++;
    }
    return wide[i & 3] + plain[i & 3];
}
)",
                                          suite::Pipeline::kOptimized);
  CHECK(suite::contains(text, "; zp warm size=1"));
  CHECK_FALSE(suite::contains(text, "; zp hot "));
  CHECK(suite::contains(text, "; split plain@split table=plain"));
  CHECK_FALSE(suite::contains(text, "wide@split"));
}
