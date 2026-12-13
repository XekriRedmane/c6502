#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// Replaces a read of a byte of memory that `KnownStateAnalysis` proves
// holds an immediate, in an operand that takes one (`LDA`, `AND`, `ORA`,
// `ADC`, `SBC`, `CMP`, `EOR`), with the immediate, and drops a store of
// the value the byte already holds. `zp_slot_symbols` places the
// zero-page slots for the alias query, or is null. The comment at the
// top of mem_const_prop.cpp gives the rules. `unchanged`, when not null,
// holds the functions that earlier runs with the same `ctx` and
// `zp_slot_symbols` left as they were, which this run skips.
asm_ast::Program apply_mem_const_prop(asm_ast::Program prog, const AsmContext& ctx,
                                      const SymbolAddrs* zp_slot_symbols,
                                      UnchangedFunctions* unchanged = nullptr);

}  // namespace c6502::passes
