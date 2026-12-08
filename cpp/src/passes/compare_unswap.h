#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Compares a value held in a register directly, where the lowering of
// an unsigned `x < y` parked it to subtract it from `y`. `STA t; LDA y;
// CLC; SBC t` leaves C = `y > x`. When `t` is then dead, `CMP y` leaves
// C = `x >= y`, the opposite, and the use of C changes to match: a
// `BCC` / `BCS` on it is inverted, and the 0 or 1 that `LDA #0; ROL`
// makes of it gets an `EOR #1`. The same goes for X or Y in place of A
// (`CPX`, `CPY`), and for a 16-bit value in A and X (`CMP y; TXA; SBC
// y+1`). `zp_slot_symbols`, which may be null, maps the slot symbols to
// their zero-page addresses for the check that `t` is dead.
asm_ast::Program apply_compare_unswap(asm_ast::Program prog, const AsmContext& ctx,
                                      const SymbolAddrs* zp_slot_symbols = nullptr);

}  // namespace c6502::passes
