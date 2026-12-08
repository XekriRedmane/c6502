#pragma once

#include "asm_ast.h"
#include "passes/type_checking.h"

namespace c6502::passes {

// Drops each `LDA #k` where A already holds k, and turns each `LDX #k`
// there into `TAX`, each `LDA #k; STA m` into `STA m`, each `LDX #k;
// STX m` or `LDY #k; STY m` whose register is dead after it into `STA
// m`, and each `CMP #k` of a known A whose N and Z are dead into `SEC`
// or `CLC`, in every function. Each k is a constant or a symbol's low or
// high byte, except in `CMP #k`. A's value is followed along each path,
// and a branch on Z adds what Z=1 says of A: after an instruction that
// sets N and Z from A, or a call of a function of `promised`, A is 0,
// and after `CMP #k`, A is k. The rewrites keep N and Z, or are made
// only where N and Z are dead and the function doesn't promise them.
//
// A lone `LDY #k` where A holds k stays, though `TAY` is a byte shorter,
// since `apply_y_peephole` drops an `LDY #k` where Y already holds k,
// and it takes Y to be unknown after a `TAY`.
asm_ast::Program apply_branch_known_a(asm_ast::Program prog, const NameSet& promised);

}  // namespace c6502::passes
