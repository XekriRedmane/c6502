// The definition's side of `[[c6502::preserves_x]]` and `preserves_y`
// on a function the compiler compiles.
//
// A caller keeps a value in X (Y) across a call of a function declared
// `preserves_x` (`preserves_y`), so the function has to return with the
// register as it found it, at every `RTS` and at every tail call. The
// function keeps the promise one of two ways, and the pass takes the
// first that works.
//
// - Nothing in the function writes the register. A call or a tail call
//   counts as a write unless the callee promises the register too, or
//   is a function of the unit that writes it nowhere, through its own
//   calls included.
// - The function pushes the register on the hardware stack as it
//   starts and pulls it back before each exit, which costs 4 bytes and
//   11 cycles where A is free at both ends (`TXA; PHA` and `PLA; TAX`).
//   Where A holds an argument or the result, it waits in the other
//   index register (`TAY; TXA; PHA; TYA`) or in `DPTR`, which no
//   function reads at its entry or its exit. Each sequence leaves the
//   carry as it was, and N and Z from A when A is live, so a carry
//   return or an N and Z return (nz_return.h) keeps its flags. A frame
//   teardown (`Ret`) writes X and Y unless they hold the result, so a
//   `Ret` is spelled out and the register comes back after it.
//
// The pushed byte sits above the return address, so the runtime helpers
// that find their caller's return address there (`inline_str_arg` and
// `inline_str_ret`) can't be called once it's pushed, and a function
// with an `inline_arg(text)` parameter that has to save the register is an
// error. Every tail call in a promising function goes to a callee that
// keeps the registers it promises and takes none of them as an argument,
// since `apply_tail_call` leaves any other call a `JSR`, and the pass
// pulls the register back before the `JMP`. A function that needs no
// save gets a `JMP` back in place of each `JSR g ; RTS`, since each of
// its callees keeps the registers by the first test. No jump-table case
// of a promising function goes on at the table's `return_to` through an
// `RTS` (`apply_jump_table_returns`), so every `RTS` of the function is
// an exit.
#pragma once

#include <string_view>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/type_checking.h"

namespace c6502::passes {

// Returns the registers that each function of `symbols` declared
// `preserves_x` or `preserves_y` returns unchanged.
RegisterPromises register_promises(const SymbolTable& symbols);

// Returns whether a call of `name` may be taken to keep `reg` ("X" or
// "Y"): under `-O` when `ctx` has the promise, and without it only for
// a routine at a fixed address, since only `-O` links check that every
// unit sees the same promise (tac_to_asm_calls.cpp).
bool trusted_promise(const AsmContext& ctx, std::string_view name, std::string_view reg,
                     bool optimized);

// Returns `prog` with each function that `ctx.promises` names keeping
// its promise, by one of the two ways above. `noreturn` names the
// functions a call of which never comes back, and `takes_text` those
// that find a string through their return address. Throws
// `CompileError("RegisterPromiseError", ...)` for one of those that has
// to save a register, and an `InternalError` for a tail call that can't
// keep the promise.
asm_ast::Program apply_register_promises(asm_ast::Program prog, const AsmContext& ctx,
                                         bool optimized, const NameSet& noreturn = {},
                                         const NameSet& takes_text = {});

// Returns the functions of `prog` that `apply_register_promises`, given
// the same arguments, counts as able to come back with `reg` ("X" or
// "Y") changed, their callees included. A function it counts as keeping
// `reg` has callers that hold a value in `reg` across a call of it with
// no save, so a later pass that makes it write `reg` breaks them. With
// no promises, every function is counted.
NameSet register_writers(const asm_ast::Program& prog, const AsmContext& ctx,
                         std::string_view reg, bool optimized, const NameSet& noreturn = {});

// Throws an `InternalError` when a function of `prog` that `ctx.promises`
// names may return, or tail-call a function that doesn't give the
// register back, with a register it promises changed. It follows A, X,
// Y, and the bytes the function pushes from its start, with each call
// taken to change the registers its callee doesn't keep, and a tail
// call of a function of the unit followed into its code. It runs on the
// finished program of `-O`, after every pass that adds code to a
// promising function or moves code out of it.
void check_register_promises(const asm_ast::Program& prog, const AsmContext& ctx,
                             const NameSet& noreturn);

}  // namespace c6502::passes
