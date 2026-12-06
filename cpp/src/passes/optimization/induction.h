#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` with each 16-bit value that a loop computes as a
// multiple of an induction variable plus a loop-invariant part kept in
// a variable of its own, which the loop steps by a constant on each
// pass, or `fn` itself when no value qualifies. Outside SSA form, or
// without a symbol table, it leaves `fn` alone.
tac_ast::Function reduce_induction_strength(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
