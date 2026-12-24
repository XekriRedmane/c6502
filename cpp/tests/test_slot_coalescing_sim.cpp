// A multiply and divide program whose locals
// src/passes/slot_coalescing.h puts in their parameters' slots gives
// the values computed here in both pipelines.
#include <cstdint>
#include <string>
#include <tuple>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim/harness.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

// `mul` takes the starting product first, which arrives in A and X, so
// that `a` and `b` arrive in their slots, where `a <<= 1` and `b >>= 1`
// shift them in place.
const std::string kMulu16 = R"c(
#include <stdint.h>
uint16_t t[6] = {0, 1, 7, 255, 300, 65535};
static uint16_t mul(uint16_t product, uint16_t a, uint16_t b) {
    while (b != 0) {
        if (b & 1)
            product += a;
        a <<= 1;
        b >>= 1;
    }
    return product;
}
static uint16_t div(uint16_t dividend, uint16_t divisor) {
    uint16_t quotient = dividend;
    uint16_t partial = 0;
    for (uint8_t i = 17; i != 0; i--) {
        uint8_t fits = partial >= divisor;
        if (fits)
            partial -= divisor;
        uint8_t out = (quotient & 0x8000) != 0;
        quotient = (quotient << 1) | fits;
        partial = (partial << 1) | out;
    }
    return quotient;
}
int main(void) {
    uint16_t n = 0;
    for (uint8_t i = 0; i < 6; i++)
        for (uint8_t j = 0; j < 6; j++)
            n = (uint16_t)(n * 3u + mul(0, t[i], t[j])
                           + (t[j] ? div(t[i], t[j]) : 0));
    return n;
}
)c";
std::int64_t expected() {
  const std::vector<std::int64_t> t = {0, 1, 7, 255, 300, 65535};
  std::int64_t n = 0;
  for (std::int64_t a : t) {
    for (std::int64_t b : t) {
      const std::int64_t q = b ? a / b : 0;
      n = (n * 3 + a * b + q) & 0xFFFF;
    }
  }
  return n;
}

TEST_CASE("slot_coalescing: multiply and divide") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    SimOptions options;
    options.optimize = optimize;
    options.inline_calls = false;
    auto r = build_sim(kMulu16, options).run();
    CHECK(r.return_int() == expected());
  }
}

// `main` keeps `l13` in its soft-stack frame, and its address goes to
// `f8` through `LoadAddress(Frame(1), __local_main__0)`, which writes
// the high byte into the next slot, `__local_main__1`. The pass saw no
// write of `__local_main__1`, took it for a byte copied into `f8`'s
// `pp10` slot, and renamed it to that slot, so `f8` got the address's
// low byte with a stale high byte
// (`stmts` seed 84098).
const std::string kLoadAddress = R"c(
unsigned long long g1 = 256;
unsigned long z4 [[c6502::zeropage]] = 128;
unsigned long *gp7 = &z4;
unsigned char hits;
void f8(int p9, unsigned int *pp10) {
    if ((*pp10 ^= 129) == 0)
        hits++;
}
int main(void) {
    unsigned int l13 = 65535;
    volatile int l14 = 2;
    unsigned char w15 = 0;
    unsigned char w16;
    do {
        w16 = 0;
        do {
            f8(30, &l13);
            l14 = (g1 ^= 1) - 255;
        } while (++w16 < 2);
        *gp7 |= 3;
    } while (++w15 < 4);
    return hits + (l13 == 65535 ? 7 : 1);
}
)c";

TEST_CASE("slot_coalescing: the high byte a LoadAddress writes keeps its slot") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto r = build_sim(kLoadAddress, optimize).run();
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 7);
  }
}

