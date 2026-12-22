#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Rewrites each `LDA M` of a function to `TXA`, and each `Mov(M, D)`
// into a `Data` or `ZP` byte to `STX D`, when M is the one memory slot
// the function stores X into and `KnownStateAnalysis` shows that X
// holds M's value before the read. `ctx` and `zp_slot_symbols`, which
// may be null, are those of the alias query by which the analysis
// forgets what M holds at a store through a pointer or a call. The
// statics and every function the pass leaves alone come back
// unchanged.
asm_ast::Program apply_x_save_slot_load(asm_ast::Program prog, const AsmContext& ctx,
                                        const SymbolAddrs* zp_slot_symbols = nullptr);

}  // namespace c6502::passes
