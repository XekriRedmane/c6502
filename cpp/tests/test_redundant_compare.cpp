#include <string>
#include <vector>

#include "asm_text.h"
#include "doctest.h"
#include "passes/redundant_compare.h"

namespace {

using c6502::asm_text::expect;
using c6502::asm_text::instructions;
using c6502::asm_text::program;

std::string run(const std::string& instrs) {
  return instructions(
      c6502::passes::apply_redundant_compare(program(instrs), c6502::passes::AsmContext{}));
}

const std::string kCmp80 = "Compare(Reg(A) ZP(128 0)) ";
const std::string kCmp81 = "Compare(Reg(A) ZP(129 0)) ";
const std::string kRet = "Return(false false false false) ";
const std::string kLda = "Mov(ZP(128 0) Reg(A) false) ";
const std::string kZero = "Compare(Reg(A) Imm(0)) ";

std::string label(const char* name) { return std::string("Label(\"") + name + "\") "; }
std::string branch(const char* cond, const char* target) {
  return std::string("Branch(") + cond + " \"" + target + "\") ";
}

}  // namespace

TEST_CASE("redundant_compare drops a compare an identical one already made") {
  SUBCASE("the only branch into the label follows the first compare") {
    // CMP M; BCS L; RTS; L: CMP M; BNE ..., so the second CMP goes.
    const std::string head = kCmp80 + branch("CS", "L") + kRet + label("L");
    const std::string tail = branch("NE", "M") + kRet + label("M") + kRet;
    CHECK(run(head + kCmp80 + tail) == expect(head + tail));
  }
  SUBCASE("falling through branches after the first compare") {
    // CMP M; BCC L1; BNE L2; CMP M. Falling through the branches
    // changes nothing, so the second CMP goes.
    const std::string head = kCmp80 + branch("CC", "L1") + branch("NE", "L2");
    const std::string tail =
        branch("EQ", "L1") + kRet + label("L1") + kRet + label("L2") + kRet;
    CHECK(run(head + kCmp80 + tail) == expect(head + tail));
  }
  SUBCASE("the label is reached by the second of two branches") {
    // CMP M; BCC L1; BCS L; ... L: CMP M. The second CMP goes, since
    // the run of branches after the first compare reaches L.
    const std::string head =
        kCmp80 + branch("CC", "L1") + branch("CS", "L") + kRet + label("L");
    const std::string tail = branch("NE", "L1") + kRet + label("L1") + kRet;
    CHECK(run(head + kCmp80 + tail) == expect(head + tail));
  }
}

