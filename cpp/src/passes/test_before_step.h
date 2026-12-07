#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Moves each pointer step `INC p; BNE l; INC p+1; l:`, or the same step
// with `INY` in place of `INC p`, past the `ORA #0; Bxx t` after it, and
// drops the `ORA #0`, in every function of `prog`. The step must follow
// an instruction that sets N and Z from the value it puts in A, with
// only stores of registers in between, and `Bxx` must be BEQ, BNE, BMI,
// or BPL. The move is made only when the bytes of `p` that the step
// changes are compiler slots and dead at `t`, Y is dead at `t` for an
// `INY`, and N and Z are dead after the branch, where the step now sets
// them. `zp_symbols` maps the compiler's zero-page slot symbols to their
// addresses, and may be null.
asm_ast::Program apply_test_before_step(asm_ast::Program prog, const SymbolAddrs* zp_symbols);

}  // namespace c6502::passes
