// Products of a 0 or 1 and a constant, which strength reduction makes
// as `(x - 1) & k ^ k` in a byte, run in the simulator.
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("boolean multiply sim: each product of a compare and a constant") {
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        uint8_t v[4] = {0, 1, 2, 200};
        uint8_t k39(uint8_t x) { return (x != 0) * 39; }
        uint8_t k200(uint8_t x) { return (x > 1) * 200; }
        uint8_t knot(uint8_t x) { return !x * 113; }
        uint8_t kneg(uint8_t x) { return (x == 2) * (uint8_t)-7; }
        int main(void) {
            int r = 0;
            for (uint8_t i = 0; i < 4; i++) {
                r = r * 3 + k39(v[i]) + k200(v[i]) + knot(v[i]) + kneg(v[i]);
            }
            return r & 0x7FFF;
        }
        )c");
  int want = 0;
  for (const int x : {0, 1, 2, 200}) {
    want = want * 3 + (x != 0) * 39 + (x > 1) * 200 + (x == 0) * 113 + (x == 2) * 249;
  }
  CHECK(a == (want & 0x7FFF));
  CHECK(b == (want & 0x7FFF));
}

}  // namespace c6502::suite
