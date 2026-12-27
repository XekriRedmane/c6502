// Runs of programs with automatic objects of an alignment above 1, which
// go in their function's aligned area on the soft stack
// (src/c99_to_tac_aligned.cpp). Each program checks its objects'
// addresses and contents itself and returns 0, on the TAC interpreter
// and in both pipelines, and the soft stack's pointers have their
// starting values again when it returns.
#include <cstdint>
#include <initializer_list>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

// The start of every program. `at` returns whether `p` is a multiple of
// `a`, a power of two.
const std::string kHead = R"c(#include <stddef.h>
#include <stdint.h>
static _Bool at(const volatile void *p, unsigned a) { return ((uintptr_t)p & (a - 1)) == 0; }
)c";

std::int64_t start_of(const sim::Simulation& sim) {
  const auto at = static_cast<std::size_t>(sim.runtime.boot_addr);
  return sim.cpu.memory[at + 1] | sim.cpu.memory[at + 5] << 8;
}

// Runs `sim` with SSP starting at `ssp`, and checks that it returns 0
// and leaves SSP and FP as they were.
void run_from(sim::Simulation sim, std::int64_t ssp) {
  CAPTURE(ssp);
  // The boot stub starts with `LDA #<ssp; STA SSP; LDA #>ssp; STA SSP+1`.
  const auto boot = static_cast<std::size_t>(sim.runtime.boot_addr);
  sim.cpu.memory[boot + 1] = static_cast<std::uint8_t>(ssp);
  sim.cpu.memory[boot + 5] = static_cast<std::uint8_t>(ssp >> 8);
  const sim::SimResult result = sim.run(20'000'000);
  CHECK(result.return_int_signed() == 0);
  CHECK(static_cast<std::int64_t>(result.word(sim.runtime.ssp)) == ssp);
  if (const auto fp = sim.symbols.find("FP"); fp != sim.symbols.end()) {
    CHECK(result.word(fp->second) == 0);
  }
}

// Checks that `body` returns 0 everywhere, with SSP starting at each of
// `count` addresses down from the usual one.
void returns_zero(const std::string& body, int count = 1) {
  const std::string source = kHead + body;
  const auto tac = run_program(source);
  REQUIRE(tac.has_value());
  CHECK(static_cast<long long>(*tac) == 0);
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    const sim::Simulation sim = build_sim(source, pipeline);
    const std::int64_t top = start_of(sim);
    for (int k = 0; k < count; ++k) {
      run_from(sim, top - k);
    }
  }
}

TEST_CASE("aligned automatic objects: every value SSP can have at the entry") {
  returns_zero(R"c(
static int one(uint8_t v) {
    alignas(2) uint8_t a[3] = {v, 1, 2};
    return !at(a, 2) || a[0] != v || a[2] != 2;
}
static int several(uint8_t v) {
    uint8_t low[2] = {v, 9};
    alignas(16) uint8_t b[5] = {v, 3};
    alignas(256) uint8_t c[256];
    alignas(1024) uint16_t d = v;
    uint16_t *p = &d;
    for (unsigned i = 0; i < 256; i++) c[i] = (uint8_t)(i ^ v);
    if (!at(b, 16) || !at(c, 256) || !at(p, 1024)) return 1;
    if (b[0] != v || b[1] != 3 || b[4] != 0 || *p != v) return 2;
    for (unsigned i = 0; i < 256; i++) if (c[i] != (uint8_t)(i ^ v)) return 3;
    return low[0] != v || low[1] != 9;
}
int main(void) { return one(7) * 10 + several(0x5A); }
)c",
               1030);
}

