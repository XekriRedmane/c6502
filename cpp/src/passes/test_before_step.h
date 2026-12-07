#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Moves each pointer step `INC p; BNE l; INC p+1; l:` (or `INY` in place
// of `INC p`) that sits between a load of A and an `ORA #0; Bxx t` that
// tests it past the branch, and drops the `ORA #0`, in every function
// of `prog`. The move is made only with the step's bytes and Y dead at
// `t`, and N and Z dead after the branch, where the step now sets them.
// `zp_symbols`
// maps the compiler's zero-page slot symbols to their addresses, and
// may be null.
asm_ast::Program apply_test_before_step(asm_ast::Program prog, const SymbolAddrs* zp_symbols);

}  // namespace c6502::passes
