// A byte times a constant of three signed powers of two is shifts and
// adds.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

TEST_CASE("strength_reduction: the PRNG step's multiply by 69 calls no helper") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "uint8_t st;\n"
      "uint8_t prng(void) { st = 69 * st + 0x53; return st >> 1; }\n",
      true);
  CHECK_FALSE(suite::contains(text, "mul8"));
}

namespace {

std::size_t count(const std::string& text, const std::string& needle) {
  std::size_t n = 0;
  for (std::size_t at = text.find(needle); at != std::string::npos; at = text.find(needle, at + 1)) {
    ++n;
  }
  return n;
}

}  // namespace

// 11 is 8 + 2 + 1, which Horner's form computes as
// `(((y << 2) + y) << 1) + y` with three ASLs and two ADCs. Over the
// non-adjacent form 16 - 4 - 1 it would take four ASLs and two SBCs.
TEST_CASE("strength_reduction: a byte times 11 is Horner's form") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "uint8_t times11(uint8_t y) { return y * 11; }\n",
      true);
  CHECK(count(text, "ASL") == 3);
  CHECK(count(text, "ADC") == 2);
  CHECK_FALSE(suite::contains(text, "SBC"));
}
