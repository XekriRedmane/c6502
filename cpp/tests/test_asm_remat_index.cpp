// `remat` on a staging store of X or Y, and on a static the function
// writes elsewhere. The read of the slot loads the static again when
// nothing between the load and the read writes the byte it reads.
#include <string>

#include "doctest.h"
#include "pass_case.h"

using c6502::testing::check_pass_case;

namespace {

const char* const kArgs =
    "{\"args\": [], \"kwargs\": {\"zp_slot_symbols\": {\"dict\": [[\"__local_f__0\", 128]]}}}";
const char* const kContext =
    "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}";

// The compare of a 16-bit static with 9999 in `cap_food`
// (examples/ultima1/twn_drop.c), which parks the high byte through X
// and then stores to the static. `between` goes between the parking
// and the read of the slot.
std::string compare_program(const std::string& between, const std::string& read) {
  return "Program([\n"
         "  Function(\"f\" true [] [\n"
         "    Mov(Data(\"player\" 120) Reg(A) false)\n"
         "    Mov(Data(\"player\" 121) Reg(X) false)\n"
         "    Mov(Reg(X) Data(\"__local_f__0\" 0) false)\n" +
         between +
         "    SetCarry\n"
         "    Sub(Imm(15) Reg(A))\n" +
         read +
         "    Sub(Imm(39) Reg(A))\n"
         "    Mov(Imm(15) Data(\"player\" 120) false)\n"
         "    Mov(Imm(39) Data(\"player\" 121) false)\n"
         "  ])\n"
         "])\n";
}

const std::string kReadSlot = "    Mov(Data(\"__local_f__0\" 0) Reg(A) false)\n";

}  // namespace

