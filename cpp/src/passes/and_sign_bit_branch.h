#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Folds `LDA M; AND #$80; BEQ/BNE` into `LDA M; BPL/BMI`, `AND #$01;
// BEQ/BNE` into `LSR A; BCC/BCS`, `LDA M; AND #$40; BEQ/BNE` into
// `BIT M; BVC/BVS`, and `LDA M; AND #$01; <LSR and ROR of memory, the
// last of M>; ORA #$00; BEQ/BNE` into the shifts and `BCC/BCS` in every
// function, where the registers and flags the rewrite changes are dead.
asm_ast::Program apply_and_sign_bit_branch(asm_ast::Program prog);

}  // namespace c6502::passes
