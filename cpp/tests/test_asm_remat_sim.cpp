#include <cstdint>
#include <string>
#include <tuple>
#include <utility>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

namespace remat_pointer_store {
// A store through a pointer between the load and the read may
// write the static, unless the static is internal and its address
// is never formed. `uint8_t t = g; *p = 7; return t;` called with
// `p == &g` returned 7 instead of the old value of `g`.
TEST_CASE("asm_remat: simulated pointer store to global") {
  std::string src = R"c(unsigned char g;
unsigned char f(unsigned char *p) {
    unsigned char t = g;
    *p = 7;
    return t;
}
int main(void) { g = 3; return f(&g); }
)c";
  CHECK(build_sim(src, Pipeline::kOptimized).run().return_int() == 3);
}

}  // namespace remat_pointer_store

namespace remat_cost_sim {
// The shape of Lode Runner's `enable_next_level_ladders` is a table
// byte copied into a local and a zero-page global, with the local read
// again after a call.
const std::string kSrc = R"c(
#include <stdint.h>
uint8_t ROWS[6] = {1, 4, 9, 16, 25, 36};
uint8_t COLS[6] = {2, 3, 5, 7, 11, 13};
uint8_t GR [[c6502::zeropage]];
uint8_t GC [[c6502::zeropage]];
uint16_t sum;
void touch(void) { sum += GR + GC; }
int main(void) {
    for (uint8_t i = 5; i != 0; i--) {
        uint8_t col = COLS[i];
        if (col == 5)
            continue;
        uint8_t row = ROWS[i];
        GR = row;
        GC = col;
        touch();
        sum += (uint16_t)(row * 3) + col;
    }
    return sum;
}
)c";
TEST_CASE("asm_remat: runs") {
  std::vector<int> rows = {1, 4, 9, 16, 25, 36};
  std::vector<int> cols = {2, 3, 5, 7, 11, 13};
  auto want = 0;
  for (std::int64_t i = 5; i > 0; i += -1) {
    if (cols[i] == 5) {
      continue;
    }
    want += rows[i] + cols[i] + rows[i] * 3 + cols[i];
  }
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto got = build_sim(kSrc, optimize).run();
    CHECK(got.return_int() == want);
  }
}

}  // namespace remat_cost_sim

// `copied_y_index` reads `a[j - 1]` as `LDA a-1,X`, which names the
// address before the array. Taking that address for the only byte the
// read reaches dropped the store of `a[0]`, and the program returned
// 63.
TEST_CASE("asm_remat: an indexed read below the object keeps its stores") {
  const char* src = R"c(#include <stdint.h>
volatile uint8_t z = 5;
uint16_t f(uint8_t n, uint8_t m, uint8_t i) {
    uint8_t a[2];
    a[0] = n; a[1] = m;
    uint16_t h = i;
    for (uint8_t j = 4; j != 0; j--) {
        if (j >= 1 && j <= 2) {
            h = (uint16_t)(h * 3u + (int8_t)a[(uint8_t)(j - 1)]);
        }
    }
    return h;
}
int main(void) { return f(z, z + 1, z) & 0x7FFF; }
)c";
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 68);
  }
}

// The search for reads of a staging store's slot ended only at a store
// that named the slot. `STA a,Y` and a store through a pointer to `a`
// may write `a[0]` too, and remat replaced the read of `a[0]` after them
// with a read of the byte `a[0]` was copied from. Each program returned
// one less than it should.
TEST_CASE("asm_remat: an indexed or pointer store ends the reads of a slot") {
  const std::pair<const char*, int> cases[] = {
      {R"c(#include <stdint.h>
volatile uint8_t z = 5;
void put(uint8_t v) { z = v; }
uint8_t f(uint32_t x, uint8_t i) {
    uint8_t a[2];
    a[0] = (uint8_t)x;
    a[1] = (uint8_t)(x >> 8);
    a[i] ^= 1;
    uint8_t c = a[0];
    put(i);
    return (uint8_t)(c + 3 * a[1] + (uint8_t)x);
}
int main(void) { return f(0x0A05u + z, 0); }
)c",
       51},
      {R"c(#include <stdint.h>
union U { uint32_t w; uint8_t b[4]; };
volatile uint8_t z;
uint8_t f(uint32_t x, uint8_t i) {
    union U u;
    u.w = x;
    u.b[i] ^= 1;
    return (uint8_t)(u.w >> i);
}
int main(void) { return f(0x40u + z, z); }
)c",
       65},
      {R"c(#include <stdint.h>
volatile uint8_t z = 0;
uint8_t f(uint8_t x, uint8_t i) {
    uint8_t a[2];
    uint8_t *p = &a[i & 1];
    a[0] = x;
    a[1] = x;
    *p ^= 1;
    uint8_t c = a[0];
    return (uint8_t)(c + x + a[1]);
}
int main(void) { return f(z + 40, z); }
)c",
       121},
  };
  for (const auto& [src, expected] : cases) {
    for (bool optimize : {false, true}) {
      INFO(src << "optimize=" << optimize);
      CHECK(build_sim(src, optimize).run().return_int() == expected);
    }
  }
}

}  // namespace
}  // namespace c6502::suite
