// A program of aligned objects and aligned members that returns 0 when
// each object's address is a multiple of its alignment, the padding
// that alignment adds reads as zero, and copies, member accesses, and
// indexed reads see the bytes the layout puts them at, in both
// pipelines and on the TAC interpreter.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

const std::string kProgram = R"c(#include <stddef.h>
#include <stdint.h>
struct rec { char tag; alignas(4) uint16_t value; char tail[3]; };
static_assert(sizeof(struct rec) == 12 && offsetof(struct rec, value) == 4);
struct rec a = { 1, 0x1234, {7, 8} };
struct rec b;
alignas(256) const uint8_t page[256] = {3, 1, 4, 1, 5};
alignas(8) uint8_t small;
alignas(16) uint8_t counter = 5;
union u { char c; alignas(8) uint8_t bytes[3]; };
union u un = { 9 };
struct bi { char c; alignas(2) _BitInt(24) v; };
struct bi big = { 1, 0x123456 };
static alignas(32) uint8_t file_static = 2;

static int low_bits(const void *p, unsigned mask) { return (int)((uintptr_t)p & mask); }

int sum_rec(const struct rec *r) {
    return r->tag + r->value + r->tail[0] + r->tail[1] + r->tail[2];
}

int main(void) {
    static alignas(64) uint8_t block_static = 3;
    if (low_bits(&a, 3) || low_bits(&a.value, 3) || low_bits(&b, 3)) return 1;
    if (low_bits(page, 0xFF) || low_bits(&small, 7) || low_bits(&counter, 15)) return 2;
    if (low_bits(&un, 7) || low_bits(&big, 1)) return 3;
    if (low_bits(&file_static, 31) || low_bits(&block_static, 63)) return 4;
    const unsigned char *bytes = (const unsigned char *)&a;
    if (bytes[1] | bytes[2] | bytes[3] | bytes[8] | bytes[9] | bytes[10] | bytes[11]) return 5;
    if (sum_rec(&a) != 1 + 0x1234 + 15) return 6;
    b = a;
    if (sum_rec(&b) != sum_rec(&a)) return 7;
    uint8_t i = counter;
    if (page[i - 1] + page[i - 2] != 5 + 1) return 8;
    ++small;
    ++counter;
    if (small != 1 || counter != 6) return 9;
    if (un.c != 9 || sizeof un != 8) return 10;
    if (big.v != 0x123456 || offsetof(struct bi, v) != 2) return 11;
    return file_static + block_static - 5;
}
)c";

TEST_CASE("alignas: aligned objects in both pipelines and on the TAC interpreter") {
  const auto tac = run_program(kProgram);
  REQUIRE(tac.has_value());
  CHECK(static_cast<long long>(*tac) == 0);
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    const sim::SimResult result = build_sim(kProgram, pipeline).run(2'000'000);
    CHECK_FALSE(result.timed_out);
    CHECK(result.return_int_signed() == 0);
  }
}

// Struct rvalues of an aligned type whose temporaries' addresses the
// program never sees. A subscript or `*` of an array member reads the
// temporary, and `,` and an assignment to a variable give the variable.
const std::string kRvalues = R"c(#include <stdint.h>
struct s { char c; alignas(4) char a[5]; };
struct s g = {1, {2, 3, 4, 5, 6}}, h = {7, {8, 9, 10, 11, 12}};
struct s *p = &g;

static int low_bits(const void *q, unsigned mask) { return (int)((uintptr_t)q & mask); }

int main(void) {
    if ((p->c ? g : h).c != 1) return 1;
    if ((p->c ? g : h).a[1] != 3) return 2;
    if (*(p->c == 7 ? g : h).a != 8) return 3;
    if (low_bits((0, g).a, 3)) return 4;
    if (low_bits((g = h).a, 3) || g.a[4] != 12) return 5;
    g.a[0] = 2;
    g = p->c == 7 ? h : g;
    return g.a[0] - 8;
}
)c";

TEST_CASE("alignas: struct rvalues of an aligned type") {
  const auto tac = run_program(kRvalues);
  REQUIRE(tac.has_value());
  CHECK(static_cast<long long>(*tac) == 0);
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    const sim::SimResult result = build_sim(kRvalues, pipeline).run(2'000'000);
    CHECK_FALSE(result.timed_out);
    CHECK(result.return_int_signed() == 0);
  }
}

}  // namespace
}  // namespace c6502::suite
