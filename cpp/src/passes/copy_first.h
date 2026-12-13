#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// Moves the plain copy of a byte ahead of the arithmetic on it, so that
// the byte is loaded once. In every function, `LDA M; op...; STA D1...;
// LDA M; STA D2...` becomes `LDA M; STA D2...; op...; STA D1...`, where
// each op works on A alone (a shift or rotate of A, `CLC`, `SEC`, or an
// `AND`, `ORA`, `EOR`, `ADC`, or `SBC` of a constant), no store
// overlaps M or a store of the other group, and A, N, and Z are dead
// after the last store. The statics come back unchanged. `unchanged`,
// when not null, holds the functions that earlier runs with the same
// `ctx` left as they were, which this run skips.
asm_ast::Program apply_copy_first(asm_ast::Program prog, const AsmContext& ctx,
                                  UnchangedFunctions* unchanged = nullptr);

}  // namespace c6502::passes
