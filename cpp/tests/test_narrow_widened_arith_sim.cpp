// Programs whose widened byte arithmetic
// src/passes/optimization/narrow_widened_arith.h narrows, run in both
// pipelines, from tests/test_narrow_widened_arith.py.
#include <cstdint>
#include <string>
#include <vector>

#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("narrow_widened_arith sim: a global shifted on two paths") {
  const char* src = R"c(#include <stdint.h>
uint8_t alive = 0x81, other = 6, key;
void f(void) {
    if (key == 3) {
        other++;
        alive >>= 1;
        return;
    }
    if (key == 4)
        alive >>= 1;
}
int main(void) {
    key = 3; f();
    key = 4; f();
    key = 5; f();
    return alive + (other << 8);
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 0x0720);
  }
}

TEST_CASE("narrow_widened_arith sim: a byte shifted left by a variable count") {
  // The shift is a 1-byte shift, which `tac_to_asm` lowers as a loop of
  // `ASL`s, where it had called `asl16`. A count of 8 or more gives 0 at
  // either width.
  const char* src = R"c(#include <stdint.h>
uint8_t s(uint8_t v, uint8_t n) { v <<= n; return v; }
int main(void) {
    int bad = 0;
    if (s(3, 2) != 12) bad |= 1;
    if (s(0x81, 1) != 2) bad |= 2;
    if (s(5, 8) != 0) bad |= 4;
    if (s(5, 12) != 0) bad |= 8;
    if (s(5, 0) != 5) bad |= 16;
    return bad;
}
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 0);
  }
}

TEST_CASE("narrow_widened_arith sim: a wide shift masked to a byte") {
  // `(x >> s) & M` with M from 1 to 255 reads one byte of x, or two at
  // 16 bits, and the results are stored both truncated to a byte and
  // kept wide. The counts reach bits of the top byte, where a signed
  // shift brings in sign bits that the mask may keep.
  struct Case {
    const char* var;
    int shift;
    int mask;
  };
  const std::vector<Case> cases = {
      {"x", 0, 0x0F},  {"x", 4, 0x0F},  {"x", 4, 0xFF},  {"x", 7, 0x01},  {"x", 8, 0xFF},
      {"x", 12, 0x0F}, {"x", 13, 0x07}, {"x", 15, 0x3F}, {"x", 20, 0x0F}, {"x", 24, 0xFF},
      {"x", 28, 0x0F}, {"x", 28, 0xFF}, {"x", 31, 0x01}, {"y", 4, 0x0F},  {"y", 12, 0xFF},
      {"y", 24, 0x7F}, {"y", 28, 0xFF}, {"y", 30, 0x03}, {"u", 4, 0x0F},  {"u", 12, 0x0F},
      {"u", 12, 0xFF}, {"u", 8, 0x80},  {"v", 12, 0x0F}, {"v", 12, 0xFF}, {"v", 6, 0x3F},
      {"z", 36, 0x3F}, {"z", 52, 0xFF}, {"z", 60, 0x0F},
  };
  const std::uint32_t x = 0x89ABCDEFu;
  const std::int32_t y = -0x12345679;
  const std::uint16_t u = 0xBEEF;
  const std::int16_t v = -0x1235;
  const std::uint64_t z = 0xFEDCBA9876543210ull;
  // Each case is a function of its own, since one function with all of
  // them overflows the unoptimized pipeline's frame.
  std::string functions;
  std::string calls;
  std::vector<int> want;
  for (std::size_t i = 0; i < cases.size(); ++i) {
    const Case& c = cases[i];
    const std::string e = std::string("((") + c.var + " >> " + std::to_string(c.shift) + ") & " +
                          std::to_string(c.mask) + ")";
    const std::string n = std::to_string(i);
    std::string type;
    std::string arg;
    switch (c.var[0]) {
      case 'x': type = "uint32_t"; arg = "0x89ABCDEFUL"; break;
      case 'y': type = "int32_t"; arg = "-0x12345679L"; break;
      case 'u': type = "uint16_t"; arg = "0xBEEFU"; break;
      case 'v': type = "int16_t"; arg = "-0x1235"; break;
      default: type = "uint64_t"; arg = "0xFEDCBA9876543210ULL"; break;
    }
    functions += "static void f" + n + "(" + type + " " + c.var + ") {\n" + "    r[" + n +
                 "] = (uint8_t)" + e + ";\n" + "    w[" + n + "] = (uint16_t)" + e + ";\n}\n";
    calls += "    f" + n + "(" + arg + ");\n";
    std::int64_t value = 0;
    switch (c.var[0]) {
      case 'x': value = x >> c.shift; break;
      case 'y': value = y >> c.shift; break;
      case 'u': value = u >> c.shift; break;
      case 'v': value = v >> c.shift; break;
      default: value = static_cast<std::int64_t>(z >> c.shift); break;
    }
    want.push_back(static_cast<int>(value & c.mask));
  }
  const std::string n = std::to_string(cases.size());
  const std::string src =
      "#include <stdint.h>\n"
      "uint8_t r[" + n + "];\n"
      "uint16_t w[" + n + "];\n" + functions + "int main(void) {\n" + calls +
      "    return 0;\n"
      "}\n";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    SimOptions options;
    options.optimize = optimize;
    options.inline_calls = false;
    sim::Simulation s = build_sim(src, options);
    const sim::SimResult r = s.run();
    const std::int64_t rb = s.symbol("r");
    const std::int64_t wb = s.symbol("w");
    for (std::size_t i = 0; i < cases.size(); ++i) {
      INFO("case " << i << ": (" << cases[i].var << " >> " << cases[i].shift << ") & "
                   << cases[i].mask);
      CHECK(r.memory[rb + i] == want[i]);
      CHECK(r.memory[wb + 2 * i] + 256 * r.memory[wb + 2 * i + 1] == want[i]);
    }
  }
}

}  // namespace c6502::suite
