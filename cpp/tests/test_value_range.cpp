// Tests of `value_range::max_value`
// (src/passes/optimization/value_range.h). Each function starts with a
// prologue that widens the bytes `b` and `c` to `ze` and `zc` and the
// signed byte `s` to `se`, and every name the tests use is an SSA name.
#include <optional>
#include <string>

#include "asdl/runtime.h"
#include "doctest.h"
#include "passes/optimization/framework.h"
#include "passes/optimization/value_range.h"

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using namespace ::c6502::passes;

Symbol local(c99::Type_data_type t) { return Symbol{.type = std::move(t), .attrs = LocalAttr{}}; }

SymbolTable types() {
  return SymbolTable{{"b", local(c99::UChar{})}, {"c", local(c99::UChar{})},
                     {"s", local(c99::SChar{})}, {"ze", local(c99::Int{})},
                     {"zc", local(c99::Int{})},  {"se", local(c99::Int{})},
                     {"t", local(c99::Int{})},   {"u", local(c99::Int{})},
                     {"r", local(c99::Int{})},   {"w", local(c99::Int{})},
                     {"uw", local(c99::UInt{})}, {"ul", local(c99::ULong{})}};
}

ir::Function fn_of(const std::string& body) {
  return std::get<ir::Function>(c6502::asdl::load<ir::Type_top_level>(
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n"
      "  SignExtend(Var(\"s\") Var(\"se\"))\n" +
      body + "  Ret(Var(\"r\"))\n])\n"));
}

// Returns `max_value` of the variable `name` in `fn`.
std::optional<c6502::asdl::Int> bound(const ir::Function& fn, const char* name) {
  const SymbolTable symbols = types();
  NameSet ssa;
  for (const auto& [n, _] : symbols) {
    ssa.insert(n);
  }
  const auto def_idx = framework::build_def_idx(fn.instructions);
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    const auto it = def_idx.find(v.name);
    return it == def_idx.end() ? nullptr : &fn.instructions[it->second];
  };
  return value_range::max_value(ir::Var{.name = name}, def_of, &symbols, &ssa);
}

// Returns `range` of the variable `name` read by the instruction that
// defines it, with the guards of `fn`.
std::optional<value_range::Interval> guarded(const ir::Function& fn, const char* name) {
  const SymbolTable symbols = types();
  NameSet ssa;
  for (const auto& [n, _] : symbols) {
    ssa.insert(n);
  }
  const auto def_idx = framework::build_def_idx(fn.instructions);
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    const auto it = def_idx.find(v.name);
    return it == def_idx.end() ? nullptr : &fn.instructions[it->second];
  };
  const value_range::Guards guards(
      fn.instructions.size(), [&](std::size_t i) { return &fn.instructions[i]; }, &symbols, &ssa);
  const value_range::Site site{.guards = &guards, .at = def_idx.at(name)};
  return value_range::range(ir::Var{.name = name}, def_of, &symbols, &ssa, &site);
}

using Iv = value_range::Interval;

}  // namespace

TEST_CASE("value_range: TestValueRange::test_zero_extend_of_a_byte") {
  CHECK(bound(fn_of(""), "ze") == c6502::asdl::Int(255));
}

TEST_CASE("value_range: TestValueRange::test_sign_extend_of_a_signed_byte_is_unbounded") {
  CHECK_FALSE(bound(fn_of(""), "se").has_value());
}

TEST_CASE("value_range: TestValueRange::test_and_with_a_constant_bounds_a_signed_value") {
  const auto fn =
      fn_of("  Binary(BitwiseAnd Var(\"se\") Constant(ConstInt(3)) Var(\"t\"))\n");
  CHECK(bound(fn, "t") == c6502::asdl::Int(3));
}

TEST_CASE("value_range: TestValueRange::test_add_and_shift") {
  const auto fn = fn_of(
      "  Binary(RightShift Var(\"ze\") Constant(ConstInt(5)) Var(\"t\"))\n"
      "  Binary(Add Var(\"t\") Constant(ConstInt(1)) Var(\"u\"))\n");
  CHECK(bound(fn, "t") == c6502::asdl::Int(7));
  CHECK(bound(fn, "u") == c6502::asdl::Int(8));
}

TEST_CASE("value_range: TestValueRange::test_add_that_may_wrap_is_unbounded") {
  const auto fn = fn_of("  Binary(Add Var(\"ze\") Constant(ConstInt(32700)) Var(\"t\"))\n");
  CHECK_FALSE(bound(fn, "t").has_value());
}

TEST_CASE("value_range: TestValueRange::test_unsigned_type_bounds_any_value") {
  CHECK(bound(fn_of(""), "uw") == c6502::asdl::Int(0xFFFF));
  CHECK_FALSE(bound(fn_of(""), "w").has_value());
}

// A signed constant holds its bit pattern, so ConstInt(65535) is -1.
// When int_const returned the pattern, max_value bounded `-1 >> b` by
// 65535 and `ze / -1` by 0.
TEST_CASE("value_range: a negative constant is unbounded") {
  const auto fn = fn_of(
      "  Binary(RightShift Constant(ConstInt(65535)) Var(\"b\") Var(\"t\"))\n"
      "  Binary(Divide Var(\"ze\") Constant(ConstInt(65535)) Var(\"u\"))\n");
  CHECK_FALSE(bound(fn, "t").has_value());
  CHECK_FALSE(bound(fn, "u").has_value());
}

// `(unsigned long)v1` for a `signed char v1`, from golden/fuzz/exprs57.c.
// A negative `v1` extends to a value near 0xFFFFFFFF, so the range of
// `s`, -128 to 127, would fold the compare of the result with
// 0xFFFFFF81 as never equal.
TEST_CASE("value_range: a sign extend into an unsigned type is bounded by the type") {
  const auto fn = fn_of("  SignExtend(Var(\"s\") Var(\"ul\"))\n");
  CHECK(guarded(fn, "ul") == Iv{0, 0xFFFFFFFF});
}

