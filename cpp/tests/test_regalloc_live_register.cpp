// A name isn't pinned to a register that an instruction writes while the
// name is live, or that still holds a value to be read where the name is
// defined (`can_pin` in cpp/src/passes/optimization_asm/regalloc.cpp).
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

namespace {

// `i` indexes `r[i]`, which gives it a Y hint, and `*q = i` loads it into
// A for a store through `q`, whose `LDY #0` writes Y. The pinning took the
// store for the second half of `i`'s own index setup, kept `i` in Y, and
// the loop never ended: `TYA; LDY #$00; STA (q),Y; INY`.
constexpr const char* kStoreThroughPointer = R"(#include <stdint.h>
uint8_t buf[16];
uint8_t last;
void f(uint8_t *q, uint8_t *r) {
    for (uint8_t i = 0; i < 10; i++) {
        r[i] = 1;
        *q = i;
    }
}
int main(void) {
    f(&last, buf);
    return last * 16 + buf[9];
}
)";

}  // namespace

TEST_CASE("regalloc: a store through a pointer of a name's value writes Y") {
  auto r = suite::build_sim(kStoreThroughPointer, true).run();
  CHECK_FALSE(r.timed_out);
  CHECK(r.return_int() == 9 * 16 + 1);
}
