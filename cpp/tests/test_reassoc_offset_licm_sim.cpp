// Programs whose address offsets src/passes/optimization/reassoc_offset.h
// reassociates and whose loop-invariant extends licm.h hoists, run in
// both pipelines, from tests/test_reassoc_offset_licm.py.
#include <string>

#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

void check_both(const std::string& src, std::int64_t want) {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == want);
  }
}

}  // namespace

TEST_CASE("reassoc_offset_licm sim: header fields after a skip of variable length") {
  check_both(R"c(unsigned char t[12] = {2, 9, 9, 7, 1, 4, 0, 0, 0, 0, 0, 0};
int f(unsigned char *d) {
    unsigned char n = d[0];
    return d[n + 1] * 100 + d[n + 2] * 10 + d[n + 3];
}
int main(void) { return f(t); }
)c", 714);
}

TEST_CASE("reassoc_offset_licm sim: a pointer advanced by a byte in a loop") {
  // 1 + 4 + ... + 34, twelve terms.
  std::int64_t want = 0;
  for (int k = 0; k < 12; ++k) want += 1 + 3 * k;
  check_both(R"c(unsigned char t[40];
int f(unsigned char *p, unsigned char step, unsigned char n) {
    int sum = 0;
    while (n--) { sum += *p; p += step; }
    return sum;
}
int main(void) {
    for (unsigned char i = 0; i < 40; i++) t[i] = i;
    return f(t + 1, 3, 12);
}
)c", want);
}

TEST_CASE("reassoc_offset_licm sim: a global read before a store to it keeps its old value") {
  // `l0` is `(g1 + 0) + (py + g2)`, with `g1` read before `g1 += l1`
  // changes it. Moving the read of `g1` to the outer add read the new
  // value (calls seed 1032). 86 + 6 + 86 + 162 + 117 is 457.
  check_both(R"c(int g1 = 86;
unsigned int g2 = 117;
void f0(unsigned char py) {
    unsigned long l0 = g1 + 0;
    unsigned char l1 = 0;
    l0 += py + g2;
    for (int it = 0; it < 3; it++) l1 += 1 + it;
    g1 += l1;
    g1 += l0;
}
int main(void) {
    f0(162);
    return g1;
}
)c", 457);
}

// The first `sum += g` reads g before the call changes it. Reassociating
// `(0 + g) + g` as `(g + g) + 0` would read both at the second add.
TEST_CASE("reassoc_offset_licm sim: a global read before a call that changes it") {
  check_both(R"c(#include <stdint.h>
uint16_t g = 5;
void bump(void) { g += 3; }
int main(void) {
    uint16_t sum = 0;
    sum += g;
    bump();
    sum += g;
    return sum;
}
)c", 13);
}

}  // namespace c6502::suite
