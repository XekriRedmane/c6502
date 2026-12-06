// A name isn't pinned to a register that still holds a value to be read
// where the name is defined (docs/optimizations/regalloc.md).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace suite = c6502::suite;

namespace {

// `get` returns 0x123B in A and X. The low byte, the index, has an X
// hint, and in X its copy out of A was `TAX`, which overwrote the high
// byte before it was stored: `JSR get; TAX; STA arr,X`.
constexpr const char* kSource = R"(#include <stdint.h>
uint8_t arr[256];
uint8_t gate = 7;
uint16_t get(void) { return gate == 0 ? 0 : 0x1234 + gate; }
void put(void) {
    uint16_t v = get();
    arr[(uint8_t)v] = (uint8_t)(v >> 8);
}
int main(void) {
    put();
    return arr[0x3B];
}
)";

}  // namespace

TEST_CASE("regalloc: a call's low byte isn't pinned to X while X holds its high byte") {
  auto r = suite::build_sim(kSource, true).run();
  CHECK_FALSE(r.timed_out);
  CHECK(r.return_int() == 0x12);
  std::string body;
  for (const std::string& line : suite::function_body(suite::codegen(kSource, true), "put")) {
    body += line + "\n";
  }
  CHECK_FALSE(suite::search(R"(JSR\s+get\s*\n\s*TAX)", body));
}
