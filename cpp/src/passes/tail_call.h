#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/slot_coalescing.h"

namespace c6502::passes {

// Rewrites each `Call(name); Return(_)` of the program's functions as
// `Jump(name)`, and each `Jump` to a label followed by a bare `Return`
// as a copy of that `Return`. A call with an inline string stays a call.
// So does a call in a function that `ctx.promises` says gives a register
// back, unless the callee gives that register back too and doesn't take
// an argument in it, since otherwise the function would have to restore
// the register after the call (register_promises.h). So does a call of a
// callee that preserves X or Y where the return hands that register
// back, since the register's value then comes from this function.
asm_ast::Program apply_tail_call(asm_ast::Program prog, const AsmContext& ctx = {});

// Throws `CompileError("AbiSelectionError", ...)` for a call that is
// still a `JSR` and passes the calling function's inline string on: a
// `Call` of a function that `abi` gives inline-string bytes, with no
// string of its own. Such a call has to become a `JMP`, so that the
// callee finds the original return address on the hardware stack, which
// `apply_tail_call` does only for a call right before a bare `Return`.
void check_inline_string_jumps(const asm_ast::Program& prog, const AbiLayouts& abi);

}  // namespace c6502::passes
