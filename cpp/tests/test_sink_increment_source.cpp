// The `-S -O` text of a post-decrement test.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

// The counter starts at 191, which keeps the test a compare. From 128 or
// below, the test becomes a branch on the counter's sign
// (countdown_test.h).
TEST_CASE("sink_increment: a post-decrement test becomes DEX and a compare with $FF") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "uint8_t tab[192];\n"
      "uint8_t find(uint8_t c) {\n"
      "    uint8_t x = 191;\n"
      "    do { if (tab[x] == c) return x + 8; } while (x-- != 0);\n"
      "    return 0;\n"
      "}\n",
      true);
  CHECK(suite::contains(text, "CPX   #$FF"));
  CHECK_FALSE(suite::contains(text, "SBC"));
}
