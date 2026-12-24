// Programs whose widened byte arithmetic
// src/passes/optimization/narrow_widened_arith.h narrows, run in both
// pipelines.
#include <cstdint>
#include <string>
#include <vector>

#include "doctest.h"
#include "passes/front_end.h"
#include "sim_case.h"
#include "tac_sim_modes.h"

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

// A few bits of a wide value at a variable shift, `(x >> k * i) & M`,
// read as one byte of x at an index where the bits lie in one byte at
// every shift and the read is estimated to take fewer bytes than the
// shift. The functions have external linkage, so that no call's
// constant reaches the shift, and the inputs add a volatile 0, so that
// no constant reaches them either. `three` and `span` take bits that
// cross a byte at some shifts, `store_between` writes the global between
// the shift and the mask, `vol` reads a volatile source, `side` has a
// count with a side effect, `rec` keeps x on the soft stack, and
// `digits` changes x in the loop.
const char* const kFieldsProgram = R"c(
uint8_t r[256];
uint8_t k;
volatile uint8_t zero;
uint32_t g;
volatile uint32_t vg;
void put(uint8_t v) { r[k++] = v; }
uint8_t nib(uint32_t x, uint8_t i) { return (x >> (4 * i)) & 0x0F; }
uint8_t byte16(uint16_t x, uint8_t i) { return (uint8_t)(x >> (8 * i)); }
uint8_t byte32(uint32_t x, uint8_t i) { return (uint8_t)(x >> (8 * i)); }
uint8_t byte64(uint64_t x, uint8_t i) { return (uint8_t)(x >> (i << 3)); }
uint8_t bit32(uint32_t x, uint8_t i) { return (x >> i) & 1; }
uint8_t bit64(uint64_t x, uint8_t i) { return (x >> i) & 1; }
uint8_t pair(uint32_t x, uint8_t i) { return (x >> (2 * i)) & 3; }
uint8_t three(uint32_t x, uint8_t i) { return (x >> (2 * i)) & 7; }
uint8_t span(uint32_t x, uint8_t i) { return (x >> (4 * i)) & 0x1F; }
uint8_t none(uint32_t x, uint8_t i) { return (x >> (4 * i)) & 0; }
uint8_t snib(int32_t x, uint8_t i) { return (x >> (4 * i)) & 0x0F; }
uint8_t sbyte(int32_t x, uint8_t i) { return (uint8_t)(x >> (8 * i)); }
uint8_t b24(unsigned _BitInt(24) x, uint8_t i) { return (uint8_t)(x >> (8 * i)); }
uint8_t b40(unsigned _BitInt(40) x, uint8_t i) { return (x >> (4 * i)) & 0x0F; }
uint8_t sum(uint32_t a, uint32_t b, uint8_t i) { return ((a + b) >> (4 * i)) & 0x0F; }
uint8_t glob(uint8_t i) { return (g >> (4 * i)) & 0x0F; }
uint8_t store_between(uint8_t i) {
    uint32_t t = g >> (4 * i);
    g = 0x55555555;
    return t & 0x0F;
}
uint8_t vol(uint8_t i) { return (vg >> (4 * i)) & 0x0F; }
uint8_t side(uint32_t x, uint8_t *p) { return (x >> (4 * (*p)++)) & 0x0F; }
uint8_t rec(uint32_t x, uint8_t i) {
    if (i == 0)
        return x & 0x0F;
    return (uint8_t)(((x >> (4 * i)) & 0x0F) + rec(x, i - 1));
}
void digits(uint32_t x, uint8_t n) {
    for (uint8_t i = n; i-- != 0;) {
        put((x >> (4 * i)) & 0x0F);
        x ^= 0x11111111;
    }
}
uint32_t x;
uint64_t y;
int32_t s;
void part1(void) {
    for (uint8_t i = 0; i < 8; i++) put(nib(x, i));
    for (uint8_t i = 0; i < 2; i++) put(byte16(0xBEEFu + zero, i));
    for (uint8_t i = 0; i < 4; i++) put(byte32(x, i));
    for (uint8_t i = 0; i < 8; i++) put(byte64(y, i));
    for (uint8_t i = 0; i < 32; i++) put(bit32(x, i));
    for (uint8_t i = 0; i < 64; i++) put(bit64(y, i));
    for (uint8_t i = 0; i < 16; i++) put(pair(x, i));
}
void part2(void) {
    for (uint8_t i = 0; i < 15; i++) put(three(x, i));
    for (uint8_t i = 0; i < 8; i++) put(span(x, i));
    for (uint8_t i = 0; i < 2; i++) put(none(x, i));
    for (uint8_t i = 0; i < 8; i++) put(snib(s, i));
    for (uint8_t i = 0; i < 4; i++) put(sbyte(s, i));
    for (uint8_t i = 0; i < 3; i++) put(b24(0xA5C3E1u + zero, i));
    for (uint8_t i = 0; i < 10; i++) put(b40(0x123456789AULL + zero, i));
    for (uint8_t i = 0; i < 8; i++) put(sum(x, 0x77777777UL + zero, i));
}
void part3(void) {
    g = x;
    for (uint8_t i = 0; i < 8; i++) put(glob(i));
    for (uint8_t i = 0; i < 8; i++) {
        g = x;
        put(store_between(i));
    }
    vg = x;
    for (uint8_t i = 0; i < 8; i++) put(vol(i));
    uint8_t j = 0;
    for (uint8_t i = 0; i < 8; i++) put(side(x, &j));
    put(j);
    for (uint8_t i = 0; i < 8; i++) put(rec(x, i));
    digits(x, 8);
}
int main(void) {
    x = 0x89ABCDEFUL + zero;
    y = 0xFEDCBA9876543210ULL + zero;
    s = -0x12345679L + zero;
    part1();
    part2();
    part3();
    uint16_t h = 0;
    for (uint8_t i = 0; i < k; i++) h = (uint16_t)(h * 31u + r[i]);
    return h;
}
)c";

