#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Turns each `SEC; SBC m`, and each `CLC; ADC #k`, whose result in A and
// overflow are dead and whose carry is read, into a `CMP`, in every
// function.
asm_ast::Program apply_carry_compare(asm_ast::Program prog);

}  // namespace c6502::passes
