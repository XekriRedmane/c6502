#pragma once

#include "asm_ast.h"
#include "passes/type_checking.h"

namespace c6502::passes {

// Drops each `LDA #k` where A already holds k, and turns each `LDX #k`
// there into `TAX`, each `LDA #k; STA m` into `STA m`, each `LDX #k;
// STX m` or `LDY #k; STY m` whose register is dead after it into `STA
// m`, and each `CMP #k` of a known A whose N and Z are dead into `SEC`
// or `CLC`, and drops each `TAX`, `TAY`, `TXA`, or `TYA` whose two
// registers already hold the same value, in every function. Each k is a
// constant or a symbol's low or high byte, except in `CMP #k`. The
// values come from `KnownStateAnalysis` (known_state.h), which takes N
// and Z to hold A's value after a call of a function of `promised`. The
// rewrites keep N and Z, or are made only where N and Z are dead and
// the function doesn't promise them. In a function of `promised`, a
// rewrite also leaves N and Z at each return set from A by the
// instruction that last set them, as `check_nz_returns` requires, with
// the calls of `noreturn` ending their paths. Before those rewrites it drops
// each branch that the known flags show is never taken and each
// instruction that no run reaches, and makes each branch that is always
// taken a `JMP`.
//
// A lone `LDY #k` where A holds k stays, though `TAY` is a byte shorter,
// since `apply_y_peephole` drops an `LDY #k` where Y already holds k,
// and it takes Y to be unknown after a `TAY`.
asm_ast::Program apply_branch_known_a(asm_ast::Program prog, const NameSet& promised,
                                      const NameSet& noreturn = {});

}  // namespace c6502::passes
