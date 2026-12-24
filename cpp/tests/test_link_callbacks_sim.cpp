// Calls that leave a unit and come back into it, linked and run: from
// a hand-written assembly file, which has no link metadata, into a C
// function of a unit compiled with -O.
#include <cstdint>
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

namespace {

// Returns what the program of `source`, compiled with -O and linked
// with the hand-written `hand`, returns in the simulator. `hand` comes
// first in the link, so a routine of it can be the program's start.
std::int64_t run_with_hand(const std::string& source, const std::string& hand) {
  TempDir tmp;
  const std::string obj = tmp.file("u.o");
  REQUIRE(compile_object(source, obj) == 0);
  write_file(tmp.file("hand.asm"), hand);
  const std::string hand_obj = tmp.file("hand.o");
  REQUIRE(compile_main({"c6502", tmp.file("hand.asm"), "-c", "-o", hand_obj}).status == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link({hand_obj, obj}, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  return sim::build_linked_sim(read_file(exe)).run().return_int();
}

}  // namespace

TEST_CASE("link callbacks: a routine that C calls reaches only what its own code calls") {
  // The file holds the start, which calls main, and beep, which f
  // calls. If a call of beep counted as a call of main, the calls would
  // make a cycle, and the link would stop. vv is 2, so the two calls of
  // f return 602 and 8, and 602 is 90 as a uint8_t.
  const std::string source = R"c(
#include <stdint.h>
void beep(void);
volatile uint8_t vv = 2;
static uint8_t f(uint16_t a, uint16_t b) { beep(); return (uint8_t)(a * b + vv); }
int main(void) { return f(vv, 300) + f(3, vv); }
)c";
  CHECK(run_with_hand(source,
                      "start:\n   SUBROUTINE\n   LDX   #$FF\n   TXS\n   JSR   main\n.l:\n   JMP   .l\n\n"
                      "beep:\n   SUBROUTINE\n   LDA   $C030\n   RTS\n") == 98);
  // each calls visit, and visit calls putc_ of the same file. sum is
  // 600 + 600 and k is 10.
  const std::string visits = R"c(
#include <stdint.h>
void each(void);
void putc_(void);
volatile uint8_t vv = 2;
uint16_t sum;
void visit(void) { uint16_t t = vv * 300u; putc_(); sum += t; }
int main(void) { uint16_t k = vv * 5u; each(); return sum + k; }
)c";
  CHECK(run_with_hand(visits,
                      "each:\n   SUBROUTINE\n   JSR   visit\n   JSR   visit\n   RTS\n\n"
                      "putc_:\n   SUBROUTINE\n   LDA   #$C1\n   RTS\n") == 1210);
}

TEST_CASE("link callbacks: a routine reaches the C that the next routine or a table calls") {
  // cb runs on into tail, which calls g, so g's locals have to stay out
  // of the bytes that f keeps x and y in, as in the case of a routine
  // that calls g itself. f returns 6 + 10.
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
  CHECK(run_with_hand(source, "cb:\n   SUBROUTINE\n   NOP\n\ntail:\n   SUBROUTINE\n   JSR   g\n   RTS\n") == 16);
  // cb calls g through a table of addresses.
  CHECK(run_with_hand(source,
                      "cb:\n   SUBROUTINE\n   JMP   (table)\n\n"
                      "table:\n   DC.W  g\n") == 16);
}

}  // namespace c6502::suite
