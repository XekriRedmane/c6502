// Calls that leave a unit and come back into it, linked and run: from
// a hand-written assembly file, which has no link metadata, into a C
// function of a unit compiled with -O.
#include <cstdint>
#include <string>
#include <vector>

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
// with the hand-written files `hands`, returns in the simulator. The
// hand-written files come first in the link, so a routine of one can be
// the program's start.
std::int64_t run_with_hand(const std::string& source, const std::vector<std::string>& hands) {
  TempDir tmp;
  std::vector<std::string> objs;
  for (std::size_t k = 0; k < hands.size(); ++k) {
    const std::string src = tmp.file("hand" + std::to_string(k) + ".asm");
    write_file(src, hands[k]);
    objs.push_back(tmp.file("hand" + std::to_string(k) + ".o"));
    REQUIRE(compile_main({"c6502", src, "-c", "-o", objs.back()}).status == 0);
  }
  objs.push_back(tmp.file("u.o"));
  REQUIRE(compile_object(source, objs.back()) == 0);
  const std::string exe = tmp.file("x");
  const compile_command::Outcome o = link(objs, exe);
  REQUIRE_MESSAGE(o.status.value_or(1) == 0, o.err());
  return sim::build_linked_sim(read_file(exe)).run().return_int();
}

std::int64_t run_with_hand(const std::string& source, const std::string& hand) {
  return run_with_hand(source, std::vector<std::string>{hand});
}

// f keeps x and y across its call of the hand-written cb, which calls g
// by one way or another. g's locals would take f's bytes if the linker
// took g to run only when f doesn't. vv is 2, so f returns 6 + 10.
const char* const kCallsG = R"c(
#include <stdint.h>
void cb(void);
void init(void);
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
int main(void) { init(); return f(); }
)c";

// The start of a program, which calls main and stays in a loop after it
// returns, and beep, which the C calls.
const char* const kStart = "start:\n   SUBROUTINE\n   LDX   #$FF\n   TXS\n   JSR   main\n.l:\n   JMP   .l\n";
const char* const kBeep = "beep:\n   SUBROUTINE\n   LDA   $C030\n   RTS\n";

// main calls f twice, and f calls beep. vv is 2, so the two calls of f
// return 602 and 8, and 602 is 90 as a uint8_t.
const char* const kCallsBeep = R"c(
#include <stdint.h>
void beep(void);
volatile uint8_t vv = 2;
static uint8_t f(uint16_t a, uint16_t b) { beep(); return (uint8_t)(a * b + vv); }
int main(void) { return f(vv, 300) + f(3, vv); }
)c";

// Stores g's address in vec. The program's init is a routine of its own,
// which cb doesn't reach.
const char* const kInitVec = "init:\n   SUBROUTINE\n   LDA   #<g\n   STA   vec\n   LDA   #>g\n   STA   vec+1\n   RTS\n";

}  // namespace

TEST_CASE("link callbacks: a routine that C calls reaches only what its own code calls") {
  // The file holds the start, which calls main, and beep, which f
  // calls. If a call of beep counted as a call of main, the calls would
  // make a cycle, and the link would stop.
  CHECK(run_with_hand(kCallsBeep, kStart + std::string(kBeep)) == 98);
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
  // cb is a label without SUBROUTINE, which runs on into tail.
  CHECK(run_with_hand(source, "zz:\n   SUBROUTINE\n   RTS\ncb:\n   NOP\ntail:\n   JSR   g\n   RTS\n") == 16);
  // cb calls the address 4 bytes before cb2, which is the JSR g of other.
  CHECK(run_with_hand(source,
                      "other:\n   SUBROUTINE\n   RTS\n   JSR   g\n   RTS\n"
                      "cb2:\n   SUBROUTINE\n   RTS\n"
                      "cb:\n   SUBROUTINE\n   JSR   cb2-4\n   RTS\n") == 16);
}

TEST_CASE("link callbacks: a routine calls the C whose address another routine stored") {
  // init stores g's address, and cb jumps through it later. Only init
  // holds the relocation of g, so a call of cb counts as a call of g
  // because an address of g is taken anywhere in the program's
  // hand-written code.
  const std::string jump = "cb:\n   SUBROUTINE\n   JMP   (vec)\n";
  CHECK(run_with_hand(kCallsG, kInitVec + jump + "vec:\n   DC.W  0\n") == 16);
  CHECK(run_with_hand(kCallsG, "vec EQU $03F0\n" + std::string(kInitVec) + jump) == 16);
  CHECK(run_with_hand(kCallsG, std::vector<std::string>{kInitVec + std::string("vec:\n   DC.W  0\n"), jump}) == 16);
  // The address stored is that of r, a routine that calls g.
  std::string own = kInitVec;
  own.replace(own.find("#<g"), 3, "#<r");
  own.replace(own.find("#>g"), 3, "#>r");
  CHECK(run_with_hand(kCallsG, own + "r:\n   SUBROUTINE\n   JSR   g\n   RTS\n" + jump + "vec:\n   DC.W  0\n") ==
        16);
  // init copies g's address from a table.
  CHECK(run_with_hand(kCallsG,
                      "init:\n   SUBROUTINE\n   LDA   rom\n   STA   vec\n   LDA   rom+1\n   STA   vec+1\n   RTS\n" +
                          jump + "rom:\n   DC.W  g\nvec:\n   DC.W  0\n") == 16);
  // init writes g's address into the operand of cb's JSR.
  CHECK(run_with_hand(kCallsG,
                      "init:\n   SUBROUTINE\n   LDA   #<g\n   STA   cb+1\n   LDA   #>g\n   STA   cb+2\n   RTS\n"
                      "cb:\n   SUBROUTINE\n   JSR   $0000\n   RTS\n") == 16);
}

TEST_CASE("link callbacks: the start of a program that a vector table names") {
  // A vector table that names start takes start's address, so every
  // routine reaches start. start reaches main, but main runs only from
  // the start, so the calls of beep make no cycle through it.
  const std::string vectors = "vecs:\n   DC.W  start\n";
  CHECK(run_with_hand(kCallsBeep, kStart + std::string(kBeep) + vectors) == 98);
  CHECK(run_with_hand(kCallsBeep, kBeep + std::string(kStart) + vectors) == 98);
  // beep ends in an RTS, so it doesn't run on into start.
  CHECK(run_with_hand(kCallsBeep, kBeep + std::string(kStart)) == 98);
  // A beep that calls main itself makes a cycle, which the link rejects.
  TempDir tmp;
  const std::string obj = tmp.file("u.o");
  REQUIRE(compile_object(kCallsBeep, obj) == 0);
  write_file(tmp.file("hand.asm"), "beep:\n   SUBROUTINE\n   JSR   main\n   RTS\n" + std::string(kStart) + vectors);
  const std::string hand = tmp.file("hand.o");
  REQUIRE(compile_main({"c6502", tmp.file("hand.asm"), "-c", "-o", hand}).status == 0);
  const compile_command::Outcome o = link({hand, obj}, tmp.file("x"));
  CHECK(o.status.value_or(0) != 0);
  CHECK(o.err().find("cycle of calls between units") != std::string::npos);
}

}  // namespace c6502::suite
