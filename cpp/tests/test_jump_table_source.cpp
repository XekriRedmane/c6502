// The `-S -O` text of tests/test_jump_table.py's switches.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

TEST_CASE("jump_table: each switch dispatches through a table") {
  const std::string text = suite::codegen(R"(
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
)", true);
  // 12 entries for pick (0 to 11) and 9 for pick_high.
  CHECK(suite::count(text, "DC.W") == 21);
  CHECK(suite::count(text, "RTS\n.jtab@") == 2);
}

TEST_CASE("jump_table: a 16-bit switch whose cases are bytes tests its high byte once") {
  // The switch jumps to the default when the high byte isn't 0, and
  // compares the low byte with each case, which makes a byte chain that
  // the pass turns into a table. A 2-byte chain in `bonus` would test
  // the high byte again at each case (`.jcmp_skip`).
  const std::string text = suite::codegen(R"(
#include <stdint.h>
uint8_t r[14];
struct pc { uint16_t race; uint16_t stats[4]; };
struct pc pcr;
static uint8_t pick(uint16_t n) {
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
void bonus(void) {
    switch (pcr.race) {
    case 1: pcr.stats[3] += 5; break;
    case 2: pcr.stats[2] += 5; break;
    case 3: pcr.stats[1] += 5; break;
    default: pcr.stats[0] += 10; break;
    }
}
int main(void) {
    for (uint16_t i = 0; i != 13; i++)
        r[i] = pick(i);
    r[13] = pick(0x0102);
    bonus();
    return 0;
}
)", true);
  INFO(text);
  CHECK(suite::count(text, "DC.W") == 12);
  const std::size_t start = text.find("\nbonus:");
  const std::size_t end = text.find("\nmain:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  REQUIRE(end > start);
  const std::string bonus = text.substr(start, end - start);
  CHECK_FALSE(suite::contains(bonus, ".jcmp_skip"));
  CHECK(suite::contains(bonus, "LDA   pcr+1\n   BNE   .default@"));
}

TEST_CASE("jump_table: a switch on a byte shifted as an int compares the byte alone") {
  // `g >> 5` is an `int`, which the optimizer narrows to a byte. The
  // switch gets no test that the control is above 255, which would stay
  // as `x > 255` on that byte.
  const std::string text = suite::codegen(R"(
#include <stdint.h>
uint8_t g, r;
void f(void) {
    switch (g >> 5) {
    case 0: r = 2; break;
    case 1: r = 3; break;
    case 2: r = 5; break;
    case 3: r = 7; break;
    case 4: r = 11; break;
    case 5: r = 13; break;
    case 6: r = 17; break;
    case 7: r = 19; break;
    }
}
int main(void) { g = 0x60; f(); return r; }
)", true);
  const std::size_t start = text.find("\nf:");
  const std::size_t end = text.find("\nmain:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  REQUIRE(end > start);
  const std::string f = text.substr(start, end - start);
  INFO(f);
  CHECK(suite::contains(f, "CMP   #$07\n   BEQ"));
  CHECK_FALSE(suite::contains(f, "#$FF"));
}
