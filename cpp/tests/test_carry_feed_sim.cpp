#include <cstdint>
#include <string>
#include <utility>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// The program's sums, with each carry kept in the flag under -O.
const char* const kSource = R"c(
#include <stdint.h>
#include <stdbool.h>
static uint8_t st[16];
static uint8_t box_right, box_top;
static void box(uint8_t px) {
    uint16_t sum = px + 9 + (px >= 10);
    box_right = (uint8_t)sum;
    bool carry = sum > 0xFF;
    box_top = px - 4 - !carry;
}
static uint8_t chain(void) {
    uint8_t sum = st[15];
    uint8_t carry = 0;
    for (int8_t i = 14; i >= 0; i--) {
        uint16_t s = sum + st[i] + carry;
        sum = (uint8_t)s;
        carry = s >> 8;
        st[i] = sum;
    }
    return sum;
}
static uint8_t add_ge(uint8_t a, uint8_t b) { return a + 7 + (b >= 10); }
static uint8_t sub_lt(uint8_t a, uint8_t b) { return a - (b < 10); }
static uint8_t high_added(uint8_t a, uint8_t b, uint8_t c) {
    uint16_t s = a + b;
    return c + (uint8_t)(s >> 8) + (uint8_t)s;
}
uint16_t main(void) {
    static const uint8_t vs[] = {0, 1, 9, 10, 11, 0x7F, 0x80, 0xF5, 0xF6, 0xF7, 0xFE, 0xFF};
    uint16_t h = 0;
    for (uint8_t i = 0; i < 12; i++) {
        box(vs[i]);
        h = h * 31 + box_right;
        h = h * 31 + box_top;
        for (uint8_t j = 0; j < 12; j++) {
            h = h * 7 + add_ge(vs[i], vs[j]) + sub_lt(vs[i], vs[j]);
            h = h * 3 + high_added(vs[i], vs[j], vs[11 - j]);
        }
    }
    for (uint8_t i = 0; i < 16; i++) st[i] = vs[i % 12] ^ i;
    for (uint8_t k = 0; k < 5; k++) h = h * 13 + chain();
    return h;
}
)c";

std::uint32_t expected() {
  const std::uint8_t vs[] = {0, 1, 9, 10, 11, 0x7F, 0x80, 0xF5, 0xF6, 0xF7, 0xFE, 0xFF};
  std::uint16_t h = 0;
  for (int i = 0; i < 12; i++) {
    const std::uint8_t px = vs[i];
    const unsigned sum = px + 9u + (px >= 10 ? 1u : 0u);
    const std::uint8_t right = static_cast<std::uint8_t>(sum);
    const bool carry = sum > 0xFF;
    const std::uint8_t top = static_cast<std::uint8_t>(px - 4 - (carry ? 0 : 1));
    h = static_cast<std::uint16_t>(h * 31 + right);
    h = static_cast<std::uint16_t>(h * 31 + top);
    for (int j = 0; j < 12; j++) {
      const std::uint8_t a = vs[i], b = vs[j], c = vs[11 - j];
      const std::uint8_t add_ge = static_cast<std::uint8_t>(a + 7 + (b >= 10 ? 1 : 0));
      const std::uint8_t sub_lt = static_cast<std::uint8_t>(a - (b < 10 ? 1 : 0));
      h = static_cast<std::uint16_t>(h * 7 + add_ge + sub_lt);
      const unsigned s = a + b;
      const std::uint8_t high = static_cast<std::uint8_t>(c + (s >> 8) + (s & 0xFF));
      h = static_cast<std::uint16_t>(h * 3 + high);
    }
  }
  std::uint8_t st[16];
  for (int i = 0; i < 16; i++) st[i] = static_cast<std::uint8_t>(vs[i % 12] ^ i);
  for (int k = 0; k < 5; k++) {
    std::uint8_t sum = st[15];
    std::uint8_t carry = 0;
    for (int i = 14; i >= 0; i--) {
      const unsigned s = sum + st[i] + carry;
      sum = static_cast<std::uint8_t>(s);
      carry = static_cast<std::uint8_t>(s >> 8);
      st[i] = sum;
    }
    h = static_cast<std::uint16_t>(h * 13 + sum);
  }
  return h;
}

}  // namespace

TEST_CASE("carry_feed sim: each sum with its carry kept in the flag gives its value") {
  const std::uint32_t want = expected();
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kSource, optimize).run().return_int() == want);
  }
}

// The shallow loop of a Bresenham line, whose 9-bit `err + dy` is
// compared with `dx` by the add's carry, run for slopes whose sums
// cross 255.
TEST_CASE("carry_feed sim: a 9-bit sum compared with a byte steps where it should") {
  const std::string source = R"c(
#include <stdint.h>
uint8_t ys;
uint16_t hash;
void line(uint8_t dx, uint8_t dy) {
    uint8_t err = dx >> 1;
    uint8_t count = dx;
    do {
        uint16_t sum = err + dy;
        err = (uint8_t)sum;
        if (sum >= dx) {
            err = (uint8_t)(sum - dx);
            ys++;
        }
        hash = (uint16_t)(hash * 3 + err);
    } while (--count);
}
int main(void) {
    line(200, 199);
    line(250, 7);
    line(140, 139);
    line(9, 3);
    return (hash ^ ys) & 0x7FFF;
}
)c";
  std::uint16_t hash = 0;
  std::uint8_t ys = 0;
  const std::pair<int, int> lines[] = {{200, 199}, {250, 7}, {140, 139}, {9, 3}};
  for (const auto& [dx, dy] : lines) {
    std::uint8_t err = static_cast<std::uint8_t>(dx >> 1);
    std::uint8_t count = static_cast<std::uint8_t>(dx);
    do {
      const unsigned sum = err + dy;
      err = static_cast<std::uint8_t>(sum);
      if (sum >= static_cast<unsigned>(dx)) {
        err = static_cast<std::uint8_t>(sum - dx);
        ys++;
      }
      hash = static_cast<std::uint16_t>(hash * 3 + err);
    } while (--count);
  }
  const int want = (hash ^ ys) & 0x7FFF;
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(source, optimize).run().return_int() == want);
  }
  CHECK(codegen(source, Pipeline::kOptimized).find(".ninebit@") != std::string::npos);
}

}  // namespace c6502::suite
