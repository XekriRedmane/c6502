// Tests of the IR checks (src/passes/ir_check.h). Each case is in
// ir_check_cases.h, with the message the check gives for its input. The
// cases of the asm2 regions are those of the packed BCD builtins and of
// `decimal_region_problems`.
#include <optional>
#include <ostream>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asdl/runtime.h"
#include "asm2_ast.h"
#include "asm_ast.h"
#include "c99_ast.h"
#include "doctest.h"
#include "errors.h"
#include "ir_check_cases.h"
#include "passes/decimal_arith.h"
#include "passes/ir_check.h"
#include "tac_ast.h"

namespace asdl = c6502::asdl;
namespace cases = c6502::testing::ir_check_cases;
namespace ir_check = c6502::passes::ir_check;
using c6502::InternalError;

namespace {

// Returns the message of the `InternalError` that `check` throws, or ""
// when it throws nothing.
template <class F>
std::string message_of(F&& check) {
  try {
    check();
  } catch (const InternalError& e) {
    return e.what();
  }
  return "";
}

c6502::passes::SymbolTable symbols_of(const cases::Names& names) {
  c6502::passes::SymbolTable out;
  for (const std::string_view n : names) {
    out.insert_or_assign(std::string(n), c6502::passes::Symbol{.type = c6502::c99_ast::Int{},
                                                                .attrs = c6502::passes::LocalAttr{}});
  }
  return out;
}

c6502::passes::NameSet names_of(const cases::Names& names) {
  c6502::passes::NameSet out;
  for (const std::string_view n : names) {
    out.emplace(n);
  }
  return out;
}

}  // namespace

TEST_CASE("the TAC checks give Python's messages") {
  for (const auto& c : cases::tac_cases()) {
    CAPTURE(c.name);
    for (const auto& check : c.checks) {
      const auto fn = std::get<c6502::tac_ast::Function>(
          asdl::load<c6502::tac_ast::Type_top_level>(check.fn));
      std::optional<c6502::passes::SymbolTable> symbols;
      if (check.symbols) symbols = symbols_of(*check.symbols);
      std::optional<c6502::passes::NameSet> ssa;
      if (check.ssa) ssa = names_of(*check.ssa);
      const ir_check::Enabled on(check.on);
      CHECK(message_of([&] {
              ir_check::check_tac(fn, "test", symbols ? &*symbols : nullptr,
                                  ssa ? &*ssa : nullptr);
            }) == check.message);
    }
  }
}

TEST_CASE("the asm checks give Python's messages") {
  const ir_check::Enabled on(true);
  for (const auto& c : cases::asm_cases()) {
    CAPTURE(c.name);
    for (const auto& check : c.checks) {
      const auto prog = asdl::load<c6502::asm_ast::Program>(check.prog);
      CHECK(message_of([&] { ir_check::check_asm(prog, "test", check.pseudos, check.phis); }) ==
            check.message);
    }
  }
}

TEST_CASE("the decimal regions' problems are Python's") {
  for (const auto& c : cases::region_cases()) {
    CAPTURE(c.name);
    for (const auto& check : c.checks) {
      const auto fn = std::get<c6502::asm2_ast::Function>(
          asdl::load<c6502::asm2_ast::Type_top_level>(check.instrs));
      std::string got;
      for (const auto& p : ir_check::decimal_region_problems(fn.instructions)) {
        if (!got.empty()) got += "; ";
        got += p;
      }
      CHECK(got == check.problems);
    }
  }
}

TEST_CASE("the asm2 checks give Python's messages") {
  const ir_check::Enabled on(true);
  for (const auto& c : cases::asm2_cases()) {
    CAPTURE(c.name);
    for (const auto& check : c.checks) {
      const auto prog = asdl::load<c6502::asm2_ast::Program>(check.prog);
      CHECK(message_of([&] { ir_check::check_asm2(prog, "test"); }) == check.message);
    }
  }
}

TEST_CASE("the checks are off unless enabled, and Enabled restores them") {
  const auto prog = asdl::load<c6502::asm_ast::Program>(
      "Program([Function(\"f\" true [] [Branch(EQ \".x\")])])");
  CHECK_FALSE(ir_check::enabled());
  CHECK(message_of([&] { ir_check::check_asm(prog, "test"); }).empty());
  {
    const ir_check::Enabled on(true);
    CHECK(ir_check::enabled());
    {
      const ir_check::Enabled off(false);
      CHECK(message_of([&] { ir_check::check_asm(prog, "test"); }).empty());
    }
    CHECK(message_of([&] { ir_check::check_asm(prog, "test"); }) ==
          "after test, function 'f': branch to missing label .x");
  }
  CHECK_FALSE(ir_check::enabled());
}

TEST_CASE("form_problems names each operand the chain can't take") {
  const auto instr = std::get<c6502::asm_ast::DecimalArith>(
      asdl::load<c6502::asm_ast::Type_instruction>(
          "DecimalArith(false [Reg(A)] [IndirectY] [ImmLabelLow(\"t\" 0)])"));
  CHECK(c6502::passes::decimal_arith::form_problems(instr) ==
        std::vector<std::string>{"DecimalArith reads Reg", "DecimalArith reads IndirectY",
                                 "DecimalArith writes ImmLabelLow"});
}

