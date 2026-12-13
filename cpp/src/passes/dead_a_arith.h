#pragma once

#include <cstddef>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

// Drops each instruction of the program's functions whose only effects
// are writes to A and the flags when A and those flags are dead after
// it, each load into X or Y, and each load into A through a zero-page
// pointer, whose value and flags nothing reads.
asm_ast::Program apply_dead_a_arith_elimination(asm_ast::Program prog);

}  // namespace c6502::passes

namespace c6502::passes::dead_a_arith {

// Returns whether `instrs[i]` is `Mov(Reg(X|Y), Reg(A))` and the N/Z
// flags at `i` already reflect the source register's value, so the
// move's own effect on the flags changes nothing. The scan goes back
// within the block from `i - 1` to the last instruction that writes N
// and Z, and follows `nz_from_after` (asm_effects.h) from there to `i`.
// It gives up at a label, a branch, a jump, or a return. The scan
// skips each instruction that `dropped`, when given, marks, as if it
// were already gone.
bool flags_reflect_src_reg(Instrs instrs, std::size_t i, const std::vector<bool>* dropped = nullptr);

}  // namespace c6502::passes::dead_a_arith
