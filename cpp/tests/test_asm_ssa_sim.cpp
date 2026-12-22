// Programs that went wrong in the asm SSA round trip
// (passes/optimization_asm/), run in the simulator.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("asm from_ssa sim: a swap of loop bytes keeps the index in Y") {
  // `t0` and `i1` swap on the loop's back edge, which `from_ssa` breaks
  // with a temporary in a frame byte, and `a & 7` is kept in Y across
  // the loop for `buf[a & 7]`. The temporary's `LDY #1` replaced the
  // index, so the second iteration on stored into `buf[1]`, and the
  // program returned 370 (fuzz program m2 of the loops faults).
  const char* src = R"c(#include <stdint.h>
uint8_t g1 = 7;
uint8_t buf[40];
[[c6502::preserves_x]] uint8_t f0(uint8_t a) {
  uint8_t t0 = 0;
  uint8_t i1 = 0;
  do {
    buf[a & 7] = g1 ^ t0;
    t0 = i1;
  } while (++i1 < 5);
  buf[t0 & 7] = a;
  return a >> (a & 7);
}
int main(void) {
  uint8_t r = f0(2);
  return r * 256 + buf[2] * 16 + buf[4];
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 66);
  }
}

TEST_CASE("asm from_ssa sim: a move of Y to itself doesn't keep the index in Y") {
  // `t0` and `a` swap on the loop's back edge, which `from_ssa` breaks
  // with a temporary in a frame byte, and the counter `i1` is kept in Y.
  // The edge's moves held `MOV Y -> Y`, which emits nothing, and
  // `keep_live_y` took it for the move that gives Y its value after the
  // edge, so the temporary's `LDY #1` replaced the counter. The loop
  // then ran twice and left 7 in `g0` (fuzz program loops550).
  const char* src = R"c(#include <stdint.h>
[[c6502::zeropage]] uint8_t g0 = 1;
uint8_t g2;
uint8_t h1(void) {
  return g0 ^ g2;
}
uint8_t f0(uint8_t a) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t i1 = 9;
  do {
    g0 = a;
    s = t0;
    t0 = a;
    a = s;
  } while (--i1);
  return h1();
}
int main(void) {
  return f0(0x80);
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 0x80);
  }
}

TEST_CASE("asm to_ssa sim: a loop that no path reaches doesn't stop the compile") {
  // `i1` is zero after the first loop, so the TAC optimizer folds
  // `if (i1)` to a jump past the second loop, after its last sweep of
  // unreachable code. The second loop's bytes kept their names through
  // `to_ssa`, each with several definitions, and `copy_propagate`
  // rewrote the copies between them back and forth forever (fuzz
  // program hang/c of the loops faults).
  const char* src = R"c(#include <stdint.h>
uint8_t g2;
uint8_t f0(void) {
  uint8_t *r = (uint8_t *)0x5030;
  uint8_t i1 = 0, i2 = 0;
  do {
    --i1;
  } while (i1 != 0);
  if (i1) {
    if (g2 == 0) goto mid2;
    do {
      if ((uint16_t)r < 0x5700) r += 0x0100;
    mid2:
      g2 = i2;
    } while (--i2);
  }
  return 7;
}
int main(void) { return f0(); }
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 7);
  }
}

}  // namespace c6502::suite
