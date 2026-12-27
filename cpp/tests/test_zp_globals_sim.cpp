// Zero-page globals (`[[c6502::zeropage]]`, src/passes/zp_globals.h)
// are initialized and aliased right in both pipelines, busy globals
// promoted under `-O` keep their values, and linked units share
// zero-page objects, including a promoted object that doesn't fit and
// goes back.
#include <cstdint>
#include <string>
#include <tuple>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

// A pointer and a counter used in a loop, a constant, an array, and a
// variable read once.
const std::string kPromote = R"c(#include <stdint.h>
uint8_t buf[8] = {1, 2, 3, 4, 5, 6, 7, 8};
uint8_t *p = buf;
uint16_t total;
const uint8_t step = 1;
uint8_t once = 9;
int main(void) {
    for (uint8_t i = 0; i < 8; i += step) total += p[i] + buf[i];
    return total + once;
}
)c";
namespace promotion {
// `-O` moves busy scalar globals into zero page.
TEST_CASE("zp_globals: runs") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto got = build_sim(kPromote, optimize).run();
    CHECK(got.return_int() == 2 * 36 + 9);
  }
}

}  // namespace promotion

namespace sim_runs {
void both(const auto& src, const auto& want) {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto got = build_sim(src, optimize).run().return_int();
    CHECK(got == want);
  }
}

TEST_CASE("zp_globals: initial values") {
  std::string src = R"c(struct s { unsigned char a; unsigned int b; };
unsigned char tab [[c6502::zeropage]][3] = {7, 8, 9};
struct s st [[c6502::zeropage]] = {1, 300};
unsigned long l [[c6502::zeropage]] = 70000;
unsigned char z [[c6502::zeropage]];
unsigned char other = 5;
unsigned char *ptr [[c6502::zeropage]] = &other;
int main(void) {
    if (tab[0] + tab[1] + tab[2] != 24) return 1;
    if (st.a != 1 || st.b != 300) return 2;
    if (l != 70000) return 3;
    if (z != 0) return 4;
    if (*ptr != 5) return 5;
    return 0;
}
)c";
  both(src, 0);
}

TEST_CASE("zp_globals: write through pointer to zp global") {
  // `n` is written through a pointer, so a cached copy of it
  // can't be reused across the store.
  std::string src = R"c(unsigned char n [[c6502::zeropage(0xA0)]] = 1;
unsigned char *p [[c6502::zeropage]];
int main(void) {
    unsigned char before = n;
    p = &n;
    *p = 5;
    return before * 10 + n;
}
)c";
  both(src, 15);
}

TEST_CASE("zp_globals: pointer global walks buffer") {
  std::string src = R"c(unsigned char buf[6] = {1, 2, 3, 4, 5, 6};
unsigned char *p [[c6502::zeropage(0xBA)]];
unsigned char sum [[c6502::zeropage]];
void add(unsigned char k) { sum += p[k]; }
int main(void) {
    p = buf;
    for (unsigned char i = 0; i < 6; i++) add(i);
    p = buf + 3;
    add(0);
    return sum;
}
)c";
  both(src, 21 + 4);
}

TEST_CASE("zp_globals: block static counter") {
  std::string src = R"c(unsigned char tick(void) {
    static unsigned char c [[c6502::zeropage]] = 10;
    return ++c;
}
int main(void) { tick(); tick(); return tick(); }
)c";
  both(src, 13);
}

TEST_CASE("zp_globals: global in pool range survives calls") {
  // The global sits where a function's locals would otherwise
  // go, and keeps its value across calls that use locals.
  std::string src = R"c(unsigned int keep [[c6502::zeropage(0x80)]] = 0;
unsigned int f(unsigned int a) {
    unsigned int x = a * 5, y = a + 7;
    return x ^ y;
}
int main(void) {
    keep = 1234;
    unsigned int r = f(3) + f(4);
    return keep - 1234 + (r == ((15u ^ 10u) + (20u ^ 11u)));
}
)c";
  both(src, 1);
}

}  // namespace sim_runs

