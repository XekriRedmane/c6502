// Loops that src/passes/optimization/page_loops.h rewrites, run in the
// simulator. Each program gives under -O what it gives without, over
// trip counts on both sides of each page boundary, and the cases that
// time a loop check what one more byte costs.
#include <cstdint>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim/cpu_run.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// Returns what `main` returns in each pipeline, requiring both runs to
// finish. The unoptimized copies of a few pages take more than the
// simulator's default limit of cycles.
PipelineReturns finished_paths(const std::string& source) {
  constexpr std::uint64_t kMaxCycles = 100'000'000;
  const sim::SimResult u = build_sim(source, Pipeline::kUnoptimized).run(kMaxCycles);
  const sim::SimResult o = build_sim(source, Pipeline::kOptimized).run(kMaxCycles);
  REQUIRE(!u.timed_out);
  REQUIRE(!o.timed_out);
  return {u.return_int_signed(), o.return_int_signed()};
}

std::string with_n(const std::string& body, int n) {
  return "#define N " + std::to_string(n) + "\n" + body;
}

// Returns the cycles that each increase of N by one adds under -O, from
// runs with N at 300 and at 600.
std::uint64_t cycles_per_byte(const std::string& body) {
  const sim::SimResult a = run_c_program(with_n(body, 300), true);
  const sim::SimResult b = run_c_program(with_n(body, 600), true);
  REQUIRE(!a.timed_out);
  REQUIRE(!b.timed_out);
  return (b.cycles - a.cycles) / 300;
}

}  // namespace

