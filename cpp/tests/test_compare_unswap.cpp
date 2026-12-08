#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "pass_case.h"
#include "sim_case.h"

using c6502::testing::check_pass_case;

namespace {

constexpr const char* kArgs =
    "{\"args\": [], \"kwargs\": {\"zp_slot_symbols\": {\"dict\": [[\"__local_f__t\", 128], "
    "[\"__local_f__u\", 129]]}}}";
constexpr const char* kContext =
    "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}";

std::string program(const std::string& body) {
  return "Program([\n"
         "  Function(\"f\" true [] [\n" +
         body +
         "  ])\n"
         "])\n";
}

const std::string kParkA =
    "    Mov(Reg(A) Data(\"__local_f__t\" 0) false)\n"
    "    Mov(Imm(10) Reg(A) false)\n"
    "    ClearCarry\n"
    "    Sub(Data(\"__local_f__t\" 0) Reg(A))\n";

const std::string kValue =
    "    Mov(Imm(0) Reg(A) false)\n"
    "    RotateLeft(Reg(A))\n"
    "    Return(true false false false)\n";

}  // namespace

TEST_CASE("compare_unswap: a value parked from A is compared, and its 0 or 1 inverted") {
  check_pass_case("compare_unswap", kArgs, kContext, program(kParkA + kValue),
                  program("    Compare(Reg(A) Imm(10))\n"
                          "    Mov(Imm(0) Reg(A) false)\n"
                          "    RotateLeft(Reg(A))\n"
                          "    Xor(Reg(A) Imm(1) Reg(A))\n"
                          "    Return(true false false false)\n"));
}

TEST_CASE("compare_unswap: a value parked from X is compared with CPX") {
  check_pass_case("compare_unswap", kArgs, kContext,
                  program("    Mov(Reg(X) Data(\"__local_f__t\" 0) false)\n"
                          "    Mov(Data(\"k\" 0) Reg(A) false)\n"
                          "    ClearCarry\n"
                          "    Sub(Data(\"__local_f__t\" 0) Reg(A))\n" +
                          kValue),
                  program("    Compare(Reg(X) Data(\"k\" 0))\n"
                          "    Mov(Imm(0) Reg(A) false)\n"
                          "    RotateLeft(Reg(A))\n"
                          "    Xor(Reg(A) Imm(1) Reg(A))\n"
                          "    Return(true false false false)\n"));
}

TEST_CASE("compare_unswap: a 16-bit value in A and X is compared byte by byte") {
  check_pass_case("compare_unswap", kArgs, kContext,
                  program("    Mov(Reg(A) Data(\"__local_f__t\" 0) false)\n"
                          "    Mov(Reg(X) Data(\"__local_f__u\" 0) false)\n"
                          "    Mov(Imm(232) Reg(A) false)\n"
                          "    ClearCarry\n"
                          "    Sub(Data(\"__local_f__t\" 0) Reg(A))\n"
                          "    Mov(Imm(3) Reg(A) false)\n"
                          "    Sub(Data(\"__local_f__u\" 0) Reg(A))\n" +
                          kValue),
                  program("    Compare(Reg(A) Imm(232))\n"
                          "    Mov(Reg(X) Reg(A) false)\n"
                          "    Sub(Imm(3) Reg(A))\n"
                          "    Mov(Imm(0) Reg(A) false)\n"
                          "    RotateLeft(Reg(A))\n"
                          "    Xor(Reg(A) Imm(1) Reg(A))\n"
                          "    Return(true false false false)\n"));
}

TEST_CASE("compare_unswap: a branch on the carry is inverted") {
  const std::string tail =
      "    Mov(Imm(1) Reg(A) false)\n"
      "    Return(true false false false)\n"
      "    Label(\".no\")\n"
      "    Mov(Imm(2) Reg(A) false)\n"
      "    Return(true false false false)\n";
  check_pass_case("compare_unswap", kArgs, kContext,
                  program(kParkA + "    Branch(CS \".no\")\n" + tail),
                  program("    Compare(Reg(A) Imm(10))\n"
                          "    Branch(CC \".no\")\n" +
                          tail));
}

