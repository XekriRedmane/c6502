#pragma once

#include "asm_ast.h"
#include "passes/type_checking.h"

namespace c6502::passes {

// Drops each `LDA #k` where A already holds k, and turns each `LDX #k`
// there into `TAX` and each `LDA #k; STA m` into `STA m`, in every
// function. A's value is followed
// along each path, and a branch on Z adds what Z=1 says of A: after an
// instruction that sets N and Z from A, or a call of a function of
// `promised`, A is 0, and after `CMP #k`, A is k. The rewrites keep N
// and Z, or are made only where N and Z are dead and the function
// doesn't promise them.
//
// It runs after `apply_tests_after_nz_calls`, so that a branch after a
// call of a function of `promised` reads the flags the callee leaves.
// An `LDY #k` where A holds k stays, though `TAY` is a byte shorter,
// since `apply_y_peephole` drops an `LDY #k` where Y already holds k,
// and it can't drop a `TAY`.
asm_ast::Program apply_branch_known_a(asm_ast::Program prog, const NameSet& promised);

}  // namespace c6502::passes
