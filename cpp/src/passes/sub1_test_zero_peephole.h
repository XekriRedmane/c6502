#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Drops the `LDA #0; CMP M` that tests M against zero after an
// `LDA M; SEC; SBC #1; STA dst` in the program's functions, and flips
// the `BCC` / `BCS` after it to read the SBC's carry instead. The code
// stays where the store to `dst` may reach M, which `writes_memory`
// settles from `ctx` and `zp_slot_symbols`, which may be null.
asm_ast::Program apply_sub1_test_zero_peephole(asm_ast::Program prog, const AsmContext& ctx,
                                               const SymbolAddrs* zp_slot_symbols);

}  // namespace c6502::passes