TEST_CASE("aligned automatic objects: areas of sizes around a page, for each alignment") {
  for (const int align : {2, 4, 16, 128, 256, 512, 4096, 16384}) {
    for (const int size : {1, 2, 127, 129, 255, 256, 257, 511, 512, 513}) {
      CAPTURE(align);
      CAPTURE(size);
      returns_zero("static int f(uint8_t *below) {\n    alignas(" + std::to_string(align) +
                       ") uint8_t a[" + std::to_string(size) + "];\n    for (unsigned i = 0; i < " +
                       std::to_string(size) +
                       "; i++) a[i] = 1;\n    return at(a, " + std::to_string(align) +
                       ") && a[0] == 1 && a[" + std::to_string(size - 1) +
                       "] == 1 && (a + " + std::to_string(size) +
                       " <= below || a >= below + 2) ? 0 : 1;\n}\n"
                       "int main(void) { alignas(2) uint8_t top[2] = {5, 6}; "
                       "return f(top) + (top[0] != 5) + (top[1] != 6); }\n",
                   3);
    }
  }
}

TEST_CASE("aligned automatic objects: recursion, function pointers, and callers' locals") {
  returns_zero(R"c(
struct odd { uint8_t b[3]; };
static uint8_t deep(uint8_t n, struct odd o, uint8_t *up) {
    uint8_t mark[3] = {n, 0xA5, o.b[2]};
    alignas(8) uint8_t a[5] = {n, o.b[0]};
    alignas(256) struct odd big = o;
    uint8_t bad = !at(a, 8) || !at(&big, 256);
    if (up) up[1]++;
    if (n) {
        struct odd next = {{o.b[1], o.b[2], (uint8_t)(o.b[0] + n)}};
        bad += deep(n - 1, next, a);
        if (a[1] != (uint8_t)(o.b[0] + 1)) bad++;
    }
    if (mark[0] != n || mark[1] != 0xA5 || mark[2] != o.b[2]) bad++;
    if (a[0] != n || a[2] || a[4] || big.b[0] != o.b[0] || big.b[2] != o.b[2]) bad++;
    return bad;
}
static uint8_t (*volatile through)(uint8_t, struct odd, uint8_t *) = deep;
int main(void) {
    long keep = 0x12345678;
    struct odd o = {{1, 2, 3}};
    uint8_t bad = deep(12, o, 0);
    bad += through(9, o, 0);
    return bad + (keep != 0x12345678) + (o.b[1] != 2);
}
)c",
               256);
}

TEST_CASE("aligned automatic objects: every way out of a function") {
  returns_zero(R"c(
struct pair { uint8_t lo, hi; };
struct three { uint8_t a, b, c; };
struct wide { alignas(4) uint8_t v[6]; };
static void sink(uint8_t *p) { p[0]++; }
static uint8_t byte_out(uint8_t n) { alignas(32) uint8_t a[4] = {n}; sink(a); if (n == 3) return a[0]; return a[1]; }
static unsigned word_out(unsigned n) { alignas(32) unsigned a[4] = {n}; sink((uint8_t *)a); return a[0]; }
static long long_out(long n) { alignas(32) long a[2] = {n}; sink((uint8_t *)a); return a[0]; }
static long long huge_out(long long n) { alignas(32) long long a[2] = {n}; sink((uint8_t *)a); return a[0]; }
static float float_out(float f) { alignas(32) float a[2] = {f}; a[1] = a[0] * 2; return a[1]; }
static struct pair pair_out(uint8_t n) { alignas(32) struct pair a = {n, 9}; sink(&a.lo); return a; }
static struct three three_out(uint8_t n) { alignas(32) struct three a = {n, 8, 9}; sink(&a.a); return a; }
static struct wide wide_out(uint8_t n) { struct wide a = {{n, 1, 2, 3, 4, 5}}; sink(a.v); return a; }
static uint8_t *pointer_out(uint8_t *p) { alignas(32) uint8_t a[4] = {1}; sink(a); return p + a[0]; }
[[c6502::return_bool_in_carry]] _Bool carry_out(uint8_t n) { alignas(32) uint8_t a[4] = {n}; sink(a); return a[0] == 4; }
static uint8_t tail_target(uint8_t *p, uint8_t n) { return p[0] + n; }
static uint8_t tail(uint8_t n) { alignas(32) uint8_t a[4] = {n}; sink(a); return tail_target(a, n); }
static void void_out(uint8_t *p) { alignas(32) uint8_t a[4] = {3}; sink(a); if (*p == 200) return; *p += a[0]; }
[[noreturn]] static void spin(void) { for (;;) {} }
static uint8_t never(uint8_t n) { alignas(32) uint8_t a[4] = {n}; sink(a); if (a[0] == 1) return 5; spin(); }
int main(void) {
    uint8_t bytes[6] = {1, 2, 3, 4, 5, 6};
    if (byte_out(3) != 4 || byte_out(4) != 0) return 1;
    if (word_out(0x12FE) != 0x12FF) return 2;
    if (long_out(0x01020304L) != 0x01020305L) return 3;
    if (huge_out(0x0102030405060708LL) != 0x0102030405060709LL) return 4;
    if (float_out(1.5f) != 3.0f) return 5;
    struct pair p = pair_out(6);
    if (p.lo != 7 || p.hi != 9) return 6;
    struct three t = three_out(6);
    if (t.a != 7 || t.b != 8 || t.c != 9) return 7;
    struct wide w = wide_out(6);
    if (w.v[0] != 7 || w.v[5] != 5 || !at(&w, 4)) return 8;
    if (wide_out(1).v[0] != 2) return 9;
    if (*pointer_out(bytes) != 3) return 10;
    if (!carry_out(3) || carry_out(4)) return 11;
    if (tail(5) != 11) return 12;
    void_out(&bytes[1]);
    if (bytes[1] != 6) return 13;
    if (byte_out(3)) bytes[5]--;
    if (never(0) != 5) return 14;
    return bytes[5] - 5;
}
)c",
               64);
}

