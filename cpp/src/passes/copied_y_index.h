#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Drops each `TXA; TAY` in the functions of `prog` whose copy of X in Y
// is read only as the index of `abs,Y` accesses before Y is written
// again, and indexes those accesses with X. An `INY` or a `DEY` among
// them is folded into the offsets of the accesses after it, which is
// done only for an object in zero page (`zp_symbols`, which may be
// null). The statics come back unchanged.
asm_ast::Program apply_copied_y_index(asm_ast::Program prog, const SymbolAddrs* zp_symbols);

}  // namespace c6502::passes
