// Tests of the range of a byte loop counter that counts down by one
// (`value_range::range` and `value_range::countdown_range`, in
// src/passes/optimization/value_range.h). Each function is in SSA form,
// and every name it uses is an SSA name.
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
using Iv = value_range::Interval;

Symbol local(c99::Type_data_type t) { return Symbol{.type = std::move(t), .attrs = LocalAttr{}}; }

SymbolTable types() {
  return SymbolTable{{"n", local(c99::UChar{})}, {"p", local(c99::UChar{})},
                     {"d", local(c99::UChar{})}, {"s", local(c99::SChar{})},
                     {"e", local(c99::SChar{})}};
}

ir::Function fn_of(const std::string& body) {
  return std::get<ir::Function>(c6502::asdl::load<ir::Type_top_level>(
      "Function(\"f\" true [] [\n" + body + "  Ret(None)\n])\n"));
}

NameSet names_of(const SymbolTable& symbols) {
  NameSet ssa;
  for (const auto& [n, _] : symbols) {
    ssa.insert(n);
  }
  return ssa;
}

struct Query {
  ir::Function fn;
  SymbolTable symbols = types();
  NameSet ssa = names_of(symbols);
  decltype(framework::build_def_idx(fn.instructions)) def_idx;
  value_range::DefOf def_of;
  value_range::Guards guards;
  value_range::Site site;

  // The queries are asked at the definition of `at`.
  Query(const std::string& body, const char* at)
      : fn(fn_of(body)),
        def_idx(framework::build_def_idx(fn.instructions)),
        def_of([this](const ir::Var& v) -> const ir::Type_instruction* {
          const auto it = def_idx.find(v.name);
          return it == def_idx.end() ? nullptr : &fn.instructions[it->second];
        }),
        guards(
            fn.instructions.size(), [this](std::size_t i) { return &fn.instructions[i]; },
            &symbols, &ssa),
        site{.guards = &guards, .at = def_idx.at(at)} {}

  std::optional<Iv> range(const char* name) const {
    return value_range::range(ir::Var{.name = name}, def_of, &symbols, &ssa, &site);
  }
  std::optional<Iv> countdown(const char* name) const {
    return value_range::countdown_range(ir::Var{.name = name}, def_of, &symbols, &ssa, &site);
  }
};

// `uint8_t p = 191; do ... while (p-- != 0);`
const char* const kDoWhile =
    "  Label(\"a\")\n"
    "  Label(\"h\")\n"
    "  Phi(Var(\"p\") [PhiArg(\"a\" Constant(ConstUChar(191))) PhiArg(\"h\" Var(\"d\"))])\n"
    "  Binary(Subtract Var(\"p\") Constant(ConstUChar(1)) Var(\"d\"))\n"
    "  JumpIfCmp(NotEqual Var(\"p\") Constant(ConstUChar(0)) \"h\")\n";

}  // namespace

// The step's edge back is taken only while the old value isn't 0, so the
// counter never wraps, and holds 0 to 191 with no test of its own.
TEST_CASE("countdown_range: a do-while counter that ends at 0") {
  const Query q(kDoWhile, "d");
  CHECK(q.range("p") == Iv{0, 191});
  CHECK(q.countdown("d") == Iv{-1, 190});
}

// `for (p = 99; p != 255; p--)`, where the counter itself reaches 255,
// which reads -1. Its range is every byte, since 255 lies above 99.
TEST_CASE("countdown_range: a counter tested for 255") {
  const Query q(
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"p\") [PhiArg(\"a\" Constant(ConstUChar(99))) PhiArg(\"l\" Var(\"d\"))])\n"
      "  JumpIfCmp(Equal Var(\"p\") Constant(ConstUChar(255)) \"x\")\n"
      "  Label(\"l\")\n"
      "  Binary(Subtract Var(\"p\") Constant(ConstUChar(1)) Var(\"d\"))\n"
      "  Jump(\"h\")\n"
      "  Label(\"x\")\n",
      "p");
  CHECK(q.countdown("p") == Iv{-1, 99});
  CHECK(q.range("p") == Iv{0, 255});
}

// `for (int8_t s = 99; s >= 0; s--)`.
TEST_CASE("countdown_range: a signed counter") {
  const Query q(
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"s\") [PhiArg(\"a\" Constant(ConstChar(99))) PhiArg(\"l\" Var(\"e\"))])\n"
      "  JumpIfCmp(LessThan Var(\"s\") Constant(ConstChar(0)) \"x\")\n"
      "  Label(\"l\")\n"
      "  Binary(Subtract Var(\"s\") Constant(ConstChar(1)) Var(\"e\"))\n"
      "  Jump(\"h\")\n"
      "  Label(\"x\")\n",
      "s");
  CHECK(q.range("s") == Iv{-1, 99});
}