TEST_CASE("slot_coalescing: a caller doesn't rely on a parameter slot the pass writes") {
  // The sweeps dropped main's second store of w's high byte, since f0
  // only read the slot then. slot_coalescing gave the counter `i`, a
  // copy of that byte, the slot, so the second call started with the
  // count the first left there.
  const char* src = R"c(#include <stdint.h>
uint8_t out[8];
uint8_t g0 = 1;
static uint8_t f0(uint8_t a, uint16_t w, uint8_t b) {
  uint8_t i = w >> 8;
  uint8_t n = (uint8_t)w;
  do {
    out[n & 7] += b;
    out[(i ^ a) & 7] += n;
    n += g0;
    i -= 1;
    g0 ^= i;
  } while (i != 0);
  return n;
}
int main(void) {
  uint8_t x = f0(3, 0x0303u, 1);
  uint8_t y = f0(1, 0x0303u, 7);
  uint16_t acc = x + 3 * y;
  for (uint8_t i = 0; i < 8; i++) acc = acc * 3 + out[i];
  return acc & 0x7FFF;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto r = build_sim(src, optimize).run();
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 4588);
  }
}

TEST_CASE("slot_coalescing: a copy that a sweep makes keeps its own byte") {
  // check's code at the start of the first sweep copied no byte of v3,
  // so its summary left v3's slot alone for callers. The sweep then made
  // a local copy of v3's low byte, and slot_coalescing gave the copy the
  // slot, which check_call_writes stopped (exprs seed 5000270).
  const char* src = R"c(int check(long v1, long v3) {
  int fail = 0;
  { long r = v3; if (r != ((long)2147483648UL)) fail |= 1; }
  { long r = v1; if (r != ((long)4294967295UL)) fail |= 4; }
  return fail;
}
int main(void) {
  return check(4294967295L, 2147483648L) | check(4294967295L, 2147483648L);
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto r = build_sim(src, optimize).run();
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0);
  }
}

TEST_CASE("slot_coalescing: a local in a callee's slot keeps another callee's argument") {
  // The loop's call of mix passes v's high bytes as 0, which the call
  // before the loop left in them, so a sweep drops their stores. The unit
  // puts f's c at the bytes of mix's v. Were main's local copy of
  // *gp << 6 to go into c, its write at the loop's head would change the
  // 0 that the next call of mix reads (stmts seed 8500095).
  const char* src = R"c(unsigned int acc;
unsigned int g = 255;
unsigned int *gp = &g;
void mix(unsigned long v) { acc = acc * 3 + (unsigned int)v + (unsigned int)(v >> 16); }
unsigned int f(int a, int b, long c) { return 0; }
int main(void) {
    unsigned char w = 0;
    mix(f(3, 0, *gp << 6));
    do {
        mix((*gp)++);
    } while (++w < 2);
    return (int)(acc & 0x7FFF);
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto r = build_sim(src, optimize).run();
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 1021);
  }
}

TEST_CASE("slot_coalescing: another unit's const declaration keeps a parameter's bytes") {
  // The second unit declares f0's a `const`, so it leaves v in a's
  // bytes across both calls. The first unit's f0 never assigns a, so
  // slot_coalescing can't give the shift's high byte a's second byte,
  // which the link would reject as a change of a `const` parameter
  // (split seed 41003154). With a = 576, the calls return 0xFF and 0x1F,
  // and r is 7 ^ 0xFF ^ 0x1F.
  const std::string a = R"c(
#include <stdint.h>
uint8_t f0(uint32_t a, uint8_t n) {
    uint16_t s = (uint16_t)((uint16_t)a >> (n & 15u)) ^ 255u;
    return (uint8_t)((uint16_t)a + s);
}
uint8_t f1(void);
int main(void) { return f1(); }
)c";
  const std::string b = R"c(
#include <stdint.h>
volatile uint8_t vv = 9;
uint8_t f0(const uint32_t a, uint8_t n);
uint8_t f1(void) {
    uint32_t v = (uint32_t)vv << 6;
    uint8_t r = 7;
    for (uint8_t i = 0; i < 2; i++) r = (uint8_t)(r ^ f0(v, i));
    return r;
}
)c";
  TempDir tmp;
  const std::string oa = tmp.file("a.o");
  const std::string ob = tmp.file("b.o");
  REQUIRE(compile_object(a, oa) == 0);
  REQUIRE(compile_object(b, ob) == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link({oa, ob}, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  CHECK(sim::build_linked_sim(read_file(exe)).run().return_int() == 231);
}

}  // namespace
}  // namespace c6502::suite
