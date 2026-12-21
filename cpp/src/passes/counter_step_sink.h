#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// Drops the load, transfer, or `CPX #0` / `CPY #0` that tests a stepped
// counter before a branch on N or Z, in every function of `prog`, where
// N and Z already reflect the counter. Where they don't, it moves the
// counter's step (`DEC`, `INC`, `DEX`, `DEY`, `INX`, or `INY`) down to
// the test if that lets the test be dropped. The comment at the
// top of counter_step_sink.cpp gives the shapes and the conditions.
// `zp_slot_symbols` places the zero-page slots for the alias query, or
// is null. `unchanged`, when not null, holds the functions that earlier
// runs with the same `ctx` and `zp_slot_symbols` left as they were,
// which this run skips.
asm_ast::Program apply_counter_step_sink(asm_ast::Program prog, const AsmContext& ctx,
                                         const SymbolAddrs* zp_slot_symbols = nullptr,
                                         UnchangedFunctions* unchanged = nullptr);

}  // namespace c6502::passes
