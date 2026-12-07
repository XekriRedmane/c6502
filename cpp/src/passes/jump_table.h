#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Turns each chain of at least four `CMP #k; BEQ case` on A, with k
// from 0 to 127, into a `JumpTable`, in every function of the program,
// when A, N/Z, C, and the index register are dead at every case and the
// default. When every k is a multiple of a power of 2, the table can
// hold an entry for every k/2^s alone, after s rounds of `LSR A; BCS
// default`, and k can then go up to 255. Where it saves bytes, points
// the entries of the cases that only call a function at the function,
// with the code after the switch as the table's `return_to`, and every
// other case pops the pushed address. It makes a table only when the
// table is shorter than the chain once the call-only stubs it removes,
// and the bytes that `apply_jump_table_returns` will save, are counted.
// The labels it adds are `.jtab@N`, `.jtdef@N`, and `.jtpop@N`,
// numbered across the program from one more than the largest already
// there.
asm_ast::Program apply_jump_tables(asm_ast::Program prog, const NameSet& promised = {});

// Lets each case of a table with a `return_to` keep the pushed address
// instead of popping it, when nothing but such cases enters the case's
// code and every path through it goes on at `return_to` without
// touching the stack. The case then ends with `RTS`, or with `JMP f` in
// place of a last `JSR f`. The rewritten case leaves the function, as
// far as the passes can tell, so this runs after the last pass that
// follows liveness through a table's `return_to`. In the functions in
// `promised`, whose every `RTS` sets N and Z from A (nz_return.h),
// `apply_nz_returns` puts a `TAX` before each new `RTS`, so a case keeps
// the address there only when X and the flags are dead at `return_to`.
asm_ast::Program apply_jump_table_returns(asm_ast::Program prog, const NameSet& promised = {});

}  // namespace c6502::passes
