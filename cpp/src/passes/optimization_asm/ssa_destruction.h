#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Returns `fn` with every `Phi` lowered to a `Mov` on each edge into its
// block, after splitting each edge from a block that ends in a `Branch`
// to a block with `Phi`s, so that no move sits between the instruction
// that sets the flags and the branch that reads them. The comment at
// the top of ssa_destruction.cpp gives the rules. `frame` names the
// Pseudos that `replace_pseudoregisters` will put in the frame, for
// `keep_y_through_copies`, which isn't run when `frame` is null.
asm_ast::Function from_ssa(const asm_ast::Function& fn, const NameSet* frame = nullptr);

}  // namespace c6502::passes
