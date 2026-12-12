// The `-S -O` text of compares kept as values: a signed `x < 0` or `x
// >= 0` takes the sign bit into C, and an unsigned ordering is a
// subtract.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

TEST_CASE("sign_test_lowering: a sign test kept as a value has no subtract") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "#include <stdbool.h>\n"
      "uint16_t a, b;\n"
      "bool n, p;\n"
      "int main(void) {\n"
      "    n = (int16_t)(a ^ b) < 0;\n"
      "    p = (int16_t)a >= 0;\n"
      "    return 0;\n"
      "}\n",
      true);
  const std::size_t at = text.find("\nmain:");
  REQUIRE(at != std::string::npos);
  const std::string body = text.substr(at);
  CHECK_FALSE(suite::contains(body, "SBC"));
  CHECK_FALSE(suite::contains(body, "BVC"));
  CHECK(suite::count(body, "ROL") == 2);
}

TEST_CASE("sign_test_lowering: an unsigned `<` or `>` with a constant moves it by one to CMP") {
  // `y < 10` is `9 >= y`, and `y > 10` is `y >= 11`, each a `CMP`
  // where `CLC; SBC` took a byte more. The 16-bit compares start with
  // a `CMP` of the low byte too.
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "uint8_t x, y, r;\n"
      "uint16_t u;\n"
      "void lt(void) { r = x + 9 + (y < 10); }\n"
      "void gt(void) { r = x + 9 + (y > 10); }\n"
      "void lt16(void) { r = u < 1000; }\n"
      "void gt16(void) { r = u > 1000; }\n",
      true);
  const auto body = [&](const std::string& name) {
    const std::size_t at = text.find("\n" + name + ":");
    REQUIRE(at != std::string::npos);
    return text.substr(at, text.find("RTS", at) - at);
  };
  CHECK(suite::contains(body("lt"), "LDA   #$09\n   CMP   y\n"));
  CHECK(suite::contains(body("gt"), "LDA   y\n   CMP   #$0B\n"));
  CHECK(suite::contains(body("lt16"), "LDA   #$E7\n   CMP   u\n   LDA   #$03\n   SBC   u+1\n"));
  CHECK(suite::contains(body("gt16"), "LDA   u\n   CMP   #$E9\n   LDA   u+1\n   SBC   #$03\n"));
  CHECK_FALSE(suite::contains(text, "CLC"));
}

TEST_CASE("sign_test_lowering: an unsigned ordering returned in the carry needs no ROL") {
  // `return level > l;` from a function that returns its `bool` in C is
  // the subtract alone, `LDA level; CLC; SBC l`.
  const std::string text =
      suite::codegen(R"(#include <stdbool.h>
#include <stdint.h>
uint8_t level, score;
[[c6502::return_bool_in_carry]]
static bool beats(uint8_t l, uint8_t s) {
    if (level != l)
        return level > l;
    return score > s;
}
int main(void) {
    int n = 0;
    level = 3; score = 7;
    if (beats(2, 9)) n += 1;
    if (!beats(4, 0)) n += 2;
    if (beats(3, 6)) n += 4;
    if (!beats(3, 7)) n += 8;
    return n;
}
)", true);
  const std::size_t start = text.find("\nbeats:");
  const std::size_t end = text.find("\nmain:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  const std::string body = text.substr(start, end > start ? end - start : 0);
  CHECK_FALSE(suite::contains(body, "ROL"));
  CHECK_FALSE(suite::contains(body, "EOR"));
}
