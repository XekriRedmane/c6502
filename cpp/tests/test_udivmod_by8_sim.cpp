// Tests of `udivmod_by8`, the helper that divides an unsigned 2- to
// 4-byte value by a byte. The helper runs on its own over every 16-bit
// dividend for divisors that between them take each of its paths, and
// C programs that divide by a constant check their own results.
#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

#include "doctest.h"
#include "rtlib/helpers.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

// A CPU with the helpers laid down as the simulator lays them, and
// `JSR udivmod_by8; BRK` at $0200.
struct HelperRunner {
  sim::Cpu cpu;
  std::uint16_t hargs = 0x04;
  std::int64_t addr = 0;

  HelperRunner() {
    const sim::Runtime rt = sim::build_runtime();
    std::copy(rt.helper_image.begin(), rt.helper_image.end(), cpu.memory.begin() + rt.helper_origin);
    hargs = rt.hargs;
    addr = rt.symbols.at(rtlib::kUdivmodBy8);
    const std::uint8_t call[] = {0x20, static_cast<std::uint8_t>(addr), static_cast<std::uint8_t>(addr >> 8), 0x00};
    std::copy(std::begin(call), std::end(call), cpu.memory.begin() + 0x200);
  }

  struct Ran {
    std::uint32_t quot;
    std::uint8_t rem;
    std::uint64_t cycles;
  };

  // Runs the helper on the `n`-byte `num` and `den`, and returns the
  // quotient it leaves in HARGS+0..n-1, the remainder in A, and the
  // cycles of the call with its JSR and RTS.
  Ran run(std::uint32_t num, int n, std::uint8_t den) {
    for (int k = 0; k < n; ++k) cpu.memory[hargs + k] = static_cast<std::uint8_t>(num >> (8 * k));
    cpu.a = den;
    cpu.x = static_cast<std::uint8_t>(n - 1);
    cpu.y = 0xA5;
    cpu.pc = 0x200;
    cpu.sp = 0xFF;
    cpu.p = sim::Cpu::kUnused;
    const std::uint64_t before = cpu.cycles;
    while (cpu.pc != 0x203) cpu.step();
    std::uint32_t quot = 0;
    for (int k = 0; k < n; ++k) quot |= std::uint32_t{cpu.memory[hargs + k]} << (8 * k);
    return {quot, cpu.a, cpu.cycles - before};
  }
};

// Checks the helper's quotient and remainder for every 16-bit dividend
// and the divisor `den`.
void every_dividend(std::uint8_t den) {
  HelperRunner runner;
  int bad = 0;
  for (std::uint32_t num = 0; num < 0x10000; ++num) {
    const HelperRunner::Ran r = runner.run(num, 2, den);
    if ((r.quot != num / den || r.rem != num % den) && ++bad <= 5) {
      FAIL_CHECK(num << " / " << int{den} << " gave " << r.quot << " remainder " << int{r.rem});
    }
  }
  CHECK(bad == 0);
}

// A linear congruential generator of the pseudo-random dividends, so
// that the tests don't depend on a library's random numbers.
struct Lcg {
  std::uint32_t state = 12345;
  std::uint32_t next() { return state = state * 1664525u + 1013904223u; }
};

// A program that divides the 16-bit values `x` from 0 in steps of
// `step` by `den` and returns the number of wrong results. The first
// loop takes the quotient and the remainder as a pair, and checks that
// `q * den + r` is `x` and that `r` is below `den`. The second takes
// only the quotient, and checks that `x - q * den` is from 0 to den - 1.
// The third takes only the remainder, and checks it against a count
// that steps with `x` and wraps at `den`. Each loop ends when `x` wraps
// past 65535.
std::string self_check_source(int den, int step) {
  const std::string d = std::to_string(den) + "u";
  const std::string s = std::to_string(step) + "u";
  return "#include <stdint.h>\n"
         "uint16_t bad;\n"
         "int main(void) {\n"
         "    uint16_t x = 0;\n"
         "    do {\n"
         "        uint16_t q = x / " + d + ";\n"
         "        uint16_t r = x % " + d + ";\n"
         "        if ((uint16_t)(q * " + d + " + r) != x || r >= " + d + ") bad++;\n"
         "        x += " + s + ";\n"
         "    } while (x >= " + s + ");\n"
         "    x = 0;\n"
         "    do {\n"
         "        uint16_t q = x / " + d + ";\n"
         "        uint16_t p = q * " + d + ";\n"
         "        if (p > x || (uint16_t)(x - p) >= " + d + ") bad++;\n"
         "        x += " + s + ";\n"
         "    } while (x >= " + s + ");\n"
         "    x = 0;\n"
         "    uint16_t c = 0;\n"
         "    do {\n"
         "        if (x % " + d + " != c) bad++;\n"
         "        c += " + s + ";\n"
         "        while (c >= " + d + ") c -= " + d + ";\n"
         "        x += " + s + ";\n"
         "    } while (x >= " + s + ");\n"
         "    return bad;\n"
         "}\n";
}

