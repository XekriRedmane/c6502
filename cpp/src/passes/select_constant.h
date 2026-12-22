#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Rewrites each `Bcc .else; LDr #k; JMP .end; .else:` of the program's
// functions, where r is dead at `.else` and the flags at `.end`, as
// `LDr #k; B!cc .end; .else:`, with the load moved above the compare
// the branch reads when the branch reads N or Z. A `?:` among constants
// then loads each constant before the branch past the rest, and no arm
// jumps.
asm_ast::Program apply_select_constant(asm_ast::Program prog);

// Rewrites the arms that `join_sink` leaves when it moves each arm's
// store of a constant (`LDA #k; STA s; JMP .end`) to the join, as
// `apply_select_constant` does. It also takes an arm that only
// a branch enters, `Bcc .arm` ... `.arm: LDr #k; JMP .end`, which a
// `switch` makes of each case, as `LDr #k; Bcc .end`, with the arm
// gone. Where every way into a join `.end: STA s` loads A with a
// constant, the loads and the store change to X or Y when that lets
// more arms go. The functions of `promised`, which set N and Z at their
// returns (nz_return.h), and the functions with a jump table are left
// alone. A join of a function of `keeps_x` or `keeps_y` doesn't change to
// the register the function promises to keep, since the code that saves
// it (register_promises.h) has already been placed.
asm_ast::Program apply_late_select_constant(asm_ast::Program prog, const NameSet& promised,
                                            const NameSet& keeps_x = {},
                                            const NameSet& keeps_y = {});

}  // namespace c6502::passes
