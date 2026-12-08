#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Exchanges X and Y in a stretch of code that ends by copying one into
// the other, in every function, and drops the copy. The register
// allocator gives a table index X, so a value loaded through the index
// for X, as an argument or the high byte of a result, goes through Y.
//
//     TAX; LDA lo_tbl,X; LDY hi_tbl,X; ...; TYA; TAX
//
// becomes `TAY; LDA lo_tbl,Y; LDX hi_tbl,Y; ...`, since the 6502 has
// `LDX abs,Y` for `LDY abs,X`. The stretch starts at a load of the
// copy's destination that reads neither register, so the destination's
// old value isn't read inside the stretch, and the copy's source has to
// be dead at that load, so its old value isn't read either. Nothing
// enters or leaves the stretch but at its ends, and it holds no call
// and no operand that reads or sets up Y implicitly (`(zp),Y`, the soft
// stack). The copy's source has to be dead after the copy, since it now
// holds the other register's value. The copy is `TYA; TAX`, so a `TXA`
// takes its place when A or the flags are live after it.
//
// An `IndexedData` of a zero-page object (`zp_symbols`, which may be
// null, and the slots) stays out, since `zp,X` has no `zp,Y` form for
// most instructions, and an `INC`, `DEC`, or shift of an indexed byte
// has no `abs,Y` form.
asm_ast::Program apply_index_swap(asm_ast::Program prog, const SymbolAddrs* zp_symbols);

}  // namespace c6502::passes