TEST_CASE("compare_unswap: the parking stays where something else needs it") {
  // The slot is read again after the compare.
  const std::string read_again = program(kParkA +
                                         "    Mov(Imm(0) Reg(A) false)\n"
                                         "    RotateLeft(Reg(A))\n"
                                         "    Add(Data(\"__local_f__t\" 0) Reg(A))\n"
                                         "    Return(true false false false)\n");
  check_pass_case("compare_unswap", kArgs, kContext, read_again, read_again);
  // The carry is returned, which `CMP` would leave inverted.
  const std::string carry = program(kParkA + "    Return(false false true false)\n");
  check_pass_case("compare_unswap", kArgs, kContext, carry, carry);
  // A, which holds `10 - x - 1`, is read after the branch.
  const std::string a_live = program(kParkA +
                                     "    Branch(CS \".no\")\n"
                                     "    Label(\".no\")\n"
                                     "    Return(true false false false)\n");
  check_pass_case("compare_unswap", kArgs, kContext, a_live, a_live);
  // A `BVS` reads the V that the `SBC` set.
  const std::string v_live = program(kParkA +
                                     "    Mov(Imm(0) Reg(A) false)\n"
                                     "    RotateLeft(Reg(A))\n"
                                     "    Branch(VS \".v\")\n"
                                     "    Return(true false false false)\n"
                                     "    Label(\".v\")\n"
                                     "    Mov(Imm(2) Reg(A) false)\n"
                                     "    Return(true false false false)\n");
  check_pass_case("compare_unswap", kArgs, kContext, v_live, v_live);
}

namespace c6502::suite {

TEST_CASE("compare_unswap sim: unsigned less-than as a value and as a branch") {
  const char* src = R"c(
#include <stdint.h>
uint8_t b8 = 77;
uint8_t lt_k(uint8_t x) { return x < 10; }
uint8_t lt_kt(uint8_t x) { return x < 10 ? 1 : 0; }
uint8_t lt_m(uint8_t x) { return x < b8; }
uint8_t lt16(uint16_t x) { return x < 1000; }
uint8_t hi_lt(uint16_t v) { return (v >> 8) < 2 ? 1 : 0; }
uint8_t pick(uint8_t x) { if (x < 10) return 3; return 4; }
int main(void) {
    static const uint8_t bytes[] = {0, 9, 10, 11, 76, 77, 255};
    static const uint16_t words[] = {0, 511, 512, 999, 1000, 1001, 65535};
    uint16_t sum = 0;
    for (uint8_t i = 0; i < 7; i++) {
        uint8_t x = bytes[i];
        sum = (uint16_t)(sum * 3 + lt_k(x) + 2 * lt_kt(x) + 4 * lt_m(x) + pick(x));
        sum = (uint16_t)(sum * 3 + lt16(words[i]) + 2 * hi_lt(words[i]));
    }
    return sum & 0x7FFF;
}
)c";
  const unsigned bytes[] = {0, 9, 10, 11, 76, 77, 255};
  const unsigned words[] = {0, 511, 512, 999, 1000, 1001, 65535};
  unsigned sum = 0;
  for (int i = 0; i < 7; ++i) {
    const unsigned x = bytes[i];
    sum = (sum * 3 + (x < 10) + 2 * (x < 10) + 4 * (x < 77) + (x < 10 ? 3 : 4)) & 0xFFFF;
    sum = (sum * 3 + (words[i] < 1000) + 2 * ((words[i] >> 8) < 2)) & 0xFFFF;
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == static_cast<int>(sum & 0x7FFF));
  }
}

TEST_CASE("compare_unswap: `x < 10` of a byte in A compares it in place") {
  const std::string text =
      codegen("#include <stdint.h>\nuint8_t f(uint8_t x) { return x < 10; }\n", true);
  CHECK(suite::contains(text, "CMP   #$0A"));
  CHECK_FALSE(suite::contains(text, "SBC"));
}

}  // namespace c6502::suite
