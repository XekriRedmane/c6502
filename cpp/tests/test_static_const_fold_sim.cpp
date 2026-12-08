// Programs whose `static const` scalars and array elements fold to
// constants, and whose nested constant adds reassociate, run under
// `-O`.
#include <cstdint>
#include <string>

#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

sim::SimResult run_optimized(const char* src) {
  const sim::SimResult r = build_sim(src, Pipeline::kOptimized).run(5'000'000);
  CHECK_FALSE(r.timed_out);
  return r;
}

}  // namespace

TEST_CASE("static_const_fold sim: a static const int's value") {
  CHECK((run_optimized(R"c(static const int magic = 0x1234;
int main(void) { return magic + 1; }
)c").return_int() & 0xFFFF) == 0x1235);
}

TEST_CASE("static_const_fold sim: a const array element's value") {
  CHECK((run_optimized(R"c(#include <stdint.h>
static const uint16_t arr[3] = {0x1234, 0x5678, 0x9ABC};
int main(void) { return arr[2]; }
)c").return_int() & 0xFFFF) == 0x9ABC);
}

TEST_CASE("static_const_fold sim: a store through a static const pointer at a folded offset") {
  // 0x4000 + 0x200 + 5 = 0x4205.
  CHECK(run_optimized(R"c(#include <stdint.h>
static uint8_t * const buf = (uint8_t * const)0x4000;
static const uint16_t offsets[3] = {0x100, 0x200, 0x300};
int main(void) { buf[offsets[1] + 5] = 0x42; return 0; }
)c").memory[0x4205] == 0x42);
}

TEST_CASE("static_const_fold sim: reassociated constants add up") {
  // main is called with no arguments, and the boot stub leaves 0 in
  // col, so main returns 300.
  CHECK((run_optimized(R"c(static const int a = 100;
static const int b = 200;
int main(int col) { return a + b + col; }
)c").return_int() & 0xFFFF) == 300);
}

// Reads and writes through a `const` pointer static that holds a static's
// address, at offsets past the first page of the object, and a copy
// through a local pointer to a static plus a constant.
TEST_CASE("static_const_fold sim: accesses through a pointer to a static") {
  const auto [a, b] = both_paths(R"c(#include <stdint.h>
struct block { uint8_t tag; uint16_t length; };
uint8_t STORE[600];
static uint8_t *const VARS = &STORE[10];
static uint8_t *const FAR = &STORE[400];
char path[40];
char text[20] = "ABCDEFGHIJKLMNOPQRS";
uint8_t len = 12;
uint8_t load(uint8_t *at) { at[1] = 0xCA; at[2] = 0x01; return 0; }
uint16_t use(char *p) { return (uint16_t)(p[0] + p[11] * 3); }
int main(void) {
  const struct block *blk = (const struct block *)VARS;
  uint16_t r = 0;
  if (load(VARS) == 0 && blk->length == 458) r += 1;
  for (uint8_t i = 0; i < 150; i++) FAR[i] = (uint8_t)(i * 3);
  r += FAR[149] + STORE[401] * 5;
  char *name = path + 5;
  for (uint8_t i = 0; i < len; i++) name[i] = text[i];
  r += use(name);
  return (int)(r & 0x7FFF);
}
)c");
  CHECK(a == b);
}

// Each program writes and reads an object through a pointer below it.
// The initializer folds to the object's address plus 0x10000 less the
// distance, and an operand such as `ARR+65520,X` gives the linker an
// address past 0xFFFF, which it refuses. `BUF` is fixed in page 1, where
// `BUF-176,X` would be a `zp,X` that wraps inside zero page. The
// simulator's own assembler takes either operand, so each program goes
// through the linker, and gives under -O what it gives without.
TEST_CASE("static_const_fold sim: pointers below an object, linked") {
  const char* const programs[] = {
      R"c(#include <stdint.h>
extern uint8_t BUF [[c6502::address(0x01A0)]][16];
static uint8_t *const P = BUF - 0xB0;
uint8_t ZPCOPY [[c6502::zeropage]][16];
int main(void) {
  for (uint8_t i = 0; i < 16; i++) ZPCOPY[i] = (uint8_t)(0xE0 + i);
  for (uint8_t i = 0xB0; i < 0xC0; i++) P[i] = (uint8_t)(i * 3);
  uint16_t sum = 0;
  for (uint8_t i = 0xB0; i < 0xC0; i++) sum = (uint16_t)(sum * 5 + P[i]);
  for (uint8_t i = 0; i < 16; i++) sum = (uint16_t)(sum * 3 + BUF[i] + ZPCOPY[i]);
  return (int)(sum & 0x7FFF);
}
)c",
      R"c(#include <stdint.h>
uint8_t ARR[16];
static uint8_t *const P = ARR - 0x10;
int main(void) {
  for (uint8_t i = 0x10; i < 0x20; i++) P[i] = (uint8_t)(i * 3);
  uint16_t sum = 0;
  for (uint8_t i = 0x10; i < 0x20; i++) sum = (uint16_t)(sum * 5 + P[i]);
  for (uint8_t i = 0; i < 16; i++) sum = (uint16_t)(sum * 3 + ARR[i]);
  return (int)(sum & 0x7FFF);
}
)c"};
  for (const char* src : programs) {
    TempDir tmp;
    std::int64_t returns[2] = {};
    for (const bool optimize : {false, true}) {
      const std::string obj = tmp.file(optimize ? "o.o" : "u.o");
      const std::string exe = tmp.file(optimize ? "o" : "u");
      REQUIRE(compile_object(src, obj, optimize) == 0);
      const auto linked = compile_main({"c6502", obj, "-o", exe});
      INFO(linked.err());
      REQUIRE(linked.status == 0);
      returns[optimize ? 1 : 0] = build_linked_sim(exe).run().return_int();
    }
    CHECK(returns[0] == returns[1]);
  }
}

// A pointer static that isn't `const` can change, so reads through it
// stay indirect. A zero-page base with an offset can't be an absolute
// base, so its accesses stay indirect too, and both give the same
// results as without -O.
TEST_CASE("static_const_fold sim: pointers that don't fold to an address") {
  const auto [a, b] = both_paths(R"c(#include <stdint.h>
uint8_t ONE[50];
uint8_t TWO[50];
uint8_t ZP [[c6502::zeropage]][20];
static uint8_t *VAR = &ONE[3];
static uint8_t *const NEAR = &ZP[2];
void swap(void) { VAR = &TWO[7]; }
int main(void) {
  for (uint8_t i = 0; i < 10; i++) VAR[i] = (uint8_t)(i + 1);
  swap();
  for (uint8_t i = 0; i < 10; i++) VAR[i] = (uint8_t)(i * 7);
  for (uint8_t i = 0; i < 10; i++) NEAR[i] = (uint8_t)(i + 40);
  return ONE[5] + TWO[9] * 3 + ZP[2] + ZP[11] * 5;
}
)c");
  CHECK(a == b);
}

}  // namespace c6502::suite
