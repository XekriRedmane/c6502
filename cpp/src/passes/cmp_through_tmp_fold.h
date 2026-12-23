#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Folds each `LDA src; STA tmp; LDA other; CMP tmp` into `LDA other;
// CMP src`, and the same with `ADC`, `SBC`, `AND`, `ORA`, or `EOR` for
// `CMP`, in every function, where the fold is sound and the load of
// `src` isn't volatile. `zp_slot_symbols`, which may be null, maps the
// slot symbols to their zero-page addresses for the check that `tmp` is
// dead after the compare (`mem_dead_after`).
asm_ast::Program apply_cmp_through_tmp_fold(asm_ast::Program prog, const AsmContext& ctx,
                                            const SymbolAddrs* zp_slot_symbols = nullptr);

// Makes the same fold where the load of `src` is volatile, unless `src`
// is a byte the compiler owns (`compiler_owned`), such as a volatile
// local. Only a `Mov` carries a volatile bit, so nothing marks the read
// once it is folded, and this runs after the last pass that may drop,
// repeat, or reorder an `ADC`, `SBC`, `AND`, `ORA`, `EOR`, or `CMP` that
// reads memory (cpp/src/passes/CLAUDE.md). The read moves past the
// load of `other` only. That load is a load of memory that isn't
// volatile, a `PLA`, or a `TXA` or `TYA`. A `TXA` or `TYA` goes, with
// the `TAX` or `TAY` that made the copy, when only stores of A follow
// the copy and nothing else reads it. Where `other`'s load is the
// volatile one and the
// operation is an `ADC`, `AND`, `ORA`, or `EOR`, whose operands commute,
// `LDA src` takes the place of that load and the operation reads
// `other`, so the volatile read still comes after the read of `src`.
asm_ast::Program apply_late_volatile_fold(asm_ast::Program prog, const AsmContext& ctx,
                                          const SymbolAddrs* zp_slot_symbols = nullptr);

}  // namespace c6502::passes
