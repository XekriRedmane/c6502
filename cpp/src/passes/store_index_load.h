#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Rewrites each `STA m; LDX m` and `STA m; LDY m` to `STA m; TAX` and
// `STA m; TAY` in every function, where m is a byte of memory and
// neither access is volatile. The transfer sets N and Z from the same
// value as the load. The statics come back unchanged.
//
// It runs after the last peephole sweep. In the sweep, `redundant_load`
// makes this rewrite only where m is a user's named object or is dead
// after the load, since `loop_counter_to_x` and `counter_to_index_reg`,
// which run between the sweeps, match a counter's `LDX m`.
asm_ast::Program apply_store_index_load(asm_ast::Program prog);

}  // namespace c6502::passes
