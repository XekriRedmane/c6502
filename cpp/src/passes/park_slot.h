#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Keeps a byte that a function parks in one of its own slots in Y, in
// X, or on the hardware stack. `STA slot` becomes `TAY`, `TAX`, or
// `PHA`, and the `LDA slot` that reads it back becomes `TYA`, `TXA`, or
// `PLA`, when the two are in straight-line code, nothing between them
// reads or writes the slot, and the slot is dead after the load.
// `slot_symbols` gives each slot symbol's address.
asm_ast::Program apply_park_slot(asm_ast::Program prog, const AsmContext& ctx,
                                 const SymbolAddrs& slot_symbols);

}  // namespace c6502::passes
