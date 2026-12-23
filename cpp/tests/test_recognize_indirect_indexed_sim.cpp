// Loads and stores through a pointer and a byte index, which the TAC
// pass `recognize_indirect_indexed` turns into `(zp),Y` accesses, read
// and write the right bytes in both pipelines.
#include <cstdint>
#include <string>
#include <tuple>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

namespace recognize_indirect_indexed_const_offset {
// `Load(ptr + k)` / `Store(v, ptr + k)` with a constant byte
// offset `0 <= k <= 255` folds to an indirect-indexed node whose
// index is `ConstUChar(k)`, lowered as `LDY #k`.
TEST_CASE("recognize_indirect_indexed: offset read and write end to end") {
  std::string src = R"c(#include <stdint.h>
static uint8_t data[4] = {1, 2, 3, 4};
uint8_t *gp;
void f(uint8_t *p) { p[1]++; p[2] += 3; gp[3]--; }
int main(void) {
    gp = data;
    f(data);
    return data[0] + 10 * data[1] + 100 * data[2]
        + 1000 * data[3];
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(src, optimize).run(5'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.return_int() == 1 + 30 + 600 + 3000);
  }
}

TEST_CASE("recognize_indirect_indexed: offset access end to end") {
  // Loads at offsets 0 and 255, and a store of a negative
  // `signed char` constant, which must be stored as its 2's
  // complement byte.
  std::string src = R"c(#include <stdint.h>
static uint8_t data[256];
static volatile uint8_t a, b;
void f(uint8_t *p, int8_t *q) {
    a = p[0];
    b = p[255];
    q[7] = -122;
}
int main(void) {
    data[0] = 0x11; data[255] = 0x99;
    f(data, (int8_t *)data);
    return 0;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto s = build_sim(src, optimize);
    auto out = s.run(5'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.memory[s.symbol("a")] == 0x11);
    CHECK(out.memory[s.symbol("b")] == 0x99);
    CHECK(out.memory[s.symbol("data") + 7] == 0x100 - 122);
  }
}

TEST_CASE("recognize_indirect_indexed: wide member end to end") {
  // A 2-byte member read, written, and updated in place through a
  // pointer, and through a pointer the function computes, which
  // stays in DPTR for the last byte of the store while the reads
  // go through the computed pointer's own bytes. asm_remat had
  // taken IndirectZp's offset as part of the pointer's address,
  // and dropped the store of that pointer's high byte.
  std::string src = R"c(#include <stdint.h>
struct rec { uint8_t a[13]; uint16_t gold; uint8_t b; };
static struct rec r[2];
struct rec *P;
static uint8_t less(uint16_t price) { return P->gold < price; }
static void clear(void) { P->gold = 0; }
static void add(struct rec *q) { q->gold += 5; }
static int bump(int *ptr) {
    if ((--ptr)[3] += 4) return 4;
    return 0;
}
int main(void) {
    static int arr[4] = {-1, -2, -3, -4};
    P = &r[1];
    P->gold = 1000;
    if (!less(1001) || less(1000)) return 1;
    add(P);
    if (r[1].gold != 1005) return 2;
    clear();
    if (r[1].gold != 0 || r[1].b != 0) return 3;
    if (bump(arr + 1) != 0 || arr[3] != 0) return 4;
    return 0;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(src, optimize).run(5'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.return_int() == 0);
  }
}

}  // namespace recognize_indirect_indexed_const_offset

namespace byte_index_sum {
// `p[i + k]` with a byte `i` whose largest value plus `k` fits in
// a byte is `(p),Y` with Y = `i + k`, so a word table read through a
// pointer at an even index, `p[i]` and `p[i + 1]` with `i = j << 1`,
// is `LDY i; LDA (p),Y; INY; LDA (p),Y`.
const std::string kSrc = R"c(#include <stdint.h>
static uint8_t data[300];
uint8_t *table;
uint16_t word(uint8_t j) {
    uint8_t i = j << 1;
    return ((uint16_t)table[i] << 8) | table[i + 1];
}
uint16_t odd(uint8_t i) {
    return ((uint16_t)table[i] << 8) | table[i + 1];
}
int main(void) {
    table = data;
    data[254] = 0x12; data[255] = 0x34; data[256] = 0x56;
    return (word(127) == 0x1234) + 2 * (odd(255) == 0x3456);
}
)c";
TEST_CASE("recognize_indirect_indexed: byte index sum: runs") {
  // `odd(255)` reads `table + 256`, past the byte Y can hold, so
  // it keeps its 16-bit add.
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(kSrc, optimize).run(5'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.return_int() == 3);
  }
}

}  // namespace byte_index_sum

namespace shared_byte_index {
// `p + ZeroExtend(i)` read by several 1-byte loads and stores, as
// in `p[i] &= m`, is `(p),Y` with Y = `i` in each of them, and a
// reader `(p + i) + k` with `k` outside 0-255 is `(t),Y` with `t =
// p + k`.
const std::string kSrc = R"c(#include <stdint.h>
static uint8_t screen[0x2100];
static const uint8_t mask[2] = {0xF0, 0x0F};
uint8_t *row;
void close(uint8_t *line, uint8_t x, uint8_t m) {
    line[x] &= mask[m];
}
void open(uint8_t *line, uint8_t x, uint8_t m) {
    const uint8_t *background = line + 0x2000;
    line[x] |= background[x] & mask[m];
}
void open_global(uint8_t x) {
    uint8_t v = row[x];
    row = screen;
    row[x] = v | 1;
}
int main(void) {
    for (uint16_t k = 0; k < 0x100; k++) {
        screen[k] = (uint8_t)k;
        screen[k + 0x2000] = 0xFF;
    }
    close(screen + 0x10, 0xF5, 0);
    open(screen + 0x10, 0x05, 1);
    row = screen + 0x80;
    open_global(0x20);
    return screen[0x105] + screen[0x15] * 256 + screen[0x20];
}
)c";
TEST_CASE("recognize_indirect_indexed: shared byte index: runs") {
  // close: 0x05 & 0xF0 = 0x00 at 0x105. open: 0x15 | (0xFF &
  // 0x0F) = 0x1F at 0x15. open_global reads row[0x20] through
  // the old row, 0xA0, and writes it with bit 0 set through the
  // new one, at 0x20.
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(kSrc, optimize).run(20'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.return_int() == 0x1F00 + 0xA1);
  }
}

}  // namespace shared_byte_index

namespace indirect_indexed_correctness {
// End-to-end: the optimized program reads/writes the right
// addresses via the indirect-indexed path.
TEST_CASE("recognize_indirect_indexed: load reads correct byte") {
  // Set up an 8-byte source array; have a zp_abi function
  // read byte 5 of it into a global. The optimized indirect-
  // indexed path should produce the same answer as the
  // unoptimized DPTR path.
  std::string src = R"c(#include <stdint.h>
static uint8_t data[8] = {0x10, 0x20, 0x30, 0x40, 0x50, 0x60, 0x70, 0x80};
static volatile uint8_t result;
[[c6502::zp_abi]]
void load(uint8_t *p, uint8_t i) {
    result = p[i];
}
int main(void) { load(data, 5); return 0; }
)c";
  auto s = build_sim(src, Pipeline::kOptimized);
  auto out = s.run(5'000'000);
  CHECK_FALSE(out.timed_out);
  auto result_addr = s.symbol("result");
  CHECK(out.memory[result_addr] == 0x60);
}

TEST_CASE("recognize_indirect_indexed: store writes correct byte") {
  std::string src = R"c(#include <stdint.h>
static uint8_t dest[8];
[[c6502::zp_abi]]
void store(uint8_t *p, uint8_t i, uint8_t v) {
    p[i] = v;
}
int main(void) { store(dest, 3, 0xAB); return 0; }
)c";
  auto s = build_sim(src, Pipeline::kOptimized);
  auto out = s.run(5'000'000);
  CHECK_FALSE(out.timed_out);
  auto dest_addr = s.symbol("dest");
  CHECK(out.memory[dest_addr + 3] == 0xAB);
}

