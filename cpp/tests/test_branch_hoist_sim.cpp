#include <algorithm>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("branch_hoist sim: both arms' argument setup runs once, above the branch") {
  const char* src = R"c(
#include <stdint.h>
uint8_t food_tbl[5] = {10, 11, 12, 13, 14};
uint8_t time_tbl[5] = {20, 21, 22, 23, 24};
uint8_t out[6];
uint8_t n;
void tick(uint8_t f, uint8_t t) {
    out[n++] = f;
    out[n++] = t;
}
void tick_snd(uint8_t f, uint8_t t) {
    out[n++] = t;
    out[n++] = f + 100;
}
void step(uint8_t t) {
    if (t < 3)
        tick(food_tbl[t], time_tbl[t]);
    else
        tick_snd(food_tbl[t], time_tbl[t]);
}
int main(void) {
    step(0);
    step(4);
    step(2);
    return 0;
}
)c";
  const std::vector<std::uint64_t> want = {10, 20, 24, 114, 12, 22};
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(src, optimize);
    const sim::SimResult r = s.run();
    std::vector<std::uint64_t> got;
    for (int k = 0; k < 6; ++k) got.push_back(r.word(s.symbol("out") + k, 1));
    CHECK(got == want);
  }
  const std::vector<std::string> body = function_body(codegen(src, true), "step");
  CHECK(std::count_if(body.begin(), body.end(), [](const std::string& line) {
          return line.find("food_tbl") != std::string::npos;
        }) == 1);
  // Once the setup sits above the branch, index_swap indexes with Y and
  // loads the time straight into X, so A no longer has to be saved.
  CHECK(std::none_of(body.begin(), body.end(), [](const std::string& line) {
    return line.find("PHA") != std::string::npos;
  }));
}

}  // namespace c6502::suite
