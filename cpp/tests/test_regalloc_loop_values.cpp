// The last round of `try_hwreg_assign`, which offers X and then Y to the
// Phi destinations that `color_graph` collects in `loop_values`
// (cpp/src/passes/optimization_asm/regalloc.cpp).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace suite = c6502::suite;

namespace {

std::string body_of(const std::string& text, const char* name) {
  std::string body;
  for (const std::string& line : suite::function_body(text, name)) {
    body += line + "\n";
  }
  return body;
}

// Ultima I's font_swap. The outer loop's counter `s` counts the eight
// scanlines and indexes nothing, and without the round it stepped a
// zero-page byte.
constexpr const char* kSwap = R"(#include <stdint.h>
uint8_t MAPCHARS_BANK[8][128];
uint8_t FONT_BANK[8][128];
void font_swap(void) {
    for (uint8_t s = 0; s < 8; s++) {
        for (uint8_t g = 0; g < 128; g++) {
            uint8_t b = MAPCHARS_BANK[s][g];
            MAPCHARS_BANK[s][g] = FONT_BANK[s][g];
            FONT_BANK[s][g] = b;
        }
    }
}
int main(void) {
    MAPCHARS_BANK[7][100] = 3;
    FONT_BANK[0][5] = 4;
    font_swap();
    return MAPCHARS_BANK[0][5] * 16 + FONT_BANK[7][100];
}
)";

// The shape of `run_chain` in examples/ali_baba/turn.c: a switch on the
// state that each case's call returns, carried round the loop.
constexpr const char* kDispatch = R"(#include <stdint.h>
uint8_t trace[16];
uint8_t n;
uint8_t step(uint8_t k) { trace[n++] = k; return k == 9 ? 0 : k + 1; }
uint8_t back(uint8_t k) { trace[n++] = k + 100; return k - 1; }
void halt(void) { trace[n++] = 200; }
void run(uint8_t state) {
    while (state != 0) {
        switch (state) {
        case 1: state = step(1); break;
        case 2: state = step(2); break;
        case 3: state = back(3) + 2; break;
        case 4: state = step(4); break;
        case 5: state = step(5); break;
        case 6: state = step(6); break;
        case 7: state = step(7); break;
        case 8: halt(); return;
        case 9: state = step(9); break;
        case 10: state = back(10); break;
        case 11: state = step(11); break;
        case 12: state = step(12); break;
        default: return;
        }
    }
}
int main(void) {
    run(1);
    return n * 16 + trace[2] - 100;
}
)";

}  // namespace

TEST_CASE("regalloc: an outer loop's counter that indexes nothing goes in X") {
  const std::string body = body_of(suite::codegen(kSwap, true), "font_swap");
  CHECK(suite::contains(body, "DEX"));
  CHECK_FALSE(suite::contains(body, "__local_font_swap__s"));
  auto r = suite::build_sim(kSwap, true).run();
  CHECK_FALSE(r.timed_out);
  CHECK(r.return_int() == 4 * 16 + 3);
}

TEST_CASE("regalloc: a switch's value carried round a loop keeps its jump table") {
  // In X, the switch's compares would be `CPX`, and `apply_jump_tables`
  // matches only compares of A.
  const std::string body = body_of(suite::codegen(kDispatch, true), "run");
  CHECK(suite::contains(body, "PHA"));
  CHECK_FALSE(suite::contains(body, "CPX"));
  auto r = suite::build_sim(kDispatch, true).run();
  CHECK_FALSE(r.timed_out);
  // step(1), step(2), back(3), step(4) to step(7), and halt(): 8 calls,
  // and the third wrote 103.
  CHECK(r.return_int() == 8 * 16 + 3);
}

namespace {

// `stmts` seed 94138, reduced. `f14` takes the address of `l17`, which
// doesn't fit its pool once the others are placed and goes to a frame
// slot, whose accesses load Y. The round put a loop counter in Y there,
// and compute_address_taken_assignments stopped the compile.
const char* const kAddressTaken = R"c(
unsigned int acc;
void mix(unsigned long v) {
    acc = (unsigned int)((acc << 1) | (acc >> 15)) ^ (unsigned int)v ^ (unsigned int)(v >> 16);
}
unsigned long g1 = ((unsigned long)3ULL);
int g2 = ((int)2ULL);
int g3 = ((int)4702ULL);
volatile unsigned int z4 [[c6502::zeropage]] = ((unsigned int)3ULL);
int ga5[4] = {((int)0ULL), ((int)127ULL), ((int)65535ULL), ((int)32767ULL)};
struct S_gs6 { unsigned char pad; signed char m0; unsigned char m1; };
struct S_gs6 gs6 = {0, ((signed char)255ULL), ((unsigned char)4ULL)};
unsigned long *gp7 = &g1;
void fin0(void) {
    mix(g1);
    mix(g2);
    mix(g3);
    mix(z4);
}
void fin1(void) {
    mix(ga5[((int)0ULL)]);
    mix(ga5[((int)1ULL)]);
    mix(ga5[((int)2ULL)]);
    mix(ga5[((int)3ULL)]);
}
void fin2(void) {
    mix(gs6.m0);
    mix(gs6.m1);
}
unsigned int f8(unsigned long p9, unsigned char *pp10) {
    unsigned char w13 = 0;
    do {
    } while (++w13 < 2);
    return w13;
}
signed char f14(unsigned long p15, unsigned long *pp16) {
    static int s19 = ((int)32768ULL);
    unsigned char l17 = ((unsigned char)2ULL);
    volatile unsigned long long l18 = ((unsigned long long)32767ULL);
    unsigned char w20 = 0;
    unsigned char w21 = 0;
    while (w20++ < 1) {
        while (w21++ < 4) {
            l18 = f8((s19 << 1), &l17);
            mix(((ga5[(w21 & ((int)3ULL))] % ((int)2ULL)) ? (-g3) : (g2 * ((signed char)255ULL))));
        }
        return (g3 >>= 4);
    }
    for (unsigned char i22 = 0; i22 < 4; i22++) {
        switch ((((int)(((--g2) - l18))) & ((int)7ULL))) {
        }
    }
}
int main(void) {
    long l25 = ((long)2147483647ULL);
    mix((g1 |= 129));
    (*gp7) = g2;
    switch ((((int)(((g2++) + ((unsigned char)1ULL)))) & ((int)7ULL))) {
        switch ((((int)((l25 |= 1))) & ((int)7ULL))) {
            if (((unsigned char)1ULL)) {
            }
        }
    }
    fin0();
    fin1();
    fin2();
    return (int)(acc & 0x7FFF);
}
)c";

}  // namespace

TEST_CASE("regalloc: a loop value stays out of Y beside an address-taken local") {
  auto r = suite::build_sim(kAddressTaken, true).run();
  CHECK_FALSE(r.timed_out);
  CHECK(r.return_int() == 23746);
}