TEST_CASE("aligned automatic objects: functions with and without a frame of their own") {
  // Under `-O`, a zp_abi function has no frame, and it restores SSP
  // before each return. A function on a cycle of calls can't use zp_abi,
  // and it has a frame, whose epilogue sets SSP. Its argument is on the
  // soft stack, or in a global when it has no parameters. Every function
  // has three returns.
  const std::string body = R"c(
struct pair { uint8_t lo, hi; };
static int all(void);
static volatile uint8_t never;
static unsigned long given;
static void sink(uint8_t *p) { p[0]++; }
static uint8_t in_a(P(uint8_t)) {
    TAKE(uint8_t)
    alignas(32) uint8_t a[4] = {n};
    sink(a);
    if (n == 3) return a[0];
    if (n == 4) return a[1] + 40;
    return OK && at(a, 32) ? n : 99;
}
static unsigned in_ax(P(unsigned)) {
    TAKE(unsigned)
    alignas(256) unsigned a[4] = {n};
    sink((uint8_t *)a);
    if (n == 0x1203) return a[0];
    if (n == 0x1204) return n + 0x100;
    return OK && at(a, 256) ? n : 99;
}
static struct pair pair_out(P(uint8_t)) {
    TAKE(uint8_t)
    alignas(16) struct pair a = {n, 9};
    sink(&a.lo);
    if (n == 3) return a;
    if (n == 4) return (struct pair){a.hi, n};
    a.hi = OK && at(&a, 16);
    return a;
}
static unsigned long in_hargs(P(unsigned long)) {
    TAKE(unsigned long)
    alignas(32) unsigned long a[2] = {n};
    sink((uint8_t *)a);
    if (n == 0x01020303) return a[0];
    if (n == 0x01020304) return ~n;
    return OK && at(a, 32) ? n : 99;
}
[[c6502::return_bool_in_carry]] static _Bool in_carry(P(uint8_t)) {
    TAKE(uint8_t)
    alignas(512) uint8_t a[4] = {n};
    sink(a);
    if (n == 3) return a[0] == 4;
    if (n == 4) return a[0] == 4;
    return OK && at(a, 512);
}
static uint8_t depth(P(uint8_t)) {
    TAKE(uint8_t)
    alignas(64) uint8_t a[4] = {n, 5};
    sink(a);
    if (n == 0) return a[1];
    if (n == 200) return 0;
    uint8_t below = CALL(depth, n - 1);
    return OK && at(a, 64) && a[0] == n + 1 && a[1] == 5 ? below + 1 : 99;
}
/* Nothing comes after this function's call of itself, so only the saved
   SSP would be live across it. */
static void drop(P(uint8_t)) {
    TAKE(uint8_t)
    alignas(64) uint8_t a[4] = {n};
    sink(a);
    if (n == 0) return;
    if (!OK) return;
    CALL(drop, n - 1);
}
/* This one calls nothing when CYCLE is empty. */
static uint8_t leaf(P(uint8_t)) {
    TAKE(uint8_t)
    alignas(64) uint8_t a[4] = {n, 5};
    a[n & 3]++;
    if (n == 3) return a[3];
    if (n == 4) return a[0];
    return a[1] + OK;
}
static int wide_results(void) {
    volatile uint8_t zero = 0;
    volatile unsigned long wide = 0x01020300;
    struct pair p = CALL(pair_out, zero + 3);
    if (p.lo != 4 || p.hi != 9) return 4;
    p = CALL(pair_out, zero + 4);
    if (p.lo != 9 || p.hi != 4) return 5;
    p = CALL(pair_out, zero + 5);
    if (p.lo != 6 || p.hi != 1) return 6;
    if (CALL(in_hargs, wide + 3) != 0x01020304 || CALL(in_hargs, wide + 4) != ~0x01020304UL) return 7;
    if (CALL(in_hargs, wide + 5) != 0x01020305) return 8;
    return 0;
}
static int all(void) {
    volatile uint8_t zero = 0;
    if (CALL(in_a, zero + 3) != 4 || CALL(in_a, zero + 4) != 40 || CALL(in_a, zero + 9) != 9) return 1;
    if (CALL(in_ax, zero + 0x1203) != 0x1204 || CALL(in_ax, zero + 0x1204) != 0x1304) return 2;
    if (CALL(in_ax, zero + 0x1205) != 0x1205) return 3;
    if (!CALL(in_carry, zero + 3) || CALL(in_carry, zero + 4) || !CALL(in_carry, zero + 5)) return 9;
    if (CALL(depth, zero + 3) != 8) return 10;
    CALL(drop, zero + 3);
    if (CALL(leaf, zero + 3) != 1 || CALL(leaf, zero + 4) != 5 || CALL(leaf, zero + 5) != 7) return 11;
    return wide_results();
}
int main(void) { return all(); }
)c";
  const std::string arguments =
      "#define P(type) type n\n#define CALL(f, value) f(value)\n#define TAKE(type) CYCLE\n";
  const std::string global =
      "#define P(type) void\n#define CALL(f, value) (given = (value), f())\n"
      "#define TAKE(type) type n = (type)given; CYCLE\n";
  const std::string cycle = "#define OK 1\n#define CYCLE if (never) (void)all();\n";
  const std::string none = "#define OK 1\n#define CYCLE\n";
  // Zero page has no room for this array.
  const std::string array =
      "#define CYCLE uint8_t pad[150]; pad[149] = 3; sink(&pad[149]);\n#define OK (pad[149] == 4)\n";
  const auto frames = [&](const std::string& head, const std::string& args) {
    return count(codegen(kHead + head + body, Pipeline::kOptimized), "prologue: " + args + " arg bytes");
  };
  returns_zero(none + arguments + body, 64);
  returns_zero(array + arguments + body, 64);
  returns_zero(cycle + arguments + body, 64);
  returns_zero(cycle + global + body, 64);
  // `depth`, `drop`, and `all`, which calls them.
  CHECK(frames(none + global, "0") == 3);
  // `all` and `wide_results` may have frames too.
  CHECK(frames(cycle + arguments, "0") <= 2);
  CHECK(frames(cycle + arguments, "1") == 6);
  CHECK(frames(cycle + global, "0") >= 8);
}

