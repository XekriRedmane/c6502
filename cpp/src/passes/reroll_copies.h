#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Turns each run of byte copies `dst[k] = src[k]`, for k from 0 to n-1,
// that the code writes out one by one into a loop that counts X or Y
// down, in every function of `prog`, when the loop is smaller. The
// comment at the top of reroll_copies.cpp gives the shapes and the
// conditions. `slot_symbols` gives the address of each compiler slot in
// zero page. Without it, no store through a pointer in zero page outside
// the runtime's block is rerolled, since the pointer may point at
// itself.
asm_ast::Program apply_reroll_copies(asm_ast::Program prog, const AsmContext& ctx,
                                     const SymbolAddrs* slot_symbols = nullptr);

}  // namespace c6502::passes
