#pragma once

#include "asm_ast.h"
#include "passes/slot_coalescing.h"

namespace c6502::passes {

// Rewrites each `Call(name); Return(_)` of the program's functions as
// `Jump(name)`, and each `Jump` to a label followed by a bare `Return`
// as a copy of that `Return`. A call with an inline string stays a call.
asm_ast::Program apply_tail_call(asm_ast::Program prog);

// Throws `CompileError("AbiSelectionError", ...)` for a call that is
// still a `JSR` and passes the calling function's inline string on: a
// `Call` of a function that `abi` gives inline-string bytes, with no
// string of its own. Such a call has to become a `JMP`, so that the
// callee finds the original return address on the hardware stack, which
// `apply_tail_call` does only for a call right before a bare `Return`.
void check_inline_string_jumps(const asm_ast::Program& prog, const AbiLayouts& abi);

}  // namespace c6502::passes