// `x = n; do { x--; ... } while (x != 0);` behind `if (n > 40) return;`
// and `if (n == 0) return;`, where the counter runs from n down to 1.
TEST_CASE("countdown_range: a counter stepped at the top, from a guarded start") {
  const Query q(
      "  JumpIfCmp(GreaterThan Var(\"n\") Constant(ConstUChar(40)) \"x\")\n"
      "  Label(\"b\")\n"
      "  JumpIfCmp(Equal Var(\"n\") Constant(ConstUChar(0)) \"x\")\n"
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"p\") [PhiArg(\"a\" Var(\"n\")) PhiArg(\"h\" Var(\"d\"))])\n"
      "  Binary(Subtract Var(\"p\") Constant(ConstUChar(1)) Var(\"d\"))\n"
      "  JumpIfCmp(NotEqual Var(\"d\") Constant(ConstUChar(0)) \"h\")\n"
      "  Label(\"x\")\n",
      "d");
  CHECK(q.range("p") == Iv{1, 40});
  CHECK(q.countdown("d") == Iv{0, 39});
}

// Without the test of n against 0, a start of 0 steps the counter to
// 255, so it may hold any value.
TEST_CASE("countdown_range: a counter stepped at the top from 0 wraps") {
  const Query q(
      "  JumpIfCmp(GreaterThan Var(\"n\") Constant(ConstUChar(40)) \"x\")\n"
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"p\") [PhiArg(\"a\" Var(\"n\")) PhiArg(\"h\" Var(\"d\"))])\n"
      "  Binary(Subtract Var(\"p\") Constant(ConstUChar(1)) Var(\"d\"))\n"
      "  JumpIfCmp(NotEqual Var(\"d\") Constant(ConstUChar(0)) \"h\")\n"
      "  Label(\"x\")\n",
      "d");
  CHECK(q.range("p") == Iv{0, 255});
  CHECK_FALSE(q.countdown("d").has_value());
}

TEST_CASE("countdown_range: an unknown start or an unguarded step gives no range") {
  const Query unknown(
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"p\") [PhiArg(\"a\" Var(\"n\")) PhiArg(\"h\" Var(\"d\"))])\n"
      "  Binary(Subtract Var(\"p\") Constant(ConstUChar(1)) Var(\"d\"))\n"
      "  JumpIfCmp(NotEqual Var(\"p\") Constant(ConstUChar(0)) \"h\")\n",
      "d");
  CHECK(unknown.range("p") == Iv{0, 255});
  CHECK_FALSE(unknown.countdown("p").has_value());
  const Query forever(
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"p\") [PhiArg(\"a\" Constant(ConstUChar(10))) PhiArg(\"h\" Var(\"d\"))])\n"
      "  Binary(Subtract Var(\"p\") Constant(ConstUChar(1)) Var(\"d\"))\n"
      "  Jump(\"h\")\n",
      "d");
  CHECK(forever.range("p") == Iv{0, 255});
  CHECK_FALSE(forever.countdown("p").has_value());
}

// `for (p = 99; p != 255; p--)` with its test made one of bit 7. The edge
// into the step shows p from 0 to 127, and the jump out shows it from 128
// up, where the counter holds only 255.
TEST_CASE("countdown_range: a counter tested on its bit 7 holds 255 after its loop") {
  const char* const body =
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"p\") [PhiArg(\"a\" Constant(ConstUChar(99))) PhiArg(\"l\" Var(\"d\"))])\n"
      "  JumpIfMasked(Var(\"p\") 128 true \"x\")\n"
      "  Label(\"l\")\n"
      "  Binary(Subtract Var(\"p\") Constant(ConstUChar(1)) Var(\"d\"))\n"
      "  Jump(\"h\")\n"
      "  Label(\"x\")\n"
      "  Copy(Var(\"p\") Var(\"n\"))\n";
  const Query at_phi(body, "p");
  CHECK(at_phi.countdown("p") == Iv{-1, 99});
  const Query after(body, "n");
  CHECK(after.range("p") == Iv{255, 255});
}

// A step of 2 isn't a step by one, so the edge back counts as a value
// from outside the loop, which may be anything.
TEST_CASE("countdown_range: a step of two gives no range") {
  const Query q(
      "  Label(\"a\")\n"
      "  Label(\"h\")\n"
      "  Phi(Var(\"p\") [PhiArg(\"a\" Constant(ConstUChar(10))) PhiArg(\"h\" Var(\"d\"))])\n"
      "  Binary(Subtract Var(\"p\") Constant(ConstUChar(2)) Var(\"d\"))\n"
      "  JumpIfCmp(NotEqual Var(\"p\") Constant(ConstUChar(0)) \"h\")\n",
      "d");
  CHECK(q.range("p") == Iv{0, 255});
}
