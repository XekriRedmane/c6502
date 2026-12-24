// Programs whose stores the asm-level backward copy propagation moves
// to the definition of the value they store, run under -O.
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("backward_copy_propagate sim: a store kept after an indexed read of its object") {
  // l[2] is arr[3], and the shift count reads arr[g8 & 7], which is
  // arr[3] too. Its old value, 1, makes the count 1, so f returns
  // 0xF0 >> 1. Moving the store of 0xF0 into arr[3] ahead of the
  // count's read would make the count 0.
  const sim::SimResult result = build_sim(R"c(
#include <stdint.h>
uint8_t g8 = 3;
uint8_t arr[8] = {1, 2, 3, 1, 128, 9, 77, 5};
uint8_t f(uint8_t p) {
    uint8_t *l = &arr[1];
    l[2] = (uint8_t)((uint8_t)(p + 255u) >> (arr[g8 & 7] & 15u));
    return arr[3];
}
int main(void) { return f(0xF1); }
)c", Pipeline::kOptimized).run(200'000);
  CHECK_FALSE(result.timed_out);
  CHECK(result.return_int() == 0x78);
}

}  // namespace c6502::suite
