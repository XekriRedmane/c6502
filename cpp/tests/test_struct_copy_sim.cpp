// Struct copies of every size, with the loop of `emit_copy_bytes`
// (cpp/src/c99_to_tac_lvalues.cpp) and without it. A copy of more than
// 255 bytes through a pointer stopped the compile under -O with "offset
// 256 out of range for 6502", and without -O put a temporary as big as
// the struct in the frame.
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

// Each check fills the source with a pattern that depends on a seed and
// the byte's index, copies it, and compares every byte, so a copy that
// misses or repeats a byte, or runs one past the end, returns the
// check's number.
const std::string kProgram = R"c(
#include <stdint.h>

#define DEFINE(T, N)                                                    \
    struct T { uint8_t b[N]; };                                         \
    static void fill_##T(struct T *p, uint8_t seed) {                  \
        for (uint16_t i = 0; i < N; i++) p->b[i] = (uint8_t)(i * 7 + seed); \
    }                                                                   \
    static int same_##T(const struct T *p, uint8_t seed) {             \
        for (uint16_t i = 0; i < N; i++)                                \
            if (p->b[i] != (uint8_t)(i * 7 + seed)) return 0;           \
        return 1;                                                       \
    }

DEFINE(s3, 3)
DEFINE(s4, 4)
DEFINE(s40, 40)
DEFINE(s255, 255)
DEFINE(s256, 256)
DEFINE(s257, 257)
DEFINE(big, 768)

struct big ga, gb;
struct s257 ha;
struct s256 ia;
struct s255 ja;
struct s40 ka, kb, karr[3];
struct s4 la, lb;
struct s3 ma, mb;
struct outer { uint8_t tag; struct s40 inner; uint8_t end; } oa;
uint8_t guard_after[4];

static void copy_ptr(struct big *d, const struct big *s) { *d = *s; }
static void to_fixed(const struct big *s) { ga = *s; }
static void from_fixed(struct big *d) { *d = gb; }

static struct s40 make40(uint8_t seed) {
    static struct s40 t;
    fill_s40(&t, seed);
    return t;
}

static struct s40 pick(int c, const struct s40 *x, const struct s40 *y) {
    return c ? *x : *y;
}

int fixed(void) {
    fill_big(&gb, 1);
    ga = gb;
    if (!same_big(&ga, 1)) return 1;
    fill_big(&gb, 2);
    to_fixed(&gb);
    if (!same_big(&ga, 2)) return 2;
    fill_big(&gb, 3);
    copy_ptr(&ga, &gb);
    if (!same_big(&ga, 3)) return 3;
    fill_big(&gb, 4);
    from_fixed(&ga);
    if (!same_big(&ga, 4)) return 4;
    return 0;
}

int edges(void) {
    static struct s257 h2;
    static struct s256 i2;
    static struct s255 j2;
    fill_s257(&h2, 5); ha = h2; if (!same_s257(&ha, 5)) return 5;
    fill_s256(&i2, 6); ia = i2; if (!same_s256(&ia, 6)) return 6;
    fill_s255(&j2, 7); ja = j2; if (!same_s255(&ja, 7)) return 7;
    ka = make40(8);
    if (!same_s40(&ka, 8)) return 8;
    return 0;
}

int small(void) {
    fill_s4(&lb, 9); la = lb; if (!same_s4(&la, 9)) return 9;
    fill_s3(&mb, 10); ma = mb; if (!same_s3(&ma, 10)) return 10;
    return 0;
}

// Each part is a function of its own, so that the unoptimized
// pipeline's frames stay under 253 bytes.
int members(void) {
    struct s40 *p = &kb;
    fill_s40(&kb, 11);
    oa.tag = 0xA5;
    oa.end = 0x5A;
    oa.inner = *p;
    if (!same_s40(&oa.inner, 11) || oa.tag != 0xA5 || oa.end != 0x5A) return 11;
    karr[1] = kb;
    karr[0].b[39] = 0x11;
    karr[2].b[0] = 0x22;
    if (!same_s40(&karr[1], 11) || karr[0].b[39] != 0x11 || karr[2].b[0] != 0x22) return 12;
    return 0;
}

int locals(void) {
    struct s40 local = kb;
    if (!same_s40(&local, 11)) return 13;
    return 0;
}

int choices(void) {
    fill_s40(&ka, 14);
    struct s40 r = pick(1, &ka, &kb);
    if (!same_s40(&r, 14)) return 14;
    r = pick(0, &ka, &kb);
    if (!same_s40(&r, 11)) return 15;
    return 0;
}