// Runs `self_check_source` on every dividend with -O, and on every 37th
// without -O, since the unoptimized program runs several times slower.
void self_check(int den) {
  for (const bool optimize : {false, true}) {
    INFO("optimize " << optimize);
    const sim::SimResult r = build_sim(self_check_source(den, optimize ? 1 : 37), optimize).run(300'000'000);
    CHECK_FALSE(r.timed_out);
    CHECK(r.return_int() == 0);
  }
}

}  // namespace

// A divisor up to 128 never sets C in the ROL of the remainder, and 129
// and 255 do. 1 skips the top byte only for a dividend below 256, and
// 255 skips it for every dividend below $FF00.
TEST_CASE("udivmod_by8 sim: every dividend of 1") { every_dividend(1); }
TEST_CASE("udivmod_by8 sim: every dividend of 3") { every_dividend(3); }
TEST_CASE("udivmod_by8 sim: every dividend of 7") { every_dividend(7); }
TEST_CASE("udivmod_by8 sim: every dividend of 10") { every_dividend(10); }
TEST_CASE("udivmod_by8 sim: every dividend of 127") { every_dividend(127); }
TEST_CASE("udivmod_by8 sim: every dividend of 128") { every_dividend(128); }
TEST_CASE("udivmod_by8 sim: every dividend of 129") { every_dividend(129); }
TEST_CASE("udivmod_by8 sim: every dividend of 255") { every_dividend(255); }

TEST_CASE("udivmod_by8 sim: every divisor on the edges and on random dividends") {
  HelperRunner runner;
  Lcg lcg;
  int bad = 0;
  for (int den = 1; den < 256; ++den) {
    std::vector<std::uint32_t> nums = {0, 1, 0xFF, 0x100, 0xFFFF, 0xFFFE, std::uint32_t(den) - 1,
                                       std::uint32_t(den), 256u * den - 1, 256u * den, 256u * den + 1};
    for (int k = 0; k < 200; ++k) nums.push_back(lcg.next() >> 16);
    for (std::uint32_t num : nums) {
      num &= 0xFFFF;
      const HelperRunner::Ran r = runner.run(num, 2, static_cast<std::uint8_t>(den));
      if ((r.quot != num / den || r.rem != num % den) && ++bad <= 5) {
        FAIL_CHECK(num << " / " << den);
      }
    }
  }
  CHECK(bad == 0);
}

TEST_CASE("udivmod_by8 sim: 3- and 4-byte dividends") {
  HelperRunner runner;
  Lcg lcg;
  int bad = 0;
  for (const int n : {3, 4}) {
    const std::uint32_t mask = n == 4 ? 0xFFFFFFFFu : 0xFFFFFFu;
    for (int den = 1; den < 256; ++den) {
      std::vector<std::uint32_t> nums = {0, 1, mask, mask - 1, std::uint32_t(den) - 1, std::uint32_t(den),
                                         std::uint32_t(den) << (8 * (n - 1))};
      for (int k = 0; k < 40; ++k) nums.push_back(lcg.next() >> (k % 32));
      for (std::uint32_t num : nums) {
        num &= mask;
        const HelperRunner::Ran r = runner.run(num, n, static_cast<std::uint8_t>(den));
        if ((r.quot != num / den || r.rem != num % den) && ++bad <= 5) {
          FAIL_CHECK(n << " bytes: " << num << " / " << den);
        }
      }
    }
  }
  CHECK(bad == 0);
}

TEST_CASE("udivmod_by8 sim: the helper's cycles") {
  // The simulator's assembler keeps a named indexed operand absolute
  // (`zp_indexed` in sim/assembler.cpp), so `ROL HARGS,X` takes 7
  // cycles. A step takes 22 cycles without a subtraction, 24 with one,
  // and 25 through `over`, and the last step's BNE falls through, 1
  // fewer. With the JSR and the RTS, a dividend below 256 * D takes 31
  // cycles to skip the top byte, its eight steps, and 17 for the last
  // ROL, the DEX, the BPL, and the RTS. Any other dividend takes 23 to
  // start, and each byte's eight steps, with 14 between the bytes for
  // the ROL, the DEX, the BPL, and the LDY #8. The helper sits within
  // one page, so no branch crosses one.
  HelperRunner runner;
  const std::int64_t last = runner.addr + 44;
  REQUIRE((runner.addr >> 8) == (last >> 8));
  std::uint64_t low_most = 0;
  std::uint64_t most = 0;
  for (const int den : {3, 7, 10, 100, 200}) {
    for (std::uint32_t num = 0; num < 0x10000; num += 3) {
      const std::uint64_t c = runner.run(num, 2, static_cast<std::uint8_t>(den)).cycles;
      most = std::max(most, c);
      if (num < 256u * den) low_most = std::max(low_most, c);
    }
  }
  CHECK(low_most <= 31 + 8 * 25 - 1 + 17);
  CHECK(most <= 23 + 2 * (8 * 25 - 1) + 14 + 17);
}

TEST_CASE("shard: udivmod_by8 every dividend of 7 from C") { self_check(7); }
TEST_CASE("shard: udivmod_by8 every dividend of 10 from C") { self_check(10); }
TEST_CASE("shard: udivmod_by8 every dividend of 200 from C") { self_check(200); }

}  // namespace c6502::suite
