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

// Returns `fn` with each byte that a loop computes as a byte induction
// variable plus or minus loop-invariant bytes, at least one of them not
// a constant, kept in a byte of its own that the loop steps beside the
// induction variable. The usual case is the index `col - k + row * W`
// of a read `T[row][col - k]` from a table with rows of `W` bytes, where
// the new byte goes in X beside `col` in Y. Outside SSA form, or without
// a symbol table, it leaves `fn` alone.
tac_ast::Function reduce_byte_induction(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