// Returns what `kFieldsProgram` puts in `r`, in order.
std::vector<int> fields_expected() {
  const std::uint32_t x = 0x89ABCDEFu;
  const std::uint64_t y = 0xFEDCBA9876543210ull;
  const std::int32_t s = -0x12345679;
  std::vector<int> out;
  const auto put = [&](std::uint64_t v) { out.push_back(static_cast<int>(v & 0xFF)); };
  for (int i = 0; i < 8; ++i) put((x >> (4 * i)) & 0x0F);
  for (int i = 0; i < 2; ++i) put(0xBEEFu >> (8 * i));
  for (int i = 0; i < 4; ++i) put(x >> (8 * i));
  for (int i = 0; i < 8; ++i) put(y >> (8 * i));
  for (int i = 0; i < 32; ++i) put((x >> i) & 1);
  for (int i = 0; i < 64; ++i) put((y >> i) & 1);
  for (int i = 0; i < 16; ++i) put((x >> (2 * i)) & 3);
  for (int i = 0; i < 15; ++i) put((x >> (2 * i)) & 7);
  for (int i = 0; i < 8; ++i) put((x >> (4 * i)) & 0x1F);
  for (int i = 0; i < 2; ++i) put(0);
  for (int i = 0; i < 8; ++i) put(static_cast<std::uint64_t>(s >> (4 * i)) & 0x0F);
  for (int i = 0; i < 4; ++i) put(static_cast<std::uint64_t>(s >> (8 * i)));
  for (int i = 0; i < 3; ++i) put(0xA5C3E1u >> (8 * i));
  for (int i = 0; i < 10; ++i) put((0x123456789Aull >> (4 * i)) & 0x0F);
  for (int i = 0; i < 8; ++i) put(((x + 0x77777777u) >> (4 * i)) & 0x0F);
  for (int i = 0; i < 8; ++i) put((x >> (4 * i)) & 0x0F);
  for (int i = 0; i < 8; ++i) put((x >> (4 * i)) & 0x0F);
  for (int i = 0; i < 8; ++i) put((x >> (4 * i)) & 0x0F);
  for (int i = 0; i < 8; ++i) put((x >> (4 * i)) & 0x0F);
  put(8);
  for (int i = 0; i < 8; ++i) {
    int total = 0;
    for (int n = 0; n <= i; ++n) total += (x >> (4 * n)) & 0x0F;
    put(static_cast<std::uint64_t>(total));
  }
  std::uint32_t d = x;
  for (int i = 8; i-- != 0;) {
    put((d >> (4 * i)) & 0x0F);
    d ^= 0x11111111u;
  }
  return out;
}