TEST_CASE("aligned automatic objects: the area is given back in a loop of calls") {
  // 200 calls that each kept their area would lower SSP by 50 KB.
  returns_zero(R"c(
static uint8_t f(uint8_t n) { alignas(256) uint8_t a[256]; a[n] = n; return a[n]; }
int main(void) {
    unsigned total = 0;
    for (uint8_t i = 0; i < 200; i++) total += f(i);
    return total != 19900;
}
)c");
}

TEST_CASE("aligned automatic objects: declarations in loops, switches, and jumps") {
  returns_zero(R"c(
static uint8_t blocks(void) {
    uint8_t *first = 0;
    for (uint8_t i = 0; i < 50; i++) {
        alignas(128) uint8_t a[4] = {i};
        if (!at(a, 128) || a[0] != i || a[1] || a[3]) return 1;
        a[1] = a[3] = 9;
        if (first && first != a) return 2;
        first = a;
        {
            alignas(64) uint8_t a[2] = {(uint8_t)(i + 1)};
            if (!at(a, 64) || a[0] != i + 1 || a[1]) return 3;
            a[1] = 7;
        }
        if (a[1] != 9) return 4;
    }
    return 0;
}
static uint8_t clauses(void) {
    uint8_t seen[1] = {0};
    for (alignas(16) uint8_t i[2] = {0, 5}; i[0] < i[1]; i[0]++) {
        if (!at(i, 16)) return 5;
        seen[0]++;
    }
    for (alignas(16) uint8_t n[2], k = 0; k < 3; k++) { n[1] = k; if (!at(n, 16) || n[1] != k) return 6; }
    return seen[0] - 5;
}
static uint8_t jumps(void) {
    uint8_t k = 0;
again:;
    alignas(32) uint8_t g[3] = {k};
    if (!at(g, 32) || g[0] != k || g[2]) return 7;
    g[2] = 1;
    if (++k < 5) goto again;
    goto past;
    {
        alignas(8) uint8_t skipped[3] = {1};
past:
        skipped[0] = 4;
        if (!at(skipped, 8) || skipped[0] != 4) return 8;
    }
    switch (k) {
        alignas(4) uint8_t in[2];
        case 5:
            in[0] = k;
            if (!at(in, 4) || in[0] != 5) return 9;
            break;
        default:
            return 10;
    }
    return 0;
}
/* Each copy of the body has the alignment too. */
static uint8_t unrolled(void) {
    uint8_t bad = 0;
    [[c6502::unroll]] for (uint8_t i = 0; i < 3; i++) {
        alignas(64) uint8_t a[2] = {i};
        uint8_t *q = (alignas(32) uint8_t[2]){i, 1};
        bad += !at(a, 64) + !at(q, 32) + (a[0] != i) + (a[1] != 0) + (q[1] != 1);
        a[1] = q[1] = 9;
    }
    return bad;
}
int main(void) { return blocks() + clauses() + jumps() + unrolled(); }
)c",
               8);
}