// `if (b < 'B' || b >= 'Q') return; ... b - 'A'`, the shape of
// buy_weapon in examples/ultima1/twn_buy.c, where the high byte of the
// difference is 0.
TEST_CASE("value_range: the jumps before a block bound a difference from below") {
  const auto fn = fn_of(
      "  JumpIfCmp(LessThan Var(\"b\") Constant(ConstUChar(66)) \"out\")\n"
      "  JumpIfCmp(GreaterOrEqual Var(\"b\") Constant(ConstUChar(81)) \"out\")\n"
      "  Binary(Subtract Var(\"ze\") Constant(ConstInt(65)) Var(\"t\"))\n"
      "  Label(\"out\")\n");
  CHECK_FALSE(bound(fn, "t").has_value());
  CHECK(guarded(fn, "t") == Iv{1, 15});
}

TEST_CASE("value_range: a jump taken bounds its target") {
  const auto fn = fn_of(
      "  JumpIfCmp(GreaterThan Var(\"b\") Constant(ConstUChar(47)) \"in\")\n"
      "  Jump(\"out\")\n"
      "  Label(\"in\")\n"
      "  Binary(Subtract Var(\"ze\") Constant(ConstInt(48)) Var(\"t\"))\n"
      "  Label(\"out\")\n");
  CHECK(guarded(fn, "t") == Iv{0, 207});
}

TEST_CASE("value_range: a block reached another way takes no bound from the jump") {
  const auto fn = fn_of(
      "  JumpIfCmp(LessThan Var(\"b\") Constant(ConstUChar(66)) \"mid\")\n"
      "  Label(\"mid\")\n"
      "  Binary(Subtract Var(\"ze\") Constant(ConstInt(65)) Var(\"t\"))\n");
  CHECK(guarded(fn, "t") == Iv{-65, 190});
}

// The test is of the wide `se`, and the bound reaches the byte `s` it
// extends, which a second extend then reads.
TEST_CASE("value_range: a jump on a compare's result bounds the source of an extend") {
  const auto fn = fn_of(
      "  Binary(GreaterOrEqual Var(\"se\") Constant(ConstInt(0)) Var(\"u\"))\n"
      "  JumpIfFalse(Var(\"u\") \"out\")\n"
      "  SignExtend(Var(\"s\") Var(\"t\"))\n"
      "  Label(\"out\")\n");
  CHECK_FALSE(bound(fn, "t").has_value());
  CHECK(guarded(fn, "t") == Iv{0, 127});
}

// `unsigned long ul = s; if (ul) ...`, reduced from YARPGen's seed 7233.
// A negative `s` extends to a value from 0xFFFFFF80 to 0xFFFFFFFF, which
// is nonzero, so the test bounds nothing of `s`.
TEST_CASE("value_range: a test of an unsigned sign extend doesn't bound its source") {
  const auto fn = fn_of(
      "  SignExtend(Var(\"s\") Var(\"ul\"))\n"
      "  JumpIfFalse(Var(\"ul\") \"out\")\n"
      "  SignExtend(Var(\"s\") Var(\"t\"))\n"
      "  Label(\"out\")\n");
  CHECK(guarded(fn, "t") == Iv{-128, 127});
}

// A Phi's argument may have been defined again by a later pass of a
// loop before the block is reached, so the block's bound on `b` doesn't
// carry into the Phi.
TEST_CASE("value_range: the jumps don't bound a Phi's arguments") {
  const auto fn = fn_of(
      "  JumpIfCmp(LessThan Var(\"b\") Constant(ConstUChar(66)) \"out\")\n"
      "  Phi(Var(\"t\") [PhiArg(\"x\" Var(\"ze\"))])\n"
      "  Binary(Subtract Var(\"ze\") Constant(ConstInt(65)) Var(\"u\"))\n"
      "  Label(\"out\")\n");
  CHECK(guarded(fn, "t") == Iv{0, 255});
  CHECK(guarded(fn, "u") == Iv{1, 190});
}

// An unsigned compare of a signed byte bounds it only where the signed
// and unsigned readings of its bits agree.
TEST_CASE("value_range: an unsigned test of a signed byte") {
  const auto low = fn_of(
      "  JumpIfCmp(GreaterOrEqual Var(\"s\") Constant(ConstUChar(100)) \"out\")\n"
      "  SignExtend(Var(\"s\") Var(\"t\"))\n"
      "  Label(\"out\")\n");
  CHECK(guarded(low, "t") == Iv{0, 99});
  const auto high = fn_of(
      "  JumpIfCmp(LessThan Var(\"s\") Constant(ConstUChar(100)) \"out\")\n"
      "  SignExtend(Var(\"s\") Var(\"t\"))\n"
      "  Label(\"out\")\n");
  CHECK(guarded(high, "t") == Iv{-128, 127});
}

// `max(19U, (unsigned int)s)`, from YARPGen's seed 300. A negative `s`
// extends to a value above 19 in `uw`, so the test `uw >= 19` doesn't
// bound `s` from below.
TEST_CASE("value_range: a test of a sign extend into an unsigned type doesn't bound its source") {
  const auto fn = fn_of(
      "  SignExtend(Var(\"s\") Var(\"uw\"))\n"
      "  JumpIfCmp(LessThan Var(\"uw\") Constant(ConstUInt(19)) \"out\")\n"
      "  SignExtend(Var(\"s\") Var(\"t\"))\n"
      "  Label(\"out\")\n");
  CHECK(guarded(fn, "t") == Iv{-128, 127});
}
