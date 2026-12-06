// A `const` local takes SSA names under -O like the same local without
// `const`, so the two compile to the same code.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace c6502::suite {

namespace {

// Returns a function with a pointer local and a byte local, each
// declared with `q` as its qualifier.
std::string program(const std::string& q) {
  return R"c(
      #include <stdint.h>
      extern uint8_t SCREEN [[c6502::address(0x4000)]][0x400];
      extern uint8_t SAVE[0x400];
      void tick(void);
      uint8_t f(uint8_t a) {
          uint8_t *)c" + q + R"c( p = &SCREEN[0] + a;
          )c" + q + R"c( uint8_t b = (uint8_t)(a * 3);
          tick();
          for (uint16_t i = 0; i < sizeof SAVE; i++)
              SAVE[i] = p[i];
          return (uint8_t)(b + b);
      }
      )c";
}

}  // namespace

TEST_CASE("to_ssa: a const local is renamed like any other scalar") {
  CHECK(codegen(program(""), true) == codegen(program("const"), true));
}

}  // namespace c6502::suite
