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

}  // namespace c6502::suite
