#include <algorithm>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("cross_jump sim: the joined blocks compute each value") {
  const char* src = R"c(
#include <stdint.h>
uint16_t t[5] = {1, 2, 4, 7, 0x300};
uint16_t r[5];
static uint16_t scale(uint16_t a, uint16_t b) {
    uint16_t p;
    if (b == 2)
        p = a << 1;
    else if (b == 4)
        p = a << 2;
    else
        p = a + b;
    return p;
}
int main(void) {
    for (uint8_t i = 0; i != 5; i++)
        r[i] = scale(0x81, t[i]);
    return 0;
}
)c";
  const std::vector<std::uint64_t> want = {0x82, 0x102, 0x204, 0x88, 0x381};
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(src, optimize);
    const sim::SimResult r = s.run();
    std::vector<std::uint64_t> got;
    for (int k = 0; k < 5; ++k) got.push_back(r.word(s.symbol("r") + 2 * k));
    CHECK(got == want);
  }
}

TEST_CASE("cross_jump sim: two returns share the stores before them") {
  // The first and second returns store the same members through the
  // hidden pointer and differ only in how A gets the code, so one of
  // them ends in a jump into the other's stores.
  const char* src = R"c(
struct cell { unsigned char code, slot; _Bool open; };
unsigned char map[16];
struct cell at(unsigned char i) {
    if (i >= 16) return (struct cell){.code = 0x60};
    unsigned char code = map[i];
    if (code < 0x40) return (struct cell){.code = code};
    return (struct cell){.code = code, .open = 1};
}
int main(void) {
    map[2] = 0x10;
    map[3] = 0x50;
    struct cell a = at(2), b = at(3), c = at(30);
    return a.code + b.code + c.code + a.open * 1000 + b.open * 2000 + c.open * 4000 + c.slot;
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 0x10 + 0x50 + 0x60 + 2000);
  }
  const std::vector<std::string> body = function_body(codegen(src, true), "at");
  CHECK(std::count(body.begin(), body.end(), "RTS") == 2);
}

}  // namespace c6502::suite
