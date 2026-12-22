// The functions that return their byte with N and Z set from it, so
// that a caller may branch on the result without testing it again.
//
// Under -O, a zp_abi function that returns a one-byte integer in A
// promises that N and Z match A at its return, with the exceptions that
// `choose_nz_returns` lists. Every unit makes that choice for a function
// with external linkage from the declaration alone, as it does the
// carry return, so a caller in another unit makes the same choice as
// the definition, and the link metadata carries `nz=true` on the `def`
// and `ext` lines so that the linker can check it.
//
// A caller drops the `ORA #$00` or `CMP #$00` after such a call
// (`redundant_compare`). The callee keeps the promise through
// `apply_nz_returns`, which runs late in the asm back end and puts a
// `TAX` before each return that doesn't already leave N and Z from A.
// `check_nz_returns` verifies the promise on the finished program.
#pragma once

#include <array>
#include <cstddef>
#include <map>
#include <optional>
#include <span>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "passes/abi_selection.h"
#include "passes/asm_liveness.h"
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
// a function that doesn't. A function of `keeps_x`, which gives X back
// to its caller (register_promises.h), gets `TAY` in place of `TAX`, and
// one of `keeps_x` and `keeps_y` gets `ORA #0`. A call or a jump to a
// function of `noreturn` ends its path.
asm_ast::Program apply_nz_returns(asm_ast::Program prog, const NameSet& promised,
                                  const NameSet& noreturn = {}, const NameSet& keeps_x = {},
                                  const NameSet& keeps_y = {});

// For each instruction of a function, whether N and Z were set from A
// before it, by the walks of `check_nz_returns`: entered with them set
// from something else (`[0]`) and from A (`[1]`), and none where that
// walk doesn't reach. At a label the state is the one after the label
// meets the ways into it.
using NzStates = std::vector<std::array<std::optional<bool>, 2>>;

// Returns the `NzStates` of each function `prog` defines, with the
// calls counted as `check_nz_returns` counts them, or nothing when
// `promised` is empty, since then there is no promise to check.
std::map<std::string, NzStates, std::less<>> nz_states(const asm_ast::Program& prog,
                                                       const NameSet& promised,
                                                       const NameSet& noreturn = {});

// Returns the first function of `promised` that `prog` defines and that
// returns with N and Z from something other than A, or none.
std::optional<std::string> broken_nz_return(const asm_ast::Program& prog,
                                            const NameSet& promised,
                                            const NameSet& noreturn = {});

// Returns whether the N and Z before `instrs[idx]` can reach a return
// before an instruction sets them again. A tail call, a `Jump` to a
// label that `instrs` doesn't have, counts as a return, since the callee
// may return the flags it was entered with, and a call of a function of
// `defined` passes them on for the same reason. A call or a jump to a
// function of `noreturn` ends the path.
bool nz_reach_return(std::span<const asm_ast::Type_instruction> instrs, const LabelMap& labels,
                     std::size_t idx, const NameSet& defined, const NameSet& noreturn);

// Returns the functions of `prog` whose N and Z at a return the walks
// of `check_nz_returns` read: those of `promised`, and each function
// that one of them reaches by a tail call, or by a call whose N and Z
// reach its return (`nz_reach_return`). The check takes such a callee
// to keep the promise where its own walk finds that it does, so a pass
// that changes the N and Z at the callee's returns breaks the caller's
// promise as it would the callee's own.
NameSet nz_returns_read(const asm_ast::Program& prog, const NameSet& promised,
                        const NameSet& noreturn = {});

// Throws an `InternalError` that names the first function of `promised`
// that `prog` defines and that returns with N and Z from something
// other than A, as the caller of such a function would then branch on
// the wrong value.
void check_nz_returns(const asm_ast::Program& prog, const NameSet& promised,
                      const NameSet& noreturn = {});

}  // namespace c6502::passes
