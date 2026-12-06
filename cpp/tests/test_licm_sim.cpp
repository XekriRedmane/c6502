// A loop that src/passes/optimization/licm.h moves a multiply out of,
// run in the simulator. The program gives under -O what it gives
// without, and the case times one more pass of the loop, which shows
// that the multiply isn't done on every pass.
#include <cstdint>
#include <string>

#include "doctest.h"
#include "sim/cpu_run.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// `step * 1333` in the loop would be a call of mul16 on every pass,
// which takes more than 200 cycles.
const char* const kInvariantMultiply = R"c(
    #include <stdint.h>
    uint8_t ART[3000];
    uint8_t out[64];
    void paint(uint8_t step) {
        for (uint8_t col = 0; col < N; col++)
            out[col] = ART[step * 1333 + col];
    }
    int main(void) {
        for (uint16_t k = 0; k < 3000; k++) ART[k] = (uint8_t)(k * 7);
        paint(2);
        return out[3] + out[N - 1];
    }
    )c";

std::string with_n(int n) { return "#define N " + std::to_string(n) + "\n" + kInvariantMultiply; }

}  // namespace

TEST_CASE("licm sim: an invariant multiply runs once") {
  const auto [a, b] = both_paths(with_n(20));
  CHECK(a == b);
  const sim::SimResult ten = run_c_program(with_n(10), true);
  const sim::SimResult fifty = run_c_program(with_n(50), true);
  REQUIRE(!ten.timed_out);
  REQUIRE(!fifty.timed_out);
  CHECK((fifty.cycles - ten.cycles) / 40 < 100);
}

}  // namespace c6502::suite