TEST_CASE("aligned automatic objects: scalars whose address is taken") {
  returns_zero(R"c(
static void bump(uint16_t *p) { *p += 3; }
static uint8_t integers(void) {
    alignas(16) uint16_t w = 5;
    alignas(8) volatile uint8_t v = 1;
    alignas(4) long l = 100000;
    volatile uint8_t *vp = &v;
    long *lp = &l;
    bump(&w);
    w++;
    w <<= 2;
    v++;
    v += *vp;
    *lp += 1;
    l -= 2;
    if (!at(&w, 16) || !at(&v, 8) || !at(&l, 4)) return 1;
    if (w != 36 || v != 4 || l != 99999 || *lp != 99999) return 3;
    uint16_t *early = &w;
    if (w > 30 && w--) *early += w;
    return w - 70;
}
static uint8_t others(void) {
    alignas(32) float f = 2.5f;
    alignas(64) _Bool b = 1;
    alignas(2) _BitInt(24) wide = 0x123456;
    alignas(2) uint8_t unseen = 7;
    const alignas(128) uint8_t c = 0x44;
    f *= f;
    b = !b;
    wide += 1;
    unseen++;
    if (!at(&f, 32) || !at(&b, 64) || !at(&wide, 2) || !at(&c, 128)) return 2;
    return f != 6.25f || b || wide != 0x123457 || unseen != 8 || *&c != 0x44;
}
/* Both sides of each assignment are in the area. */
static uint8_t between(void) {
    alignas(16) uint16_t from = 0x1234;
    volatile alignas(8) uint16_t v = from;
    alignas(4) uint16_t to = v;
    alignas(4) uint16_t *q = &from;
    uint16_t **pq = &q;
    volatile uint16_t *pv = &v;
    uint16_t *pf = &from, *pt = &to;
    if (*pv != 0x1234 || to != 0x1234 || *pq != pf) return 5;
    from = 0x5678;
    v = from;
    to = v;
    q = &to;
    return *pv != 0x5678 || *pt != 0x5678 || *pq != pt || !at(pq, 4);
}
int main(void) { return integers() + others() + between(); }
)c",
               64);
}

