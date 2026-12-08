#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Rewrites each `Bcc .else; LDr #k; JMP .end; .else:` of the program's
// functions, where r is dead at `.else` and the flags at `.end`, as
// `LDr #k; B!cc .end; .else:`, with the load moved above the compare
// the branch reads when the branch reads N or Z. A `?:` among constants
// then loads each constant before the branch past the rest, and no arm
// jumps.
asm_ast::Program apply_select_constant(asm_ast::Program prog);

}  // namespace c6502::passes
