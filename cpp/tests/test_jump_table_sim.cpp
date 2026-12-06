#include <vector>

#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("jump_table sim: each case and the default give their values") {
  const char* src = R"c(
#include <stdint.h>
uint8_t r[25];
static uint8_t pick(uint8_t n) {
    switch (n) {
    case 0: return 7;
    case 1: return 11;
    case 2: return 13;
    case 4: return 17;
    case 5: return 19;
    case 6: return 23;
    case 7: return 29;
    case 9: return 31;
    case 10: return 37;
    case 11: return 41;
    default: return 1;
    }
}
static uint8_t pick_high(uint8_t n) {
    switch (n) {
    case 100: return 2;
    case 101: return 3;
    case 102: return 5;
    case 103: return 7;
    case 104: return 11;
    case 105: return 13;
    case 106: return 17;
    case 107: return 19;
    case 108: return 23;
    default: return 0;
    }
}
int main(void) {
    for (uint8_t i = 0; i != 13; i++)
        r[i] = pick(i);
    r[13] = pick(200);
    for (uint8_t i = 0; i != 11; i++)
        r[14 + i] = pick_high((uint8_t)(99 + i));
    return 0;
}
)c";
  const std::vector<int> want = {7, 11, 13, 1, 17, 19, 23, 29, 1, 31, 37, 41, 1,
                                 1, 0,  2,  3, 5,  7,  11, 13, 17, 19, 23, 0};
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(src, optimize);
    const sim::SimResult r = s.run();
    const std::int64_t base = s.symbol("r");
    std::vector<int> got;
    for (int k = 0; k < 25; ++k) got.push_back(r.memory[base + k]);
    CHECK(got == want);
  }
}

TEST_CASE("jump_table sim: a wide switch whose cases are bytes tests its high bytes first") {
  // Each control below whose low byte matches a case and whose high
  // bytes aren't zero, such as 0x0101 or -255 (0xFF01), goes to the
  // default. The four-case switches dispatch through a table.
  const char* src = R"c(
#include <stdint.h>
uint8_t r[24];
static uint8_t pick16(uint16_t n) {
    switch (n) {
    case 0: return 7;
    case 1: return 11;
    case 2: return 13;
    case 3: return 17;
    case 255: return 19;
    default: return 1;
    }
}
static uint8_t pick_int(int n) {
    switch (n) {
    case 1: return 23;
    case 2: return 29;
    case 3: return 31;
    case 4: return 37;
    default: return 2;
    }
}
static uint8_t pick32(uint32_t n) {
    switch (n) {
    case 1: return 41;
    case 200: return 43;
    default: return 3;
    }
}
static uint8_t pick_none(int n) {
    switch (n) {
    case 1: return 47;
    case 2: return 53;
    }
    return 4;
}
int main(void) {
    static const uint16_t u[] = {0, 1, 2, 3, 255, 4, 0x0101, 0x0200, 0xFF03, 0x01FF};
    for (uint8_t i = 0; i != 10; i++)
        r[i] = pick16(u[i]);
    static const int s[] = {1, 4, 0, 5, -255, -1, 0x0102};
    for (uint8_t i = 0; i != 7; i++)
        r[10 + i] = pick_int(s[i]);
    static const uint32_t l[] = {1, 200, 0x10001, 0x01000000UL + 200};
    for (uint8_t i = 0; i != 4; i++)
        r[17 + i] = pick32(l[i]);
    r[21] = pick_none(2);
    r[22] = pick_none(0x0101);
    r[23] = pick_none(-254);
    return 0;
}
)c";
  const std::vector<int> want = {7,  11, 13, 17, 19, 1, 1, 1, 1, 1, 23, 37,
                                 2,  2,  2,  2,  2,  41, 43, 3, 3, 53, 4, 4};
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(src, optimize);
    const sim::SimResult r = s.run();
    const std::int64_t base = s.symbol("r");
    std::vector<int> got;
    for (int k = 0; k < 24; ++k) got.push_back(r.memory[base + k]);
    CHECK(got == want);
  }
}

}  // namespace c6502::suite
