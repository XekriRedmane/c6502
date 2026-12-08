#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` with the constant of each byte index `s + k` or `s - k`
// of an `IndexedLoad` or `IndexedSymbolStore` moved into the access's
// `offset`, so that the access reads `s` itself, or `fn` itself when no
// access qualifies. `a[i - 1]` then reads `a-1,X` with `i` in X, in
// place of computing `i - 1` into a register of its own. The index has
// to be an SSA name and `s` one too. Returns `fn` unchanged outside SSA
// form or without a symbol table.
tac_ast::Function fold_index_offset(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
