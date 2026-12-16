#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// Retargets each branch and `JMP` of the program's functions whose
// target's tests are decided on its edge, and each branch that is never
// taken to the instruction after it, except that a way into a `keep`
// loop stays on a label of that loop. A branch whose target follows the
// code it falls into, where the tests are decided on the way it falls
// through, gets a `JMP` after it to the point past those tests. The
// labels it adds are `.vthread@N`, numbered across the program from one
// more than the largest already there. `ctx` is the compile's context, and
// `zp_slot_symbols` places the zero-page slots for the alias query, or
// is null. `unchanged`, when not null, holds the functions that earlier
// runs with the same `ctx` and `zp_slot_symbols` left as they were,
// which this run skips.
asm_ast::Program apply_branch_value_thread(asm_ast::Program prog, const AsmContext& ctx,
                                           const SymbolAddrs* zp_slot_symbols = nullptr,
                                           UnchangedFunctions* unchanged = nullptr);

}  // namespace c6502::passes