TEST_CASE("aligned automatic objects: initializers and struct copies") {
  returns_zero(R"c(
struct in { alignas(2) uint8_t a; uint8_t b; uint16_t c; };
struct s { uint8_t t; alignas(8) struct in i[2]; uint8_t e; };
union u { uint8_t c; alignas(4) uint32_t l; uint8_t b[9]; };
struct huge { uint8_t head; alignas(16) uint8_t bytes[290]; };
struct s g = {1, {{2, 3, 400}, {5, 6, 700}}, 8};
static struct huge source;
static uint8_t nonzero(const void *p, unsigned n) {
    const uint8_t *b = p;
    while (n--) if (*b++) return 1;
    return 0;
}
static void dirty(void) { alignas(2) uint8_t a[400]; for (unsigned i = 0; i < 400; i++) a[i] = 0xEE; g.e += a[399] == 0; }
/* C23 6.7.11p11 zeroes the padding of a default-initialized object. */
static uint8_t empty(void) {
    struct s z = {};
    union u y = {};
    struct s part[2] = {{.t = 1}};
    return nonzero(&z, sizeof z) || nonzero(&y, sizeof y) || part[0].t != 1 ||
           nonzero(&part[0].i[0], sizeof part[0].i) || nonzero(&part[1], sizeof part[1]);
}
static uint8_t structs(void) {
    struct s a = {.e = 9, .i = {[1] = {.c = 1234}}};
    if (a.t || a.i[0].a || a.i[1].c != 1234 || a.e != 9 || !at(&a, 8) || !at(&a.i[1], 2)) return 2;
    struct s b = g, c;
    c = b;
    c.i[1] = a.i[1];
    if (b.i[0].c != 400 || c.i[0].b != 3 || c.i[1].c != 1234 || c.i[1].b || b.i[1].b != 6) return 3;
    g = c;
    return 0;
}
static uint8_t copies(void) {
    struct s a, b = g;
    if (g.i[1].c != 1234 || g.t != 1) return 4;
    struct s *p = &a;
    *p = b;
    a.i[0] = p->i[1];
    if (a.i[0].c != 1234 || a.t != 1) return 5;
    alignas(32) auto inferred = a;
    return !at(&inferred, 32) || inferred.i[0].c != 1234;
}
static uint8_t arrays(void) {
    alignas(16) char text[] = "aligned";
    alignas(16) char cut[4] = "ab";
    if (!at(text, 16) || sizeof text != 8 || text[6] != 'd' || text[7] || cut[1] != 'b' || cut[3]) return 6;
    constexpr alignas(32) uint8_t fixed[3] = {4, 5, 6};
    if (!at(fixed, 32) || fixed[1] != 5) return 8;
    alignas(2) uint8_t grid[3][4] = {{1, 2}, {[3] = 7}};
    uint8_t r = 1;
    if (grid[r][3] != 7 || grid[0][1] != 2 || grid[2][3]) return 9;
    volatile struct in vol = {1, 2, 3};
    vol.c += 4;
    struct in copy = {vol.a, vol.b, vol.c};
    return copy.c - 7;
}
static uint8_t large(void) {
    source.bytes[289] = 77;
    struct huge h = source, h2;
    h.head = 5;
    h2 = h;
    if (!at(&h2, 16) || !at(h2.bytes, 16) || h2.bytes[289] != 77 || h2.head != 5) return 7;
    return 0;
}
int main(void) {
    dirty();
    return empty() + structs() + copies() + arrays() + large();
}
)c",
               16);
}

