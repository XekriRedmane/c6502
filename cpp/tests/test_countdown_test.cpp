// The code that `-O` gives the loops that count a byte down to their
// end (countdown_test.h). test_countdown_test_sim.cpp runs them.
#include <cstdint>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "passes/optimization/value_range.h"

namespace c6502::suite {

namespace {

const char* const kLoops = R"c(
#include <stdint.h>
extern void use(uint8_t v);
uint8_t buf[256], buf2[256];
uint8_t n_ext;
void while_n(void) { uint8_t n = 100; while (n--) buf[n] = 1; }
void for_ff(void) { for (uint8_t i = 99; i != 0xFF; i--) buf[i] = 2; }
void for_postdec(void) { for (uint8_t i = 100; i-- > 0;) buf2[i] = 3; }
void do_call(void) { uint8_t i = 100; do use(i); while (i-- != 0); }
void do_call_191(void) { uint8_t i = 191; do use(i); while (i-- != 0); }
void dec_top(const uint8_t *src, uint8_t *dst) {
    uint8_t x = 40;
    do { x--; dst[x] = src[x]; } while (x != 0);
}
void dec_top_ext(const uint8_t *src, uint8_t *dst) {
    uint8_t x = n_ext;
    do { x--; dst[x] = src[x]; } while (x != 0);
}
void keep(void) { [[c6502::keep]] for (uint8_t i = 99; i != 0xFF; i--) buf[i] = 2; }
uint8_t exit_u(void) {
    uint8_t i = 4;
    while (i != 0xFF) { i--; use(i); }
    use(7);
    return i & 3;
}
int8_t exit_s(void) {
    int8_t s = 4;
    do use(s); while (--s >= 0);
    use(7);
    return s;
}
uint8_t m0, g0, g1, g2;
uint8_t early_out(void) {
    uint8_t i = 8;
    do { i--; if (i == 0) return 9; buf[i] = 1; } while (i != 0);
    buf[0] = 2;
    return 3;
}
uint8_t skip_rest(void) {
    uint8_t i = 8;
    do { i--; if (i != 0) continue; buf[i] = 1; use(5); } while (i != 0);
    return 3;
}
uint8_t plus_one(uint8_t a, uint8_t c) {
    uint8_t t0 = 0;
    uint8_t i = (uint8_t)((c & 7) + 1);
    do { --i; g0 = buf[a & 31]; g1 = t0; t0 = g1; } while (i != 0);
    buf[t0 & 7] = t0;
    return 1;
}
uint8_t copy_out(void) {
    uint8_t t0 = g1, i3 = 0, i1 = 0;
    uint8_t *p = &t0;
    do {
        uint8_t i2 = 9;
        do { --i2; t0 = i2; } while (i2 != 0);
    } while (i1 != 0);
    if (t0 == 0x80) { do { } while (++i3 < 2); }
    return buf[i3 & 31];
}
void once(void) {
    uint8_t i = 1;
    do { --i; if (g0 > 0) break; } while (i != 0);
}
)c";

// Returns the text of the function `name` in `text`, up to the next
// function.
std::string function_text(const std::string& text, const std::string& name) {
  const auto start = text.find("\n" + name + ":");
  REQUIRE(start != std::string::npos);
  const auto end = text.find("SUBROUTINE", start + name.size() + 20);
  return text.substr(start, end == std::string::npos ? std::string::npos : end - start);
}

}  // namespace

TEST_CASE("countdown_test: a counter from at most 128 ends its loop with a branch on its sign") {
  const std::string text = codegen(kLoops, true);
  for (const char* fn : {"while_n", "for_ff", "for_postdec", "do_call", "dec_top"}) {
    const std::string f = function_text(text, fn);
    INFO(f);
    CHECK(f.find("BPL") != std::string::npos);
    CHECK(f.find("#$FF") == std::string::npos);
  }
  // `do { x--; ... } while (x != 0)` steps Y once before the loop and
  // once at its end, and tests nothing else.
  const std::string top = function_text(text, "dec_top");
  INFO(top);
  CHECK(top.find("LDY   #$27") != std::string::npos);
  CHECK(top.find("TYA") == std::string::npos);
}

TEST_CASE("countdown_test: a counter that may start above 128, and a keep loop, keep their tests") {
  // do_call_191's counter starts at 191, and dec_top_ext's at a value
  // read from memory.
  const std::string text = codegen(kLoops, true);
  CHECK(function_text(text, "do_call_191").find("CMP   #$FF") != std::string::npos);
  CHECK(function_text(text, "dec_top_ext").find("TYA") != std::string::npos);
  CHECK(function_text(text, "keep").find("CPX   #$FF") != std::string::npos);
}

