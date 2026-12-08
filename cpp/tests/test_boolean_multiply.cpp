// Products of a 0 or 1 and a constant, which strength reduction makes
// as `(x - 1) & k ^ k` in a byte.
#include <string>
#include <string_view>

#include "compile_case.h"
#include "doctest.h"

namespace c6502::suite {
namespace {

std::string body_of(const std::string& text, std::string_view name) {
  std::string out;
  for (const std::string& line : function_body(text, name)) {
    out += line + "\n";
  }
  return out;
}

}  // namespace

TEST_CASE("boolean multiply: a compare times a constant masks in place of shifts") {
  const std::string text = codegen(R"c(
        #include <stdint.h>
        uint8_t flip, out;
        void f(void) { out = (flip != 0) * 39; }
        )c",
                                   true);
  const std::string body = body_of(text, "f");
  CHECK(contains(body, "AND #$27"));
  CHECK(contains(body, "EOR #$27"));
  CHECK_FALSE(contains(body, "ASL"));
}

TEST_CASE("boolean multiply: a constant made of two shifts is left to them") {
  // Three times the compare's result b is `b + 2 * b`, which takes no
  // more bytes than the mask.
  const std::string text = codegen(R"c(
        #include <stdint.h>
        uint8_t flip, out;
        void f(void) { out = (flip != 0) * 3; }
        )c",
                                   true);
  CHECK_FALSE(contains(body_of(text, "f"), "EOR"));
}

}  // namespace c6502::suite