TEST_CASE("aligned automatic objects: parameters and return values") {
  returns_zero(R"c(
struct s { uint8_t c; alignas(16) uint8_t a[5]; };
struct tiny { alignas(2) uint8_t a; };
static struct s g = {1, {2, 3, 4, 5, 6}};
static uint8_t looks(uint8_t skew, struct s p, struct tiny t) {
    uint8_t *q = p.a;
    q[1] += skew;
    struct tiny *u = &t;
    u->a++;
    return at(q, 16) && at(u, 2) && p.a[1] == 3 + skew && t.a == 5 && p.c == 1 && p.a[4] == 6;
}
static uint8_t reads(struct s p, uint8_t i) { return p.a[i] + p.c; }
static uint8_t third(const uint8_t *q) { return at(q, 16) ? q[2] : 0; }
static uint8_t assigned(struct s p, struct s o) { uint8_t t = third((p = o).a); return p.a[0] + t; }
static struct s makes(uint8_t v) { struct s r = {v, {v, 1}}; uint8_t *q = r.a; q[2] = 9; return r; }
static struct s passes(struct s p) { p.c++; return p; }
static struct tiny halves(uint8_t v) { return (struct tiny){v}; }
static uint8_t first(void) {
    if (!looks(1, g, (struct tiny){4})) return 1;
    return 0;
}
static uint8_t second(void) {
    if (!looks(200, passes(passes((struct s){255, {2, 3, 4, 5, 6}})), halves(4))) return 1;
    if (g.a[1] != 3) return 2;
    return 0;
}
static uint8_t third_part(void) {
    if (reads(g, 2) != 5 || reads(makes(7), 2) != 16) return 3;
    if (assigned(g, makes(7)) != 16) return 4;
    struct s *to = &g;
    to->a[0] = 50;
    *to = makes(to->a[0]);
    if (g.a[0] != 50 || g.a[1] != 1) return 5;
    return halves(3).a - 3;
}
int main(void) { return first() + second() + third_part(); }
)c",
               32);
}

TEST_CASE("aligned automatic objects: compound literals and temporaries") {
  returns_zero(R"c(
struct s { uint8_t c; alignas(4) uint8_t a[5]; };
struct small { alignas(2) uint8_t a[2]; };
static struct s g = {1, {2, 3, 4, 5, 6}}, h = {7, {8, 9, 10, 11, 12}};
static struct s f(uint8_t c) { return c ? g : h; }
static struct small two(uint8_t c) { return (struct small){{c, 9}}; }
/* A temporary lives until the end of the full expression it's in. */
static uint8_t holds(const uint8_t *p, uint8_t i, uint8_t v) { return at(p, 4) && p[i] == v; }
static uint8_t low(const uint8_t *p) { return ((uintptr_t)p & 3) * 16 + *p; }
static uint8_t pair(const uint8_t *p) { return at(p, 2) ? p[0] + p[1] : 0; }
static uint8_t sum(const uint8_t *p) { uint8_t t = 0; for (uint8_t i = 0; i < 5; i++) t += p[i]; return at(p, 4) ? t : 0; }
static const uint8_t *file = (static alignas(64) uint8_t[3]){1, 2, 3};
static volatile uint8_t yes = 1;
static uint8_t temporaries(void) {
    struct s *p = &g;
    if (!holds((yes ? h : g).a, 0, 8)) return 1;
    if (low(&(p->c == 1 ? g : h).a[2]) != 2 * 16 + 4) return 2;
    if (sum(f(0).a) != 50 || sum(f(yes).a) != 20) return 3;
    if (!holds((0, yes ? g : h).a, 4, 6)) return 4;
    if (!holds((*p = h).a, 3, 11) || g.a[3] != 11) return 5;
    if (pair(two(6).a) != 15) return 6;
    return 0;
}
static uint8_t literals(void) {
    uint8_t *q = (alignas(128) uint8_t[4]){1, yes, 3};
    if (!at(q, 128) || q[1] != 1 || q[3]) return 7;
    struct s *l = &(struct s){.a = {[4] = 9}};
    if (!at(l, 4) || l->c || l->a[4] != 9) return 8;
    unsigned *w = &(alignas(16) unsigned){600};
    if (!at(w, 16) || *w != 600) return 9;
    for (uint8_t i = 0; i < 3; i++) {
        uint8_t *each = (alignas(8) uint8_t[3]){i};
        if (!at(each, 8) || each[0] != i || each[1]) return 10;
        each[1] = 5;
    }
    static const uint8_t *in = (static alignas(32) uint8_t[2]){4, 5};
    return !at(file, 64) || !at(in, 32) || file[2] != 3 || in[1] != 5;
}
int main(void) { return temporaries() + literals(); }
)c",
               16);
}

