#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` with the 16-bit values that one loop computes as a
// multiple of an induction variable plus a loop-invariant part, each
// kept in a variable of its own that the loop steps by a constant on
// each pass. A call changes at most one loop, and it leaves out a value
// that the indexed addressing modes or split tables read more cheaply.
// It returns `fn` itself when no value is reduced. Outside SSA form, or
// without a symbol table, it leaves `fn` alone.
tac_ast::Function reduce_induction_strength(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
