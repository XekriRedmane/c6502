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

const std::string kSrc = R"c(#include <stdint.h>
uint16_t passes;
void delay(uint8_t count) {
    do {
        [[c6502::keep]] for (uint8_t y = 3; --y;) {
        }
        passes++;
    } while (--count);
}
int main(void) {
    delay(5);
    delay(0);
    return passes;
}
)c";
TEST_CASE("counter_to_index_reg: runs") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(kSrc, optimize).run();
    CHECK(out.return_int() == 5 + 256);
  }
}

TEST_CASE("counter_to_index_reg: keeps the counter's start where a later load reads it from A") {
  // `MOV #9 -> n` leaves 9 in A, so `redundant_load` drops the
  // `LDA #9` of `g2 = 9`. The pass turned the move into `LDX #9`, and
  // `g2` was stored from whatever A held, so main returned 2 (fuzz
  // program m3 of the loops faults).
  const char* src = R"c(#include <stdint.h>
uint8_t g1 = 7, g2;
uint8_t buf[40];
void f0(void) {
  uint8_t x = 0, i = 0;
  do {
    buf[x] = 1;
  } while (++x < 7);
  while (i != 1) {
    uint8_t n = 9;
    do {
      --n;
      g2 = 9;
    } while (n != 0);
    --i;
    if (g2 != 2) x = g1 ^ 3;
    buf[x] = i;
  }
}
int main(void) {
  g2 = 1;
  f0();
  return g2;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 9);
  }
}

TEST_CASE("counter_to_index_reg: a global counter keeps the value the loop leaves") {
  // The pass moved `gc` into X, so neither the store before the loop nor
  // the count down reached memory. Main read 5, the value from before `f`, in
  // place of 0 (b1 of the second loops review), and `h`, which keeps X,
  // read 5 on every call in place of 4, 3, 2, and 1 (b2).
  SUBCASE("a read after the function returns") {
    const char* src = R"c(#include <stdint.h>
uint8_t gc = 5;
uint8_t g1 = 1;
void f(void) {
  gc = 8;
  do {
    g1 += g1;
  } while (--gc);
}
int main(void) {
  f();
  return gc;
}
)c";
    for (bool optimize : {false, true}) {
      INFO("optimize=" << optimize);
      CHECK(build_sim(src, optimize).run().return_int() == 0);
    }
  }
  SUBCASE("a read by a callee that keeps X") {
    const char* src = R"c(#include <stdint.h>
uint8_t gc = 5;
uint8_t g1 = 0;
[[c6502::preserves_x]] void h(void) { g1 += gc; }
void f(void) {
  gc = 4;
  do {
    h();
  } while (--gc);
}
int main(void) {
  f();
  return g1;
}
)c";
    for (bool optimize : {false, true}) {
      INFO("optimize=" << optimize);
      CHECK(build_sim(src, optimize).run().return_int() == 10);
    }
  }
}

}  // namespace
}  // namespace c6502::suite
