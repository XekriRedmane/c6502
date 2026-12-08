// Functions of a unit that end alike, whose shared tail
// src/passes/shared_tails.h puts in a function of its own, run in both
// pipelines and compiled on their own and linked.
#include <cstdint>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// `store` takes its multiplier in X, so that `v` arrives in its slot and
// each caller ends in the same stores into it, `STA v_0; LDA #0; STA
// v_1; LDX #3; JMP store`. Passed in A and X, `v` left only `LDX #0; JMP
// store`, which is too short to share.
const char* const kSource = R"c(
#include <stdint.h>
uint16_t acc;
uint8_t tab[8] = { 1, 2, 3, 4, 5, 6, 7, 8 };
void store(uint8_t m [[c6502::in_x]], uint16_t v) { acc = acc * m + v; }
void f1(uint8_t i) { store(3, tab[i]); }
void f2(uint8_t i) { store(3, (uint8_t)(tab[i] + 1)); }
void f3(uint8_t i) { store(3, (uint8_t)(tab[i] << 1)); }
int main(void) {
    f1(2); f2(5); f3(7); f1(0);
    return acc;
}
)c";
constexpr std::int64_t kExpected = ((3 * 3 + 7) * 3 + 16) * 3 + 1;

}  // namespace

TEST_CASE("shared_tails: functions in different sections don't share a tail") {
  const std::string tail = "{ put(b); put(c); put(d); put(a); }\n";
  const std::string head = "unsigned char a, b, c, d;\nvoid put(unsigned char x);\n";
  // In one section the two functions share their tail.
  CHECK(contains(codegen(head + "void boot(void) " + tail + "void run(void) " + tail,
                         Pipeline::kOptimized),
                 "@tail0:"));
  // `boot` in a section of its own keeps its tail, since a shared tail
  // would have `run` jump into another section, which a linker script
  // may place apart or load at another time.
  CHECK_FALSE(contains(codegen(head + "[[c6502::section(\".boot\")]] void boot(void) " + tail +
                                   "void run(void) " + tail,
                               Pipeline::kOptimized),
                       "@tail"));
}

TEST_CASE("shared_tails sim: a tail is shared and the program runs") {
  CHECK(contains(codegen(kSource, Pipeline::kOptimized), "@tail0:"));
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kSource, optimize).run().return_int() == kExpected);
  }
}

// Window setters store constants to the same bytes in different orders.
// `win_text` and `win_stats` store four of the same constants, which go
// last in each and are shared, and `win_full` shares the last two.
const char* const kWindows = R"c(
#include <stdint.h>
uint8_t wdth, lft, btm, top, cv, ch;
void win_text(void) { wdth = 30; lft = 0; btm = 24; top = 20; cv = 20; ch = 0; }
void win_stats(void) { wdth = 9; lft = 31; btm = 24; top = 20; cv = 20; ch = 0; }
void win_full(void) { wdth = 40; btm = 24; lft = 0; top = 0; cv = 0; ch = 0; }
void win_view(void) { wdth = 38; btm = 19; lft = 1; top = 1; cv = 1; ch = 0; }
static uint16_t sum;
static void take(void) {
    sum = (uint16_t)(sum * 7 + wdth + 2 * lft + 3 * btm + 5 * top + 11 * cv + 13 * ch);
    ch = 9;
}
int main(void) {
    win_text(); take();
    win_stats(); take();
    win_full(); take();
    win_view(); take();
    return sum & 0x7FFF;
}
)c";

std::int64_t windows_expected() {
  const int sets[4][6] = {{30, 0, 24, 20, 20, 0}, {9, 31, 24, 20, 20, 0},
                          {40, 0, 24, 0, 0, 0}, {38, 1, 19, 1, 1, 0}};
  std::uint16_t sum = 0;
  for (const auto& s : sets) {
    sum = static_cast<std::uint16_t>(sum * 7 + s[0] + 2 * s[1] + 3 * s[2] + 5 * s[3] +
                                     11 * s[4] + 13 * s[5]);
  }
  return sum & 0x7FFF;
}

TEST_CASE("shared_tails sim: constant stores are ordered so that more of them are shared") {
  const std::string text = codegen(kWindows, Pipeline::kOptimized);
  // `win_text` keeps the two stores `win_stats` doesn't have and jumps
  // to the shared rest, or runs on into it, which stores 24 ($18).
  const std::vector<std::string> body = function_body(text, "win_text");
  CHECK(body.size() <= 5);
  for (const std::string& line : body) {
    CHECK_FALSE(contains(line, "#$18"));
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kWindows, optimize).run().return_int() == windows_expected());
  }
}

TEST_CASE("shared_tails sim: the program compiled on its own and linked runs") {
  // The linker puts one function right before the tail and drops its
  // jump.
  TempDir tmp;
  const std::string obj = tmp.file("a.o");
  const std::string exe = tmp.file("a.out");
  REQUIRE(compile_object(kSource, obj) == 0);
  const compile_command::Outcome linked = link({obj}, exe);
  REQUIRE(linked.status.has_value());
  REQUIRE(*linked.status == 0);
  bool tails = false;
  for (const auto& [name, addr] : symbols(exe)) {
    if (contains(name, "@tail")) tails = true;
  }
  CHECK(tails);
  CHECK(build_linked_sim(exe).run().return_int() == kExpected);
}

}  // namespace c6502::suite