TEST_CASE("recognize_indirect_indexed: unoptimized still works") {
  // The pass only fires under -O. Verify both modes
  // produce the same result.
  std::string src = R"c(#include <stdint.h>
static uint8_t data[8] = {1, 2, 3, 4, 5, 6, 7, 8};
static volatile uint8_t result;
[[c6502::zp_abi]]
void load(uint8_t *p, uint8_t i) {
    result = p[i];
}
int main(void) { load(data, 4); return 0; }
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto s = build_sim(src, optimize);
    auto out = s.run(5'000'000);
    CHECK_FALSE(out.timed_out);
    auto result_addr = s.symbol("result");
    CHECK(out.memory[result_addr] == 5);
  }
}

TEST_CASE("recognize_indirect_indexed: negative signed char index") {
  // `p[i]` with `int8_t i = -1` addresses p - 1. The fold
  // accepted the SignExtend of i, and `(p),Y` read p + 255.
  std::string src = R"c(#include <stdint.h>
uint8_t data[8] = {10, 11, 12, 13, 14, 15, 16, 17};
uint8_t ld(const uint8_t *p, int8_t i) { return p[i]; }
void st(uint8_t *p, int8_t i, uint8_t v) { p[i] = v; }
int main(void) {
    uint8_t r = ld(data + 4, -1);
    st(data + 4, -2, 99);
    return r + (data[2] == 99) * 100;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(src, optimize).run(5'000'000);
    CHECK(out.return_int() == 113);
  }
}

