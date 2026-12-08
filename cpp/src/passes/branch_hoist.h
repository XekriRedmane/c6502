#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Moves the instructions that both ways out of a conditional branch
// start with to just before the branch, in each function of the
// program. The ways out are the fall-through and the branch's target,
// and each has to be entered by that branch alone. The fall-through
// can't start with a label, and the target's labels have no other
// reference and no instruction falling into them. A moved instruction
// leaves the flag the branch reads alone, so the branch goes the same
// way, and each way then runs the same instructions as before.
//
// An `if` whose arms set up the same arguments for different calls,
// `TAX; LDA FOOD_TBL,X; ...; JMP tick` against `...; JMP tick_snd`,
// keeps one copy of the setup. The pass is in the sweep, so that the
// passes after it there work on the one copy, and it leaves the test at
// the top of a loop to `rotate_loop_test`.
asm_ast::Program apply_branch_hoist(asm_ast::Program prog);

}  // namespace c6502::passes
