// Tests that run carry_return's peepholes on asm.
#include <string>

#include "asm_text.h"
#include "doctest.h"
#include "passes/carry_return.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;
using c6502::passes::AsmContext;
using c6502::passes::SymbolAddrs;

std::string lda(int k) { return "Mov(Imm(" + std::to_string(k) + ") Reg(A) false) "; }
std::string cmp(int k) { return "Compare(Reg(A) Imm(" + std::to_string(k) + ")) "; }
const std::string kRetC = "Return(false false true false) ";

std::string tails(const std::string& text) {
  return instructions(c6502::passes::apply_carry_return_tails(program(text)));
}

std::string const_fold(const std::string& text) {
  return instructions(c6502::passes::apply_carry_const_fold(program(text)));
}

std::string branch_fold(const std::string& text, const SymbolAddrs* slots = nullptr) {
  return instructions(
      c6502::passes::apply_carry_branch_fold(program(text), AsmContext{}, slots));
}

}  // namespace

TEST_CASE("carry_const_fold folds a compare of a known constant") {
  SUBCASE("to SEC and CLC") {
    CHECK(const_fold(lda(1) + cmp(1) + kRetC) == expect("SetCarry " + kRetC));
    CHECK(const_fold(lda(0) + cmp(1) + kRetC) == expect("ClearCarry " + kRetC));
  }
  SUBCASE("with A live, only the compare folds, from the 1 A holds") {
    CHECK(const_fold(lda(1) + cmp(1) + "Return(true false true false)") ==
          expect(lda(1) + "SetCarry Return(true false true false)"));
  }
  SUBCASE("from a register") {
    // `return false;` after `LDY #0`, as `CPY #1` once the 0 is loaded
    // with TYA and `TYA; CMP #1` is folded.
    CHECK(const_fold("Mov(Imm(0) Reg(Y) false) Compare(Reg(Y) Imm(1)) " + kRetC) ==
          expect("Mov(Imm(0) Reg(Y) false) ClearCarry " + kRetC));
  }
  SUBCASE("not at a label that another path reaches with another Y") {
    const std::string text = R"(Mov(Imm(0) Reg(Y) false) Branch(CS ".l") )"
                             R"(Mov(Imm(2) Reg(Y) false) Label(".l") Compare(Reg(Y) Imm(1)) )" +
                             kRetC;
    CHECK(const_fold(text) == expect(text));
  }
  SUBCASE("at a label that every path reaches with the same Y") {
    const std::string head = R"(Mov(Imm(2) Reg(Y) false) Branch(CS ".l") )"
                             R"(Mov(Imm(2) Reg(Y) false) Label(".l") )";
    CHECK(const_fold(head + "Compare(Reg(Y) Imm(1)) " + kRetC) ==
          expect(head + "SetCarry " + kRetC));
  }
  SUBCASE("from what a branch on Z shows of A") {
    // A is 0 where `LDA m; BNE` falls through.
    const std::string head = R"(Mov(Data("m" 0) Reg(A) false) Branch(NE ".l") )";
    const std::string tail = R"(Label(".l") Return(false false true false) )";
    CHECK(const_fold(head + cmp(1) + tail) == expect(head + "ClearCarry " + tail));
  }
  SUBCASE("after the register steps, from the value it steps to") {
    const std::string head = "Mov(Imm(0) Reg(Y) false) Inc(Reg(Y)) ";
    CHECK(const_fold(head + "Compare(Reg(Y) Imm(1)) " + kRetC) == expect(head + "SetCarry " + kRetC));
  }
  SUBCASE("not after a load of a byte of memory") {
    const std::string text =
        R"(Mov(Imm(0) Reg(Y) false) Mov(Data("m" 0) Reg(Y) false) Compare(Reg(Y) Imm(1)) )" + kRetC;
    CHECK(const_fold(text) == expect(text));
  }
  SUBCASE("from the constant a store writes through A") {
    // `LDA #$1F; STA arr; LDA #0; STA i; CMP #1` from yarpgen seed 900295.
    // A holds the 0 of the second load at the `CMP`.
    const std::string head = lda(31) + R"(Mov(Reg(A) Data("arr" 4) false) )" +
                             R"(Mov(Imm(0) Data("i" 0) false) )";
    CHECK(const_fold(head + cmp(1) + kRetC) == expect(head + "ClearCarry " + kRetC));
  }
}

TEST_CASE("carry_const_fold settles a branch on the carry right after SEC or CLC") {
  const std::string tail = R"(Mov(Imm(1) Reg(A) false) Label(".l") )" + kRetC;
  SUBCASE("one that never goes is dropped") {
    CHECK(const_fold(R"(SetCarry Branch(CC ".l") )" + tail) == expect("SetCarry " + tail));
    CHECK(const_fold(R"(ClearCarry Branch(CS ".l") )" + tail) == expect("ClearCarry " + tail));
  }
  SUBCASE("one that always goes becomes a jump") {
    CHECK(const_fold(R"(SetCarry Branch(CS ".l") )" + tail) ==
          expect(R"(SetCarry Jump(".l" []) )" + tail));
  }
  SUBCASE("not with an instruction between") {
    const std::string text = R"(SetCarry Inc(Reg(X)) Branch(CC ".l") )" + tail;
    CHECK(const_fold(text) == expect(text));
  }
}

