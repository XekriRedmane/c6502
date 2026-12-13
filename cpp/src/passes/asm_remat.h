#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// Rewrites each read of a `__local_<fn>__*` staging slot whose value
// can be recomputed at the read to read the source itself, drops a
// staging store that no path then reads, and turns a store into a slot
// that nothing reads any more into its load. The source is an
// immediate, a byte or an element that nothing changes in between, or a
// byte read through a zero-page pointer, `(zp),Y`, when nothing in
// between writes Y, the pointer, or memory the pointer may reach. A read
// is a load into A, X, or Y (only A for `(zp),Y`), or an `ADC`, `SBC`,
// `AND`, `ORA`, `EOR`, or `CMP` of A, which is rewritten only when the
// store then goes. Reads are looked for past a branch out of the block.
// `zp_slot_symbols`, which may be null, maps each slot symbol to its
// zero-page address. `unchanged`, when not null, holds the functions
// that earlier runs with the same `ctx` and `zp_slot_symbols` left as
// they were, which this run skips.
asm_ast::Program apply_remat(asm_ast::Program prog, const AsmContext& ctx,
                             const SymbolAddrs* zp_slot_symbols = nullptr,
                             UnchangedFunctions* unchanged = nullptr);

}  // namespace c6502::passes
