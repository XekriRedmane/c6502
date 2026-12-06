// Tests the identity folds of constant folding. A Binary of a variable
// and the constant that leaves it unchanged becomes a Copy of the
// variable when the variable is an integer or pointer as wide as the
// result.
#include <string>

#include "asdl/runtime.h"
#include "doctest.h"
#include "passes/optimization/constant_folding.h"

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using c6502::passes::LocalAttr;
using c6502::passes::Symbol;
using c6502::passes::SymbolTable;
using c6502::passes::constant_folding::fold;
using c6502::passes::constant_folding::FoldOutcome;

Symbol local(c99::Type_data_type t) { return Symbol{.type = std::move(t), .attrs = LocalAttr{}}; }

c99::Type_data_type pointer_to(c99::Type_data_type t) {
  return c99::Pointer{.referenced_type = std::move(t)};
}

// Returns the dump of what constant folding makes of `instr`, or
// "unchanged".
std::string folded(const std::string& instr, const SymbolTable& symbols) {
  const auto r = fold(c6502::asdl::load<ir::Type_instruction>(instr + "\n"), &symbols);
  if (r.outcome != FoldOutcome::kReplaced) {
    return "unchanged";
  }
  return c6502::asdl::dump(*r.instr);
}

SymbolTable ints() {
  return {{"x", local(c99::Int{})},   {"y", local(c99::Int{})},  {"u", local(c99::UInt{})},
          {"c", local(c99::UChar{})}, {"d", local(c99::UChar{})}, {"s", local(c99::SChar{})},
          {"l", local(c99::Long{})},  {"m", local(c99::Long{})},  {"f", local(c99::Float{})},
          {"g", local(c99::Float{})}};
}

}  // namespace

TEST_CASE("constant_fold: x + 0, 0 + x, and x - 0 are x") {
  const SymbolTable s = ints();
  CHECK(folded("Binary(Add Var(\"x\") Constant(ConstInt(0)) Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(Add Constant(ConstInt(0)) Var(\"x\") Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(Subtract Var(\"x\") Constant(ConstInt(0)) Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(Add Var(\"c\") Constant(ConstUChar(0)) Var(\"d\"))", s) ==
        "Copy(Var(\"c\") Var(\"d\"))\n");
  CHECK(folded("Binary(Add Var(\"l\") Constant(ConstLong(0)) Var(\"m\"))", s) ==
        "Copy(Var(\"l\") Var(\"m\"))\n");
}

TEST_CASE("constant_fold: 0 - x is a negation and stays") {
  CHECK(folded("Binary(Subtract Constant(ConstInt(0)) Var(\"x\") Var(\"y\"))", ints()) ==
        "unchanged");
}

TEST_CASE("constant_fold: x | 0, x ^ 0, and x & all-ones are x") {
  const SymbolTable s = ints();
  CHECK(folded("Binary(BitwiseOr Constant(ConstInt(0)) Var(\"x\") Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(BitwiseXor Var(\"x\") Constant(ConstInt(0)) Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(BitwiseAnd Var(\"x\") Constant(ConstInt(-1)) Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(BitwiseAnd Constant(ConstUInt(65535)) Var(\"x\") Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(BitwiseAnd Var(\"c\") Constant(ConstUChar(255)) Var(\"d\"))", s) ==
        "Copy(Var(\"c\") Var(\"d\"))\n");
}

TEST_CASE("constant_fold: x & a mask narrower than x or short of all-ones stays") {
  const SymbolTable s = ints();
  // 255 clears the high byte of an int.
  CHECK(folded("Binary(BitwiseAnd Var(\"x\") Constant(ConstInt(255)) Var(\"y\"))", s) ==
        "unchanged");
  // A byte all-ones constant against an int is widened before the AND.
  CHECK(folded("Binary(BitwiseAnd Var(\"x\") Constant(ConstUChar(255)) Var(\"y\"))", s) ==
        "unchanged");
}

TEST_CASE("constant_fold: x * 1, 1 * x, x / 1, x << 0, and x >> 0 are x") {
  const SymbolTable s = ints();
  CHECK(folded("Binary(Multiply Var(\"x\") Constant(ConstInt(1)) Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(Multiply Constant(ConstInt(1)) Var(\"x\") Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(Divide Var(\"x\") Constant(ConstInt(1)) Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(LeftShift Var(\"x\") Constant(ConstUChar(0)) Var(\"y\"))", s) ==
        "Copy(Var(\"x\") Var(\"y\"))\n");
  CHECK(folded("Binary(RightShift Var(\"s\") Constant(ConstInt(0)) Var(\"s\"))", s) ==
        "Copy(Var(\"s\") Var(\"s\"))\n");
}

TEST_CASE("constant_fold: 1 / x, 0 << x, and 0 >> x stay") {
  const SymbolTable s = ints();
  CHECK(folded("Binary(Divide Constant(ConstInt(1)) Var(\"x\") Var(\"y\"))", s) == "unchanged");
  CHECK(folded("Binary(LeftShift Constant(ConstInt(0)) Var(\"x\") Var(\"y\"))", s) ==
        "unchanged");
  CHECK(folded("Binary(RightShift Constant(ConstInt(0)) Var(\"x\") Var(\"y\"))", s) ==
        "unchanged");
}

TEST_CASE("constant_fold: an identity whose result is wider or narrower than x stays") {
  const SymbolTable s = ints();
  CHECK(folded("Binary(Add Var(\"c\") Constant(ConstInt(0)) Var(\"x\"))", s) == "unchanged");
  CHECK(folded("Binary(Add Var(\"x\") Constant(ConstInt(0)) Var(\"c\"))", s) == "unchanged");
  CHECK(folded("Binary(Multiply Var(\"l\") Constant(ConstLong(1)) Var(\"x\"))", s) ==
        "unchanged");
}

TEST_CASE("constant_fold: an identity that changes signedness at one width is a Copy") {
  CHECK(folded("Binary(Add Var(\"x\") Constant(ConstInt(0)) Var(\"u\"))", ints()) ==
        "Copy(Var(\"x\") Var(\"u\"))\n");
}

TEST_CASE("constant_fold: p + 0 and 0 + p are p, whatever p points to") {
  SymbolTable s{{"p", local(pointer_to(c99::Long{}))},
                {"q", local(pointer_to(c99::Long{}))},
                {"b", local(pointer_to(c99::UChar{}))}};
  CHECK(folded("Binary(Add Var(\"p\") Constant(ConstInt(0)) Var(\"q\"))", s) ==
        "Copy(Var(\"p\") Var(\"q\"))\n");
  CHECK(folded("Binary(Add Constant(ConstInt(0)) Var(\"p\") Var(\"b\"))", s) ==
        "Copy(Var(\"p\") Var(\"b\"))\n");
  CHECK(folded("Binary(Add Var(\"p\") Constant(ConstInt(1)) Var(\"q\"))", s) == "unchanged");
}

TEST_CASE("constant_fold: a float identity stays, since -0.0 + 0.0 is +0.0") {
  CHECK(folded("Binary(Add Var(\"f\") Constant(ConstFloat(0)) Var(\"g\"))", ints()) ==
        "unchanged");
}

TEST_CASE("constant_fold: an identity needs the symbol table") {
  const auto r = fold(c6502::asdl::load<ir::Type_instruction>(
                          "Binary(Add Var(\"x\") Constant(ConstInt(0)) Var(\"y\"))\n"),
                      nullptr);
  CHECK(r.outcome == FoldOutcome::kUnchanged);
}
