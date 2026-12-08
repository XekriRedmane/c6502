// The sibling copies of coalesce_moves: names of several bytes copied
// out of one location outside the graph (cpp/src/passes/optimization_asm/coalescing.cpp).
#include <string>

#include "asdl/runtime.h"
#include "asm_ast.h"
#include "doctest.h"
#include "passes/optimization/interference.h"
#include "passes/optimization_asm/coalescing.h"

namespace {

namespace ir = c6502::asm_ast;
using c6502::passes::InterferenceGraph;
using c6502::passes::InterferenceNode;

// Two pointers that two calls of `row` return in `row@ret`, each read
// and then dead before the next call, as in the loop of Lode Runner's
// `compute_shifted_sprite`.
constexpr const char* kFunction =
    "Function(\"f\" true [] [\n"
    "  Call(\"row\" [] [] None)\n"
    "  Mov(Pseudo(\"row@ret\" 0) Pseudo(\"p\" 0) false)\n"
    "  Mov(Pseudo(\"row@ret\" 1) Pseudo(\"p\" 1) false)\n"
    "  Mov(Pseudo(\"p\" 0) Reg(A) false)\n"
    "  Mov(Reg(A) Data(\"OUT\" 0) false)\n"
    "  Mov(Pseudo(\"p\" 1) Reg(A) false)\n"
    "  Mov(Reg(A) Data(\"OUT\" 1) false)\n"
    "  Call(\"row\" [] [] None)\n"
    "  Mov(Pseudo(\"row@ret\" 0) Reg(A) false)\n"
    "  Mov(Reg(A) Pseudo(\"q\" 0) false)\n"
    "  Mov(Pseudo(\"row@ret\" 1) Reg(A) false)\n"
    "  Mov(Reg(A) Pseudo(\"q\" 1) false)\n"
    "  Mov(Pseudo(\"q\" 0) Reg(A) false)\n"
    "  Mov(Reg(A) Data(\"OUT\" 2) false)\n"
    "  Mov(Pseudo(\"q\" 1) Reg(A) false)\n"
    "  Mov(Reg(A) Data(\"OUT\" 3) false)\n"
    "  Return(false false false false)\n"
    "])";

InterferenceGraph graph_of(int width) {
  InterferenceGraph g;
  for (const char* n : {"p", "q"}) {
    g.nodes.emplace(n, InterferenceNode{.name = n, .width = width});
  }
  return g;
}

}  // namespace

TEST_CASE("coalesce_moves: two pointers copied out of one F@ret share their bytes") {
  const auto fn = c6502::asdl::load<ir::Function>(kFunction);
  InterferenceGraph g = graph_of(2);
  const auto result = c6502::passes::coalesce_moves(fn, g);
  CHECK(result.resolve("q") == result.resolve("p"));
  CHECK(g.nodes.size() == 1);
}

TEST_CASE("coalesce_moves: sibling pointers that are live at once stay apart") {
  const auto fn = c6502::asdl::load<ir::Function>(kFunction);
  InterferenceGraph g = graph_of(2);
  g.add_edge("p", "q");
  const auto result = c6502::passes::coalesce_moves(fn, g);
  CHECK(result.resolve("q") == "q");
  CHECK(result.resolve("p") == "p");
}

TEST_CASE("coalesce_moves: 1-byte copies of one location stay apart") {
  // Two loads of one byte, merged, would be one value live across
  // everything between them.
  const auto fn = c6502::asdl::load<ir::Function>(
      "Function(\"f\" true [] [\n"
      "  Mov(Data(\"COL\" 0) Reg(A) false)\n"
      "  Mov(Reg(A) Pseudo(\"p\" 0) false)\n"
      "  Mov(Pseudo(\"p\" 0) Reg(A) false)\n"
      "  Mov(Reg(A) Data(\"OUT\" 0) false)\n"
      "  Mov(Pseudo(\"g\" 0) Reg(A) false)\n"
      "  Mov(Reg(A) Pseudo(\"q\" 0) false)\n"
      "  Mov(Pseudo(\"q\" 0) Reg(A) false)\n"
      "  Mov(Reg(A) Data(\"OUT\" 1) false)\n"
      "  Mov(Pseudo(\"g\" 0) Reg(A) false)\n"
      "  Mov(Reg(A) Pseudo(\"r\" 0) false)\n"
      "  Mov(Pseudo(\"r\" 0) Reg(A) false)\n"
      "  Mov(Reg(A) Data(\"OUT\" 2) false)\n"
      "  Return(false false false false)\n"
      "])");
  InterferenceGraph g;
  for (const char* n : {"p", "q", "r"}) {
    g.nodes.emplace(n, InterferenceNode{.name = n, .width = 1});
  }
  const auto result = c6502::passes::coalesce_moves(fn, g);
  CHECK(result.resolve("r") == "r");
  CHECK(result.resolve("q") == "q");
}
