#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Drops each `LDA M; ASL A` (or `ROL A`, `LSR A`, `ROR A`) that sets C
// to the bit of M that C already holds, when A and N/Z are dead after
// it. With `zp_slot_symbols` (slot name to address, or null), a slot
// named as `Data` and the `ZP` byte at its address count as one byte.
asm_ast::Program apply_carry_recompute_drop(asm_ast::Program prog, const AsmContext& ctx,
                                            const SymbolAddrs* zp_slot_symbols = nullptr);

}  // namespace c6502::passes
