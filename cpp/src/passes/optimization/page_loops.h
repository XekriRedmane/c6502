#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` with each counted loop over a 16-bit index rewritten as a
// loop over pages. A constant trip count up to 256 takes a byte index,
// however the index is read. A larger or variable trip count takes a
// byte index that steps through each page and a pointer for each
// address that steps by 256 once a page, when the index is used only as
// the offset of byte loads and stores from loop-invariant addresses.
// Two nested loops that walk the whole rows of a 2-D array, row by row,
// become one loop first. The accesses keep their order, so the loops
// read and write the same bytes in the same sequence. It returns `fn`
// itself when no loop is rewritten. Outside SSA form, or without a
// symbol table, it leaves `fn` alone.
tac_ast::Function make_page_loops(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