TEST_CASE("carry_return_tails copies the tail through a jump and a fall-through") {
  CHECK(tails(R"(Branch(EQ "T") )" + lda(0) + R"(Jump("E" []) Label("T") )" + lda(1) +
              R"(Label("E") )" + cmp(1) + kRetC) ==
        expect(R"(Branch(EQ "T") )" + lda(0) + cmp(1) + kRetC + R"(Label("T") )" + lda(1) +
               cmp(1) + kRetC + R"(Label("E") )" + cmp(1) + kRetC));
}

TEST_CASE("carry_branch_fold branches on the captured carry") {
  const std::string capture = R"(Call("g" [] [] None) )" + lda(0) + "RotateLeft(Reg(A)) ";
  const std::string tail = R"(ClearCarry Label("L") Return(false false false false))";
  SUBCASE("BNE becomes BCS") {
    CHECK(branch_fold(capture + R"(Branch(NE "L") )" + tail) ==
          expect(R"(Call("g" [] [] None) Branch(CS "L") )" + tail));
  }
  SUBCASE("BEQ becomes BCC") {
    CHECK(branch_fold(capture + R"(Branch(EQ "L") )" + tail) ==
          expect(R"(Call("g" [] [] None) Branch(CC "L") )" + tail));
  }
  SUBCASE("kept when the carry is read") {
    // After `ROL A` C is 0, and the ADC on the fall-through reads it.
    // Without the ROL, C would be the callee's.
    const std::string text = capture +
                             R"(Branch(NE "L") Mov(Data("d" 0) Reg(A) false)
                                Add(Imm(1) Reg(A)) Mov(Reg(A) Data("d" 0) false)
                                Label("L") Return(false false false false))";
    CHECK(branch_fold(text) == expect(text));
  }
  SUBCASE("a capture turned back into C goes") {
    CHECK(branch_fold(capture + cmp(1) + kRetC) == expect(R"(Call("g" [] [] None) )" + kRetC));
  }
}

TEST_CASE("carry_branch_fold on a capture that is stored and loaded for the test") {
  const std::string v = R"(Data("__local_f__v" 0))";
  const std::string flag = R"(Data("__local_f__flag" 0))";
  const std::string out = R"(Data("out" 0))";
  const SymbolAddrs slots = {{"__local_f__v", 0x80}, {"__local_f__flag", 0x81}};
  auto shape = [&](const std::string& between, const std::string& after_branch) {
    return R"(Call("g" [] [] None) Mov(Reg(A) )" + v + " false) " + lda(0) +
           "RotateLeft(Reg(A)) Mov(Reg(A) " + flag + " false) Mov(" + v +
           " Reg(A) false) Mov(Reg(A) " + out + " false) " + between + " Mov(" + flag +
           R"( Reg(A) false) Branch(NE "T") )" + after_branch + " " + lda(1) +
           R"(Return(true false false false) Label("T") )" + lda(2) + "Return(true false false false)";
  };
  SUBCASE("branches on C after the other work") {
    CHECK(branch_fold(shape("", ""), &slots) ==
          expect(R"(Call("g" [] [] None) Mov(Reg(A) )" + v + " false) Mov(" + v +
                 " Reg(A) false) Mov(Reg(A) " + out + R"( false) Branch(CS "T") )" + lda(1) +
                 R"(Return(true false false false) Label("T") )" + lda(2) +
                 "Return(true false false false)"));
  }
  SUBCASE("kept when C changes in between") {
    const std::string text = shape("ClearCarry", "");
    CHECK(branch_fold(text, &slots) == expect(text));
  }
  SUBCASE("kept when the flag is written in between") {
    const std::string text = shape("Mov(Reg(A) " + flag + " false)", "");
    CHECK(branch_fold(text, &slots) == expect(text));
  }
  SUBCASE("kept when a pointer in the flag's bytes is read in between") {
    // `STA ($81),Y` reads the flag's byte as the pointer's low byte.
    const std::string text = shape("Mov(Imm(0) IndirectZpY(129) false)", "");
    CHECK(branch_fold(text, &slots) == expect(text));
  }
  SUBCASE("kept when the flag is read again") {
    const std::string text = shape("", "Mov(" + flag + " Reg(A) false)");
    CHECK(branch_fold(text, &slots) == expect(text));
  }
  SUBCASE("kept across a call") {
    const std::string text = shape(R"(Call("h" [] [] None))", "");
    CHECK(branch_fold(text, &slots) == expect(text));
  }
}