TEST_CASE("recognize_indirect_indexed: a far offset added before the loop reads the right bytes") {
  // `p + 300` and `p + 1000` are computed once, in the loops'
  // preheaders, and `p` differs between the calls.
  std::string src = R"c(#include <stdint.h>
uint8_t buf[1300];
uint8_t dst[200];
void copy_far(const uint8_t *p) {
    for (uint8_t i = 0; i < 200; i++)
        dst[i] = p[300 + i];
}
void fill_far(uint8_t *p, uint8_t n) {
    for (uint8_t i = 0; i < n; i++)
        p[1000 + i] = i;
}
int main(void) {
    for (uint16_t k = 0; k < sizeof buf; k++)
        buf[k] = (uint8_t)(k >> 2);
    copy_far(buf);
    uint8_t a = dst[0] + dst[199];
    copy_far(buf + 1);
    uint8_t b = dst[3];
    fill_far(buf + 2, 50);
    return a + (b == (304 >> 2)) * 1000 + (buf[1051] == 49) * 2000 + (buf[1052] == (uint8_t)(1052 >> 2)) * 4000;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(src, optimize).run(5'000'000);
    CHECK_FALSE(out.timed_out);
    CHECK(out.return_int() == (300 >> 2) + (499 >> 2) + 1000 + 2000 + 4000);
  }
}

TEST_CASE("recognize_indirect_indexed: p[0] on a pointer whose address is taken") {
  std::string src = R"c(#include <stdint.h>
uint8_t data[4] = {5, 6, 7, 8};
void step(uint8_t **q) { *q += 2; }
uint8_t first(uint8_t *p) {
    step(&p);
    return p[0];
}
int main(void) { return first(data); }
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(src, optimize).run(5'000'000);
    CHECK(out.return_int() == 7);
  }
}

}  // namespace indirect_indexed_correctness

namespace shared_index {

// This is Ultima I's sky_wipe, cut down. Each line reads the screen at
// `line[0x1F + k]` and two tables' rows at `row[k]`, where the rows are
// pointers stepped by 3 past a `continue`. Based 0x1F lower, the rows
// take the screen's index, so no access swaps Y for `k`.
const char* const kSkyWipe = R"c(#include <stdint.h>
uint8_t MASK[120][3];
uint8_t PIX[120][3];
uint8_t SCREEN[64][40];
uint8_t top = 1;
void wipe(void) {
    for (uint8_t i = 0; i < 120; i++) {
        uint8_t line = (uint8_t)(top + i);
        if (line < 3 || line >= 50)
            continue;
        uint8_t *screen = SCREEN[line];
        for (uint8_t k = 0; k < 3; k++) {
            uint8_t col = 0x1F + k;
            screen[col] = (screen[col] & MASK[i][k]) | PIX[i][k];
        }
    }
}
int main(void) {
    for (uint8_t r = 0; r < 120; r++)
        for (uint8_t k = 0; k < 3; k++) {
            MASK[r][k] = (uint8_t)(0xF0 | (r + k));
            PIX[r][k] = (uint8_t)(r * 3 + k);
        }
    for (uint8_t r = 0; r < 64; r++)
        for (uint8_t c = 0; c < 40; c++) SCREEN[r][c] = (uint8_t)(r ^ c);
    wipe();
    uint16_t sum = 0;
    for (uint8_t r = 0; r < 64; r++)
        for (uint8_t c = 0x1E; c < 0x23; c++) sum = (uint16_t)(sum * 5 + SCREEN[r][c]);
    return (int)(sum & 0x7FFF);
}
)c";

TEST_CASE("recognize_indirect_indexed: table rows rebased to share the screen's index") {
  const auto [a, b] = both_paths(kSkyWipe);
  CHECK(a == b);
  const std::string text = codegen(kSkyWipe, true);
  CHECK(search(R"(#<\(MASK-31\))", text));
  CHECK(search(R"(#<\(PIX-31\))", text));
}

