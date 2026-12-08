#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Returns `fn` with each `Mov(Imm(0), Reg(A)); Or(X, Reg(A))`, the first
// not volatile, made `Mov(X, Reg(A))`, and each add of 0 with the carry
// clear that an `Add` into A follows after only `Mov`s made a `Mov`,
// with the `ClearCarry` moved to that `Add`.
asm_ast::Function absorb_zero_load(asm_ast::Function fn);

}  // namespace c6502::passes
