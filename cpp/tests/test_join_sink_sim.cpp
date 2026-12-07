#include <algorithm>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("join_sink sim: an if chain stores its local once, at the join") {
  // `pick` from round 4's analysis of Ultima I. Each arm loads its
  // constant and goes to the join, which stores it.
  const char* src = R"c(
#include <stdint.h>
uint8_t out[4];
uint8_t step(uint8_t p, uint8_t t) { return p ^ t ^ 0x10; }
uint8_t pick(uint8_t p, uint8_t t) {
    uint8_t s;
    if ((int8_t)p < 0 || p < t)
        s = 0xFF;
    else if (p != t)
        s = 1;
    else
        s = 0;
    uint8_t r = step(t, t);
    return r + s;
}
int main(void) {
    out[0] = pick(0x90, 5);
    out[1] = pick(3, 5);
    out[2] = pick(7, 5);
    out[3] = pick(5, 5);
    return 0;
}
)c";
  const std::vector<std::uint64_t> want = {0x0F, 0x0F, 0x11, 0x10};
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(src, optimize);
    const sim::SimResult r = s.run();
    std::vector<std::uint64_t> got;
    for (int k = 0; k < 4; ++k) got.push_back(r.word(s.symbol("out") + k, 1));
    CHECK(got == want);
  }
  const std::vector<std::string> body = function_body(codegen(src, true), "pick");
  CHECK(std::count_if(body.begin(), body.end(), [](const std::string& line) {
          return line.starts_with("STA") && line.find("pick__s") != std::string::npos;
        }) == 1);
}

}  // namespace c6502::suite
