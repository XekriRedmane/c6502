// The dissolve loop of a 16-bit LFSR, which tests the bit that
// `lfsr & 1` saves through the carry of the shift (`and_sign_bit_branch`)
// and `++n != 0` on the INCs of `n` (`inc_low_byte_test`).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

// The sum's expected value comes from running the same steps in Python.
const std::string kLfsr = R"c(
#include <stdint.h>
#include <stdbool.h>
uint16_t sum;
void step_all(uint16_t lfsr, uint16_t n) {
    do {
        bool out = lfsr & 1;
        lfsr >>= 1;
        if (out)
            lfsr ^= 0xB400;
        sum += lfsr;
    } while (++n != 0);
}
int main(void) {
    step_all(0xACE1, 0xFF00);
    return sum & 0x7FFF;
}
)c";

TEST_CASE("lfsr_loop: the saved bit and the 16-bit count are tested on the flags") {
  Options options;
  options.optimize = true;
  options.inline_calls = false;
  const std::string text = codegen(kLfsr, options);
  const std::size_t start = text.find("\nstep_all:");
  const std::size_t end = text.find("\nmain:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  const std::string body = text.substr(start, end > start ? end - start : 0);
  CHECK_FALSE(contains(body, "AND   #$01"));
  CHECK_FALSE(contains(body, "ORA"));
}

TEST_CASE("lfsr_loop: the program runs as before") {
  for (const Pipeline pipeline : {Pipeline::kUnoptimized, Pipeline::kOptimized}) {
    auto s = build_sim(kLfsr, pipeline);
    const auto r = s.run(2'000'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 32437);
  }
}

}  // namespace
}  // namespace c6502::suite
