// Calls of `copy_first`, each with the program given to the pass and the
// program it returns.
#include <string>

#include "doctest.h"
#include "pass_case.h"

using c6502::testing::check_pass_case;

namespace {

const char* kContext =
    "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}";

std::string fn(const std::string& body) {
  return "Program([\n  Function(\"f\" true [] [\n" + body + "  ])\n])\n";
}

void check(const std::string& in, const std::string& out) {
  check_pass_case("copy_first", "{\"args\": [], \"kwargs\": {}}", kContext, fn(in), fn(out));
}

void check_unchanged(const std::string& in) { check(in, in); }

// `count = dy; err = dy >> 1` as line_again's loop setup gives it, with
// the copy after the shift.
const std::string kShiftThenCopy =
    "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
    "    LogicalShiftRight(Reg(A))\n"
    "    Mov(Reg(A) Data(\"err\" 0) false)\n"
    "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
    "    Mov(Reg(A) Data(\"count\" 0) false)\n";

const std::string kNext =
    "    Label(\"L\")\n"
    "    Mov(Data(\"err\" 0) Reg(A) false)\n"
    "    Return(true false false false)\n";

}  // namespace

TEST_CASE("copy_first: the copy moves ahead of the shift and the second load goes") {
  check(kShiftThenCopy + kNext,
        "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
        "    Mov(Reg(A) Data(\"count\" 0) false)\n"
        "    LogicalShiftRight(Reg(A))\n"
        "    Mov(Reg(A) Data(\"err\" 0) false)\n" +
            kNext);
}

TEST_CASE("copy_first: an add of a constant and several stores in each group move together") {
  check(
      "    Mov(Data(\"m\" 0) Reg(A) false)\n"
      "    ClearCarry\n"
      "    Add(Imm(3) Reg(A))\n"
      "    Mov(Reg(A) Data(\"a\" 0) false)\n"
      "    Mov(Reg(A) Data(\"b\" 0) false)\n"
      "    Mov(Data(\"m\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"c\" 0) false)\n"
      "    Mov(Reg(A) Data(\"d\" 0) false)\n" +
          kNext,
      "    Mov(Data(\"m\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"c\" 0) false)\n"
      "    Mov(Reg(A) Data(\"d\" 0) false)\n"
      "    ClearCarry\n"
      "    Add(Imm(3) Reg(A))\n"
      "    Mov(Reg(A) Data(\"a\" 0) false)\n"
      "    Mov(Reg(A) Data(\"b\" 0) false)\n" +
          kNext);
}

TEST_CASE("copy_first: A read after the stores keeps the order") {
  check_unchanged(kShiftThenCopy + "    Return(true false false false)\n");
}

TEST_CASE("copy_first: N or Z read after the stores keeps the order") {
  check_unchanged(kShiftThenCopy +
                  "    Branch(EQ \"L\")\n"
                  "    Mov(Imm(1) Reg(A) false)\n" +
                  kNext);
}

TEST_CASE("copy_first: a first store into the byte loaded again keeps the order") {
  check_unchanged(
      "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
      "    LogicalShiftRight(Reg(A))\n"
      "    Mov(Reg(A) Data(\"dy\" 0) false)\n"
      "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"count\" 0) false)\n" +
      kNext);
}

TEST_CASE("copy_first: two stores into the same byte keep their order") {
  check_unchanged(
      "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
      "    LogicalShiftRight(Reg(A))\n"
      "    Mov(Reg(A) Data(\"err\" 0) false)\n"
      "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"err\" 0) false)\n" +
      kNext);
}

TEST_CASE("copy_first: an op that reads memory keeps the order") {
  check_unchanged(
      "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
      "    ClearCarry\n"
      "    Add(Data(\"count\" 0) Reg(A))\n"
      "    Mov(Reg(A) Data(\"err\" 0) false)\n"
      "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"count\" 0) false)\n" +
      kNext);
}

TEST_CASE("copy_first: a load of another byte keeps the order") {
  check_unchanged(
      "    Mov(Data(\"dy\" 0) Reg(A) false)\n"
      "    LogicalShiftRight(Reg(A))\n"
      "    Mov(Reg(A) Data(\"err\" 0) false)\n"
      "    Mov(Data(\"dx\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"count\" 0) false)\n" +
      kNext);
}

TEST_CASE("copy_first: a volatile load keeps the order") {
  check_unchanged(
      "    Mov(Data(\"dy\" 0) Reg(A) true)\n"
      "    LogicalShiftRight(Reg(A))\n"
      "    Mov(Reg(A) Data(\"err\" 0) false)\n"
      "    Mov(Data(\"dy\" 0) Reg(A) true)\n"
      "    Mov(Reg(A) Data(\"count\" 0) false)\n" +
      kNext);
}
