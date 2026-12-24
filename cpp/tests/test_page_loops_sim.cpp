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

// `value` reads a counter of one page as a value, which the one-page
// rewrite allows, and `ne(0)` takes the guard that skips a page loop
// of no passes.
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
// only once a page. Without the pass, the 16-bit counter and the two
// pointers stepped in each pass cost about 50 cycles a byte, counted
// from their instructions, so a bound of 30 separates the two.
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

// `clear` reads the outer counter after its nest, and `part`, whose
// inner loop stops short of the row, stays two loops.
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

// Two copies in a row whose second continues the first. MAP at 0x6000
// is three pages and HP at 0x6300 follows it, as MAP_PACKED and OBJ_HP
// do in Ultima I's out_entry. The fused loop copies four pages, so no
// access of `HP,X` is left.
const char* const kAdjacentCopies = R"c(
    #include <stdint.h>
    extern uint8_t MAP [[c6502::address(0x6000)]][0x300];
    extern uint8_t HP [[c6502::address(0x6300)]][0x100];
    uint8_t src[0x400];
    void save(void) {
        for (uint16_t i = 0; i < sizeof MAP; i++)
            MAP[i] = src[i];
        for (uint16_t i = 0; i < sizeof HP; i++)
            HP[i] = src[sizeof MAP + i];
    }
    int main(void) {
        for (uint16_t k = 0; k < sizeof src; k++) src[k] = (uint8_t)(k * 7 + (k >> 8));
        save();
        uint16_t sum = 0;
        for (uint16_t k = 0; k < 0x400; k++) sum = (uint16_t)(sum * 3 + *(uint8_t *)(0x6000 + k));
        return (int)(sum & 0x7FFF);
    }
    )c";

TEST_CASE("page loops sim: a copy into the object after another fuses with it") {
  const auto [a, b] = finished_paths(kAdjacentCopies);
  CHECK(a == b);
  const std::string text = codegen(kAdjacentCopies, true);
  CHECK(text.find("HP,X") == std::string::npos);
  CHECK(text.find("#$04") != std::string::npos);
}

// Of these loops in a row, only `walk`'s fuse. `gap`'s second object
// starts a byte after the first ends, `between` stores between the
// loops, and `other` stores another value. `byte`'s loops continue each
// other, but the fused loop would need a byte counter past 255. The two
// byte loops of `walk` fill one array and fuse into one of 15 passes,
// after which `walk` returns both counters. `keep` returns a value that
// its second loop computes.
TEST_CASE("page loops sim: loops in a row that don't continue each other") {
  const auto [a, b] = finished_paths(R"c(
        #include <stdint.h>
        extern uint8_t A [[c6502::address(0x6000)]][0x100];
        extern uint8_t B [[c6502::address(0x6101)]][0x10];
        uint8_t src[0x200];
        uint8_t arr[0x140];
        volatile uint8_t mark;
        void gap(void) {
            for (uint16_t i = 0; i < sizeof A; i++) A[i] = src[i];
            for (uint16_t i = 0; i < sizeof B; i++) B[i] = src[sizeof A + i];
        }
        void between(void) {
            for (uint8_t i = 0; i < 10; i++) arr[i] = src[i];
            mark = arr[3];
            for (uint8_t i = 0; i < 5; i++) arr[10 + i] = src[10 + i];
        }
        void other(void) {
            for (uint8_t i = 0; i < 10; i++) arr[i] = 1;
            for (uint8_t i = 0; i < 5; i++) arr[10 + i] = 2;
        }
        void byte(void) {
            for (uint8_t i = 0; i < 200; i++) arr[i] = src[i];
            for (uint8_t i = 0; i < 100; i++) arr[200 + i] = src[200 + i];
        }
        uint8_t keep(uint8_t x) {
            uint8_t t = 0;
            for (uint8_t i = 0; i < 10; i++) arr[i] = x;
            for (uint8_t j = 0; j < 5; j++) {
                t = (uint8_t)(x * 3 + 1);
                arr[10 + j] = x;
            }
            return t;
        }
        uint8_t walk(void) {
            uint8_t i, j;
            for (i = 0; i < 10; i++) arr[i] = 7;
            for (j = 0; j < 5; j++) arr[10 + j] = 7;
            return (uint8_t)(i + j);
        }
        uint16_t check(uint16_t sum) {
            for (uint16_t k = 0; k < sizeof arr; k++) { sum = (uint16_t)(sum * 3 + arr[k]); arr[k] = 0; }
            for (uint16_t k = 0; k < 0x111; k++) sum = (uint16_t)(sum * 5 + *(uint8_t *)(0x6000 + k));
            return sum;
        }
        int main(void) {
            for (uint16_t k = 0; k < sizeof src; k++) src[k] = (uint8_t)(k ^ (k >> 3));
            uint16_t sum = 0;
            gap();
            sum = check(sum);
            between();
            sum = check(sum + mark);
            other();
            sum = check(sum);
            byte();
            sum = check(sum);
            sum = check(sum + walk());
            sum = check(sum + keep(9));
            return (int)(sum & 0x7FFF);
        }
        )c");
  CHECK(a == b);
}

