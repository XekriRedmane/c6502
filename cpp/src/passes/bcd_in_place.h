#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Folds the slots around a one-byte `DecimalArith` into its operands, in
// each function of the program. `cnt[i] = __c6502_bcd_add(cnt[i], 1)`
// arrives as a load of `cnt,X` into a slot, the add from that slot into
// another, and a store of the second slot into `cnt,X`, and leaves as
// `SED; CLC; LDA cnt,X; ADC #1; STA cnt,X; CLD`.
//
// The load folds into `left` when the slot is dead after the add. The
// store folds into `dst` when its slot is dead after the store, and N
// and Z are too, since the 6502 sets them from the binary sum after a
// decimal `ADC` where the code before set them with an `LDA` of the
// result. The store may come after instructions that neither touch the
// destination, its index register, or the slot, nor need A, as the carry
// capture of `__c6502_bcd_ckd_add` does, which reads the carry the add
// leaves.
//
// The operands it folds in are `Data`, `ZP`, and `IndexedData`, which
// only this pass puts in a `DecimalArith`, so it runs after every pass
// that rewrites operands. An `IndexedData` indexed by Y stays out of a
// chain with a soft-stack operand, whose `LDY #off` would change Y.
// `slot_symbols` gives the zero-page address of each slot symbol.
asm_ast::Program apply_bcd_in_place(asm_ast::Program prog, const AsmContext& ctx,
                                    const SymbolAddrs& slot_symbols);

}  // namespace c6502::passes
