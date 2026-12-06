// The functions that return their byte with N and Z set from it, so
// that a caller may branch on the result without testing it again.
//
// Under -O, every function the unit reaches through zp_abi that returns
// a one-byte integer in A, other than one returning in the carry flag
// or one at a fixed address, promises that N and Z match A at its
// return (`choose_nz_returns`). Every unit decides that from the
// declaration alone, as it does the carry return, so a caller in
// another unit agrees with the definition, and the link metadata
// carries `nz=true` on the `def` and `ext` lines so that the linker can
// check it.
//
// A caller drops the `ORA #$00` or `CMP #$00` after such a call
// (`redundant_compare`). The callee keeps the promise through
// `apply_nz_returns`, which runs late in the asm back end and puts a
// `TAX` before each return that doesn't already leave N and Z from A.
// `check_nz_returns` verifies the promise on the finished program.
#pragma once

#include "asm_ast.h"
#include "passes/abi_selection.h"
#include "passes/type_checking.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns the functions of `symbols` that are zp_abi in `abi` and return
// a one-byte integer in A: not in the carry flag, not at a fixed
// address, not `main`, and not `noreturn`. A function whose declaration
// in `c99` names a register or a zero-page address for a parameter
// isn't chosen either, since that is how a routine written in assembly
// is declared, and its code sets the flags as it does. A `static`
// function's calls are all in `prog`, so it is chosen only when a
// call's result goes to a conditional jump or is returned, since
// otherwise the promise would cost it a `TAX` and save no caller
// anything.
NameSet choose_nz_returns(const tac_ast::Program& prog, const c99_ast::Program& c99,
                          const SymbolTable& symbols, const Abi& abi, const TypeTable* types);

// Returns `prog` with every return of each function of `promised` that
// it defines leaving N and Z from A, by a `TAX` before a return that
// doesn't, and by `JSR f; TAX; RTS` in place of a tail call `JMP f` of
// a function that doesn't. A call or a jump to a function of `noreturn`
// ends its path.
asm_ast::Program apply_nz_returns(asm_ast::Program prog, const NameSet& promised,
                                  const NameSet& noreturn = {});

// Throws an `InternalError` that names the first function of `promised`
// that `prog` defines and that returns with N and Z from something
// other than A, as the caller of such a function would then branch on
// the wrong value.
void check_nz_returns(const asm_ast::Program& prog, const NameSet& promised,
                      const NameSet& noreturn = {});

}  // namespace c6502::passes