TEST_CASE("countdown_test: every loop in a keep loop keeps its tests and steps") {
  // A pass that looked only at the jump's target and the block around
  // the test would give each of these a BPL on its counter's bit 7. k7's
  // test isn't in the block that the keep loop's start label begins, k8
  // and k9 count down in a loop nested in a keep loop, and k17 tests its
  // counter in two places.
  const std::string text = codegen(R"c(
#include <stdint.h>
uint8_t buf[256], buf2[256], g, h;
void k7(void) {
    [[c6502::keep]] for (uint8_t i = 100;;) {
        if (buf[i]) g = 0;
        buf2[i] = 1;
        if (i-- == 0) break;
    }
}
void k8(void) {
    [[c6502::keep]] for (uint8_t j = 5; j; j--) {
        uint8_t i = 40;
        do { i--; buf[i] = j; } while (i);
    }
}
void k9(void) {
    [[c6502::keep]] for (uint8_t j = 5; j != 0xFF; j--) {
        for (uint8_t i = 40; i != 0xFF; i--) { if (buf[i] == 5) g++; buf[i] = j; }
    }
}
void k17(uint8_t n) {
    n &= 31;
    [[c6502::keep]] for (;;) {
        n--; buf[n] = 1;
        if (g) h++;
        if (n == 0) break;
        if (h) g++;
        if (n == 0xFF) break;
    }
}
void k15(void) {
    for (uint8_t j = 5; j != 0xFF; j--) {
        [[c6502::keep]] for (uint8_t i = 40; i != 0xFF; i--) buf[i] = j;
    }
}
)c",
                                   true);
  for (const char* fn : {"k7", "k8", "k9", "k17"}) {
    const std::string f = function_text(text, fn);
    INFO(f);
    CHECK(f.find("BPL") == std::string::npos);
  }
  // A keep loop nested in another loop leaves the outer loop's test to
  // the passes, which test the outer counter's bit 7.
  const std::string outer = function_text(text, "k15");
  INFO(outer);
  CHECK(outer.find("#$FF") != std::string::npos);
  CHECK(outer.find("BPL") != std::string::npos);
}

TEST_CASE("countdown_test: a test that the counter's range decides is left to the passes that fold it") {
  // s is 1 to 127 in the loop, so `s - 1 < 255` always holds. Testing
  // the bit 7 of `s - 1` in its place would cost a subtract and a branch
  // on every pass.
  const std::string text = codegen(R"c(
#include <stdint.h>
uint8_t sub_test(int8_t s) {
    uint8_t t = 0;
    if (s > 0) {
        do {
            if (s - 1 < 255 && s < 5) t += 3;
            s--;
        } while (s > 0);
    }
    return t;
}
)c",
                                   true);
  const std::string f = function_text(text, "sub_test");
  INFO(f);
  CHECK(f.find("SBC") == std::string::npos);
}

TEST_CASE("countdown_test: a counter read after its loop reads as -1") {
  // The call between the loop and the read leaves nothing that the asm
  // passes know about the counter, so each constant comes from the TAC.
  const std::string text = codegen(kLoops, true);
  const std::string u = function_text(text, "exit_u");
  INFO(u);
  CHECK(u.find("LDA   #$03\n   RTS") != std::string::npos);
  CHECK(u.find("AND") == std::string::npos);
  const std::string s = function_text(text, "exit_s");
  INFO(s);
  CHECK(s.find("LDA   #$FF\n   RTS") != std::string::npos);
}

TEST_CASE("countdown_test: a step at the top stays where the body tests the counter for 0") {
  const std::string text = codegen(kLoops, true);
  // `if (i == 0) return` leaves the loop's own test always taken, and
  // the asm passes drop it and the code after the loop.
  const std::string early = function_text(text, "early_out");
  INFO(early);
  CHECK(early.find("BPL") == std::string::npos);
  CHECK(early.find("#$03") == std::string::npos);
  // `if (i != 0) continue` jumps straight back to the step.
  const std::string skip = function_text(text, "skip_rest");
  INFO(skip);
  CHECK(skip.find("DEX\n   BNE   .loop") != std::string::npos);
  CHECK(skip.find("BPL") == std::string::npos);
}

TEST_CASE("countdown_test: a step at the top stays where a copy of the counter is read after the loop") {
  // `&t0` keeps t0 out of SSA, so `t0 = i2` stays a copy. The test
  // `i2 != 0` on the way out shows t0 as 0 after the loop, and the code
  // that reads t0 there folds away.
  const std::string text = codegen(kLoops, true);
  const std::string f = function_text(text, "copy_out");
  INFO(f);
  CHECK(f.find("BPL") == std::string::npos);
  CHECK(f.find("#$80") == std::string::npos);
}

TEST_CASE("countdown_test: a step at the top stays in a loop that runs once") {
  // The test of i after the step is never taken, and the asm passes drop
  // it and the break that jumps past it, where a test of bit 7 after a
  // step at the bottom stays.
  const std::string text = codegen(kLoops, true);
  const std::string f = function_text(text, "once");
  INFO(f);
  CHECK(f.find("g0") == std::string::npos);
  CHECK(f.find("BPL") == std::string::npos);
}

TEST_CASE("countdown_test: a loop that starts at x + 1 and steps at its top starts at x") {
  const std::string text = codegen(kLoops, true);
  const std::string f = function_text(text, "plus_one");
  INFO(f);
  for (const char* op : {"INX", "INY", "ADC", "SBC", "DEC"}) {
    CHECK(f.find(op) == std::string::npos);
  }
}

TEST_CASE("countdown_test: the range walks over a chain of joins stay linear") {
  // Each join of the chain is a Phi of the byte before it and that byte
  // less 1, so a walk without its memo reads each earlier Phi twice as
  // often as the one after it, to the depth the walks stop at. The test
  // `i >= 128` at the end makes the exit-value fold walk the chain from
  // `return i`. The walks read 312 definitions with the memo and 2,098
  // without it.
  std::string src = "#include <stdint.h>\nuint8_t buf[256], g;\nuint8_t f(uint8_t a) {\n  uint8_t i = a;\n";
  for (int k = 0; k < 60; ++k) {
    src += "  if (buf[" + std::to_string(k) + "]) { if (i == 0) return " + std::to_string(k) +
           "; i--; }\n";
  }
  src += "  if (i >= 128) return i;\n  return 0;\n}\n";
  const std::uint64_t before = passes::value_range::definition_walks();
  codegen(src, true);
  const std::uint64_t walks = passes::value_range::definition_walks() - before;
  MESSAGE("definition walks: " << walks);
  CHECK(walks < 10 * 60);
}

}  // namespace c6502::suite
