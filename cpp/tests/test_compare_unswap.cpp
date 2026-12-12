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

namespace {

// `STA t; LDA #9; CMP t`, the compare `9 >= x` of x in A, which is `10 > x`.
const std::string kParkConstant =
    "    Mov(Reg(A) Data(\"__local_f__t\" 0) false)\n"
    "    Mov(Imm(9) Reg(A) false)\n"
    "    Compare(Reg(A) Data(\"__local_f__t\" 0))\n";

const std::string kAddCarry =
    "    Mov(Data(\"m\" 0) Reg(A) false)\n"
    "    Add(Imm(0) Reg(A))\n"
    "    Return(true false false false)\n";

const std::string kFlipped =
    "    Xor(Reg(A) Imm(255) Reg(A))\n"
    "    Compare(Reg(A) Imm(246))\n";

}  // namespace

TEST_CASE("compare_unswap: a compare with a constant is read as `k > x`") {
  SUBCASE("made a 0 or 1, it compares with k+1 and inverts") {
    check_pass_case("compare_unswap", kArgs, kContext, program(kParkConstant + kValue),
                    program("    Compare(Reg(A) Imm(10))\n"
                            "    Mov(Imm(0) Reg(A) false)\n"
                            "    RotateLeft(Reg(A))\n"
                            "    Xor(Reg(A) Imm(1) Reg(A))\n"
                            "    Return(true false false false)\n"));
  }
  SUBCASE("added, it compares the complement in place") {
    check_pass_case("compare_unswap", kArgs, kContext, program(kParkConstant + kAddCarry),
                    program(kFlipped + kAddCarry));
  }
  SUBCASE("from X, it copies X to A first") {
    check_pass_case("compare_unswap", kArgs, kContext,
                    program("    Mov(Reg(X) Data(\"__local_f__t\" 0) false)\n"
                            "    Mov(Imm(9) Reg(A) false)\n"
                            "    Compare(Reg(A) Data(\"__local_f__t\" 0))\n" +
                            kAddCarry),
                    program("    Mov(Reg(X) Reg(A) false)\n" + kFlipped + kAddCarry));
  }
  SUBCASE("a store of another register between stays before it") {
    check_pass_case("compare_unswap", kArgs, kContext,
                    program("    Mov(Reg(A) Data(\"__local_f__t\" 0) false)\n"
                            "    Mov(Reg(X) Data(\"__local_f__u\" 0) false)\n"
                            "    Mov(Imm(9) Reg(A) false)\n"
                            "    Compare(Reg(A) Data(\"__local_f__t\" 0))\n"
                            "    Mov(Data(\"__local_f__u\" 0) Reg(A) false)\n"
                            "    Add(Imm(0) Reg(A))\n"
                            "    Return(true false false false)\n"),
                    program("    Mov(Reg(X) Data(\"__local_f__u\" 0) false)\n" + kFlipped +
                            "    Mov(Data(\"__local_f__u\" 0) Reg(A) false)\n"
                            "    Add(Imm(0) Reg(A))\n"
                            "    Return(true false false false)\n"));
  }
  SUBCASE("read only by BEQ or BNE, it compares the register with k") {
    const std::string tail =
        "    Branch(NE \".no\")\n"
        "    Mov(Imm(1) Reg(A) false)\n"
        "    Return(true false false false)\n"
        "    Label(\".no\")\n"
        "    Mov(Imm(2) Reg(A) false)\n"
        "    Return(true false false false)\n";
    check_pass_case("compare_unswap", kArgs, kContext,
                    program("    Mov(Reg(X) Data(\"__local_f__t\" 0) false)\n"
                            "    Mov(Imm(9) Reg(A) false)\n"
                            "    Compare(Reg(A) Data(\"__local_f__t\" 0))\n" +
                            tail),
                    program("    Compare(Reg(X) Imm(9))\n" + tail));
    // A `BMI` after the label reads the N of the compare, which the
    // complement's compare keeps and the register's doesn't.
    const std::string n_read =
        "    Branch(NE \".no\")\n"
        "    Label(\".no\")\n"
        "    Branch(MI \".neg\")\n"
        "    Mov(Imm(1) Reg(A) false)\n"
        "    Return(true false false false)\n"
        "    Label(\".neg\")\n"
        "    Mov(Imm(2) Reg(A) false)\n"
        "    Return(true false false false)\n";
    check_pass_case("compare_unswap", kArgs, kContext, program(kParkConstant + n_read),
                    program(kFlipped + n_read));
  }
  SUBCASE("a 16-bit value in A and X compares with k+1 byte by byte") {
    check_pass_case("compare_unswap", kArgs, kContext,
                    program("    Mov(Reg(A) Data(\"__local_f__t\" 0) false)\n"
                            "    Mov(Reg(X) Data(\"__local_f__u\" 0) false)\n"
                            "    Mov(Imm(231) Reg(A) false)\n"
                            "    Compare(Reg(A) Data(\"__local_f__t\" 0))\n"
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
  SUBCASE("it stays where A is read after, or k is 255") {
    const std::string a_read = program(kParkConstant +
                                       "    Mov(Reg(A) Data(\"r\" 0) false)\n" + kAddCarry);
    check_pass_case("compare_unswap", kArgs, kContext, a_read, a_read);
    const std::string top = program(
        "    Mov(Reg(A) Data(\"__local_f__t\" 0) false)\n"
        "    Mov(Imm(255) Reg(A) false)\n"
        "    Compare(Reg(A) Data(\"__local_f__t\" 0))\n" +
        kValue);
    check_pass_case("compare_unswap", kArgs, kContext, top, top);
  }
  SUBCASE("it stays where the byte was just loaded, which later passes compare in memory") {
    for (const std::string& tail : {kAddCarry, kValue}) {
      const std::string loaded =
          program("    Mov(Data(\"n\" 0) Reg(A) false)\n" + kParkConstant + tail);
      check_pass_case("compare_unswap", kArgs, kContext, loaded, loaded);
    }
  }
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

TEST_CASE("compare_unswap sim: a register compared with a constant, as a value and added") {
  const char* src = R"c(
#include <stdint.h>
uint8_t le_k(uint8_t x) { return x <= 9; }
uint8_t lt_k(uint8_t x) { return x < 10; }
uint8_t add_a(uint8_t a, uint8_t b) { return b + (a <= 9); }
uint8_t add_x(uint8_t a, uint8_t b) { return a + (b < 10); }
uint8_t two(uint8_t a, uint8_t b) { return (a <= 9) + (b < 20); }
uint8_t le16(uint16_t x) { return x <= 999; }
uint8_t lt16(uint16_t x) { return x < 1000; }
int main(void) {
    static const uint8_t bytes[] = {0, 9, 10, 11, 19, 20, 255};
    static const uint16_t words[] = {0, 511, 512, 999, 1000, 1001, 65535};
    uint16_t sum = 0;
    for (uint8_t i = 0; i < 7; i++) {
        for (uint8_t j = 0; j < 7; j++) {
            uint8_t x = bytes[i], y = bytes[j];
            sum = (uint16_t)(sum * 3 + add_a(x, y) + 2 * add_x(x, y) + 4 * two(x, y));
        }
        sum = (uint16_t)(sum * 3 + le_k(bytes[i]) + 2 * lt_k(bytes[i]));
        sum = (uint16_t)(sum * 3 + le16(words[i]) + 2 * lt16(words[i]));
    }
    return sum & 0x7FFF;
}
)c";
  const unsigned bytes[] = {0, 9, 10, 11, 19, 20, 255};
  const unsigned words[] = {0, 511, 512, 999, 1000, 1001, 65535};
  unsigned sum = 0;
  for (int i = 0; i < 7; ++i) {
    for (int j = 0; j < 7; ++j) {
      const unsigned x = bytes[i], y = bytes[j];
      const unsigned add_a = (y + (x <= 9)) & 0xFF;
      const unsigned add_x = (x + (y < 10)) & 0xFF;
      const unsigned two = (x <= 9) + (y < 20);
      sum = (sum * 3 + add_a + 2 * add_x + 4 * two) & 0xFFFF;
    }
    sum = (sum * 3 + (bytes[i] <= 9) + 2 * (bytes[i] < 10)) & 0xFFFF;
    sum = (sum * 3 + (words[i] <= 999) + 2 * (words[i] < 1000)) & 0xFFFF;
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == static_cast<int>(sum & 0x7FFF));
  }
  const std::string text = codegen(src, true);
  const std::size_t start = text.find("\nadd_a:");
  const std::size_t end = text.find("\nadd_x:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  CHECK(suite::contains(text.substr(start, end - start), "EOR   #$FF\n   CMP   #$F6"));
}

TEST_CASE("compare_unswap: `x < 10` of a byte in A compares it in place") {
  const std::string text =
      codegen("#include <stdint.h>\nuint8_t f(uint8_t x) { return x < 10; }\n", true);
  CHECK(suite::contains(text, "CMP   #$0A"));
  CHECK_FALSE(suite::contains(text, "SBC"));
}

}  // namespace c6502::suite
