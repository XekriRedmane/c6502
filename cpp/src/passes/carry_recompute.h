#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// Drops each `LDA M; ASL A` (or `ROL A`, `LSR A`, `ROR A`) that sets C
// to the bit of M that C already holds, when A and N/Z are dead after
// it. With `zp_slot_symbols` (slot name to address, or null), a slot
// named as `Data` and the `ZP` byte at its address count as one byte.
// `unchanged`, when not null, holds the functions that earlier runs with
// the same `ctx` and `zp_slot_symbols` left as they were, which this run
// skips.
asm_ast::Program apply_carry_recompute_drop(asm_ast::Program prog, const AsmContext& ctx,
                                            const SymbolAddrs* zp_slot_symbols = nullptr,
                                            UnchangedFunctions* unchanged = nullptr);

}  // namespace c6502::passes
