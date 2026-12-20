#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Turns each chain of at least four `CMP #k; BEQ case` on A, with k
// from 0 to 255, into a `JumpTable`, in every function of the program,
// when N/Z, C, and the index register are dead at every case and the
// default. A has to be dead there too, except at a case where it holds
// the case's k on every way in, which gets an `LDA #k`. The table is indexed by k / 2^s for an s such that 2^s
// divides every k, after s rounds of `LSR A; BCS default`, and the
// index goes up to 127, so a chain with a k above 127 takes a table
// only when every k is even. Where it saves bytes, points
// the entries of the cases that only call a function at the function,
// with the code after the switch as the table's `return_to`, and every
// other case pops the pushed address. It makes a table only when the
// table is shorter than the chain once the call-only stubs it removes,
// and the bytes that `apply_jump_table_returns` will save, are counted.
// The labels it adds are `.jtab@N`, `.jtdef@N`, and `.jtpop@N`,
// numbered across the program from one more than the largest already
// there. `keeps` names the functions that `apply_jump_table_returns`
// leaves alone.
asm_ast::Program apply_jump_tables(asm_ast::Program prog, const NameSet& promised = {},
                                   const NameSet& keeps = {});

// Lets each case of a table with a `return_to` keep the pushed address
// instead of popping it, when the rewrite saves bytes, only cases that
// keep the address enter the case's code, and every path through it
// goes on at `return_to` without touching the stack. The case then ends
// with `RTS`, or with `JMP f` in place of a last `JSR f`. The liveness
// walks take the rewritten case for a return from the function, so this
// runs after the last pass that follows liveness through a table's
// `return_to`. In the functions in `promised`, whose every `RTS` sets N
// and Z from A (nz_return.h), `apply_nz_returns` may put a `TAX` before
// each new `RTS`, so a case keeps the address there only when X and the
// flags are dead at `return_to`. The functions in `keeps` promise to
// give a register back (register_promises.h), and are left alone, so
// that each `RTS` in them is an exit from the function.
asm_ast::Program apply_jump_table_returns(asm_ast::Program prog, const NameSet& promised = {},
                                          const NameSet& keeps = {});

}  // namespace c6502::passes
