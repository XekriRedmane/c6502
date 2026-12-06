// Loops that src/passes/optimization/induction.h rewrites, run in the
// simulator. Each program gives under -O what it gives without, and the
// cases that time a loop check what one more pass costs, which shows
// that the multiply or the add of a base isn't done on every pass.
#include <cstdint>
#include <string>

#include "doctest.h"
#include "sim/cpu_run.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// Returns the program `body` with `N` defined as `n`.
std::string with_n(const std::string& body, int n) {
  return "#define N " + std::to_string(n) + "\n" + body;
}

// Returns the cycles that each increase of N by one adds under -O, from
// runs with N at 10 and at 50.
std::uint64_t cycles_per_pass(const std::string& body) {
  const sim::SimResult a = run_c_program(with_n(body, 10), true);
  const sim::SimResult b = run_c_program(with_n(body, 50), true);
  REQUIRE(!a.timed_out);
  REQUIRE(!b.timed_out);
  return (b.cycles - a.cycles) / 40;
}

}  // namespace

// A row index multiplied by the row's length becomes a pointer that
// steps by the length. In the loop, `s * 96` would be a shift-and-add
// loop of eight steps on every pass.
const char* const kRowStride = R"c(
    #include <stdint.h>
    uint8_t BANK[60 * 96];
    uint8_t roll(uint8_t g) {
        uint8_t carry = BANK[g];
        for (uint8_t s = 0; s < N; s++) {
            uint8_t b = BANK[s * 96 + g];
            BANK[s * 96 + g] = carry;
            carry = b;
        }
        return carry;
    }
    int main(void) {
        for (uint16_t k = 0; k < 60 * 96; k++) BANK[k] = (uint8_t)k;
        uint8_t carry = roll(5);
        return BANK[96 + 5] + BANK[(N - 1) * 96 + 5] + carry;
    }
    )c";

TEST_CASE("induction sim: a row stride steps a pointer") {
  const auto [a, b] = both_paths(with_n(kRowStride, 20));
  CHECK(a == b);
  CHECK(cycles_per_pass(kRowStride) < 70);
}

// A 16-bit index into two arrays becomes two pointers that step by one.
const char* const kWideIndex = R"c(
    #include <stdint.h>
    uint8_t src[600];
    uint8_t dst[600];
    void copy(uint8_t *d, const uint8_t *s, uint16_t n) {
        for (uint16_t i = 0; i < n; i++)
            d[i] = s[i];
    }
    int main(void) {
        for (uint16_t k = 0; k < 600; k++) src[k] = (uint8_t)(k ^ (k >> 8));
        copy(dst, src, N * 10);
        return dst[1] + dst[N * 10 - 1] + dst[N * 10];
    }
    )c";

TEST_CASE("induction sim: a 16-bit index steps two pointers") {
  const auto [a, b] = both_paths(with_n(kWideIndex, 30));
  CHECK(a == b);
  // Each increase of N copies ten more bytes, so the bound allows 60
  // cycles a byte.
  CHECK(cycles_per_pass(kWideIndex) < 10 * 60);
}

// A byte counter that wraps from 255 to 0 inside the loop. Its row
// offset `i * 3` jumps back to 0 when it wraps, so the offset can't be
// a pointer stepped by 3, and the program has to read the rows the
// counter names.
TEST_CASE("induction sim: a wrapping byte counter keeps its multiply") {
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        uint8_t T[256 * 3];
        int main(void) {
            for (uint16_t k = 0; k < 256 * 3; k++) T[k] = (uint8_t)(k >> 2);
            uint16_t sum = 0;
            uint8_t i = 250;
            do {
                sum += T[i * 3];
            } while (++i != 4);
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

// A signed compare of the counter's byte bounds it only from -128 to
// 127, so the counter still wraps from 255 to 0 inside the loop.
TEST_CASE("induction sim: a counter compared as a signed byte keeps its multiply") {
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        uint8_t T[256 * 3];
        int main(void) {
            for (uint16_t k = 0; k < 256 * 3; k++) T[k] = (uint8_t)(k >> 2);
            uint16_t sum = 0;
            for (uint8_t i = 250; (int8_t)i < 5; i++)
                sum += T[i * 3];
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

// The same counter with a bound that keeps it from wrapping, counting
// down. Each pass steps the row pointer back by 3.
TEST_CASE("induction sim: a counter that counts down") {
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        uint8_t T[200 * 3];
        int main(void) {
            for (uint16_t k = 0; k < 200 * 3; k++) T[k] = (uint8_t)(k * 5);
            uint16_t sum = 0;
            for (uint8_t i = 199; i > 2; i--)
                sum += T[i * 3 + 1];
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

}  // namespace c6502::suite
