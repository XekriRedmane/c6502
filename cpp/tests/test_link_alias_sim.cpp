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

TEST_CASE("link alias: a pointer read through a callee's parameter slot") {
  // In the second unit f0 and f1 never run at once, so the unit puts
  // f0's p and f1's b in one pair of bytes. After the second call of f0
  // that pair still holds p, and the read of p[1] may go through it. The
  // first unit's f1 calls f0, so the linker places the two apart, and
  // the read has to name f0's slot, which `outline_runs` has moved out
  // of f4's body, and never f1's, which holds vv.
  const std::string first = R"c(
#include <stdint.h>
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
volatile uint8_t vv = 9;
uint8_t f0(uint8_t a, uint8_t *p);
uint16_t f4(uint8_t a, uint8_t *p);
uint16_t f1(uint16_t a, uint32_t b) {
    return (uint16_t)(a + (uint16_t)b + f0(1, &arr[0]));
}
int main(void) {
    return f4(3, &arr[2]);
}
)c";
  const std::string second = R"c(
#include <stdint.h>
extern volatile uint8_t vv;
uint16_t f1(uint16_t a, uint32_t b);
uint8_t f0(uint8_t a, uint8_t *p) {
    return (uint8_t)(a + p[1]);
}
uint16_t f4(uint8_t a, uint8_t *p) {
    uint8_t w = f0(a, p);
    uint16_t y = f1(1, vv);
    uint8_t x = f0(a, p);
    return (uint16_t)(w + x + y + p[1]);
}
)c";
  TempDir tmp;
  const std::string obj0 = tmp.file("u0.o");
  const std::string obj1 = tmp.file("u1.o");
  REQUIRE(compile_object(first, obj0) == 0);
  REQUIRE(compile_object(second, obj1) == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link({obj0, obj1}, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  // 253 + 13 + 253 + 250, where f1 returns 1 + 9 + 3.
  CHECK(sim::build_linked_sim(read_file(exe)).run().return_int() == 769);
}

TEST_CASE("link alias: a pointer read through a callee's slot names the slot") {
  // f4 reads p[1] through f0's p, which still holds p after the second
  // call. outline_runs moves both stores into f0's p out to f4@run0, so
  // f4's body no longer names the slot. The read still has to name it,
  // since the linker relocates the operand by its symbol, and `($82),Y`
  // would read whatever the linker puts at $82.
  const std::string text = codegen(R"c(
#include <stdint.h>
extern volatile uint8_t vv;
uint16_t f1(uint8_t a);
uint8_t f0(uint8_t a, uint8_t *p) {
    return (uint8_t)(a + p[1]);
}
uint16_t f4(uint8_t a, uint8_t *p) {
    uint8_t w = f0(a, p);
    uint16_t y = f1(vv);
    uint8_t x = f0(a, p);
    return (uint16_t)(w + x + y + p[1]);
}
)c",
                                   true);
  INFO(text);
  REQUIRE(text.find("f4@run0:") != std::string::npos);
  CHECK(text.find("($") == std::string::npos);
  std::size_t count = 0;
  for (std::size_t at = text.find("(__zpabi_f0__p_0),Y"); at != std::string::npos;
       at = text.find("(__zpabi_f0__p_0),Y", at + 1)) {
    ++count;
  }
  CHECK(count == 2);
}

}  // namespace c6502::suite
