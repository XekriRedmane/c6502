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

// The byte index `col - 30 + line * 50` of a row of a 2-D table, read in
// a loop that indexes the screen's row by `col`. The index becomes a
// byte stepped beside `col`, so the inner loop is `LDA ART,X; STA
// (row),Y; INY; INX`. Computing the index on each pass would take `TYA;
// SEC; SBC #$1E; CLC; ADC offset; TAX`, 13 cycles in place of the
// `INX`'s 2.
const char* const kTableRow = R"c(
    #include <stdint.h>
    uint8_t ART[4][50];
    uint8_t SCREEN[4][100];
    uint8_t *const LINES[4] = {SCREEN[0], SCREEN[1], SCREEN[2], SCREEN[3]};
    void draw(void) {
        for (uint8_t line = 0; line < 4; line++) {
            uint8_t *row = LINES[line];
            for (uint8_t col = 30; col < 30 + N; col++)
                row[col] = ART[line][col - 30];
        }
    }
    int main(void) {
        for (uint8_t i = 0; i < 4; i++)
            for (uint8_t j = 0; j < 50; j++)
                ART[i][j] = (uint8_t)(i * 50 + j + 1);
        draw();
        return SCREEN[0][30] + SCREEN[3][30 + N - 1] + SCREEN[2][29] + SCREEN[1][30 + N];
    }
    )c";

TEST_CASE("induction sim: a table row's byte index steps beside the column") {
  const auto [a, b] = both_paths(with_n(kTableRow, 20));
  CHECK(a == b);
  // Each increase of N adds a pass to each of the four rows.
  CHECK(cycles_per_pass(kTableRow) < 4 * 25);
}

// A byte index that is a parameter plus the counter. With the parameter
// at 240, the index wraps past 255 to the start of the table, and the
// stepped byte wraps with it.
const char* const kOffsetCopy = R"c(
    #include <stdint.h>
    uint8_t buf[256];
    void shift(uint8_t offset) {
        for (uint8_t i = 0; i < N; i++)
            buf[i] = buf[(uint8_t)(offset + i)];
    }
    int main(void) {
        for (uint16_t k = 0; k < 256; k++) buf[k] = (uint8_t)(k * 7 + 3);
        shift(240);
        return buf[0] + buf[15] + buf[16] * 3 + buf[N - 1] * 5 + buf[N] * 7;
    }
    )c";

TEST_CASE("induction sim: a byte index that wraps steps beside the counter") {
  const auto [a, b] = both_paths(with_n(kOffsetCopy, 30));
  CHECK(a == b);
  CHECK(cycles_per_pass(kOffsetCopy) < 25);
}

// A byte index that is a parameter minus the counter, so that the index
// counts down while the counter counts up.
TEST_CASE("induction sim: a byte index that subtracts the counter") {
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        uint8_t T[256];
        uint8_t U[40];
        void reverse(uint8_t t) {
            for (uint8_t i = 0; i < 40; i++)
                U[i] = T[(uint8_t)(t - i)];
        }
        int main(void) {
            for (uint16_t k = 0; k < 256; k++) T[k] = (uint8_t)(k * 5 + 1);
            reverse(20);
            return U[0] + U[20] * 3 + U[21] * 5 + U[39] * 7;
        }
        )c");
  CHECK(a == b);
}

// A `loops` program, reduced. `p1.b` is read in the loop by an
// `IndirectIndexedLoad`, whose result `defs_in` didn't count as a
// definition, so the byte induction took it for a value from outside
// the loop and read it in the preheader before the load. -O returned 1.
TEST_CASE("induction sim: a byte that subtracts a value loaded in the loop") {
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        struct P2 { uint8_t a, b; };
        struct P3 { uint8_t a; uint16_t w; };
        struct P3 e1;
        void f2(struct P2 p1) {
            uint8_t i = 0;
            do {
                e1 = (struct P3){(i - p1.b), 256u};
                i--;
            } while (i);
        }
        int main(void) {
            f2((struct P2){1, 2});
            return e1.a;
        }
        )c");
  CHECK(a == b);
  CHECK(b == 255);
}

// `stmts` seed 80097, reduced. `g3 <<= 0` folds to a copy of `g3` into
// itself, and induction followed that copy from `g3` back to `g3`
// without end.
TEST_CASE("induction sim: a global copied into itself in a loop") {
  const auto [a, b] = both_paths(R"c(
        unsigned char g2 = 255;
        int g3 = 7;
        unsigned char r;
        void f(int p) {
            for (unsigned char j = 0; j < 1; j++) {
                p = (g3 <<= 0);
            }
            r = g2 > p;
        }
        int main(void) {
            f(1000);
            return r + g3;
        }
        )c");
  CHECK(a == b);
  CHECK(a == 8);
}

// Rows of 3 bytes in tables of more than 256, as Ultima I's sky_wipe
// reads them. Strength reduction makes `i * 3` into `(i << 1) + i`
// before induction runs, and the sum of the two forms of `i` steps each
// row's address by 3, past the `continue` as well. Computing both rows
// from `i` takes more than the 155 cycles that the test allows a pass of
// the outer loop.
const char* const kRowsOfThree = R"c(
    #include <stdint.h>
    uint8_t MASK[120][3];
    uint8_t PIX[120][3];
    uint8_t SCREEN[120][3];
    uint8_t start;
    void wipe(void) {
        for (uint8_t i = 0; i < N; i++) {
            uint8_t line = (uint8_t)(start + i);
            if (line < 4)
                continue;
            for (uint8_t k = 0; k < 3; k++)
                SCREEN[i][k] = (SCREEN[i][k] & MASK[i][k]) | PIX[i][k];
        }
    }
    int main(void) {
        for (uint8_t r = 0; r < 120; r++)
            for (uint8_t k = 0; k < 3; k++) {
                MASK[r][k] = (uint8_t)(r * 5 + k);
                PIX[r][k] = (uint8_t)(r ^ (k << 4));
                SCREEN[r][k] = (uint8_t)(r + k * 9);
            }
        start = 1;
        wipe();
        uint16_t sum = 0;
        for (uint8_t r = 0; r < 120; r++)
            for (uint8_t k = 0; k < 3; k++) sum = (uint16_t)(sum * 3 + SCREEN[r][k]);
        return (int)(sum & 0x7FFF);
    }
    )c";

TEST_CASE("induction sim: rows of three bytes past a continue") {
  const auto [a, b] = both_paths(with_n(kRowsOfThree, 110));
  CHECK(a == b);
  CHECK(cycles_per_pass(kRowsOfThree) < 155);
}

// Sums of forms that don't share one induction variable stay unreduced.
// `i * 3 + j` adds the forms of two counters, and `i * 3 - i * 3` has no
// stride. Each program gives under -O what it gives without.
TEST_CASE("induction sim: sums of forms that don't step one variable") {
  const auto [a, b] = both_paths(R"c(
        #include <stdint.h>
        uint8_t T[500];
        uint16_t sum;
        void two(void) {
            uint8_t j = 3;
            for (uint8_t i = 0; i < 100; i++, j += 2)
                sum = (uint16_t)(sum * 3 + T[(uint16_t)i * 3 + j]);
        }
        void none(uint16_t base) {
            for (uint8_t i = 0; i < 50; i++)
                sum = (uint16_t)(sum * 5 + T[base + (uint16_t)i * 3 - (uint16_t)i * 3 + i]);
        }
        int main(void) {
            for (uint16_t k = 0; k < 500; k++) T[k] = (uint8_t)(k * 11 + (k >> 4));
            two();
            none(7);
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

}  // namespace c6502::suite
