#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` with each loop-invariant extend, `Truncate`, `Binary`,
// `Unary`, and `GetAddress` that is worth moving moved to the end of its
// loop's preheader, or `fn` itself when none moves. Outside SSA form it
// leaves `fn` alone, and without a symbol table it moves only the
// extends and `Truncate`s.
tac_ast::Function hoist_loop_invariants(tac_ast::Function fn, const framework::PassContext& ctx);

// Returns `fn` with each instruction that defines one of `names` moved
// as `hoist_loop_invariants` would move it, and every other instruction
// left in place. An instruction that LICM moves only along with a moved
// reader stays unless that reader defines one of `names` too. It's for
// a pass that makes such an instruction after LICM has run.
tac_ast::Function hoist_loop_invariants_of(tac_ast::Function fn, const framework::PassContext& ctx,
                                           const NameSet& names);

}  // namespace c6502::passes
