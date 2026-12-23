// The code that `-O` gives the loops that count a byte down to their
// end (countdown_test.h). test_countdown_test_sim.cpp runs them.
#include <string>

#include "compile_case.h"
#include "doctest.h"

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

TEST_CASE("countdown_test: a counter with no known range, and a keep loop, keep their tests") {
  const std::string text = codegen(kLoops, true);
  CHECK(function_text(text, "do_call_191").find("CMP   #$FF") != std::string::npos);
  CHECK(function_text(text, "dec_top_ext").find("TYA") != std::string::npos);
  CHECK(function_text(text, "keep").find("CPX   #$FF") != std::string::npos);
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

}  // namespace c6502::suite
