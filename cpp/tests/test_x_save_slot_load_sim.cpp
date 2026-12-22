#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

TEST_CASE("x_save_slot_load: a DEX leaves X apart from the slot") {
  // `t` lives in X, loaded from g1, and the loop stores g1 through `p`
  // after each `--t`. The pass took the DEX for a write that keeps X
  // equal to g1 and read g1 from X, so the loop stored t in place of g1
  // and main returned 0 in place of 1792 (b3 of the second loops review).
  const char* src = R"c(#include <stdint.h>
uint8_t g1 = 7;
uint8_t buf[4];
uint8_t *volatile where = buf;
void f(void) {
  uint8_t t = g1;
  uint8_t *p = where;
  uint8_t i = 7;
  uint8_t j = 0;
  do {
    --t;
    *p = g1;
  } while (--i);
  do {
    g1 = t;
  } while (--j);
}
int main(void) {
  f();
  return buf[0] * 256 + g1;
}
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 1792);
  }
}

}  // namespace
}  // namespace c6502::suite
