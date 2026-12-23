// Byte indexes of the form `i + k` and `i - k`, whose constant
// passes/optimization/index_offset.h moves into the access's offset,
// run in the simulator.
#include <utility>
#include <vector>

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
  const int shifted[8] = {2, 3, 4, 5, 6, 7, 8, 8};
  int want = 0;
  for (const int v : shifted) want = want * 2 + v;
  for (int i = 0; i < 5; i++) want += shifted[i + 3];
  for (int i = 250; i < 256; i++) want += ((i + 9) & 0xFF) * 7 & 0xFF;
  CHECK(a == (want & 0x7FFF));
  CHECK(b == (want & 0x7FFF));
}

// A byte of an automatic integer at the index `i - 1`, read through
// the integer's address. Folding the `- 1` into the offset started the
// read one byte before the integer, in a parameter's zero-page slot, a
// register's slot, or the frame. The asm passes then took no byte of x
// as read and dropped a store into it (`f` returned 245 for 10), and
// three of the programs didn't compile.
TEST_CASE("index_offset sim: a byte of an automatic integer at an index minus a constant") {
  const std::vector<std::pair<const char*, int>> cases = {
      {R"c(#include <stdint.h>
uint8_t f(uint8_t i, uint32_t x) {
    if (i == 0) return 7;
    return (x >> (8 * (uint8_t)(i - 1))) & 15;
}
volatile uint8_t one = 1;
int main(void) { return f(one + 1, 0x12345678) + f(one, 0x12345679); }
)c",
       15},
      {R"c(#include <stdint.h>
volatile uint8_t one = 1;
uint8_t get(uint8_t v) { return v ^ one; }
uint8_t f(uint8_t i, uint8_t k, uint32_t x) {
    uint8_t t = get(k);
    x ^= 0x01010101;
    if (i == 0) return 7;
    return t + (uint8_t)(x >> (8 * (uint8_t)(i - 1)));
}
uint8_t g(uint32_t x, uint8_t i, uint8_t d) {
    uint8_t r = 0;
    if (d) r = g(x + 3, i, d - 1);
    if (i >= 3 && i <= 6) r += (uint8_t)(x >> (8 * (uint8_t)(i - 3)));
    return r;
}
int main(void) {
    uint8_t s = 0;
    for (uint8_t i = 1; i <= 4; i++) s = s * 5 + f(i, i, 0x12345678);
    for (uint8_t i = 3; i <= 6; i++) s = s * 7 + g(0x87654321, i, 2);
    return s;
}
)c",
       213},
      {R"c(#include <stdint.h>
volatile uint8_t z;
uint8_t f(uint32_t x, uint8_t i) {
    if (i == 0) return 7;
    return (x >> (8 * (uint8_t)(i - 1))) & 15;
}
int main(void) { return f(0x12345678UL + z, 1); }
)c",
       8},
      {R"c(#include <stdint.h>
volatile uint8_t z;
uint8_t g(uint32_t x, uint8_t i, uint8_t d) {
    uint8_t r = 0;
    if (d) r = g(x + 3, i, d - 1);
    if (i >= 6 && i <= 9) r += (uint8_t)(x >> (8 * (uint8_t)(i - 6)));
    return r;
}
int main(void) { return g(0x87654321UL + z, 7, 2); }
)c",
       201},
  };
  for (const auto& [src, want] : cases) {
    INFO(src);
    const auto [a, b] = both_paths(src);
    CHECK(a == want);
    CHECK(b == want);
  }
}

}  // namespace c6502::suite
