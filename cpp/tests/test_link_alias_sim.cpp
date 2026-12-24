// Programs whose -O code depends on which zero-page slots share a byte,
// compiled to an object and linked, so that the linker places the
// slots anew for the whole program.
#include <cstdint>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim/harness.h"

namespace c6502::suite {

namespace {

// Compiles each of `units` with `-c -O`, links them, and returns what
// the program returns.
std::int64_t run_units(const std::vector<std::string>& units) {
  TempDir tmp;
  std::vector<std::string> objs;
  for (std::size_t k = 0; k < units.size(); ++k) {
    objs.push_back(tmp.file("u" + std::to_string(k) + ".o"));
    REQUIRE(compile_object(units[k], objs.back()) == 0);
  }
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link(objs, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  return sim::build_linked_sim(read_file(exe)).run().return_int();
}

}  // namespace

TEST_CASE("link alias: an owner from another unit keeps its parameter in a share") {
  // The first unit passes f3's a on to f0 and to f1, whose declaration
  // makes b `const`, and puts the three in one set of bytes. f1, in the
  // second unit, calls f0 with another value, which writes those bytes
  // while f1's b is still to be read. f0 is a global function that f1
  // doesn't reach, so f1 stays out of the share.
  CHECK(run_units({R"c(
#include <stdint.h>
volatile uint8_t vv = 9;
uint32_t f1(uint8_t a, const uint32_t b);
uint32_t f0(uint32_t a) { return a + vv; }
uint32_t f3(uint32_t a) {
    uint32_t x = f0(a);
    return x + f1(5, a);
}
int main(void) { return (int)(f3(100) & 0x7FFF); }
)c",
                   R"c(
#include <stdint.h>
uint32_t f0(uint32_t a);
uint32_t f1(uint8_t a, uint32_t b) {
    uint32_t r = f0((uint32_t)a * 3);
    return r + b;
}
)c"}) == 233);
}

TEST_CASE("link alias: a global owner's parameter is live across each of its calls") {
  // The second unit passes f2's b on to f0 and puts the two in one set of
  // bytes. The first unit keeps l in f2's b across the call of f2, on the
  // promise of the `const` declaration, and f2 calls f1, which passes f0
  // another b. f2 has external linkage, so its b counts as live across
  // the call of f1, which can come back to f0, and f2 stays out of the
  // share.
  CHECK(run_units({R"c(
#include <stdint.h>
volatile uint8_t vv = 9;
uint32_t f2(uint8_t a, const uint32_t b);
uint32_t f0(uint8_t a, uint32_t b);
uint32_t f4(uint8_t a) {
    uint32_t l = (uint32_t)a + vv;
    uint32_t r = f2(1, l);
    return r + l;
}
uint32_t f1(uint8_t a) { return f0(a, (uint32_t)a + 1000); }
int main(void) { return (int)(f4(100) & 0x7FFF); }
)c",
                   R"c(
#include <stdint.h>
uint32_t f1(uint8_t a);
uint32_t f0(uint8_t a, uint32_t b) { return a + b; }
uint32_t f2(uint8_t a, uint32_t b) {
    uint32_t x = f0(a, b);
    return x + f1(a);
}
)c"}) == 1221);
}

TEST_CASE("link alias: a function declared inside a body has the convention of one at file scope") {
  // The first unit declares f0 only inside f1. It has to give the call
  // of f0, and so f1 itself, the convention that the second unit gives
  // them from its declarations at file scope.
  CHECK(run_units({R"c(
#include <stdint.h>
uint16_t f1(uint16_t a) {
    extern uint16_t f0(uint16_t a, uint16_t b);
    return f0(a, (uint16_t)(a + 1000));
}
)c",
                   R"c(
#include <stdint.h>
uint16_t f1(uint16_t a);
uint16_t f0(uint16_t a, uint16_t b) { return (uint16_t)(a + b); }
int main(void) { return f1(7); }
)c"}) == 1014);
}

TEST_CASE("link alias: two shares of a unit that meet through another unit") {
  // The first unit puts G2's b in X's bytes, and the second unit puts X's
  // p in G1's, so after the link G2's b and G1's a are in the same bytes.
  // If F kept v in G1's a, the call of G2 would store b's argument over v.
  // The two programs differ in the order of G2's parameters, which
  // decides whether that store comes before the copy of v.
  const std::string x = R"c(
#include <stdint.h>
uint32_t G1(const uint32_t a);
extern volatile uint8_t vv;
uint32_t X(uint32_t p) { uint32_t q = G1(p) + vv; return (q << 3) + p; }
)c";
  const std::string head = R"c(
#include <stdint.h>
volatile uint8_t vv = 9;
uint32_t X(const uint32_t p);
uint32_t G1(uint32_t a) { return a * 3u + vv; }
)c";
  const std::string tail = R"c(
int main(void) { uint32_t r = F(1); r ^= F(2); return (int)((r ^ (r >> 16)) & 0x7FFF); }
)c";
  CHECK(run_units({head + R"c(
uint32_t G2(uint32_t b, uint32_t c) { uint32_t t = X(b); return t ^ c; }
uint32_t F(uint8_t k) {
    uint32_t v = (uint32_t)vv * 1000u + k;
    uint32_t r = G1(v);
    r += G2((uint32_t)vv + 77777u, v);
    return r;
}
)c" + tail,
                   x}) == 0);
  CHECK(run_units({head + R"c(
uint32_t G2(uint32_t c, uint32_t b) { uint32_t t = X(b); return t ^ c; }
uint32_t F(uint8_t k) {
    uint32_t v = (uint32_t)vv * 1000u + k;
    uint32_t r = G1(v);
    r += G2(v, (uint32_t)vv + 77777u);
    return r;
}
)c" + tail,
                   x}) == 0);
  // Here the share that holds v has the owner from the other unit, Y.
  // The first unit puts the static C's b in J's bytes, and the second
  // unit puts Y's p in J's, so C's b would meet v after the link.
  CHECK(run_units({R"c(
#include <stdint.h>
volatile uint8_t vv = 9;
uint32_t Y(const uint32_t p);
static uint32_t H(uint32_t p) { return Y(p) * 3u + vv; }
static uint32_t C(uint32_t b, uint32_t c) { uint32_t t = b * 5u; t ^= c; return t + (t >> 7) + vv; }
uint32_t J(uint32_t q) { return C(q, 7u) + vv; }
uint32_t F(uint8_t k) {
    uint32_t v = (uint32_t)vv * 1000u + k;
    uint32_t r = H(v);
    r += C((uint32_t)vv + 77777u, v);
    return r;
}
)c" + tail,
                   R"c(
#include <stdint.h>
uint32_t J(const uint32_t q);
extern volatile uint8_t vv;
uint32_t Y(uint32_t p) { return J(p) + vv; }
)c"}) == 30);
}

TEST_CASE("link alias: a callee's argument bytes across a call of another function") {
  // main passes g16 to f as c twice, with a call of mix between. f and
  // mix never run at once, so the linker may give mix's v the bytes of
  // f's c. The second call then has to store c again, whatever bytes
  // the unit's own plan gave the two.
  const std::string source = R"c(
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
static uint16_t h;
static uint16_t f(int16_t a, uint8_t b, uint8_t *p, uint32_t c) {
    return (uint16_t)((uint16_t)a + b + p[1] + (uint16_t)c + (uint16_t)g32);
}
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix(f(g8, (uint8_t)g16, &arr[4], g16));
    mix(f((int16_t)(g8 | 0x8000u), 0, &arr[3], g16));
    return h & 0x7FFF;
}
)c";
  TempDir tmp;
  const std::string obj = tmp.file("u.o");
  REQUIRE(compile_object(source, obj) == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link({obj}, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  CHECK(sim::build_linked_sim(read_file(exe)).run().return_int() == 32693);
}

TEST_CASE("link alias: a pointer read through a callee's parameter slot") {
  // In the second unit f0 and f1 never run at once, so the unit puts
  // f0's p and f1's b in one pair of bytes. After the second call of f0
  // that pair still holds p, and the read of p[1] may go through it. The
  // first unit's f1 calls f0, so the linker places the two apart, and
  // the read has to name f0's slot, which `outline_runs` has moved out
  // of f4's body, and never f1's, which holds vv.
  const std::string first = R"c(
#include <stdint.h>
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
volatile uint8_t vv = 9;
uint8_t f0(uint8_t a, uint8_t *p);
uint16_t f4(uint8_t a, uint8_t *p);
uint16_t f1(uint16_t a, uint32_t b) {
    return (uint16_t)(a + (uint16_t)b + f0(1, &arr[0]));
}
int main(void) {
    return f4(3, &arr[2]);
}
)c";
  const std::string second = R"c(
#include <stdint.h>
extern volatile uint8_t vv;
uint16_t f1(uint16_t a, uint32_t b);
uint8_t f0(uint8_t a, uint8_t *p) {
    return (uint8_t)(a + p[1]);
}
uint16_t f4(uint8_t a, uint8_t *p) {
    uint8_t w = f0(a, p);
    uint16_t y = f1(1, vv);
    uint8_t x = f0(a, p);
    return (uint16_t)(w + x + y + p[1]);
}
)c";
  TempDir tmp;
  const std::string obj0 = tmp.file("u0.o");
  const std::string obj1 = tmp.file("u1.o");
  REQUIRE(compile_object(first, obj0) == 0);
  REQUIRE(compile_object(second, obj1) == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link({obj0, obj1}, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  // 253 + 13 + 253 + 250, where f1 returns 1 + 9 + 3.
  CHECK(sim::build_linked_sim(read_file(exe)).run().return_int() == 769);
}

TEST_CASE("link alias: a pointer read through a callee's slot names the slot") {
  // f4 reads p[1] through f0's p, which still holds p after the second
  // call. outline_runs moves both stores into f0's p out to f4@run0, so
  // f4's body no longer names the slot. The read still has to name it,
  // since the linker relocates the operand by its symbol, and `($82),Y`
  // would read whatever the linker puts at $82.
  const std::string text = codegen(R"c(
#include <stdint.h>
extern volatile uint8_t vv;
uint16_t f1(uint8_t a);
uint8_t f0(uint8_t a, uint8_t *p) {
    return (uint8_t)(a + p[1]);
}
uint16_t f4(uint8_t a, uint8_t *p) {
    uint8_t w = f0(a, p);
    uint16_t y = f1(vv);
    uint8_t x = f0(a, p);
    return (uint16_t)(w + x + y + p[1]);
}
)c",
                                   true);
  INFO(text);
  REQUIRE(text.find("f4@run0:") != std::string::npos);
  CHECK(text.find("($") == std::string::npos);
  std::size_t count = 0;
  for (std::size_t at = text.find("(__zpabi_f0__p_0),Y"); at != std::string::npos;
       at = text.find("(__zpabi_f0__p_0),Y", at + 1)) {
    ++count;
  }
  CHECK(count == 2);
}

}  // namespace c6502::suite
