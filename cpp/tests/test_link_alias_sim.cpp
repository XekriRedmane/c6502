// Programs whose -O code depends on which zero-page slots share a byte,
// compiled to an object and linked, so that the linker places the
// slots anew for the whole program.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim/harness.h"

namespace c6502::suite {

TEST_CASE("link alias: a callee's argument bytes across a call of another function") {
  // main passes g16 to f as c twice, with a call of mix between. f and
  // mix never run at once, so the linker may give mix's v the bytes of
  // f's c. The second call then has to store c again, whatever bytes
  // the unit's own plan gave the two.
  const std::string source = R"c(
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
static uint16_t h;
static uint16_t f(int16_t a, uint8_t b, uint8_t *p, uint32_t c) {
    return (uint16_t)((uint16_t)a + b + p[1] + (uint16_t)c + (uint16_t)g32);
}
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix(f(g8, (uint8_t)g16, &arr[4], g16));
    mix(f((int16_t)(g8 | 0x8000u), 0, &arr[3], g16));
    return h & 0x7FFF;
}
)c";
  TempDir tmp;
  const std::string obj = tmp.file("u.o");
  REQUIRE(compile_object(source, obj) == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link({obj}, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  CHECK(sim::build_linked_sim(read_file(exe)).run().return_int() == 32693);
}

}  // namespace c6502::suite
