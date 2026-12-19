// Tests where `apply_jump_tables` starts a table, the largest case
// value it takes, how it halves case values that are all even, and what
// it does where a case or the default reads A.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/jump_table.h"

namespace {

using c6502::asm_text::instructions;
using c6502::asm_text::program;

// A switch on `n` of `count` cases, `first`, `first + step`, and so on,
// each storing its value, and a default that returns.
std::string switch_of(int first, int step = 1, int count = 9) {
  std::string chain = R"(Mov(Data("n" 0) Reg(A) false) )";
  std::string cases;
  for (int k = first; k < first + count * step; k += step) {
    const std::string v = std::to_string(k);
    chain += "Compare(Reg(A) Imm(" + v + ")) Branch(EQ \".c" + v + "\") ";
    cases += "Label(\".c" + v + "\") Mov(Imm(" + v + R"() Data("n" 0) false) )" +
             "Return(false false false false) ";
  }
  return chain + R"(Jump(".def" []) )" + cases + R"(Label(".def") Return(false false false false))";
}

std::string run(int first, int step = 1, int count = 9) {
  return instructions(
      c6502::passes::apply_jump_tables(program(switch_of(first, step, count))));
}

// A switch on `n` of the cases 0 to 8, each storing its value, where
// case 3 stores A, which holds 3 there, and a default that stores A too
// when `default_reads_a`. Only one case reads A, since an `LDA #k` at
// every case would make the table 12 bytes longer than the chain.
std::string storing_a(bool default_reads_a) {
  std::string chain = R"(Mov(Data("n" 0) Reg(A) false) )";
  std::string cases;
  for (int k = 0; k < 9; ++k) {
    const std::string v = std::to_string(k);
    chain += "Compare(Reg(A) Imm(" + v + ")) Branch(EQ \".c" + v + "\") ";
    const std::string src = k == 3 ? "Reg(A)" : "Imm(" + v + ")";
    cases += "Label(\".c" + v + "\") Mov(" + src + R"( Data("m" 0) false) Return(false false false false) )";
  }
  const std::string def = default_reads_a ? R"(Mov(Reg(A) Data("m" 0) false) )" : "";
  return instructions(c6502::passes::apply_jump_tables(program(
      chain + R"(Jump(".def" []) )" + cases + R"(Label(".def") )" + def + "Return(false false false false)")));
}

}  // namespace

TEST_CASE("jump_tables starts a table at 0 when that costs no more than a lower bound check") {
  const std::string out = run(2);
  CHECK(out.find("Compare(Reg(A) Imm(2))") == std::string::npos);
  CHECK(out.find(R"(JumpTable(".jtab@0" "Y" 0 [".def" ".def" ".c2")") != std::string::npos);
}

TEST_CASE("jump_tables starts a table at its first case past that") {
  const std::string out = run(3);
  CHECK(out.find("Compare(Reg(A) Imm(3))") != std::string::npos);
  CHECK(out.find(R"(Branch(CC ".def"))") != std::string::npos);
  CHECK(out.find(R"(JumpTable(".jtab@0" "Y" 3 [".c3")") != std::string::npos);
}

TEST_CASE("jump_tables takes a case value of 127 and none above") {
  CHECK(run(119).find(R"(".c127"])") != std::string::npos);
  CHECK(run(128).find("JumpTable") == std::string::npos);
}

TEST_CASE("jump_tables gives even case values an entry each, indexed by the value halved") {
  CHECK(run(0, 2).find(R"(Compare(Reg(A) Imm(17))
Branch(CS ".def")
LogicalShiftRight(Reg(A))
Branch(CS ".def")
JumpTable(".jtab@0" "Y" 0 [".c0" ".c2" ".c4" ".c6" ".c8" ".c10" ".c12" ".c14" ".c16"] None))") !=
        std::string::npos);
}

TEST_CASE("jump_tables halves the value once for each factor of 2 the case values share") {
  const std::string out = run(0, 4, 12);
  CHECK(out.find("LogicalShiftRight(Reg(A))\nBranch(CS \".def\")\n"
                 "LogicalShiftRight(Reg(A))\nBranch(CS \".def\")\nJumpTable") != std::string::npos);
  CHECK(out.find(R"(0 [".c0" ".c4" ".c8")") != std::string::npos);
}

TEST_CASE("jump_tables takes even case values above 127, and bounds the table by the first") {
  const std::string out = run(130, 2, 12);
  CHECK(out.find("Compare(Reg(A) Imm(130))\nBranch(CC \".def\")\n"
                 "Compare(Reg(A) Imm(153))\nBranch(CS \".def\")\n"
                 "LogicalShiftRight(Reg(A))\nBranch(CS \".def\")\n") != std::string::npos);
  CHECK(out.find(R"(JumpTable(".jtab@0" "Y" 65 [".c130" ".c132")") != std::string::npos);
}

// The table enters a case with A holding the index, so a case that reads
// A gets back the value the chain's `CMP #k; BEQ` showed A to hold.
TEST_CASE("jump_tables loads A with the case's value at a case that reads A") {
  const std::string out = storing_a(false);
  CHECK(out.find("JumpTable") != std::string::npos);
  CHECK(out.find("Label(\".c3\")\nMov(Imm(3) Reg(A) false)\nMov(Reg(A) Data(\"m\" 0) false)") !=
        std::string::npos);
}

TEST_CASE("jump_tables leaves a switch whose default reads A") {
  CHECK(storing_a(true).find("JumpTable") == std::string::npos);
}