// A copy with a trip count the caller passes, from 0 bytes to a little
// under three pages. The counter is read after the loop, where it holds
// the trip count.
TEST_CASE("page loops sim: a variable trip count") {
  const auto [a, b] = finished_paths(R"c(
        #include <stdint.h>
        uint16_t s1;
        uint8_t src[700];
        uint8_t dst[700];
        uint16_t last;
        void copy(uint16_t n) {
            uint16_t i;
            for (i = 0; i < n; i++)
                dst[i] = src[i];
            last = i;
        }
        static const uint16_t counts[] = {0, 1, 2, 255, 256, 257, 511, 512, 513, 600, 699};
        int main(void) {
            for (uint16_t k = 0; k < 700; k++) src[k] = (uint8_t)(k * 7 + (k >> 8));
            uint16_t sum = 0;
            for (uint8_t c = 0; c < sizeof counts / sizeof counts[0]; c++) {
                for (uint16_t k = 0; k < 700; k++) dst[k] = 0xEE;
                copy(counts[c]);
                for (uint16_t k = 0; k < 700; k++) { s1 += dst[k]; sum += s1; }
                sum += last;
            }
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

// Constant trip counts, each returning the counter after the loop. A
// count up to 256 takes one page, and a larger one starts with a
// partial page unless it is a multiple of 256.
TEST_CASE("page loops sim: constant trip counts") {
  const auto [a, b] = finished_paths(R"c(
        #include <stdint.h>
        uint16_t s1;
        uint8_t src[700];
        uint8_t dst[700];
        #define COPY(name, n) \
            uint16_t name(void) { \
                uint16_t i; \
                for (i = 0; i < n; i++) dst[i] = src[i]; \
                return i; \
            }
        COPY(c1, 1)
        COPY(c255, 255)
        COPY(c256, 256)
        COPY(c257, 257)
        COPY(c512, 512)
        COPY(c600, 600)
        uint16_t check(uint16_t sum) {
            for (uint16_t k = 0; k < 700; k++) {
                s1 += dst[k]; sum += s1;
                dst[k] = 0;
            }
            return sum;
        }
        int main(void) {
            for (uint16_t k = 0; k < 700; k++) src[k] = (uint8_t)(k ^ (k >> 3));
            uint16_t sum = 0;
            sum = check(sum + c1());
            sum = check(sum + c255());
            sum = check(sum + c256());
            sum = check(sum + c257());
            sum = check(sum + c512());
            sum = check(sum + c600());
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

// Source and destination overlap, one byte apart in each direction. The
// rewrite keeps the order of the accesses, so the forward copy still
// spreads the first byte over the buffer.
TEST_CASE("page loops sim: overlapping source and destination") {
  const auto [a, b] = finished_paths(R"c(
        #include <stdint.h>
        uint16_t s1;
        uint8_t buf[700];
        void up(uint8_t *p, uint16_t n) {
            for (uint16_t i = 0; i < n; i++) p[i + 1] = p[i];
        }
        void down(uint8_t *p, uint16_t n) {
            for (uint16_t i = 0; i < n; i++) p[i] = p[i + 1];
        }
        int main(void) {
            for (uint16_t k = 0; k < 700; k++) buf[k] = (uint8_t)(k * 3);
            down(buf + 10, 600);
            uint16_t sum = 0;
            for (uint16_t k = 0; k < 700; k++) { s1 += buf[k]; sum += s1; }
            up(buf + 5, 400);
            for (uint16_t k = 0; k < 700; k++) { s1 += buf[k]; sum += s1; }
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

// The other shapes of a counted loop: `<=`, `!=` with a variable count,
// a signed counter, a body with a branch and a call, a volatile
// destination, and a counter of one page read as a value.
TEST_CASE("page loops sim: other loop shapes") {
  const auto [a, b] = finished_paths(R"c(
        #include <stdint.h>
        uint16_t s1;
        uint8_t src[700];
        uint8_t dst[700];
        volatile uint8_t vdst[300];
        uint8_t twice(uint8_t x) { return (uint8_t)(x + x); }
        void le(void) { for (uint16_t i = 0; i <= 299; i++) dst[i] = src[i] + 1; }
        void ne(uint16_t n) { for (uint16_t i = 0; i != n; i++) dst[i] = src[i] ^ 0x55; }
        void sgn(void) { for (int i = 0; i < 520; i++) dst[i] = src[i] - 3; }
        void branchy(void) {
            for (uint16_t i = 0; i < 650; i++)
                if (src[i] & 1)
                    dst[i] = twice(src[i]);
        }
        void vol(void) { for (uint16_t i = 0; i < 300; i++) vdst[i] = src[i]; }
        void value(void) { for (uint16_t i = 0; i < 200; i++) dst[i] = (uint8_t)(i + i / 3); }
        uint16_t check(uint16_t sum) {
            for (uint16_t k = 0; k < 700; k++) {
                s1 += dst[k]; sum += s1;
                dst[k] = 0;
            }
            return sum;
        }
        int main(void) {
            for (uint16_t k = 0; k < 700; k++) src[k] = (uint8_t)(k ^ (k >> 2));
            uint16_t sum = 0;
            le();
            sum = check(sum);
            ne(0);
            sum = check(sum);
            ne(513);
            sum = check(sum);
            sgn();
            sum = check(sum);
            branchy();
            sum = check(sum);
            vol();
            for (uint16_t k = 0; k < 300; k++) sum += vdst[k];
            value();
            sum = check(sum);
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

// A copy of N bytes steps a byte index in each pass, and the pointers
// only once a page. The 16-bit counter and the two pointers stepped in
// each pass that it replaces took about 50 cycles a byte by the count of
// their instructions.
const char* const kCopyTiming = R"c(
    #include <stdint.h>
    uint8_t src[600];
    uint8_t dst[600];
    void copy(uint8_t *d, const uint8_t *s, uint16_t n) {
        for (uint16_t i = 0; i < n; i++)
            d[i] = s[i];
    }
    int main(void) {
        copy(dst, src, N);
        return dst[0];
    }
    )c";

TEST_CASE("page loops sim: a copy steps the pointers once a page") {
  CHECK(cycles_per_byte(kCopyTiming) < 30);
  const std::string text = codegen(with_n(kCopyTiming, 1), true);
  CHECK(text.find("@pageloop@") != std::string::npos);
}

// Nests over whole rows of 2-D arrays: a clear, a pass that reads the
// next row of the array it writes, a swap of two arrays of four pages, a
// nest whose inner loop calls a function, and a volatile array. The
// outer counter is read after its nest. A nest whose inner loop stops
// short of the row stays two loops, and gives the same result.
TEST_CASE("page loops sim: nests over whole rows") {
  const auto [a, b] = finished_paths(R"c(
        #include <stdint.h>
        uint16_t s1;
        uint8_t T[11][11];
        uint8_t FB[8][128];
        uint8_t MB[8][128];
        volatile uint8_t V[5][7];
        uint8_t twice(uint8_t x) { return (uint8_t)(x + x); }
        uint8_t clear(void) {
            uint8_t y;
            for (y = 0; y < 11; y++)
                for (uint8_t x = 0; x < 11; x++)
                    T[y][x] = 0;
            return y;
        }
        void shift(void) {
            for (uint8_t y = 0; y < 10; y++)
                for (uint8_t x = 0; x < 11; x++)
                    T[y][x] = T[y + 1][x] - T[y][x];
        }
        void swap(void) {
            for (uint8_t s = 0; s < 8; s++)
                for (uint8_t g = 0; g < 128; g++) {
                    uint8_t t = FB[s][g];
                    FB[s][g] = MB[s][g];
                    MB[s][g] = t;
                }
        }
        void calls(void) {
            for (uint8_t y = 0; y < 11; y++)
                for (uint8_t x = 0; x < 11; x++)
                    T[y][x] = twice(T[y][x]);
        }
        void vol(void) {
            for (uint8_t y = 0; y < 5; y++)
                for (uint8_t x = 0; x < 7; x++)
                    V[y][x] = T[y][x];
        }
        void part(void) {
            for (uint8_t y = 0; y < 11; y++)
                for (uint8_t x = 0; x < 10; x++)
                    T[y][x] = 9;
        }
        uint16_t check(uint16_t sum) {
            for (uint8_t y = 0; y < 11; y++)
                for (uint8_t x = 0; x < 11; x++) {
                    s1 += T[y][x];
                    sum += s1;
                }
            return sum;
        }
        int main(void) {
            for (uint16_t k = 0; k < 1024; k++) {
                FB[k >> 7][k & 127] = (uint8_t)k;
                MB[k >> 7][k & 127] = (uint8_t)(k >> 2);
            }
            for (uint8_t k = 0; k < 121; k++) T[k / 11][k % 11] = (uint8_t)(k * 5);
            uint16_t sum = clear();
            sum = check(sum);
            for (uint8_t k = 0; k < 121; k++) T[k / 11][k % 11] = (uint8_t)(k * 5);
            shift();
            sum = check(sum);
            calls();
            sum = check(sum);
            vol();
            for (uint8_t y = 0; y < 5; y++) sum += V[y][6];
            part();
            sum = check(sum);
            swap();
            for (uint16_t k = 0; k < 1024; k += 9) sum += FB[k >> 7][k & 127] + MB[k >> 7][k & 127];
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

// A clear of a 2-D array of 121 bytes is one loop with its index in X.
TEST_CASE("page loops sim: a nest over a small array is one loop") {
  const std::string text = codegen(R"c(
        #include <stdint.h>
        uint8_t T[11][11];
        void clear(void) {
            for (uint8_t y = 0; y < 11; y++)
                for (uint8_t x = 0; x < 11; x++)
                    T[y][x] = 0;
        }
        )c",
                                   true);
  CHECK(text.find("STA   T,X") != std::string::npos);
  CHECK(text.find("#$79") != std::string::npos);
}

}  // namespace c6502::suite