const std::string kHeader = R"c(#include <stdint.h>
extern uint8_t *src [[c6502::zeropage]];
extern uint8_t total [[c6502::zeropage]];
extern uint16_t big [[c6502::zeropage(0x90)]];
uint8_t sum(uint8_t n);
)c";
// Defines `src`, `total`, and `big`, and calls `sum`.
const auto kUnitA = kHeader + R"c(uint8_t *src [[c6502::zeropage]];
uint8_t total [[c6502::zeropage]] = 5;
uint16_t big [[c6502::zeropage(0x90)]] = 1000;
uint8_t buf[4] = {1, 2, 3, 4};
int main(void) { src = buf; return sum(4) + big; }
)c";
// Defines `count`, which it places at $26 on its own, where unit A
// puts `src`, since `count` comes before the externs; and reads and
// writes A's objects.
const auto kUnitB = "unsigned char count [[c6502::zeropage]] = 2;\n" + kHeader + R"c(
uint8_t sum(uint8_t n) {
    for (uint8_t i = 0; i < n; i++) total += src[i] * count;
    big += total;
    return total;
}
)c";
namespace linking {

std::int64_t link_and_run(const std::vector<std::string>& sources) {
  TempDir tmp;
  std::vector<std::string> paths;
  for (std::size_t k = 0; k < sources.size(); ++k) {
    const std::string path = tmp.file(cat("u", k, ".o"));
    CHECK(compile_object(sources[k], path) == 0);
    paths.push_back(path);
  }
  const std::string out = tmp.file("out");
  const auto o = link(paths, out);
  REQUIRE_MESSAGE(o.status == 0, o.err());
  return build_linked_sim(out).run().return_int();
}

TEST_CASE("zp_globals: a linked program runs") {
  // total = 5 + (1+2+3+4) * 2 = 25, big = 1000 + 25.
  CHECK(link_and_run({kUnitA, kUnitB}) == 25 + 1025);
}

TEST_CASE("zp_globals: a unit indexes through an extern zero-page pointer in place") {
  // Under -O, unit B has a provisional address for `src`, which unit A
  // defines, so it reads `src[i]` with `(src),Y` and copies nothing into
  // DPTR. The linker gives `src` its address.
  const std::string text = codegen(kUnitB, true);
  CHECK(contains(text, "(src),Y"));
  CHECK_FALSE(contains(text, "DPTR)"));
  CHECK_FALSE(contains(text, "src\tEQU"));
}

// `-O` moves each pointer below into zero page, where the linker's own
// `__zp_init` sets it to the address of an object or a function that only
// the pointer's unit can name.
TEST_CASE("zp_globals: a pointer starts with the address of an internal object") {
  sim_runs::both(R"c(static int x[3] = {5, 6, 7};
int *p = x + 1;
char *s = "abc";
int *lit = (int[2]){8, 9};
int main(void) {
    p++;
    s++;
    lit++;
    return *p * 1000 + *lit * 100 + (*s == 'b');
}
)c",
       7901);
}

TEST_CASE("zp_globals: a pointer starts with the address of a static function") {
  sim_runs::both(R"c(static void f(void) {}
void (*fp)(void) = f;
int main(void) {
    int same = fp == f;
    fp = 0;
    return same * 2 + (fp == 0);
}
)c",
       3);
}

const std::string kStaticX = R"c(static int x[2] = {5, 6};
int *p = x;
char *s = "abc";
int other(void);
int main(void) {
    p++;
    s++;
    return *p * 1000 + *s + other();
}
)c";

