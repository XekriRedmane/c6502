// A local array in zero page written and read with its index in X.
#include <cstdint>
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace suite = c6502::suite;

namespace {

// `codes` is a local array in zero page, written two elements a step,
// as draw_map in examples/ultima1/stuph_input.c writes its codes. 4 + 1
// is 5, and 5 * 10 + 4 is 54.
const std::string kSource =
    "#include <stdint.h>\n"
    "uint8_t out[38];\n"
    "void fill(uint8_t base) {\n"
    "    uint8_t codes[38];\n"
    "    for (uint8_t i = 0; i < 38; i += 2) {\n"
    "        codes[i] = base;\n"
    "        codes[i + 1] = base + 1;\n"
    "    }\n"
    "    for (uint8_t i = 0; i < 38; i++)\n"
    "        out[i] = codes[i];\n"
    "}\n"
    "int main(void) {\n"
    "    fill(4);\n"
    "    return out[37] * 10 + out[0];\n"
    "}\n";

}  // namespace

TEST_CASE("copied_y_index: a zero-page local array indexed with the counter in X") {
  const std::string text = suite::codegen(kSource, true);
  CHECK(suite::contains(text, "STA   __local_fill__codes,X"));
  CHECK(suite::contains(text, "STA   __local_fill__codes+1,X"));
  CHECK(suite::contains(text, "LDA   __local_fill__codes,X"));
  for (const std::string& line : suite::function_body(text, "fill")) {
    CHECK(line != "TAY");
  }
}

TEST_CASE("copied_y_index: the array written through X reads back in both pipelines") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(suite::build_sim(kSource, optimize).run().return_int() == 54);
  }
}
