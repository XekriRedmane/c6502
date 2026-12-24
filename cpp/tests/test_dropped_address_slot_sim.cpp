// `(void)&x;` stores x's address in a temporary that no other
// instruction names. Without -O that temporary still gets a frame slot,
// and the other locals keep theirs.
#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

TEST_CASE("an address that is taken and dropped gets a frame slot") {
  CHECK(both_paths("int main(void) { int x = 1; (void)&x; return x; }\n") ==
        PipelineReturns{1, 1});
  CHECK(both_paths("int main(void) { int y = 2; int x = 1; (void)&x; int z = 3;\n"
                   "  (void)&z; return x * 100 + y * 10 + z; }\n") == PipelineReturns{123, 123});
}

}  // namespace
}  // namespace c6502::suite
