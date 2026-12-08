// Byte indexes of the form `i + k` and `i - k`, whose constant
// passes/optimization/index_offset.h moves into the access's offset,
// run in the simulator.
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("index_offset sim: indexes plus and minus a constant") {
  // `high` reads `big + 9 - 256 + i`, since every i from 250 up wraps.
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        uint8_t buf[8] = {1, 2, 3, 4, 5, 6, 7, 8};
        uint8_t big[260];
        uint8_t pick(uint8_t i) { return buf[(uint8_t)(i + 3)]; }
        uint8_t high(uint8_t i) {
            if (i < 250) return 0;
            return big[(uint8_t)(i + 9)];
        }
        int main(void) {
            for (uint8_t i = 1; i < 8; i++) buf[i - 1] = buf[i];
            for (uint16_t k = 0; k < 260; k++) big[k] = (uint8_t)(k * 7);
            int r = 0;
            for (uint8_t i = 0; i < 8; i++) r = r * 2 + buf[i];
            for (uint8_t i = 0; i < 5; i++) r += pick(i);
            for (uint8_t i = 250; i != 0; i++) r += high(i);
            return r & 0x7FFF;
        }
        )c");
  // buf after the shift is {2, 3, 4, 5, 6, 7, 8, 8}.
  const int shifted[8] = {2, 3, 4, 5, 6, 7, 8, 8};
  int want = 0;
  for (const int v : shifted) want = want * 2 + v;
  for (int i = 0; i < 5; i++) want += shifted[i + 3];
  for (int i = 250; i < 256; i++) want += ((i + 9) & 0xFF) * 7 & 0xFF;
  CHECK(a == (want & 0x7FFF));
  CHECK(b == (want & 0x7FFF));
}

}  // namespace c6502::suite
