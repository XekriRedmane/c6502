// A static initializer that converts an address to an integer. A
// pointer or a 16-bit integer holds the whole address, an 8-bit integer
// holds its low byte, which the object format writes as `DC.B <(name)`,
// and any other integer or floating type is an error, since only the
// linker knows the address.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

// Each comparison that holds sets one bit of what `main` returns, so
// 511 means every one holds.
const std::string kProgram = R"c(#include <stdbool.h>
int y[3];
unsigned char lo = (unsigned char)(unsigned)&y[1];
unsigned char lo2 = (unsigned char)&y[2];
signed char slo = (signed char)&y[1];
unsigned w = (unsigned)&y[1];
static const unsigned char clo = (unsigned char)&y[1];
static const unsigned cw = (unsigned)&y[2];
bool b = &y;
unsigned char tab[2] = {(unsigned char)&y, (unsigned char)&y[1]};
int main(void) {
  static unsigned char slocal = (unsigned char)&y[1];
  unsigned a = (unsigned)&y[1];
  return (lo == (unsigned char)a) + 2 * (lo2 == (unsigned char)(a + 2)) +
         4 * ((unsigned char)slo == lo) + 8 * (w == a) + 16 * (clo == lo) +
         32 * (cw == a + 2) + 64 * b + 128 * (tab[1] == lo && tab[0] == (unsigned char)(a - 2)) +
         256 * (slocal == lo);
}
)c";

TEST_CASE("a static initializer holds an address converted to a 16-bit or 8-bit integer") {
  CHECK(both_paths(kProgram) == PipelineReturns{511, 511});
  CHECK(tac_main(kProgram).value == 511);
}

TEST_CASE("a static initializer can't convert an address to a type that can't hold it") {
  const std::string reason =
      "c6502 can write an address in a static initializer only as a pointer, a 16-bit "
      "integer, or the low byte in an 8-bit integer, since the address is known only when the "
      "program is linked";
  const auto rejected = [&](const std::string& declaration, const std::string& converted) {
    CAPTURE(declaration);
    const Error e =
        compile_error(Stage::kTac, "int y;\n" + declaration + "\nint main(void) { return 0; }\n");
    CHECK(is_source_error(e.type));
    CHECK(e.message == "a static initializer converts " + converted + ", and " + reason);
  };
  rejected("unsigned long v = (unsigned long)&y;", "an address to unsigned long");
  rejected("float v = (float)(unsigned)&y;", "an address to float");
  rejected("_Bool v = (unsigned char)&y;", "the low byte of an address to bool");
  rejected("unsigned v = (unsigned char)&y;", "the low byte of an address to unsigned int");
  rejected("char *v = (char *)(unsigned char)&y;", "the low byte of an address to char *");
}

}  // namespace
}  // namespace c6502::suite
