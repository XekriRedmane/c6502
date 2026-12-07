#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Rewrites each `TXA; TAY` whose Y serves only as the index of `abs,Y`
// accesses before Y is written again to index those accesses with X,
// and drops the `TXA; TAY`, in every function of `prog`. An `INY` or a
// `DEY` among them is folded into the offsets of the accesses after it,
// which is done only for an object in zero page (`zp_symbols`, which may
// be null). The statics come back unchanged.
asm_ast::Program apply_copied_y_index(asm_ast::Program prog, const SymbolAddrs* zp_symbols);

}  // namespace c6502::passes
