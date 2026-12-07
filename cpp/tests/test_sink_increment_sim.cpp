// Programs whose `Y = X + c` src/passes/optimization/sink_increment.h
// moves past the last read of `X` give the values C does in both
// pipelines.
#include <cstdint>
#include <string>
#include <tuple>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

void both(const auto& src, const auto& expected) {
  for (bool optimize : {false, true}) {
    auto r = build_sim(src, optimize).run(200'000);
    CHECK_FALSE_MESSAGE(r.timed_out, cat("optimize=", optimize));
    CHECK_MESSAGE(r.return_int() == expected, cat("optimize=", optimize));
  }
}

TEST_CASE("sink_increment: static written before last read") {
  // The add of the static `s` moved past `s = 5`, so h got 6.
  std::string src = R"c(static unsigned s;
unsigned g, h;
void f(void) { unsigned t = s + 1; s = 5; g = s; h = t; }
int main(void) { s = 1; f(); return h * 10 + g; }
)c";
  both(src, 25);
}

TEST_CASE("sink_increment: src y postincrement chain") {
  std::string src = R"c(#include <stdint.h>
uint8_t tab[4] = {3, 5, 7, 9};
uint8_t out[3];
void copy3(uint8_t y) {
    out[0] = tab[y++];
    out[1] = tab[y++];
    out[2] = tab[y];
}
int main(void) { copy3(1); return out[0] + out[1] * 16; }
)c";
  both(src, 5 + 7 * 16);
}

TEST_CASE("sink_increment: post decrement tests") {
  // `x-- != 0` tests the decremented value against -1, for each
  // width and signedness, with the count running out at 0 and
  // at a match.
  std::string src = R"c(#include <stdint.h>
uint8_t tab[8] = {9, 8, 7, 6, 5, 4, 3, 2};
uint8_t find(uint8_t c) {
    uint8_t x = 7;
    do { if (tab[x] == c) return x + 10; } while (x-- != 0);
    return 0;
}
int8_t sdown(int8_t n) { int8_t k = 0;
    while (n-- != -3) k++; return k; }
uint16_t wdown(uint16_t n) { uint16_t k = 0;
    while (n--) k += 2; return k; }
int main(void) {
    return find(5) + find(1) * 100 + sdown(4) * 1000
        + (int)wdown(300);
}
)c";
  both(src, 4 + 10 + 0 + 7 * 1000 + 600);
}

// `*p++` through a static pointer reads or writes through the pointer
// and steps it after the access, so the pointer isn't copied first.
TEST_CASE("sink_increment: *p++ through a static pointer") {
  std::string src = R"c(static const unsigned char *src;
static unsigned char *dst;
static unsigned char a, b;
static const unsigned char data[] = {1, 2, 3, 4};
static unsigned char out[3];
void get2(void) { src++; a = *src++; b = *src++; }
void put2(unsigned char v) { *dst++ = v; *dst++ = v + 1; }
int main(void) {
    src = data;
    dst = out;
    get2();
    put2(7);
    return a * 16 + b + (src - data) * 256 + out[0] * 4096 + out[1] - (dst - out);
}
)c";
  both(src, 2 * 16 + 3 + 3 * 256 + 7 * 4096 + 8 - 2);
  const std::string asm_of = codegen(src, Pipeline::kOptimized);
  for (const char* name : {"get2", "put2"}) {
    INFO(name);
    const std::string body = between(asm_of, std::string("\n") + name + ":\n", "RTS");
    CHECK(contains(body, "(src),Y") != contains(body, "(dst),Y"));
    CHECK(!contains(body, "LDA   src"));
    CHECK(!contains(body, "LDA   dst"));
  }
}

// `src`'s address is taken, so `*t` may read `src`'s own bytes, and the
// read stays after the step. Here it reads the low byte that the step
// wrote.
TEST_CASE("sink_increment: a static pointer whose address is taken keeps its order") {
  std::string src = R"c(static const unsigned char *src;
static unsigned char a;
void step(void) {
    const unsigned char *t = src;
    src++;
    a = *t;
}
int main(void) {
    src = (const unsigned char *)&src;
    unsigned char lo = (unsigned char)(unsigned int)src;
    step();
    return a == (unsigned char)(lo + 1);
}
)c";
  both(src, 1);
}

}  // namespace
}  // namespace c6502::suite
