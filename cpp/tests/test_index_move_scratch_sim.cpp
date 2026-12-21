#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// Two loops that load a byte through one pointer and store it through
// another, indexed by a counter that the register allocator keeps in X.
// `draw` is stuph_input.c's `dst[i] = plane[codes[i]]`, and `blit` is
// tm_render.c's `line[x] = *src`.
const char* kSource = R"c(
#include <stdint.h>
uint8_t plane[16] = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
                     0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D, 0x1E, 0x1F};
uint8_t codes[8] = {3, 1, 4, 1, 5, 9, 2, 6};
uint8_t out[8];
uint8_t line[48];
uint8_t shape[6] = {0xA1, 0xA2, 0xA3, 0xA4, 0xA5, 0xA6};
void draw(uint8_t *dst, const uint8_t *pl, const uint8_t *cd, uint8_t n) {
    for (uint8_t i = 0; i < n; i++) dst[i] = pl[cd[i]];
}
void blit(uint8_t *ln, const uint8_t *src, uint8_t x, uint8_t n) {
    while (n--) {
        if (x < 40) ln[x] = *src;
        src++;
        x++;
    }
}
int main(void) {
    draw(out, plane, codes, 8);
    draw(out, plane + 8, codes, 3);
    blit(line, shape, 2, 4);
    blit(line, shape + 2, 38, 4);
    return 0;
}
)c";

bool any_line_has(const std::vector<std::string>& body, const std::string& text) {
  return std::any_of(body.begin(), body.end(), [&](const std::string& line) {
    return line.find(text) != std::string::npos;
  });
}

}  // namespace

TEST_CASE("index_move_scratch sim: an index moved from X into Y beside a value in A") {
  std::vector<std::uint64_t> want_out = {0x1B, 0x19, 0x1C, 0x11, 0x15, 0x19, 0x12, 0x16};
  std::vector<std::uint64_t> want_line(48, 0);
  for (int k = 0; k < 4; ++k) {
    want_line[2 + k] = 0xA1 + k;
  }
  want_line[38] = 0xA3;
  want_line[39] = 0xA4;
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    sim::Simulation s = build_sim(kSource, optimize);
    const sim::SimResult r = s.run();
    CHECK_FALSE(r.timed_out);
    std::vector<std::uint64_t> got_out;
    for (int k = 0; k < 8; ++k) got_out.push_back(r.word(s.symbol("out") + k, 1));
    CHECK(got_out == want_out);
    std::vector<std::uint64_t> got_line;
    for (int k = 0; k < 48; ++k) got_line.push_back(r.word(s.symbol("line") + k, 1));
    CHECK(got_line == want_line);
  }
  // With -O the move goes through a zero-page byte, `STX t; LDY t`, where
  // it went through the stack, `PHA; TXA; TAY; PLA`.
  const std::string text = codegen(kSource, true);
  for (const char* fn : {"draw", "blit"}) {
    INFO("function=" << fn);
    const std::vector<std::string> body = function_body(text, fn);
    CHECK_FALSE(body.empty());
    CHECK_FALSE(any_line_has(body, "PHA"));
    CHECK(any_line_has(body, "STX"));
  }
}

}  // namespace c6502::suite