TEST_CASE("ir_check: a read of an automatic integer at a variable index starts inside it") {
  namespace c99 = c6502::c99_ast;
  using c6502::passes::LocalAttr;
  using c6502::passes::Symbol;
  c6502::passes::SymbolTable symbols;
  symbols.insert_or_assign("x", Symbol{.type = c99::ULong{}, .attrs = LocalAttr{}});
  symbols.insert_or_assign("i", Symbol{.type = c99::UChar{}, .attrs = LocalAttr{}});
  symbols.insert_or_assign("d", Symbol{.type = c99::UChar{}, .attrs = LocalAttr{}});
  symbols.insert_or_assign("w", Symbol{.type = c99::UInt{}, .attrs = LocalAttr{}});
  const auto check = [&](const std::string& load) {
    const auto fn = std::get<c6502::tac_ast::Function>(asdl::load<c6502::tac_ast::Type_top_level>(
        "Function(\"f\" true [\"x\" \"i\"] [" + load + " Ret(Var(\"d\"))])"));
    return message_of([&] { ir_check::check_tac(fn, "test", &symbols); });
  };
  const ir_check::Enabled on(true);
  CHECK(check("IndexedLoad(\"x\" Var(\"i\") Var(\"d\") false 0 0)").empty());
  CHECK(check("IndexedLoad(\"x\" Var(\"i\") Var(\"d\") false 3 0)").empty());
  CHECK(check("IndexedLoad(\"x\" Constant(ConstUChar(0)) Var(\"w\") false -1 0)").empty());
  const std::string bad =
      "after test, function 'f': a read of the automatic object x at a variable index and offset ";
  const std::string rest = " that isn't one byte of an integer of 2 to 8 bytes inside it";
  CHECK(check("IndexedLoad(\"x\" Var(\"i\") Var(\"d\") false -1 0)") == bad + "-1" + rest);
  CHECK(check("IndexedLoad(\"x\" Var(\"i\") Var(\"d\") false 4 0)") == bad + "4" + rest);
  CHECK(check("IndexedLoad(\"x\" Var(\"i\") Var(\"w\") false 0 0)") == bad + "0" + rest);
  CHECK(check("IndexedSymbolStore(\"x\" Var(\"i\") Var(\"d\") false 0)") ==
        "after test, function 'f': a store to the automatic object x at a variable index");
}

TEST_CASE("ir_check: a function allocates its aligned area once, at its entry") {
  const auto check = [](const std::string& body) {
    const auto fn = std::get<c6502::tac_ast::Function>(asdl::load<c6502::tac_ast::Type_top_level>(
        "Function(\"f\" true [] [" + body + "])"));
    return message_of([&] { ir_check::check_tac(fn, "test"); });
  };
  const ir_check::Enabled on(true);
  const std::string save = "SaveStackPointer(Var(\"s\")) ";
  const std::string allocate = "AllocateAligned(40 16 Var(\"p\")) ";
  const std::string restore = "RestoreStackPointer(Var(\"s\")) Ret(None)";
  const std::string head = "after test, function 'f': ";
  CHECK(check(save + allocate + restore).empty());
  CHECK(check(save + allocate + "Label(\"top\") Jump(\"top\") " + restore).empty());
  // A pass can leave out the restores that no return reaches, and the
  // save with them.
  CHECK(check(allocate + "Label(\"top\") Jump(\"top\")").empty());
  CHECK(check(save + allocate + allocate + restore) == head + "more than one AllocateAligned");
  CHECK(check("Label(\"top\") " + save + allocate + "Jump(\"top\") " + restore) ==
        head + "a jump to top runs the AllocateAligned again");
  CHECK(check("Jump(\"in\") Label(\"in\") " + save + allocate + restore) ==
        head + "Jump before the AllocateAligned; a jump to in runs the AllocateAligned again");
  CHECK(check(allocate + save + restore) ==
        head + "RestoreStackPointer without a SaveStackPointer before the AllocateAligned");
  CHECK(check(save + restore) == head + "RestoreStackPointer without an AllocateAligned");
}

TEST_CASE("ir_check: test_element_rmw.py::TestCheckIr::test_element_indexed_by_y_rejected") {
  // `INC tab,Y` has no 6502 addressing mode.
  const auto prog = asdl::load<c6502::asm_ast::Program>(
      "Program([Function(\"f\" true [] [Inc(IndexedData(\"tab\" 0 Y)) "
      "Return(false false false false)])])");
  const ir_check::Enabled on(true);
  CHECK(message_of([&] { ir_check::check_asm(prog, "a test"); }) ==
        "after a test, function 'f': Inc of IndexedData(name='tab', offset=0, index=Y()), "
        "which has no 6502 addressing mode (only abs,X)");
}
