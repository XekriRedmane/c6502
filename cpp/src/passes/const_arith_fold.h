#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Folds these kinds of arithmetic on constants in A. They are an `AND`,
// `ORA`, or `EOR` of an immediate after an immediate load, an identity `AND`
// or `ORA` after a write of A or with N and Z dead, an add of
// constants, a label's high byte plus a constant, a shift that takes in
// a 1, an add of 0 with the carry known, and an add or subtract of $80
// with the carry known and C and V dead, which is `EOR #$80`. A half of
// the address of an object in `ctx.fixed` counts as its value in the
// add of 0 and in the load before an `ORA` or `AND`.
asm_ast::Program apply_const_arith_fold(asm_ast::Program prog, const AsmContext& ctx = {});

}  // namespace c6502::passes
