// The linker keeps every local of a function that reaches a local beyond
// the byte its name gives (`drop_unused_locals` in
// cpp/src/passes/linker_metadata.cpp).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

// `d[5]` is five of `fill`'s slots, and `d,Y` names only the first. The
// linker dropped the other four as unused, and placed the locals of
// `helper`, which `fill` calls while `d` is live, on `d[1]` and `d[2]`.
const std::string kSrc = R"c(
#include <stdint.h>
uint8_t out[8];
uint8_t helper(uint8_t v) {
    uint8_t t = v * 3;
    uint8_t u = t + 1;
    uint8_t w = u ^ 0x55;
    return (uint8_t)(w + t + u);
}
void fill(uint8_t n) {
    uint8_t d[5];
    uint8_t c = 0;
    do {
        d[c] = helper(c);
        c++;
    } while (c < n);
    do {
        c--;
        out[c] = d[c];
    } while (c != 0);
}
int main(void) {
    fill(5);
    return out[0] + out[1] + out[2] + out[3] + out[4];
}
)c";

TEST_CASE("linker: a local array's slots that only an index reaches stay") {
  TempDir tmp;
  const std::string obj = tmp.file("arr.o");
  REQUIRE(compile_object(kSrc, obj) == 0);
  const std::string exe = tmp.file("arr");
  REQUIRE(compile_main({"c6502", obj, "-o", exe}).status == 0);
  // The TAC interpreter and the unlinked pipelines give 495.
  CHECK(build_linked_sim(exe).run().return_int() == 495);
}

}  // namespace
}  // namespace c6502::suite