// The rebase doesn't fire where `k + c` can pass 0xFF, which would
// wrap the shared index to the start of the page, or where the row
// doesn't start at an object's address, which would take a subtract at
// run time. Each program gives under -O what it gives without.
TEST_CASE("recognize_indirect_indexed: rows that keep their own index") {
  const char* const src = R"c(#include <stdint.h>
uint8_t T[20][32];
uint8_t BIG[300];
uint8_t n = 30;
void wide(void) {
    for (uint8_t i = 0; i < 20; i++) {
        uint8_t *out = BIG + i;
        for (uint8_t k = 0; k < n; k++) {
            uint8_t col = 0xF0 + k;
            out[col] ^= T[i][k];
        }
    }
}
void rows(const uint8_t *from, uint8_t *to) {
    for (uint8_t i = 0; i < 20; i++, from += 32, to += 3) {
        for (uint8_t k = 0; k < 4; k++) {
            uint8_t col = 0x20 + k;
            to[col] += from[k];
        }
    }
}
int main(void) {
    for (uint16_t k = 0; k < 300; k++) BIG[k] = (uint8_t)(k * 7);
    for (uint8_t r = 0; r < 20; r++)
        for (uint8_t k = 0; k < 32; k++) T[r][k] = (uint8_t)(r * 32 + k);
    wide();
    rows(&T[0][0], BIG);
    uint16_t sum = 0;
    for (uint16_t k = 0; k < 300; k++) sum = (uint16_t)(sum * 3 + BIG[k]);
    return (int)(sum & 0x7FFF);
}
)c";
  const auto [a, b] = both_paths(src);
  CHECK(a == b);
  CHECK_FALSE(search(R"(-240\)|-32\))", codegen(src, true)));
}

// `after` reads its stepped row pointer after the `do` loop, and
// `inside` reads it in the body after the step. A rebased start would
// leave those reads 0x1F short, so each row keeps its own index, and the
// program gives under -O what it gives without.
TEST_CASE("recognize_indirect_indexed: a stepped row read past its step") {
  const char* const src = R"c(#include <stdint.h>
uint8_t MASK[120][3];
uint8_t PIX[120][3];
uint8_t SCREEN[64][40];
const uint8_t *last;
void after(void) {
    const uint8_t *row = &MASK[0][0];
    uint8_t i = 0;
    do {
        uint8_t *screen = SCREEN[i & 63];
        for (uint8_t k = 0; k < 3; k++) {
            uint8_t col = 0x1F + k;
            screen[col] ^= row[k];
        }
        row += 3;
    } while (++i < 100);
    last = row;
}
void inside(void) {
    const uint8_t *row = &PIX[0][0];
    for (uint8_t i = 0; i < 100; i++) {
        uint8_t *screen = SCREEN[i & 63];
        for (uint8_t k = 0; k < 3; k++) {
            uint8_t col = 0x1F + k;
            screen[col] += row[k];
        }
        row += 3;
        screen[5] = row[0];
    }
}
int main(void) {
    for (uint8_t r = 0; r < 120; r++)
        for (uint8_t k = 0; k < 3; k++) {
            MASK[r][k] = (uint8_t)(r * 5 + k);
            PIX[r][k] = (uint8_t)(r ^ (k << 4));
        }
    after();
    inside();
    uint16_t sum = (uint16_t)(last - &MASK[0][0]) + *last;
    for (uint8_t r = 0; r < 64; r++)
        for (uint8_t c = 0; c < 0x23; c++) sum = (uint16_t)(sum * 3 + SCREEN[r][c]);
    return (int)(sum & 0x7FFF);
}
)c";
  const auto [a, b] = both_paths(src);
  CHECK(a == b);
}

// `a2.v[g0 & 1] &= 6` loads and stores through one address `p + 1`, and
// each access defined its own `<p>.y1 = i + 1`, which the IR checks
// stopped as a name defined twice. The sum is now defined once, after
// `p`'s definition, and both accesses use it. build_sim runs the IR
// checks.
TEST_CASE("recognize_indirect_indexed: a load and a store share the index sum") {
  const std::string src = R"c(
struct T { unsigned char s; unsigned char v[2]; };
unsigned char g0 = 1;
unsigned char f1(struct T a2) {
  a2.v[g0 & 1] &= 6;
  return a2.v[1];
}
struct T t = {1, {2, 7}};
int main(void) { return f1(t); }
)c";
  CHECK(both_paths(src) == PipelineReturns{6, 6});
}

}  // namespace shared_index

}  // namespace
}  // namespace c6502::suite
