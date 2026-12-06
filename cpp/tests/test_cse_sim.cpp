#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {

namespace {

void check_both(const std::string& src, std::int64_t want) {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == want);
  }
}

}  // namespace

TEST_CASE("cse sim: repeated subscripts and tests") {
  // cmp(1, 0) is -1, since 1 < 3. cmp(3, 0) is 3 + 7 = 10. cmp(9, 4) is
  // 1, since 9 > 2.
  check_both(R"c(unsigned char t[8] = {9, 3, 3, 7, 1, 2, 5, 4};
unsigned char *p = t;
int cmp(unsigned char k, unsigned char n) {
    if (k < p[n + 1]) return -1;
    if (k == p[n + 1]) return p[n + 2] + p[n + 3];
    return 1;
}
int main(void) {
    return cmp(1, 0) * 100 + cmp(3, 0) + cmp(9, 4) * 1000;
}
)c", -100 + 10 + 1000);
}

TEST_CASE("cse sim: a store between two loads of an element") {
  check_both(R"c(unsigned char t[4] = {1, 2, 3, 4};
int f(unsigned char *p) {
    int a = p[1];
    p[1] = 9;
    return a * 10 + p[1];
}
int main(void) { return f(t); }
)c", 29);
}

TEST_CASE("cse sim: one element's address for a read and a write") {
  // Each `GetAddress(T)` has its own destination, and the pass keys every
  // one by `T`, so `T + a` and `T + b` are each built once. swap(700, 3)
  // exchanges 1 and 7, and bump(3) takes T[3] from 1 to 2.
  const std::string src = R"c(#include <stdint.h>
uint8_t T[1000];
void swap(uint16_t a, uint16_t b) {
    uint8_t t = T[a];
    T[a] = T[b];
    T[b] = t;
}
void bump(uint16_t i) { T[i] = T[i] + 1; }
int main(void) {
    T[700] = 1;
    T[3] = 7;
    swap(700, 3);
    bump(3);
    return T[700] * 100 + T[3];
}
)c";
  check_both(src, 702);
  const std::string text = codegen(src, true);
  CHECK(count(between(text, "\nswap:\n", "\nbump:\n"), "#>T") == 2);
  CHECK(count(between(text, "\nbump:\n", "\nmain:\n"), "#>T") == 1);
}

TEST_CASE("cse sim: an element's address across a call") {
  // The address of T[i] is the same before and after the call, but the
  // element's value isn't, so the second read loads it again.
  check_both(R"c(#include <stdint.h>
uint8_t T[1000];
void set(uint16_t i) { T[i] = 5; }
int f(uint16_t i) {
    uint8_t a = T[i];
    set(i);
    return a * 10 + T[i];
}
int main(void) { T[600] = 2; return f(600); }
)c", 25);
}

TEST_CASE("cse sim: doubles") {
  check_both(R"c(int f(double d) {
    if (d - 1 != 5) return 1;
    if (d - 2 != 4) return 2;
    return 0;
}
int main(void) { return f(6.0); }
)c", 0);
}

}  // namespace c6502::suite
