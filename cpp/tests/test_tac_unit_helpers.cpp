// Tests of helpers beside the TAC passes that no record kind covers:
// the inliner's size measure and the register effects of a call to a
// routine declared `preserves_x` or `preserves_y`.
#include <string>
#include <variant>

#include "asm_ast.h"
#include "c99_to_tac.h"
#include "doctest.h"
#include "passes/asm_liveness.h"
#include "passes/front_end.h"
#include "passes/optimization/inline_functions.h"

namespace {

namespace tac = c6502::tac_ast;
namespace asm_ir = c6502::asm_ast;

}  // namespace

TEST_CASE("inline_cost: test_inline_functions.py::TestRewrite::test_cost_counts_widths") {
  c6502::passes::FrontEndOptions options;
  options.preprocess = false;
  options.optimize = true;
  std::string err;
  auto front = c6502::passes::front_end(
      "static unsigned long add(unsigned long a, unsigned long b) {\n"
      "    return a + b;\n"
      "}\n"
      "static unsigned char addc(unsigned char a, unsigned char b) {\n"
      "    return a + b;\n"
      "}\n",
      options, err);
  const tac::Program prog =
      c6502::c99_to_tac::translate_program(front.prog, front.symbols, &front.types);
  const auto function = [&](const std::string& name) -> const tac::Function& {
    for (const auto& tl : prog.top_level) {
      if (const auto* fn = std::get_if<tac::Function>(&tl); fn && fn->name == name) {
        return *fn;
      }
    }
    FAIL("no function ", name);
    return std::get<tac::Function>(prog.top_level.at(0));
  };
  CHECK(c6502::passes::inline_cost(function("add"), front.symbols) == 4);
  // The byte add is promoted to `int`: two extends, an add, and a
  // truncate, each with a 2-byte operand.
  CHECK(c6502::passes::inline_cost(function("addc"), front.symbols) == 8);
}

// An address that becomes part of a load's or store's absolute operand
// (`LDA tiles+300`) isn't counted, so a byte read or written there
// counts 1.
TEST_CASE("inline_cost: an absolute address isn't counted") {
  namespace c99 = c6502::c99_ast;
  using c6502::passes::LocalAttr;
  using c6502::passes::StaticAttr;
  using c6502::passes::Symbol;
  c6502::passes::SymbolTable symbols;
  const c99::Type_data_type ptr = c99::Pointer{.referenced_type = c99::UChar{}};
  symbols.insert_or_assign("tiles", Symbol{.type = c99::UChar{}, .attrs = StaticAttr{}});
  symbols.insert_or_assign("t", Symbol{.type = c99::UChar{}, .attrs = LocalAttr{}});
  symbols.insert_or_assign("i", Symbol{.type = c99::UInt{}, .attrs = LocalAttr{}});
  for (const char* p : {"p", "q", "r"}) {
    symbols.insert_or_assign(p, Symbol{.type = ptr, .attrs = LocalAttr{}});
  }
  const tac::Type_val wide = tac::Constant{.const_ = tac::ConstUInt{.value = 0x12C}};
  const tac::Type_val t = tac::Var{.name = "t"};
  const tac::Type_val i = tac::Var{.name = "i"};
  const tac::Type_val p = tac::Var{.name = "p"};
  const tac::Type_val q = tac::Var{.name = "q"};
  const tac::Type_val r = tac::Var{.name = "r"};
  tac::Function fn{.name = "f"};
  fn.instructions = {
      tac::IndexedLoad{.name = "tiles", .index = wide, .dst = t},
      tac::IndexedSymbolStore{.name = "tiles", .index = wide, .src = t},
      tac::IndexedLoad{.name = "tiles", .index = i, .dst = t},
      tac::GetAddress{.operand = tac::Var{.name = "tiles"}, .dst = p},
      tac::Binary{.op = tac::Add{}, .src1 = p, .src2 = wide, .dst = q},
      tac::Load{.src_ptr = q, .dst = t},
      tac::Store{.src = t, .dst_ptr = q},
      tac::Ret{},
  };
  CHECK(c6502::passes::inline_cost(fn, symbols) == 1 + 1 + 2 + 1 + 1);
  // An address that's also read as a value costs its bytes.
  fn.instructions.insert(fn.instructions.end() - 1, tac::Copy{.src = q, .dst = r});
  CHECK(c6502::passes::inline_cost(fn, symbols) == 1 + 1 + 2 + 2 + 2 + 2 + 2 + 2);
}

TEST_CASE("preserves: test_preserves.py::TestCalls::test_call_carries_the_set") {
  const asm_ir::Type_instruction call = asm_ir::Call{.name = "f", .preserves = {"X", "Y"}};
  CHECK_FALSE(c6502::passes::kills_x(call));
  CHECK_FALSE(c6502::passes::kills_y(call));
}

TEST_CASE("preserves: test_preserves.py::TestCalls::test_plain_call_clobbers") {
  const asm_ir::Type_instruction call = asm_ir::Call{.name = "f"};
  CHECK(c6502::passes::kills_x(call));
  CHECK_FALSE(c6502::passes::call_preserves(call, "Y"));
}
