// A loop's one constant or unchanging byte loaded into A once, in front
// of the loop.
#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

// Loads each qualifying loop's constant or unchanging byte of memory in
// A once, before the loop, in every function of `prog`, and removes the
// loop's loads of it and the `TXA` / `TYA` transfers whose value
// nothing reads. The comment at the top of loop_constant_a.cpp gives
// the shape and the conditions. `ctx` and `zp_slot_symbols`, which may
// be null, are what `may_alias` takes to tell whether the loop may write
// the byte.
asm_ast::Program apply_loop_constant_a(asm_ast::Program prog, const AsmContext& ctx = {},
                                       const SymbolAddrs* zp_slot_symbols = nullptr);

}  // namespace c6502::passes
