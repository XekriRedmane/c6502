#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Turns each `SEC; SBC m`, and each `CLC; ADC #k`, whose result in A is
// dead and whose carry is read into a `CMP`, in every function. It runs
// after `dead_a_arith` in the sweep, which drops such an add whose
// carry feeds only adds that are dead too.
asm_ast::Program apply_carry_compare(asm_ast::Program prog);

}  // namespace c6502::passes
