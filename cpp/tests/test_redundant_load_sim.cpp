// Programs whose loads the asm-level redundant-load elimination drops
// give the values C does.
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

namespace index_register_of_indexed_data {
// `tab,X` and `tab,Y` are different bytes unless X equals Y.
TEST_CASE("redundant_load: simulated table chase") {
  std::string src = R"c(
unsigned char tab[8] = {3, 0, 0, 7, 0, 0, 0, 0};
unsigned char g;
unsigned char f(unsigned char i) { unsigned char j = tab[i]; if (j == 0) return 0; g = tab[j]; return j; }
int main(void) { unsigned char r = f(0); return g * 100 + r; }
)c";
  CHECK(build_sim(src, Pipeline::kOptimized).run().return_int() == 703);
}

}  // namespace index_register_of_indexed_data

namespace rows_of_two_tables_sim {
// Two 2-D arrays whose tables of row addresses share the low
// bytes, read and written in one row, as Lode Runner's LEVEL_MAP and
// LEVEL_BG are.
const std::string kSrc = R"c(#include <stdint.h>
static uint8_t map[16][28];
static uint8_t bg[16][28];
uint8_t row, col;
void fall(void) {
    uint8_t r = row + 1;
    if (bg[r][col] == 1 && (int8_t)col >= 0) {
        uint8_t above = r - 1;
        if (bg[above][col] == 0) {
            map[above][col] = 7;
            bg[above][col] = 7;
        }
    }
}
int main(void) {
    for (uint8_t i = 0; i < 16; i++)
        for (uint8_t j = 0; j < 28; j++)
            bg[i][j] = (uint8_t)(i + j) & 1;
    row = 4; col = 4;
    fall();
    return map[4][4] + bg[4][4] * 16 + bg[5][4] * 256;
}
)c";
TEST_CASE("redundant_load: runs") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto out = build_sim(kSrc, optimize).run();
    CHECK(out.return_int() == 7 + 7 * 16 + 256);
  }
}

}  // namespace rows_of_two_tables_sim

namespace load_after_index_load {
// After `p[1] = 1`, Y holds 1 and so does the byte `(p),Y` reads. The
// read of p[3] that follows loads Y with 3 first, so it can't be moved
// ahead of that load to become `TYA`. l is 0xEF, and f returns
// 250 + 3 + 0xEF.
TEST_CASE("redundant_load sim: a pointer load after the index it reads by") {
  const sim::SimResult result = build_sim(R"c(
#include <stdint.h>
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint32_t g32 = 0x89ABCDEFUL;
uint16_t f(uint8_t *const p, uint8_t q) {
    uint8_t l = (uint8_t)((uint8_t)g32 | (uint8_t)(p[1] + q));
    p[1] = 1;
    p[1] = (l != 255) ? p[3] : p[0];
    return (uint16_t)(p[1] + q + l);
}
int main(void) { return f(arr, 3); }
)c", Pipeline::kOptimized).run(200'000);
  CHECK_FALSE(result.timed_out);
  CHECK(result.return_int() == 492);
}
}  // namespace load_after_index_load

}  // namespace
}  // namespace c6502::suite