TEST_CASE("page loops sim: the rewrite of a loop keeps its pointer's type") {
  // `page_loop` held a reference to the type of a base pointer's symbol
  // while `fresh` added the temporaries of the rewrite, and the symbol
  // table moves its entries when it grows. When it grew there, the
  // compile read freed memory and crashed. Whether the table grows at
  // that point depends on how many symbols come before, so the case is
  // the whole program that crashed.
  const PipelineReturns r = finished_paths(R"c(#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1;
uint8_t g1 = 7, g2;
[[c6502::zeropage]] static uint8_t m0 = 3;
static uint8_t m1 = 0;
#define buf ((uint8_t *)0x5000)
uint8_t h0(uint8_t q) {
  uint8_t s = 0, i = 4;
  do {
    s += g0;
    s ^= m0;
    buf[(q + i) & 31] += s;
  } while (--i);
  return s + g1;
}
uint8_t h1(void) {
  return g0 ^ g2 ^ m1;
}
[[c6502::preserves_x, c6502::preserves_y]] char f0(void) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t t1 = 17;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i1 = 0;
  if (t1) {
    if (t1 != 0xFF) {
      s = t1;
      t1 = 239;
      m1 = s;
      buf[t0 & 7] = t1;
    }
  } else {
    {
      q = (uint8_t *)((uint16_t)r ^ 0x0200);
      *r = t0;
      *q = g1;
    }
  }
  i1 = 0;
  do {
    if (g2 < (uint8_t)(i1 ^ m1)) {
      t1 = 2;
      m0 = i1;
    } else {
      t0 = i1;
      t0 = t1;
    }
  } while (++i1 < 2);
  return h0(m1);
}
uint8_t f1(uint8_t a) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i2 = 0;
  if (1) {
    a = 0x7F;
    if (g1 >= a) {
      a = t0;
    }
  }
  i2 = 7;
  do {
    if (g2 == 0x7F) break;
  } while (--i2);
  ++t0;
  return 0;
}
[[c6502::preserves_y]] static bool f2(uint8_t a) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 0xFF;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 2;
  uint8_t i3 = 0;
  uint8_t i4 = 0;
  uint8_t i5 = 0;
  i3 = 5;
  for (;;) {
    if (i3 == 1) break;
    s = a;
    a = m0;
    m0 = s;
    if (m0 >= 2) {
      if (!0) {
        p[a & 7] = 0;
        ++t0;
      } else {
        buf[i3 & 31] = 0;
      }
    } else {
      if ((uint16_t)r < 0x5700) r += 0x0100;
    }
    i3--;
  }
  i4 = 0;
  do {
    --a;
  } while (++i4 < 4);
  i4 = g2;
  i5 = 2;
  do {
    m1 = 0x7F;
    m1 = 0x80;
  } while (--i5);
  i5 = 0x80;
  return 0 >> (0 & 7);
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  mix(f0());
  if (f0()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1(0));
  if (f1(0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f2(0x20));
  if (f2(0x20)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f0());
  if (f0()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1(0));
  if (f1(0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f2(0x80));
  if (f2(0x80)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  for (uint16_t i = 48; i < 0x0A00; i += 256) mix(buf[i]);
  return acc & 0x7FFF;
}
)c");
  CHECK(r.unoptimized == r.optimized);
}

TEST_CASE("page loops sim: a copy of a global back into itself before a loop") {
  // `b0 = g1; g1 = b0` gives each of b0 and g1 a copy of the other as
  // its definition. g1 isn't renamed by SSA, and the walk through the
  // copies from the loop's counter went around the two forever, so the
  // compile never ended.
  const PipelineReturns r = finished_paths(R"c(#include <stdint.h>
static uint8_t g1 = 7;
uint8_t gc = 5;
int8_t f0(void) {
  uint8_t b0 = g1;
  g1 = b0;
  for (gc = 0; gc < 7; gc++) {
    --b0;
  }
  return 1;
}
int main(void) { return f0() + gc; }
)c");
  CHECK(r.unoptimized == 8);
  CHECK(r.optimized == 8);
}

