#include <cstdint>
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

sim::SimResult run(const std::string& src, Pipeline pipeline) { return build_sim(src, pipeline).run(); }

TEST_CASE("inline_shift_direct: uint16 lsl inplace") {
  // `x <<= 1` on a 2-byte unsigned. Compound assignment makes
  // x both src and dst at the TAC level; after SSA regalloc
  // they typically share a ZP slot, and the inline shift's
  // leading Mov drops via the self-Mov peephole, leaving a
  // bare `ASL $XX; ROL $XX` pair.
  std::string src = R"c(unsigned int f(unsigned int x) { x <<= 1; return x; }
unsigned int main(void) { return f(0x1234u); }
)c";
  CHECK(run(src, Pipeline::kUnoptimized).return_int() == 0x2468);
  CHECK(run(src, Pipeline::kOptimized).return_int() == 0x2468);
}

TEST_CASE("inline_shift_direct: a byte shifted by 6 shifts once and rotates twice") {
  // `x << 6` is `LSR A; ROR A; ROR A; AND #$C0`, and `x >> 6` is `ASL
  // A; ROL A; ROL A; AND #$03`.
  std::string src = R"c(unsigned char hi(unsigned char x) { return x << 6; }
unsigned char lo(unsigned char x) { return x >> 6; }
unsigned int main(void) {
    unsigned int sum = 0;
    for (unsigned char i = 0; i < 250; i += 7) sum = sum * 3 + hi(i) + lo(i + 1);
    return sum;
}
)c";
  unsigned int sum = 0;
  for (unsigned i = 0; i < 250; i += 7) {
    sum = (sum * 3 + ((i << 6) & 0xFF) + (((i + 1) & 0xFF) >> 6)) & 0xFFFF;
  }
  CHECK(run(src, Pipeline::kUnoptimized).return_int() == sum);
  CHECK(run(src, Pipeline::kOptimized).return_int() == sum);
  const std::string text = codegen(src, true);
  CHECK(contains(text, "AND   #$C0"));
  CHECK(contains(text, "AND   #$03"));
}

TEST_CASE("inline_shift_direct: int16 lsr signed") {
  std::string src = R"c(int f(int x) { x >>= 1; return x; }
int main(void) { return f(-5); }
)c";
  // -5 >> 1 = -3 (arithmetic right shift).
  CHECK(run(src, Pipeline::kUnoptimized).return_int_signed() == -3);
  CHECK(run(src, Pipeline::kOptimized).return_int_signed() == -3);
}

TEST_CASE("inline_shift_direct: uint16 lsr unsigned") {
  std::string src = R"c(unsigned int f(unsigned int x) { x >>= 1; return x; }
unsigned int main(void) { return f(0xFFFEu); }
)c";
  CHECK(run(src, Pipeline::kUnoptimized).return_int() == 0x7FFF);
  CHECK(run(src, Pipeline::kOptimized).return_int() == 0x7FFF);
}

TEST_CASE("inline_shift_direct: uint32 lsl") {
  // 4-byte left shift exercises ASL b0; ROL b1; ROL b2; ROL b3.
  std::string src = R"c(unsigned long f(unsigned long x) { x <<= 1; return x; }
unsigned long main(void) { return f(0x80000001UL); }
)c";
  // 0x80000001 << 1 = 0x100000002 → 0x00000002 (32-bit wrap).
  CHECK(run(src, Pipeline::kUnoptimized).return_long() == 0x2);
  CHECK(run(src, Pipeline::kOptimized).return_long() == 0x2);
}

TEST_CASE("inline_shift_direct: int32 lsr signed") {
  // 4-byte signed right shift: capture sign into carry, then
  // ROR through all 4 bytes high-to-low.
  std::string src = R"c(long f(long x) { x >>= 1; return x; }
long main(void) { return f(-100000L); }
)c";
  // -100000 >> 1 = -50000.
  CHECK(run(src, Pipeline::kUnoptimized).return_long_signed() == -50000);
  CHECK(run(src, Pipeline::kOptimized).return_long_signed() == -50000);
}

TEST_CASE("inline_shift_direct: strength reduced multiply") {
  // `x * 2` after strength reduction → `x << 1`, lowered via
  // the inline direct-shift pattern.
  std::string src = R"c(unsigned int f(unsigned int x) { return x * 2; }
unsigned int main(void) { return f(0x4321u); }
)c";
  CHECK(run(src, Pipeline::kUnoptimized).return_int() == 0x8642);
  CHECK(run(src, Pipeline::kOptimized).return_int() == 0x8642);
}

}  // namespace
}  // namespace c6502::suite
