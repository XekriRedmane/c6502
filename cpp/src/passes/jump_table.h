#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Turns each chain of at least four `CMP #k; BEQ case` on A, with k
// from 0 to 127, into a `JumpTable`, in every function of the program,
// when A, N/Z, C, and the index register are dead at every case and the
// default. When every k is a multiple of a power of 2, the table can
// hold an entry for every k/2^s alone, after s rounds of `LSR A; BCS
// default`, and k can then go up to 255. Where it saves bytes, points
// the entries of the cases that only call a function at the function,
// with the code after the switch as the table's `return_to`. It makes a
// table only when the table is shorter than the chain once the
// call-only stubs it removes are counted. The labels it adds are
// `.jtab@N`, `.jtdef@N`, and `.jtpop@N`, numbered across the program
// from one more than the largest already there.
asm_ast::Program apply_jump_tables(asm_ast::Program prog);

}  // namespace c6502::passes