TEST_CASE("remat: a byte parked through X is loaded again from a static the function writes after the read") {
  check_pass_case("remat", kArgs, kContext, compare_program("", kReadSlot),
                  "Program([\n"
                  "  Function(\"f\" true [] [\n"
                  "    Mov(Data(\"player\" 120) Reg(A) false)\n"
                  "    Mov(Data(\"player\" 121) Reg(X) false)\n"
                  "    SetCarry\n"
                  "    Sub(Imm(15) Reg(A))\n"
                  "    Mov(Data(\"player\" 121) Reg(A) false)\n"
                  "    Sub(Imm(39) Reg(A))\n"
                  "    Mov(Imm(15) Data(\"player\" 120) false)\n"
                  "    Mov(Imm(39) Data(\"player\" 121) false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("remat: a store to another byte of the static between the load and the read doesn't stop it") {
  const std::string other = "    Mov(Reg(A) Data(\"player\" 120) false)\n";
  check_pass_case("remat", kArgs, kContext, compare_program(other, kReadSlot),
                  "Program([\n"
                  "  Function(\"f\" true [] [\n"
                  "    Mov(Data(\"player\" 120) Reg(A) false)\n"
                  "    Mov(Data(\"player\" 121) Reg(X) false)\n"
                  "    Mov(Reg(A) Data(\"player\" 120) false)\n"
                  "    SetCarry\n"
                  "    Sub(Imm(15) Reg(A))\n"
                  "    Mov(Data(\"player\" 121) Reg(A) false)\n"
                  "    Sub(Imm(39) Reg(A))\n"
                  "    Mov(Imm(15) Data(\"player\" 120) false)\n"
                  "    Mov(Imm(39) Data(\"player\" 121) false)\n"
                  "  ])\n"
                  "])\n");
}

TEST_CASE("remat: a store to the same byte, or an indexed store to the static, between the load and the read stops it") {
  for (const std::string between :
       {"    Mov(Reg(A) Data(\"player\" 121) false)\n",
        "    Mov(Reg(A) IndexedData(\"player\" 0 Y) false)\n",
        "    Inc(Data(\"player\" 121))\n"}) {
    INFO(between);
    const std::string program = compare_program(between, kReadSlot);
    check_pass_case("remat", kArgs, kContext, program, program);
  }
}

// `mon_hit` in examples/ultima1/out_combat.c parks bytes in one slot
// several times. The parking store goes when no path reads the slot
// before the next store to it, and stays when one does.
TEST_CASE("remat: a parking store goes when the slot is written again before any other read") {
  const std::string reuse =
      "    Add(Imm(1) Reg(A))\n"
      "    Mov(Reg(A) Data(\"__local_f__0\" 0) false)\n"
      "    Label(\".l\")\n"
      "    Mov(Data(\"__local_f__0\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"out\" 0) false)\n"
      "  ])\n"
      "])\n";
  std::string in = compare_program("", kReadSlot);
  in.replace(in.rfind("  ])\n])\n"), std::string::npos, reuse);
  std::string want = compare_program("", "    Mov(Data(\"player\" 121) Reg(A) false)\n");
  want.erase(want.find("    Mov(Reg(X) Data(\"__local_f__0\" 0) false)\n"),
             std::string("    Mov(Reg(X) Data(\"__local_f__0\" 0) false)\n").size());
  want.replace(want.rfind("  ])\n])\n"), std::string::npos, reuse);
  check_pass_case("remat", kArgs, kContext, in, want);
}

TEST_CASE("remat: a parking store stays when another block may read the slot") {
  const std::string later =
      "    Label(\".l\")\n"
      "    Mov(Data(\"__local_f__0\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"out\" 0) false)\n"
      "  ])\n"
      "])\n";
  std::string in = compare_program("", kReadSlot);
  in.replace(in.rfind("  ])\n])\n"), std::string::npos, later);
  check_pass_case("remat", kArgs, kContext, in, in);
}

TEST_CASE("remat: a byte parked through Y follows the load into Y, and a write of Y in between stops it") {
  const std::string through_y =
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(Data(\"g\" 1) Reg(Y) false)\n"
      "    Mov(Reg(Y) Data(\"__local_f__0\" 0) false)\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Data(\"__local_f__0\" 0) Reg(A) false)\n"
      "    Return(true false false false)\n"
      "  ])\n"
      "])\n";
  check_pass_case("remat", kArgs, kContext, through_y,
                  "Program([\n"
                  "  Function(\"f\" true [] [\n"
                  "    Mov(Data(\"g\" 1) Reg(Y) false)\n"
                  "    Mov(Imm(0) Reg(A) false)\n"
                  "    Mov(Data(\"g\" 1) Reg(A) false)\n"
                  "    Return(true false false false)\n"
                  "  ])\n"
                  "])\n");
  const std::string y_changed =
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(Data(\"g\" 1) Reg(Y) false)\n"
      "    Inc(Reg(Y))\n"
      "    Mov(Reg(Y) Data(\"__local_f__0\" 0) false)\n"
      "    Mov(Data(\"__local_f__0\" 0) Reg(A) false)\n"
      "    Return(true false false false)\n"
      "  ])\n"
      "])\n";
  check_pass_case("remat", kArgs, kContext, y_changed, y_changed);
}

// Each byte of a zp_abi parameter has a slot symbol of its own, and an
// access through the parameter's first byte's name may reach any of
// them. `u.d = 9` on a 12-byte parameter `u` is `STA __zpabi_f__u_0,Y`
// with Y = 11.
TEST_CASE("remat: a store through another byte's name of the same parameter stops it") {
  const auto program = [](const std::string& between) {
    return "Program([\n"
           "  Function(\"f\" true [] [\n"
           "    Mov(Data(\"__zpabi_f__u_11\" 0) Reg(X) false)\n"
           "    Mov(Reg(X) Data(\"__local_f__0\" 0) false)\n"
           "    Mov(Imm(9) Reg(A) false)\n" +
           between +
           "    Mov(Data(\"__local_f__0\" 0) Reg(A) false)\n"
           "    Return(true false false false)\n"
           "  ])\n"
           "])\n";
  };
  const std::string other_byte = "    Mov(Reg(A) Data(\"__zpabi_f__u_10\" 0) false)\n";
  check_pass_case("remat", kArgs, kContext, program(other_byte),
                  "Program([\n"
                  "  Function(\"f\" true [] [\n"
                  "    Mov(Data(\"__zpabi_f__u_11\" 0) Reg(X) false)\n"
                  "    Mov(Imm(9) Reg(A) false)\n" +
                      other_byte +
                      "    Mov(Data(\"__zpabi_f__u_11\" 0) Reg(A) false)\n"
                      "    Return(true false false false)\n"
                      "  ])\n"
                      "])\n");
  for (const std::string between :
       {"    Mov(Reg(A) IndexedData(\"__zpabi_f__u_0\" 0 Y) false)\n",
        "    Mov(Reg(A) Data(\"__zpabi_f__u_0\" 11) false)\n"}) {
    INFO(between);
    check_pass_case("remat", kArgs, kContext, program(between), program(between));
  }
}

// `LDA zp,Y` doesn't exist, so a read of a zero-page array by Y takes
// `abs,Y`, a byte more than a read of the zero-page slot. With the
// slot still read after `.l`, its store stays, and so does the read.
TEST_CASE("remat: a zero-page element indexed by Y costs a byte more than a zero-page slot") {
  const std::string kept =
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(IndexedData(\"__local_f__arr\" 0 Y) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"__local_f__0\" 0) false)\n"
      "    Mov(Data(\"__local_f__0\" 0) Reg(A) false)\n"
      "    Label(\".l\")\n"
      "    Mov(Data(\"__local_f__0\" 0) Reg(X) false)\n"
      "    Return(true true false false)\n"
      "  ])\n"
      "])\n";
  check_pass_case("remat",
                  "{\"args\": [], \"kwargs\": {\"zp_slot_symbols\": {\"dict\": "
                  "[[\"__local_f__0\", 128], [\"__local_f__arr\", 130]]}}}",
                  kContext, kept, kept);
}
