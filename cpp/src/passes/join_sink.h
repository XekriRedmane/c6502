#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Moves an instruction that ends two or more ways into a join to the
// join itself, in each function of the program, until none is left. A
// way in is a branch or a `JMP` to one of the join's labels, or the
// fall-through from the instruction before the labels. The ways that
// drop the instruction are the fall-through and the `JMP`s with the
// same instruction before them, or, when nothing falls into the join,
// the largest group of `JMP`s with the same instruction before them.
// The other ways in go to a new label after the moved instruction,
// `.sink@N`, numbered across the program from one more than the largest
// already there. A join at the function's start, a join that a jump
// table or a label operand names, and a join that a `JMP` with register
// arguments reaches are left alone.
//
// A non-volatile move into memory from anything but a register is
// `LDA src; STA dst` once emitted, so its store can move without its
// load, and an `if` chain whose arms end `LDA #k; STA s; JMP join`
// keeps one `STA s` at the join. A way that drops the instruction runs
// the same instructions as before less a `JMP`, which changes no
// register, flag, or memory, so a volatile access can move too.
asm_ast::Program apply_join_sink(asm_ast::Program prog);

}  // namespace c6502::passes
