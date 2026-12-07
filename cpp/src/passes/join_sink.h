#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Moves an instruction that ends every way into a join to the join
// itself, in each function of the program, until none is left. A way
// in is a `JMP` to one of the join's labels, which drops its copy, or
// the fall-through from the instruction before the labels. The copy
// before each of at least two ways in has to be the same load, store,
// arithmetic, shift, compare, push, or pull, and the fall-through, when
// there is one, has to be among them. A branch to the join, and a `JMP`
// with some other instruction before it, go to a new label after the
// moved instruction, `.sink@N`, numbered across the program from one
// more than the largest already there. A join at the function's start,
// and one that a jump table or a label operand names, is left alone.
//
// A non-volatile move into memory from anything but a register is
// `LDA src; STA dst` once emitted, so its store can move without its
// load, and an `if` chain whose arms end `LDA #k; STA s; JMP join`
// keeps one `STA s` at the join. Each way in runs the same instructions
// as before less a `JMP`, which changes no register, flag, or memory,
// so any of those instructions can move, a volatile access included.
//
// The pass runs after the last peephole fixed point (CLAUDE.md).
asm_ast::Program apply_join_sink(asm_ast::Program prog);

}  // namespace c6502::passes
