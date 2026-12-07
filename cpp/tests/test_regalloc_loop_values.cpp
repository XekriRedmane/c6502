// The last round of `try_hwreg_assign`, which offers X and then Y to the
// values loops carry round that no hint names
// (`color_graph` in cpp/src/passes/optimization_asm/regalloc.cpp).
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

// Ultima I's font_swap: the outer loop's counter `s` counts the eight
// scanlines and indexes nothing, and stepped a zero-page byte.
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
  // In X, the switch's compares would be `CPX`, which the jump table
  // doesn't take.
  const std::string body = body_of(suite::codegen(kDispatch, true), "run");
  CHECK(suite::contains(body, "PHA"));
  CHECK_FALSE(suite::contains(body, "CPX"));
  auto r = suite::build_sim(kDispatch, true).run();
  CHECK_FALSE(r.timed_out);
  // step(1), step(2), back(3), step(4) to step(7), and halt(): 8 calls,
  // and the third wrote 103.
  CHECK(r.return_int() == 8 * 16 + 3);
}
