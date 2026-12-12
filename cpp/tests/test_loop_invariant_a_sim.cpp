// Runs of `loop_invariant_a`'s output in the simulator.
#include <string>

#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("loop_invariant_a keeps the key's load in a loop that stores a constant") {
  // `m = 7` is `LDA #7; STA m`, which overwrites the key that the hoisted
  // compare would read from A, so the search would end at the entry
  // equal to 7.
  const std::string source = R"(
unsigned char tab[16];
unsigned char key;
unsigned char m;

unsigned char find(void) {
  unsigned char i = 0;
  for (;;) {
    if (tab[i] == key) {
      return i;
    }
    m = 7;
    i++;
  }
}

int main(void) {
  for (unsigned char j = 0; j < 16; j++) {
    tab[j] = j;
  }
  key = 9;
  return find();
}
)";
  CHECK(both_paths(source) == PipelineReturns{9, 9});
}

}  // namespace c6502::suite