TEST_CASE("aligned automatic objects: what may alias them") {
  // Each store through a pointer, and each call, has to be seen by the
  // read after it.
  returns_zero(R"c(
static uint8_t *kept;
static uint8_t other = 1;
static void poke(void) { *kept = 42; }
static uint8_t mix(uint8_t *a, uint8_t *b) { *a = 1; *b = 2; return *a; }
int main(void) {
    alignas(16) uint8_t x[4] = {1, 2, 3, 4};
    alignas(16) uint8_t y[4] = {5};
    kept = &x[1];
    if (x[1] != 2) return 1;
    poke();
    if (x[1] != 42) return 2;
    uint8_t i = other;
    x[i] = 9;
    if (x[1] != 9 || x[2] != 3) return 3;
    uint8_t *p = other ? x : &other;
    *p = 8;
    if (x[0] != 8 || other != 1) return 4;
    if (mix(&x[3], &x[3]) != 2 || mix(x, y) != 1 || mix(&other, x) != 1) return 5;
    kept = &other;
    poke();
    return x[1] - 9 + (other != 42) + (y[0] != 2);
}
)c",
               16);
}

TEST_CASE("aligned automatic objects: with the attributes of a calling convention") {
  returns_zero(R"c(
static void sink(uint8_t *p) { p[0]++; }
/* The allocation comes before the argument in C is read. */
uint8_t carry_in(uint8_t v, _Bool c [[c6502::in_carry]]) {
    alignas(16) uint8_t a[3] = {v};
    sink(a);
    return at(a, 16) ? a[0] + c : 0;
}
[[c6502::return_bool_in_carry]] _Bool both(uint8_t v, _Bool c [[c6502::in_carry]]) {
    alignas(256) uint8_t a[3] = {v};
    sink(a);
    return at(a, 256) && a[0] == 3 && !c;
}
/* The marked call pushes the caller's live locals. */
uint8_t down(uint8_t n) {
    alignas(32) uint8_t a[4] = {n, 7};
    sink(a);
    if (n) sink(&a[1]);
    uint8_t below = 0;
    if (n) {
        [[c6502::save_hardware_stack]] below = down(n - 1);
    }
    return below + (a[0] != n + 1) + (a[1] != (n ? 8 : 7)) + !at(a, 32);
}
int main(void) {
    volatile uint8_t yes = 1;
    if (carry_in(5, yes) != 7 || carry_in(5, !yes) != 6) return 1;
    if (both(2, yes) || !both(2, !yes) || both(3, !yes)) return 2;
    return down(9);
}
)c",
               32);
}

TEST_CASE("aligned automatic objects: a static function called in a loop") {
  returns_zero(R"c(
static uint8_t total;
static void add(uint8_t v) { alignas(4) uint8_t a[2] = {v, 1}; total += a[0] + a[1] + !at(a, 4); }
int main(void) {
    for (uint8_t i = 0; i < 10; i++) add(i);
    return total - 55;
}
)c");
}

}  // namespace
}  // namespace c6502::suite
