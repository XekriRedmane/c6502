// Calls that leave a unit and come back into it, linked and run: from
// a hand-written assembly file, which has no link metadata, into a C
// function of a unit compiled with -O.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim/harness.h"

namespace c6502::suite {

TEST_CASE("link callbacks: a C function that hand-written code calls back") {
  // f keeps x and y across its call of cb, a hand-written routine that
  // calls g. g's locals would take f's bytes if the linker took g to
  // run only when f doesn't. vv is 2, so f returns 6 + 10.
  const std::string source = R"c(
#include <stdint.h>
void cb(void);
volatile uint8_t vv = 2;
uint8_t w;
void g(void) {
    uint32_t a = vv * 100003UL;
    uint32_t b = a * 7 + vv;
    w = (uint8_t)(a + b + (b >> 9));
}
uint8_t f(void) {
    uint32_t x = vv * 3UL;
    uint32_t y = vv * 5UL;
    cb();
    return (uint8_t)(x + y);
}
int main(void) { return f(); }
)c";
  TempDir tmp;
  const std::string obj = tmp.file("u.o");
  REQUIRE(compile_object(source, obj) == 0);
  write_file(tmp.file("hand.asm"), "cb:\n   SUBROUTINE\n   JSR   g\n   RTS\n");
  const std::string hand = tmp.file("hand.o");
  REQUIRE(compile_main({"c6502", tmp.file("hand.asm"), "-c", "-o", hand}).status == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link({obj, hand}, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  CHECK(sim::build_linked_sim(read_file(exe)).run().return_int() == 16);
}

}  // namespace c6502::suite