TEST_CASE("zp_globals: a pointer to a static object beside another unit's object of its name") {
  // The two units also share the names of their string literals.
  CHECK(link_and_run({kStaticX, R"c(int x[2] = {70, 80};
char *t = "xyz";
int other(void) { t++; return x[1] + *t; }
)c"}) == 6000 + 'b' + 80 + 'y');
  CHECK(link_and_run({kStaticX, R"c(static int x[2] = {70, 80};
int *q = x;
char *t = "xyz";
int other(void) { q++; t++; return *q + *t; }
)c"}) == 6000 + 'b' + 80 + 'y');
}

TEST_CASE("zp_globals: a pointer to another unit's object beside a static object of its name") {
  TempDir tmp;
  const std::string a = tmp.file("a.o");
  const std::string b = tmp.file("b.o");
  REQUIRE(compile_object(kStaticX, a) == 0);
  REQUIRE(compile_object(R"c(extern int x[2];
int *q = x;
int other(void) { q++; return *q; }
)c",
                         b) == 0);
  const auto o = link({a, b}, tmp.file("out"));
  CHECK(o.status != 0);
  CHECK(contains(o.err(), "undefined symbol `x`"));
}

// Unit A leaves 4 bytes below $80; unit B promotes three busy
// 2-byte counters, so one goes back in the data segment.
const std::string kFull = R"c(#include <stdint.h>
uint8_t fill [[c6502::zeropage]][86];
uint16_t count(void);
int main(void) { fill[85] = 3; return count() + fill[85]; }
)c";
const std::string kCounters = R"c(#include <stdint.h>
uint16_t a = 1, b = 2, c = 3;
uint16_t count(void) {
    for (uint8_t i = 0; i < 10; i++) { a += 1; b += a; c += b; }
    return a + b + c;
}
)c";
TEST_CASE("zp_globals: promoted object that doesnt fit runs") {
  std::int64_t a = 1;
  std::int64_t b = 2;
  std::int64_t c = 3;
  for (int k = 0; k < 10; ++k) {
    a += 1;
    b += a;
    c += b;
  }
  CHECK(link_and_run({kFull, kCounters}) == ((a + b + c + 3) & 0xFFFF));
}

// `copy4` copies four zero-page objects that its unit places at
// consecutive addresses. The linker places objects without a declared
// address in the order the units first name them, so in the linked
// program they can be apart, and a loop over `p,X` would read the wrong
// bytes.
const std::string kCopy4 = R"c(
uint8_t buf[4];
void copy4(void) { buf[0] = p; buf[1] = r; buf[2] = t; buf[3] = u; }
)c";
const std::string kCopy4Main = R"c(#include <stdint.h>
uint8_t q [[c6502::zeropage]] = 1;
uint8_t s [[c6502::zeropage]] = 2;
extern uint8_t buf[4];
void copy4(void);
int main(void) {
    copy4();
    return buf[0] + 3 * buf[1] + 7 * buf[2] + 11 * buf[3] + q + s;
}
)c";
constexpr std::int64_t kCopy4Result = 10 + 3 * 20 + 7 * 30 + 11 * 40 + 1 + 2;

TEST_CASE("zp_globals: a unit copies its own zero-page objects, which the linker moves apart") {
  // The first unit names `r`, so the linker places `r` before `p`.
  const std::string main = R"c(#include <stdint.h>
extern uint8_t r [[c6502::zeropage]];
)c" + kCopy4Main.substr(kCopy4Main.find('\n') + 1);
  const std::string own = R"c(#include <stdint.h>
uint8_t p [[c6502::zeropage]] = 10;
uint8_t r [[c6502::zeropage]] = 20;
uint8_t t [[c6502::zeropage]] = 30;
uint8_t u [[c6502::zeropage]] = 40;
)c" + kCopy4;
  CHECK(link_and_run({main, own}) == kCopy4Result);
}

TEST_CASE("zp_globals: a unit copies extern zero-page objects, which the linker places apart") {
  const std::string defs = R"c(#include <stdint.h>
uint8_t p [[c6502::zeropage]] = 10;
uint8_t q [[c6502::zeropage]] = 1;
uint8_t r [[c6502::zeropage]] = 20;
uint8_t s [[c6502::zeropage]] = 2;
uint8_t t [[c6502::zeropage]] = 30;
uint8_t u [[c6502::zeropage]] = 40;
)c" + kCopy4Main.substr(kCopy4Main.find("extern uint8_t buf"));
  const std::string ext = R"c(#include <stdint.h>
extern uint8_t p [[c6502::zeropage]];
extern uint8_t r [[c6502::zeropage]];
extern uint8_t t [[c6502::zeropage]];
extern uint8_t u [[c6502::zeropage]];
)c" + kCopy4;
  CHECK(link_and_run({defs, ext}) == kCopy4Result);
}

TEST_CASE("zp_globals: copies of zero-page objects at their declared addresses still loop") {
  const std::string pinned = R"c(#include <stdint.h>
uint8_t p [[c6502::zeropage(0x30)]] = 10;
uint8_t r [[c6502::zeropage(0x31)]] = 20;
uint8_t t [[c6502::zeropage(0x32)]] = 30;
uint8_t u [[c6502::zeropage(0x33)]] = 40;
)c" + kCopy4;
  CHECK(contains(codegen(pinned, true), " p,X\n"));
  CHECK(link_and_run({kCopy4Main, pinned}) == kCopy4Result);
}

}  // namespace linking

}  // namespace
}  // namespace c6502::suite
