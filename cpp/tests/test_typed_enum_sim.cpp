// The simulator tests of tests/test_typed_enum.py: a program that checks
// C23's enumerations with a fixed underlying type (§6.7.3.3) returns 0,
// and narrowing casts in static initializers give the values C does, in
// both pipelines.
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

namespace narrowing_cast_in_static_init {
// A cast to a narrower integer type in a static initializer kept
// the value it was given, so `static long v = (unsigned char)400;`
// stored 400. `test_sizeof_and_promotions` found it with `(unsigned
// char)(M + M)`.
TEST_CASE("typed_enum: values") {
  for (const auto& [src, want] :
       std::vector<std::tuple<std::string, int>>{{"static long v = (unsigned char)400;", 144},
                                                 {"static int v = (signed char)200;", -56},
                                                 {"static const int v = (signed char)200;", -56},
                                                 {"static unsigned v = (unsigned char)-1;", 255},
                                                 {"static long v = (short)40000;", -25536},
                                                 {"static int v = (bool)256;", 1}}) {
    auto program = src + " int main(void) { return v; }";
    for (bool optimize : {false, true}) {
      INFO("src=" << src << " optimize=" << optimize);
      auto result = build_sim(program, optimize).run();
      CHECK(result.return_int_signed() == want);
    }
  }
}

}  // namespace narrowing_cast_in_static_init

const std::string kProgram = R"c(
#include <stdint.h>

enum kind : uint8_t;
struct node { enum kind k; uint8_t v; };
int score(enum kind k);

enum kind : uint8_t { LEAF = 1, PAIR, LIST = 200, LAST };
enum big : unsigned int { BIG = 40000 };
enum F : uint8_t { M = 200 };
enum sc : signed char { NEG = -3, POS = 3 };
enum wide : long { MEGA = 1000000 };
enum flag : bool { OFF, ON };
enum hw : unsigned short { TOP = 65535 };

static const uint8_t weights[PAIR + 1] = { [LEAF] = 5, [PAIR] = 7 };
struct node nodes[3] = { { LEAF, 10 }, { PAIR, 20 }, { LIST, 30 } };
static enum kind last = LAST;
static int sum = M + M;

int score(enum kind k) {
    switch (k) {
    case LEAF: return 1;
    case PAIR: return 2;
    case LIST: return 4;
    default: return 8;
    }
}

enum kind next(enum kind k) { return k + 1; }

// Each part is a function of its own, so that the unoptimized
// pipeline's frames stay under 253 bytes.
int uses(void) {
    int r = 0;
    int below = 0;
    for (uint8_t i = 0; i < 3; i++) {
        r += score(nodes[i].k);
        if (nodes[i].k < LIST) below++;
    }
    if (r != 7) return 3;
    if (below != 2) return 4;
    if (weights[PAIR] != 7 || weights[LEAF] != 5) return 5;
    return 0;
}

int promotions(void) {
    if (M + M != 400 || sum != 400) return 6;
    if (!(BIG > 32767)) return 7;
    if (BIG / 3 != 13333) return 8;
    if (!(NEG < 0) || NEG + POS != 0 || sizeof NEG != 1) return 9;
    if (MEGA / 1000 != 1000 || sizeof(MEGA) != 4) return 10;
    if (ON + ON != 2 || sizeof(ON) != 1) return 11;
    if (LAST != 201 || last != 201) return 12;
    // unsigned short promotes to unsigned int, which wraps.
    if (TOP != 65535u || TOP + 1 != 0) return 21;
    if (-M != -200) return 22;
    return 0;
}

int objects(void) {
    enum kind k = LIST;
    k++;
    if (k != LAST) return 13;
    enum kind w = LAST;
    w += 60;
    if (w != 5) return 14;
    uint8_t t[4] = {0};
    t[nodes[1].k] = 9;
    if (t[PAIR] != 9) return 15;
    return 0;
}

int inferred(void) {
    auto a = M;
    typeof(BIG) b = BIG;
    if (sizeof a != 1 || b != 40000u || sizeof b != 2) return 16;
    constexpr uint8_t c = M;
    if (c != 200) return 17;
    uint8_t x = nodes[2].k;
    switch (x) {
    case LIST: break;
    default: return 18;
    }
    return 0;
}

int pointers(void) {
    uint8_t *p = &nodes[0].k;
    *p = PAIR;
    if (score(nodes[0].k) != 2) return 19;
    if (next(LIST) != LAST || next(LAST) != 202) return 20;
    return 0;
}

int main(void) {
    if (sizeof(struct node) != 2) return 1;
    if (sizeof(LEAF) != 1 || sizeof(enum kind) != 1) return 2;
    int r = uses();
    if (r == 0) r = promotions();
    if (r == 0) r = objects();
    if (r == 0) r = inferred();
    if (r == 0) r = pointers();
    return r;
}
)c";
namespace programs {
TEST_CASE("typed_enum: asm sim") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto result = build_sim(kProgram, optimize).run();
    CHECK_FALSE(result.timed_out);
    CHECK(result.return_int_signed() == 0);
  }
}

// An enumeration constant is an integer constant expression whatever
// its enum's underlying type (C23 §6.6p8, §6.7.3.3p13), so it can be
// any of the constants an array size, a `_BitInt` width, an
// enumerator's value, a case label, or a static assertion takes. An array size written as one bare constant of type `unsigned
// char`, `long long`, or `unsigned long long` was rejected with "array
// size must be an integer constant".
TEST_CASE("typed_enum: constants of every underlying type are integer constant expressions") {
  const std::string program = R"c(
#include <stdint.h>

enum e8 : uint8_t { N = 4 };
enum es : signed char { S = 3 };
enum ell : long long { LL = 5 };
enum eull : unsigned long long { ULL = 6 };
enum eb : bool { B = true };
enum eus : unsigned short { US = 7 };

uint8_t a[N];
uint8_t b[S];
uint8_t c[LL];
uint8_t d[ULL];
uint8_t e[B];
uint8_t f[US];
uint8_t g[4ll];
uint8_t h[4ull];

static_assert(N == 4);
enum e2 : uint8_t { P = N + 1, Q = ULL };
_BitInt(N + 8) wide;

int pick(uint8_t v) {
    switch (v) {
    case N: return 1;
    case S: return 2;
    case LL: return 3;
    case ULL: return 4;
    default: return 0;
    }
}

int main(void) {
    if (sizeof a != 4 || sizeof b != 3 || sizeof c != 5 || sizeof d != 6) return 1;
    if (sizeof e != 1 || sizeof f != 7 || sizeof g != 4 || sizeof h != 4) return 2;
    if (P != 5 || Q != 6 || sizeof wide != 2) return 3;
    if (pick(4) != 1 || pick(3) != 2 || pick(5) != 3 || pick(6) != 4) return 4;
    return 0;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto result = build_sim(program, optimize).run();
    CHECK_FALSE(result.timed_out);
    CHECK(result.return_int_signed() == 0);
  }
}

}  // namespace programs

}  // namespace
}  // namespace c6502::suite