int fields_checksum() {
  std::uint16_t h = 0;
  for (const int v : fields_expected()) h = static_cast<std::uint16_t>(h * 31u + v);
  return static_cast<std::int16_t>(h);
}

TEST_CASE("narrow_widened_arith sim: a few bits of a wide value at a variable shift") {
  const std::string src = std::string("#include <stdint.h>\n") + kFieldsProgram;
  const std::vector<int> want = fields_expected();
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    SimOptions options;
    options.optimize = optimize;
    options.inline_calls = false;
    sim::Simulation s = build_sim(src, options);
    const sim::SimResult r = s.run();
    const std::int64_t rb = s.symbol("r");
    CHECK(static_cast<std::size_t>(r.memory[s.symbol("k")]) == want.size());
    for (std::size_t i = 0; i < want.size(); ++i) {
      INFO("r[" << i << "]");
      CHECK(r.memory[rb + i] == want[i]);
    }
    CHECK((r.return_int() & 0xFFFF) == (fields_checksum() & 0xFFFF));
  }
}

TEST_CASE("narrow_widened_arith sim: a bit of a 3-byte value at a variable shift reads one byte") {
  // With a call of `lsr32`, which needs x copied to HARGS and a 0 in
  // HARGS+3, `bit` takes 26 bytes. With a read of one byte of x indexed
  // by Y it takes 23. `bit` has external linkage and is called with a
  // volatile input, so no constant reaches it.
  const std::string src =
      "#include <stdint.h>\n"
      "volatile unsigned _BitInt(24) in = 0xA5C3E1;\n"
      "uint8_t bit(unsigned _BitInt(24) x, uint8_t i) { return (x >> i) & 1; }\n"
      "int main(void) {\n"
      "    uint8_t s = 0;\n"
      "    for (uint8_t i = 0; i < 24; i++) s += (uint8_t)(bit(in, i) << (i & 7));\n"
      "    return s;\n"
      "}\n";
  Options options;
  options.optimize = true;
  options.inline_calls = false;
  std::string body;
  for (const std::string& line : function_body(codegen(src, options), "bit")) {
    body += line + "\n";
  }
  INFO(body);
  CHECK_FALSE(contains(body, "JSR lsr32"));
  CHECK(contains(body, ",Y"));
  // The three bytes, each rebuilt from its bits: 0xA5 + 0xC3 + 0xE1.
  CHECK(both_paths(src) == PipelineReturns{(0xA5 + 0xC3 + 0xE1) & 0xFF, (0xA5 + 0xC3 + 0xE1) & 0xFF});
}

TEST_CASE("narrow_widened_arith sim: the TAC interpreter reads a byte of an automatic object") {
  // The optimized TAC reads `x`'s bytes with an IndexedLoad of the
  // parameter at a variable index.
  c6502::passes::FrontEndOptions options;
  options.include_dir = "include";
  options.preprocess = false;
  std::string err;
  const std::string src = std::string(
                              "typedef unsigned char uint8_t;\n"
                              "typedef unsigned int uint16_t;\n"
                              "typedef unsigned long uint32_t;\n"
                              "typedef long int32_t;\n"
                              "typedef unsigned long long uint64_t;\n") +
                          kFieldsProgram;
  const tac_sim_modes::PlainAndOptimized got =
      tac_sim_modes::run_plain_and_optimized(tac_sim_modes::translate(src, options, err));
  const std::string want = "{\"value\": " + std::to_string(fields_checksum()) + "}";
  CHECK(tac_sim_modes::outcome_json(got.plain) == want);
  REQUIRE(got.optimized);
  CHECK(tac_sim_modes::outcome_json(*got.optimized) == want);
}

}  // namespace c6502::suite