TEST_CASE("page loops sim: a global read or written beside the counter") {
  // Each program reads or writes a global in a loop's test, in the outer
  // loop of a nest, or in or between two loops in a row. Its result
  // differs when the pass drops that read or write.
  struct Case {
    const char* source;
    int expected;
  };
  const Case cases[] = {
      // The test's side effect also runs on the pass that ends the loop.
      {R"c(unsigned char h;
int main(void) { for (unsigned m = 0; h++, m < 1; m++) { h = 0; } return h; }
)c", 1},
      {R"c(unsigned char h;
int main(void) { unsigned m = 0; while (h++, m < 1) { h = 0; m++; } return h; }
)c", 1},
      {R"c(unsigned char h;
static unsigned char f(void) { h++; return 1; }
int main(void) { for (unsigned m = 0; f() && m < 3; m++) ; return h; }
)c", 4},
      // The value that the last test read is returned after the loop.
      {R"c(unsigned char h;
int main(void) {
  unsigned char t = 0;
  for (unsigned m = 0; t = h, m < 300; m++) h++;
  return t;
}
)c", 44},
      // The outer loop of a nest over one array writes a global.
      {R"c(#include <stdint.h>
uint8_t a[4][8];
uint8_t row, sum;
int main(void) {
  for (uint8_t y = 0; y < 4; y++) {
    row = y;
    for (uint8_t x = 0; x < 8; x++) a[y][x] = 1;
  }
  for (uint8_t y = 0; y < 4; y++)
    for (uint8_t x = 0; x < 8; x++) sum += a[y][x];
  return row * 100 + sum;
}
)c", 332},
      // A loop that the next one continues writes a global.
      {R"c(#include <stdint.h>
uint8_t a[512];
uint8_t last;
int main(void) {
  for (uint16_t i = 0; i < 256; i++) { a[i] = 1; last = (uint8_t)i; }
  for (uint16_t i = 0; i < 256; i++) a[256 + i] = 1;
  return last + a[0] + a[511];
}
)c", 257},
      // A global is written between two such loops.
      {R"c(#include <stdint.h>
uint8_t a[512];
uint8_t g;
int main(void) {
  for (uint16_t i = 0; i < 256; i++) a[i] = 1;
  g = 5;
  for (uint16_t i = 0; i < 256; i++) a[256 + i] = 1;
  return g + a[0] + a[511];
}
)c", 7},
  };
  for (const Case& c : cases) {
    INFO(c.source);
    const PipelineReturns r = finished_paths(c.source);
    CHECK(r.unoptimized == c.expected);
    CHECK(r.optimized == c.expected);
  }
}

TEST_CASE("page loops sim: a value that the loop's test computes is read after the loop") {
  // The value after the loop is the one of the test that ends it, one
  // step past the last pass. Where the trip count is a variable, that
  // test is also the only one when the count is 0.
  struct Case {
    const char* source;
    int expected;
  };
  const Case cases[] = {
      {R"c(#include <stdint.h>
uint8_t a[300], g;
int main(void){ unsigned t=0; for (unsigned m=0; t=m+5, m<100; m++) { a[m]=1; g++; } return t; }
)c", 105},
      {R"c(#include <stdint.h>
uint8_t a[300]; uint8_t g;
int main(void){ unsigned t=0; for (unsigned m=0; t=m*3, m<200; m++) { a[m]=1; g=(uint8_t)t; } return t+g; }
)c", 685},
      {R"c(#include <stdint.h>
uint8_t a[700]; volatile unsigned vn=0, vk=7;
int main(void){ unsigned n=vn,k=vk,t=0; for (unsigned m=0; t=k*3+1, m<n; m++) a[m]=1; return t+a[0]; }
)c", 22},
      {R"c(#include <stdint.h>
uint8_t a[700]; volatile unsigned vn=600, vk=7;
int main(void){ unsigned n=vn,k=vk,t=0; for (unsigned m=0; t=k*3+1, m!=n; m++) a[m]=1; return t+a[599]; }
)c", 23},
      {R"c(#include <stdint.h>
uint8_t a[700];
int main(void){ uint8_t*p=a; for (unsigned m=0; p=a+m, m<250; m++) a[m]=1; *p=9; return a[250]*10+a[249]; }
)c", 91},
      {R"c(#include <stdint.h>
uint8_t a[20][32];
int main(void){ unsigned t=0; for (unsigned y=0; t=y*32, y<20; y++) for (unsigned x=0;x<32;x++) a[y][x]=1; return t+a[19][31]; }
)c", 641},
      {R"c(#include <stdint.h>
uint8_t g; [[gnu::noinline]] void s(void){g++;}
int main(void){ unsigned t; for (unsigned m=0; t=m*5+3, m<40; m++) s(); return t+g; }
)c", 243},
  };
  for (const Case& c : cases) {
    INFO(c.source);
    const PipelineReturns r = finished_paths(c.source);
    CHECK(r.unoptimized == c.expected);
    CHECK(r.optimized == c.expected);
  }
}

}  // namespace c6502::suite