// The value of an assignment through a pointer is what it stored.
int values(void) {
    struct s40 local;
    struct s40 *q = &karr[2];
    fill_s40(&ka, 16);
    local = (*q = ka);
    if (!same_s40(&local, 16) || !same_s40(&karr[2], 16)) return 16;
    return 0;
}

int main(void) {
    int r = fixed();
    if (r == 0) r = edges();
    if (r == 0) r = small();
    if (r == 0) r = members();
    if (r == 0) r = locals();
    if (r == 0) r = choices();
    if (r == 0) r = values();
    if (r == 0 && (guard_after[0] | guard_after[3])) r = 17;
    return r;
}
)c";

TEST_CASE("struct copy: every size copies every byte, in both pipelines") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto result = build_sim(kProgram, optimize).run();
    CHECK_FALSE(result.timed_out);
    CHECK(result.return_int_signed() == 0);
  }
}

// The value of an assignment to a member at offset 0 is the member. The
// value was the whole object that holds the member, because the
// member's place has the object's name and offset 0, so the copy of the
// value into the 40-byte `g.dst` moved sizeof(outer) bytes, 41, and its
// last byte landed in `g.guard`.
TEST_CASE("struct copy: the value of an assignment to a member at offset 0 is the member") {
  const std::string program = R"c(
#include <stdint.h>
struct s40 { uint8_t b[40]; };
struct outer { struct s40 inner; uint8_t end; } oa;
struct { struct s40 dst; uint8_t guard; } g;
struct s40 src;

// Two functions, so that the unoptimized pipeline's frames stay under
// 253 bytes.
int to_member(void) {
    const struct s40 *p = &src;
    g.dst = (oa.inner = *p);
    if (g.guard != 0x77) return 1;
    for (uint8_t i = 0; i < 40; i++)
        if (g.dst.b[i] != (uint8_t)(i * 3 + 1) || oa.inner.b[i] != g.dst.b[i]) return 2;
    if (oa.end != 0x5A) return 3;
    return 0;
}

int to_local(void) {
    struct s40 local = (oa.inner = src);
    if (local.b[39] != (uint8_t)(39 * 3 + 1)) return 4;
    return 0;
}

int main(void) {
    for (uint8_t i = 0; i < 40; i++) src.b[i] = (uint8_t)(i * 3 + 1);
    oa.end = 0x5A;
    g.guard = 0x77;
    int r = to_member();
    if (r == 0) r = to_local();
    return r;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto result = build_sim(program, optimize).run();
    CHECK_FALSE(result.timed_out);
    CHECK(result.return_int_signed() == 0);
  }
}

// The caller's slot for a returned struct is a local, so without -O a
// struct of more than about 250 bytes can't be returned, since the slot
// doesn't fit in a frame. Under -O the slot is in memory of its own.
TEST_CASE("struct copy: a struct of 300 bytes returned by value under -O") {
  const std::string program = R"c(
#include <stdint.h>
struct big { uint8_t b[300]; };
struct big ga;
static struct big make(uint8_t seed) {
    static struct big t;
    for (uint16_t i = 0; i < 300; i++) t.b[i] = (uint8_t)(i + seed);
    return t;
}
int main(void) {
    ga = make(3);
    for (uint16_t i = 0; i < 300; i++)
        if (ga.b[i] != (uint8_t)(i + 3)) return 1;
    return 0;
}
)c";
  auto result = build_sim(program, true).run();
  CHECK_FALSE(result.timed_out);
  CHECK(result.return_int_signed() == 0);
}

// The copy of a 768-byte struct from a pointer to a fixed object needs
// no temporary, so the unoptimized frame holds only the loop's few
// temporaries, and under -O there's no frame and a loop of a few
// instructions for each 256 bytes in place of 768 loads and stores.
TEST_CASE("struct copy: a large copy through a pointer is a loop without a frame") {
  const std::string source = R"c(
#include <stdint.h>
struct big { uint8_t b[768]; };
extern struct big dst [[c6502::address(0xB400)]];
void copy(const struct big *src) { dst = *src; }
)c";
  CHECK(contains(codegen(source, false), "prologue: 2 arg bytes"));
  const std::string text = codegen(source, true);
  CHECK_FALSE(contains(text, "prologue"));
  CHECK(count(text, "STA") < 20);
}

}  // namespace
}  // namespace c6502::suite