TEST_CASE("redundant_compare keeps a compare with another way in") {
  SUBCASE("after the branch of another compare") {
    const std::string text = kCmp80 + branch("CC", "L1") + kCmp81 + kRet + label("L1") + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a fall-through into the label") {
    // The label is also reached by falling through, where the flags may
    // differ.
    const std::string text = kCmp80 + branch("CS", "L") + "Mov(Imm(1) Reg(A) false) " +
                             label("L") + kCmp80 + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("a second branch to the label") {
    const std::string text = kCmp80 + branch("CS", "L") + kCmp81 + branch("EQ", "L") + kRet +
                             label("L") + kCmp80 + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("another operand") {
    const std::string text = kCmp80 + branch("CS", "L") + kRet + label("L") + kCmp81 + kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_compare drops a compare with zero after the register's write") {
  // `CMP #$00` after the instruction that set N and Z from the same
  // register, when C is dead.
  SUBCASE("after a load") {
    const std::string tail = branch("NE", "L") + kRet + label("L") + kRet;
    CHECK(run(kLda + kZero + tail) == expect(kLda + tail));
  }
  SUBCASE("with a store between") {
    const std::string sta = "Mov(Reg(A) ZP(129 0) false) ";
    const std::string tail = branch("NE", "L") + kRet + label("L") + kRet;
    CHECK(run(kLda + sta + kZero + tail) == expect(kLda + sta + tail));
  }
  SUBCASE("kept when C is read") {
    const std::string text = kLda + kZero + branch("CS", "L") + kRet + label("L") + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept after a store with a Y setup") {
    // `STA (FP),Y` loads Y first, which sets N and Z from Y.
    const std::string text = kLda + "Mov(Reg(A) Frame(3) false) " + kZero + branch("NE", "L") +
                             kRet + label("L") + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept after a store of Y through (zp),Y") {
    // `TYA; STA ($90),Y` sets N and Z from Y.
    const std::string text = "Mov(ZP(128 0) Reg(X) false) Mov(Reg(Y) IndirectZpY(144) false) " +
                             std::string("Compare(Reg(X) Imm(0)) ") + branch("NE", "L") + kRet +
                             label("L") + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept after a store of X through (zp),Y") {
    // `TXA; STA ($90),Y` sets N and Z from X.
    const std::string text = "Mov(ZP(128 0) Reg(Y) false) Mov(Reg(X) IndirectZpY(144) false) " +
                             std::string("Compare(Reg(Y) Imm(0)) ") + branch("NE", "L") + kRet +
                             label("L") + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept after a store of X to a frame slot") {
    // `TXA; LDY #3; STA (FP),Y` sets N and Z from X, then from Y.
    const std::string text = "Mov(ZP(128 0) Reg(Y) false) Mov(Reg(X) Frame(3) false) " +
                             std::string("Compare(Reg(Y) Imm(0)) ") + branch("NE", "L") + kRet +
                             label("L") + kRet;
    CHECK(run(text) == expect(text));
  }
  SUBCASE("after a store of A through (zp),Y") {
    const std::string sta = "Mov(Reg(A) IndirectZpY(144) false) ";
    const std::string tail = branch("NE", "L") + kRet + label("L") + kRet;
    CHECK(run(kLda + sta + kZero + tail) == expect(kLda + sta + tail));
  }
  SUBCASE("after a move of A to itself") {
    // `Mov(A, A)` emits nothing.
    const std::string self = "Mov(Reg(A) Reg(A) false) ";
    const std::string tail = branch("NE", "L") + kRet + label("L") + kRet;
    CHECK(run(kLda + self + kZero + tail) == expect(kLda + self + tail));
  }
  SUBCASE("kept after a label") {
    const std::string text = kLda + label("M") + kZero + branch("NE", "L") + kRet + label("L") +
                             "Jump(\"M\" []) ";
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_compare drops the test of a join whose every way in set the flags") {
  // An `ORA #$00` after a label, where every way in set N and Z from A,
  // as `equal = a == b; if (!equal) ...` leaves it: `LDA #$00; BEQ end;
  // LDA #$01; end: STA equal; ORA #$00`.
  const std::string ora0 = "Or(Imm(0) Reg(A)) ";
  auto join = [&](const std::string& first, bool with_ora) {
    return first + branch("EQ", "end") + "Mov(Imm(1) Reg(A) false) " + label("end") +
           "Mov(Reg(A) ZP(129 0) false) " + (with_ora ? ora0 : "") + branch("NE", "L") + kRet +
           label("L") + kRet;
  };
  SUBCASE("every way in set the flags") {
    const std::string first = "Mov(Imm(0) Reg(A) false) ";
    CHECK(run(join(first, true)) == expect(join(first, false)));
  }
  SUBCASE("kept when a way in set them otherwise") {
    // The branch to `end` follows a call, whose flags aren't A's.
    const std::string text = join("Call(\"g\" [] [] None) ", true);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept at a jump table's target") {
    const std::string text = kLda + "JumpTable(\"t\" \"Y\" 0 [\"end\"] None) " + label("end") + ora0 +
                             branch("NE", "L") + kRet + label("L") + kRet;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_compare takes the carry of an add for a compare with its operand") {
  // `CMP m` after `LDA m; CLC; ADC x` sets C opposite to the add's
  // carry, so a branch on C takes the opposite condition without it.
  // That's `if (new_lo < lo)` after `new_lo = lo + offset` in Zork's
  // `branch_to_offset`.
  auto instrs = [](const std::string& store, const std::string& tail, bool folded) {
    std::string text = "Mov(ZP(138 0) Reg(A) false) ClearCarry Add(ZP(145 0) Reg(A)) Mov(Reg(A) " +
                       store + " false) ";
    text += folded ? branch("CC", ".l") : "Compare(Reg(A) ZP(138 0)) " + branch("CS", ".l");
    return text + "Inc(ZP(146 0)) " + label(".l") + tail + kRet;
  };
  SUBCASE("the compare goes and the branch flips") {
    CHECK(run(instrs("ZP(144 0)", "", false)) == expect(instrs("ZP(144 0)", "", true)));
  }
  SUBCASE("kept when the store writes m") {
    const std::string text = instrs("ZP(138 0)", "", false);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept when Z is read after") {
    const std::string text = instrs("ZP(144 0)", branch("EQ", ".m") + label(".m"), false);
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_compare takes the borrow of a subtraction for a compare of its operands") {
  // `left = hp - damage; hp_lo = left; hp_hi = left >> 8; if (damage <=
  // hp)`, with hp parked in ZP 130 and 131 and damage in ZP 132.
  auto instrs = [](const std::string& between, const std::string& tail, bool folded) {
    std::string text =
        "Mov(ZP(140 0) Reg(A) false) Mov(Reg(A) ZP(131 0) false) Mov(ZP(141 0) Reg(A) false) "
        "Mov(Reg(A) ZP(130 0) false) SetCarry Sub(ZP(132 0) Reg(A)) Mov(Reg(A) ZP(133 0) false) "
        "Mov(ZP(131 0) Reg(A) false) Sub(Imm(0) Reg(A)) Mov(Reg(A) ZP(134 0) false) "
        "Mov(ZP(133 0) Reg(A) false) Mov(Reg(A) ZP(141 0) false) Mov(ZP(134 0) Reg(A) false) "
        "Mov(Reg(A) ZP(140 0) false) " +
        between;
    if (!folded) {
      text += "Mov(ZP(130 0) Reg(A) false) Compare(Reg(A) ZP(132 0)) Mov(ZP(131 0) Reg(A) false) "
              "Sub(Imm(0) Reg(A)) ";
    }
    return text + branch("CC", ".l") + "Inc(ZP(146 0)) " + label(".l") + tail + kRet;
  };
  SUBCASE("the compare goes") {
    CHECK(run(instrs("", "", false)) == expect(instrs("", "", true)));
  }
  SUBCASE("kept when a store between writes y") {
    const std::string text = instrs("Mov(Reg(A) ZP(132 0) false) ", "", false);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept when a store between writes the slot that names x") {
    const std::string text = instrs("Mov(Reg(A) ZP(130 0) false) ", "", false);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept when something between isn't a move") {
    const std::string text = instrs("Inc(ZP(150 0)) ", "", false);
    CHECK(run(text) == expect(text));
  }
  SUBCASE("kept when A is read after the branch") {
    const std::string text = instrs("", "Mov(Reg(A) ZP(150 0) false) ", false);
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_compare sends a branch on a known sign past the test of it") {
  // `clamp_vel`: `if (v > 8) return 8; if (v < -8) return -8; return v;`
  // with v in A. v is negative where the `BMI` is taken and nonnegative
  // where the `BCC` is taken, so the outcome of the `ORA; BPL` at `.e0` is
  // known on each path.
  const std::string head = "Or(Imm(0) Reg(A)) " + branch("MI", ".e0") + "Compare(Reg(A) Imm(9)) ";
  const std::string ret8 = "Mov(Imm(8) Reg(A) false) " + kRet;
  const std::string test = "Or(Imm(0) Reg(A)) " + branch("PL", ".e1");
  const std::string rest = "Compare(Reg(A) Imm(248)) " + branch("CS", ".e1") +
                           "Mov(Imm(248) Reg(A) false) " + kRet + label(".e1") +
                           "Mov(Reg(A) Reg(X) false) " + kRet;
  SUBCASE("each branch goes on") {
    const std::string text = head + branch("CC", ".e0") + ret8 + label(".e0") + test + rest;
    // One branch moves per call. The `BMI` goes first, to a label made
    // after the test, and then the `BCC` to `.e1`.
    const std::string moved = "Or(Imm(0) Reg(A)) " + branch("MI", ".e0_sign") +
                              "Compare(Reg(A) Imm(9)) ";
    const std::string first =
        moved + branch("CC", ".e0") + ret8 + label(".e0") + test + label(".e0_sign") + rest;
    CHECK(run(text) == expect(first));
    CHECK(run(first) == expect(moved + branch("CC", ".e1") + ret8 + label(".e0") + test +
                               label(".e0_sign") + rest));
  }
  SUBCASE("kept when Z is read where the BCC would land") {
    // After `CMP #9` Z isn't set from A, and the `BEQ` at `.e1` reads it.
    const std::string tail = "Compare(Reg(A) Imm(248)) " + branch("CS", ".e1") +
                             "Mov(Imm(248) Reg(A) false) " + kRet + label(".e1") +
                             branch("EQ", ".e2") + label(".e2") + kRet;
    const std::string text = "Or(Imm(0) Reg(A)) " + branch("MI", ".e0_sign") +
                             "Compare(Reg(A) Imm(9)) " + branch("CC", ".e0") + ret8 + label(".e0") +
                             test + label(".e0_sign") + tail;
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_compare takes the borrow of a subtraction past stores that miss its operands") {
  auto instrs = [](const std::string& between, bool folded) {
    std::string text = R"(Mov(Data("x" 0) Reg(A) false) SetCarry Sub(Data("y" 0) Reg(A)) )"
                       "Mov(Reg(A) ZP(133 0) false) " +
                       between;
    if (!folded) {
      text += R"(Mov(Data("x" 0) Reg(A) false) Compare(Reg(A) Data("y" 0)) )";
    }
    return text + branch("CC", ".l") + "Inc(ZP(146 0)) " + label(".l") + kRet;
  };
  SUBCASE("the compare goes") {
    CHECK(run(instrs("", false)) == expect(instrs("", true)));
  }
  SUBCASE("kept when a store through a pointer may write x") {
    const std::string text = instrs("Mov(Reg(A) IndirectZpY(144) false) ", false);
    CHECK(run(text) == expect(text));
  }
}

TEST_CASE("redundant_compare keeps a compare of a subtraction's operands in the other order") {
  // The compare of `y` with `x` after `x - y` sets C from `y - x`.
  const std::string text =
      "Mov(ZP(141 0) Reg(A) false) SetCarry Sub(ZP(132 0) Reg(A)) Mov(Reg(A) ZP(133 0) false) "
      "Mov(ZP(132 0) Reg(A) false) Compare(Reg(A) ZP(141 0)) " +
      branch("CC", ".l") + "Inc(ZP(146 0)) " + label(".l") + kRet;
  CHECK(run(text) == expect(text));
}

TEST_CASE("redundant_compare's label_refs counts the branches, jumps, and label operands") {
  namespace ir = c6502::asm_ast;
  const std::vector<ir::Type_instruction> instrs = {
      ir::Branch{.cond = ir::NE{}, .target = ".a"},
      ir::Jump{.target = ".a", .reg_args = {}},
      ir::Mov{.src = ir::ImmLabelLow{.name = ".b", .offset = 0},
              .dst = ir::Reg{.reg = ir::A{}},
              .is_volatile = false},
      ir::DecimalArith{.subtract = false,
                       .left = {ir::ZP{.address = 128, .offset = 0}},
                       .right = {ir::ImmLabelHigh{.name = ".c", .offset = 0}},
                       .dst = {ir::ZP{.address = 130, .offset = 0}}},
      ir::Label{.name = ".a"},
  };
  const auto refs = c6502::passes::redundant_compare::label_refs(instrs);
  REQUIRE(refs.get(".a") != nullptr);
  CHECK(*refs.get(".a") == std::vector<long>{0, 1});
  REQUIRE(refs.get(".b") != nullptr);
  CHECK(*refs.get(".b") == std::vector<long>{-1});
  REQUIRE(refs.get(".c") != nullptr);
  CHECK(*refs.get(".c") == std::vector<long>{-1});
  CHECK(refs.get(".d") == nullptr);
  CHECK(refs.table_targets.empty());
}
