// Byte indexes of the form `i + k` and `i - k`, whose constant
// passes/optimization/index_offset.h moves into the access's offset.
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

TEST_CASE("index_offset: `a[i - 1]` reads `a-1,X` with i in X") {
  const std::string text = codegen(R"c(
        #include <stdint.h>
        uint8_t zbuf[4];
        void f(void) {
            for (uint8_t i = 1; i < 4; i++)
                zbuf[i - 1] = zbuf[i];
        }
        )c",
                                   true);
  const std::string body = body_of(text, "f");
  CHECK(contains(body, "STA zbuf-1,X"));
  CHECK_FALSE(contains(body, "DEX"));
}

TEST_CASE("index_offset: an index that something else reads stays") {
  // The fold would keep both `i` and `i + 2` live, since `out` reads the
  // sum.
  const std::string text = codegen(R"c(
        #include <stdint.h>
        uint8_t buf[8], out, n;
        void f(void) {
            uint8_t j = n + 2;
            out = j;
            buf[j] = 0;
        }
        )c",
                                   true);
  CHECK_FALSE(contains(body_of(text, "f"), "buf+2"));
}

TEST_CASE("index_offset: `a[n - 1]` folds past an array of known length only") {
  // With n = 0 the index is 255, which only `buf4` is too short for.
  const std::string text = codegen(R"c(
        #include <stdint.h>
        extern uint8_t buf[];
        uint8_t buf4[4];
        uint8_t out;
        void f(uint8_t n) { out = buf[(uint8_t)(n - 1)]; }
        void g(uint8_t n) { out = buf4[(uint8_t)(n - 1)]; }
        )c",
                                   true);
  CHECK_FALSE(contains(body_of(text, "f"), "buf-1"));
  CHECK(contains(body_of(text, "g"), "LDA buf4-1,X"));
}

TEST_CASE("index_offset: an index that another instruction also computes stays") {
  // A later pass shares `i - 1` between `a[i - 1]` and `--i`, and the
  // fold would leave both computed.
  const std::string text = codegen(R"c(
        #include <stdint.h>
        uint8_t src[9], dst[8];
        void f(uint8_t i) {
            for (; i != 0; --i)
                dst[i - 1] = src[i];
        }
        )c",
                                   true);
  CHECK_FALSE(contains(body_of(text, "f"), "dst-1"));
}

}  // namespace c6502::suite
