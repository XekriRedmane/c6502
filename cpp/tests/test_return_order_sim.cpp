// Runs of programs whose static functions return their bytes in an order
// other than the default under -O (src/passes/return_order.h), in both
// pipelines and in the TAC interpreter.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

// `cell_rand` gets its code back from `cell_type` in A, `spawn` tests
// the code and passes x and y on, `find` returns x and y as a 2-byte
// struct, and `walk` captures the struct across recursive calls. `weigh`
// makes its high byte with a call, and `weigh_again` returns its result
// unchanged.
const std::string kProgram =
    "#include <stdint.h>\n"
    "struct cell { uint8_t x, y; };\n"
    "struct coded { struct cell at; uint8_t code; };\n"
    "uint8_t map[16][16];\n"
    "uint8_t seed = 7;\n"
    "uint8_t total;\n"
    "uint8_t rnd(void) { seed = (uint8_t)(seed * 5 + 3); return seed; }\n"
    "uint8_t cell_type(uint8_t x, uint8_t y) { return map[y][x]; }\n"
    "void put(uint8_t code, uint8_t x, uint8_t y) { map[y][x] = code; total += x + y; }\n"
    "static struct coded cell_rand(void) {\n"
    "    uint8_t y = rnd() & 0x0F;\n"
    "    uint8_t x = rnd() & 0x0F;\n"
    "    return (struct coded){{x, y}, cell_type(x, y)};\n"
    "}\n"
    "static void spawn(uint8_t want) {\n"
    "    for (uint8_t n = 0; n < 20; ++n) {\n"
    "        struct coded c = cell_rand();\n"
    "        if (c.code == want) { put(want + 1, c.at.x, c.at.y); return; }\n"
    "    }\n"
    "}\n"
    "struct cell find(void) {\n"
    "    struct coded c;\n"
    "    do { c = cell_rand(); } while (c.code != 0);\n"
    "    return c.at;\n"
    "}\n"
    "static unsigned weigh(uint8_t x, uint8_t y) {\n"
    "    return (unsigned)cell_type(x, y) << 8 | (uint8_t)(x ^ y);\n"
    "}\n"
    "static unsigned weigh_again(uint8_t x, uint8_t y) { return weigh(y, x); }\n"
    "static struct coded walk(uint8_t n) {\n"
    "    if (n == 0) return cell_rand();\n"
    "    struct coded c = walk(n - 1);\n"
    "    c.code += n;\n"
    "    return c;\n"
    "}\n"
    "int main(void) {\n"
    "    for (uint8_t i = 0; i < 16; ++i) map[i][i] = 2;\n"
    "    spawn(0);\n"
    "    spawn(2);\n"
    "    struct cell f = find();\n"
    "    unsigned w = weigh(3, 3) + weigh_again(4, 5);\n"
    "    struct coded c = walk(3);\n"
    "    return total + f.x * 3 + f.y + (w >> 8) * 7 + (w & 0xFF) + c.code + c.at.x +\n"
    "           c.at.y;\n"
    "}\n";

TEST_CASE("return_order: static functions whose callers use their bytes differently") {
  const std::int64_t expected = 52;
  const TacOutcome tac = tac_main(kProgram);
  REQUIRE_MESSAGE(!tac.error, tac.error->message);
  CHECK(tac.value == expected);
  for (const bool inline_calls : {true, false}) {
    for (const bool optimize : {false, true}) {
      INFO("inline_calls=" << inline_calls << " optimize=" << optimize);
      SimOptions o;
      o.optimize = optimize;
      o.inline_calls = inline_calls;
      CHECK(build_sim(kProgram, o).run().return_int_signed() == expected);
    }
  }
}

}  // namespace
}  // namespace c6502::suite
