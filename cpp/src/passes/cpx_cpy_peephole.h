#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Rewrites each `TXA; CMP R` (or `TYA; CMP R`) of the program's
// functions as `CPX R` (or `CPY R`), and each `LDA M; STA t; CPX t`
// whose load isn't volatile as `CPX M`, when A is dead after the compare
// and the operands allow it. `apply_late_volatile_fold` makes the `CPX M`
// of a volatile load. The statics come back unchanged.
asm_ast::Program apply_cpx_cpy_peephole(asm_ast::Program prog, const AsmContext& ctx);

}  // namespace c6502::passes
