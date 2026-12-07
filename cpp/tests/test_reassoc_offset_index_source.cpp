// A pointer plus a constant indexed by a byte counter, which
// reassoc_offset leaves as the base of `(p),Y`.
#include <cstdint>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace suite = c6502::suite;

namespace {

// The copy has the shape of draw_map's row copy in
// examples/ultima1/stuph_input.c. `dst` is a row's address plus 1, made
// from two tables, and `i` counts down from 37 to 0. Row 1 is `buf`, so
// the copy writes `buf[1 .. 38]` with `codes[i] + 1`. buf[1] is 1 and
// buf[38] is 38, and 1 + 38 * 2 is 77.
const std::string kSource =
    "#include <stdint.h>\n"
    "uint8_t buf[40];\n"
    "uint8_t codes[38];\n"
    "uint8_t LO[2];\n"
    "uint8_t HI[2];\n"
    "void copy_row(uint8_t s) {\n"
    "    uint8_t *dst = (uint8_t *)((LO[s] | HI[s] << 8) + 1);\n"
    "    for (int8_t i = 37; i >= 0; i--)\n"
    "        dst[i] = codes[i] + 1;\n"
    "}\n"
    "int main(void) {\n"
    "    uint16_t a = (uint16_t)buf;\n"
    "    LO[1] = (uint8_t)a;\n"
    "    HI[1] = a >> 8;\n"
    "    for (uint8_t i = 0; i < 38; i++) codes[i] = i;\n"
    "    copy_row(1);\n"
    "    return buf[1] + buf[38] * 2;\n"
    "}\n";

}  // namespace

TEST_CASE("reassoc_offset: a row address plus 1 is the base of (p),Y in a count-down copy") {
  const std::string text = suite::codegen(kSource, true);
  // Y holds `i`, and no 16-bit add of `i` to the row address is left.
  CHECK(suite::search(R"(STA   \(__local_copy_row__\w+\),Y)", text));
  CHECK_FALSE(suite::contains(text, "LDY   #$01"));
  CHECK_FALSE(suite::search(R"(TXA\n   CLC\n   ADC)", text));
}

TEST_CASE("reassoc_offset: the count-down copy through a row address runs in both pipelines") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(suite::build_sim(kSource, optimize).run().return_int() == 77);
  }
}
