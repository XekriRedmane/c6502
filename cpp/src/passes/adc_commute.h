#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Drops the `LDA mem` of each `STA temp; ...; LDA mem; [CLC|SEC]; ADC
// temp; [STA mem]` in the program's functions, rewriting the `ADC temp`
// (or `AND temp`, `ORA temp`, `EOR temp`) to read `mem`, rewrites the
// operation of each `LDA mem; STA temp; TXA|TYA; [CLC|SEC]; ADC temp`
// to read `mem` as well, drops the `LDA mem` of each `.L: LDA mem;
// [CLC|SEC]; ADC temp` that every way into `.L` reaches just after a
// store to `temp`, and then runs `apply_register_copy_commute` on the
// result. `mem` may be an immediate, as in `16 + 2 * k`, whose
// constant is the left operand.
asm_ast::Program apply_adc_commute(asm_ast::Program prog, const AsmContext& ctx);

// Rewrites `LDA #k; [CLC | SEC]; ADC m` (or `AND m`, `ORA m`) as `TXA;
// [CLC | SEC]; ADC #k` when X holds the byte `m` (and the same with Y).
// The load may be of a byte `n` in memory instead of a constant, when
// it isn't a volatile access, and `ADC n` then reads it.
//
// X holds `m` when the straight-line code before the load last stored X
// there or loaded X from it (not as a volatile access), and no
// instruction since has written X or may have written `m`. A write
// through a pointer counts unless `m` is out of every pointer's reach
// (`unreachable_by_pointer`, installed as the pointer proof), and a
// label, a call, or any other kind of instruction ends the scan.
asm_ast::Program apply_register_copy_commute(asm_ast::Program prog,
                                             const AsmContext& ctx);

}  // namespace c6502::passes
