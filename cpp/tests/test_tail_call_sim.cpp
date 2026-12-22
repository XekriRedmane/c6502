#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

TEST_CASE("tail_call: a callee that keeps X leaves the caller's high byte") {
  // f1 returns h0's byte widened to 16 bits, and the high byte's `LDX #0`
  // sits before the `JSR h0`, which keeps X. The call became `JMP h0`,
  // after which the `LDX #0` was dropped as dead, so main returned 1537
  // in place of 1 (c1 of the second loops review).
  const char* src = R"c(#include <stdint.h>
uint8_t g0 = 1;
uint8_t g1 = 7;
uint16_t wa[16];
[[c6502::preserves_x]] uint8_t h0(void) { return g0; }
uint16_t f1(void) {
  uint8_t b1 = g1;
  uint16_t x0 = 1u;
  uint16_t *q2 = wa;
  while (q2 < wa + 9) {
    if ((int16_t)x0 >= 0) break;
    --x0;
    b1 = g0;
  }
  g1 ^= b1;
  return h0();
}
void trash(uint8_t a, uint8_t b) { wa[a & 15] = b; }
int main(void) {
  trash(3, 5);
  wa[1] = 0x55;
  return f1();
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 1);
  }
}

}  // namespace
}  // namespace c6502::suite
