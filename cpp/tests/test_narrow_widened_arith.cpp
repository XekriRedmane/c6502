// The `-S -O` text of byte shifts.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace {

namespace suite = c6502::suite;

// Returns the `-S -O` text of `source` from `from` to the first `to`.
std::string between(const std::string& source, const std::string& from, const std::string& to) {
  const std::string text = suite::codegen(source, true);
  const std::size_t start = text.find(from);
  const std::size_t end = text.find(to);
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  return text.substr(start, end > start ? end - start : 0);
}

}  // namespace

TEST_CASE("narrow_widened_arith: a byte global shifted on two paths shifts one byte") {
  const std::string body = between(
      R"(#include <stdint.h>
uint8_t alive = 0x81, other = 6, key;
void f(void) {
    if (key == 3) {
        other++;
        alive >>= 1;
        return;
    }
    if (key == 4)
        alive >>= 1;
}
int main(void) {
    key = 3; f();
    key = 4; f();
    key = 5; f();
    return alive + (other << 8);
}
)",
      "\nf:", "\nmain:");
  INFO(body);
  CHECK(suite::count(body, "LSR   alive") == 2);
  CHECK_FALSE(suite::contains(body, "ROR"));
}

TEST_CASE("narrow_widened_arith: a byte shifted left by a variable count is a loop of 1-byte shifts") {
  // `v` arrives in A, and the loop shifts it there
  // (`shift_in_a._shift_loop_in_a`), where it had called `asl16`.
  const std::string body =
      between(R"(#include <stdint.h>
uint8_t s(uint8_t v, uint8_t n) { v <<= n; return v; }
int main(void) {
    int bad = 0;
    if (s(3, 2) != 12) bad |= 1;
    if (s(0x81, 1) != 2) bad |= 2;
    if (s(5, 8) != 0) bad |= 4;
    if (s(5, 12) != 0) bad |= 8;
    if (s(5, 0) != 5) bad |= 16;
    return bad;
}
)", "\ns:", "\nmain:");
  CHECK(suite::contains(body, ".shift_loop@0:\n   ASL\n"));
  CHECK_FALSE(suite::contains(body, "ROL"));
  CHECK_FALSE(suite::contains(body, "JSR"));
}

TEST_CASE("narrow_widened_arith: a 32-bit shift masked to a nibble shifts one byte") {
  // The second digit is bits 4 to 7 of the low byte, which four `LSR`s
  // leave with nothing above them for the mask to clear. The test and
  // the argument mask one shift, which CSE shares, and without the
  // rewrite that shift is a call to `lsr32`.
  const std::string body = between(R"(#include <stdint.h>
uint32_t bcd = 0x1234;
uint8_t out[2];
static uint32_t get(void) { return bcd; }
static void digit(uint8_t d) { out[d & 1] = d; }
void coins(void) {
    uint32_t b = get();
    if ((b & 0x0F) != 0)
        digit(b & 0x0F);
    if (((b >> 4) & 0x0F) != 0)
        digit((b >> 4) & 0x0F);
}
int main(void) { coins(); return out[0] + out[1]; }
)",
                                   "\ncoins:", "\nmain:");
  INFO(body);
  CHECK_FALSE(suite::contains(body, "lsr32"));
  CHECK(suite::count(body, "   LSR\n   LSR\n   LSR\n   LSR\n") == 1);
  CHECK_FALSE(suite::contains(body, "   LSR\n   AND"));
}

// narrow_byte_range makes a compare of `v5 & 127` a byte compare through
// truncates named `%4.1.lo0` and `%4.1.lo1`. The narrowing of a
// truncate of `%4.1` would name its own truncate `%4.1.lo1` as well,
// which the IR checks report as a name defined twice (exprs seed 70267).
TEST_CASE("narrow_widened_arith: a truncate's name is one no other pass took") {
  const std::string text = suite::codegen(
      "long v1 = 1L;\n"
      "unsigned long v5 = 4294967295UL;\n"
      "int check(void) {\n"
      "    int fail = 0;\n"
      "    { int r = (((v5 & ((signed char)127)) != (((signed char)255) == ((int)2))) && v1);"
      " if (r != ((int)1)) fail |= 2; }\n"
      "    return fail;\n"
      "}\n"
      "int main(void) { return check(); }\n",
      true);
  CHECK(suite::contains(text, "\ncheck:"));
}

// The 16-bit sum is read by the compare as well as by the truncate, so
// it stays, and the byte stored in `err` is its low byte.
TEST_CASE("narrow_widened_arith: a sum that stays wide is added once") {
  const std::string body = between(R"(#include <stdint.h>
uint8_t err = 200, dy = 100, dx = 250, hits;
void step(void) {
    uint16_t sum = err + dy;
    err = (uint8_t)sum;
    if (sum >= dx) hits++;
}
int main(void) { step(); return err + hits; }
)",
                                   "\nstep:", "\nmain:");
  INFO(body);
  CHECK(suite::count(body, "ADC   dy") == 1);
}
