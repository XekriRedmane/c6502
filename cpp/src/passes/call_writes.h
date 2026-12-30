// The bytes of memory a call of a function of the unit may write, from
// the `JSR` until control comes back.
//
// A function's summary is the union of what `memory_effects` gives for
// each instruction of it and of the functions it calls or tail-calls,
// and the hardware stack, where the `JSR` pushes the return address. It
// rests on these conventions, which no single instruction's code shows.
//
//   * A call runs the instructions of the function it names, and of the
//     functions those call, and nothing else. A function the unit
//     doesn't define, a call through `icall`, and a `JumpIndirect` run
//     code that isn't among the unit's functions, so a function that
//     reaches one has no summary.
//   * Control comes back only through the callee's `Return` or `Ret`.
//     A call of a function in `noreturn` never comes back, so the bytes
//     that function writes don't reach the caller.
//   * A `Frame`, `Stack`, or pointer operand names a byte by the value
//     FP, SSP, DPTR, a zero-page pointer, or Y holds inside the callee,
//     which no location of the caller's names, so a function that
//     writes through one has no summary. An indexed write may reach any
//     byte of its object, whatever the index holds.
//   * DPTR is scratch at a call (`is_call_scratch`). A function called
//     directly never reads it before writing it, and a call may leave
//     any value in it, so the alias query (`may_alias` in
//     asm_aliasing.h) takes every call to write both of its bytes, with
//     a summary or without. A function may then use it freely, as
//     index_move_scratch does, since its value at a return is never
//     read, and the dead-store walk (asm_dead_store.h) takes its value
//     to die at a direct call and at a return. The `icall` trampoline
//     reads it, since it jumps through it. SSP, FP, and HARGS have no
//     such convention: a call may read them, and writes them as its
//     summary says.
//   * The passes that run after the summaries were taken add no write
//     to a function that its callers' rewrites depend on.
//     `check_call_writes` checks this for the parameter slots. A
//     function counts as writing each of its own parameter bytes that
//     one of its locals copies, since slot_coalescing, which runs after
//     the sweeps, may give such a local the parameter's own slot. A
//     sweep can make that copy after callers were rewritten under a
//     summary without it, so slot_coalescing also takes the summaries
//     the callers were rewritten under, and renames a local only to a
//     parameter byte that they all count as written.
//
// cpp/tests/test_known_state.cpp proves the analysis's facts across a
// call of a function that has a summary, by running the callee's code
// in place of the `JSR`.
#pragma once

#include <map>
#include <string>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/asm_effects.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// The bytes each function of the unit that has a summary may write
// when called, by name. Each location is a `Data` or `ZP` byte, a whole
// object (`kObject`), or the hardware stack.
using CallWrites = std::map<std::string, std::vector<MemLoc>, std::less<>>;

// Returns whether `op` is a byte of DPTR, which is scratch at a call by
// the convention at the top of this file: its value dies at a direct
// call (not one through `icall`) and at a return.
bool is_call_scratch(const asm_ast::Type_operand& op);

// Returns the summary of each function of `prog` that has one, by the
// conventions at the top of this file. `noreturn` names the functions
// that never return.
CallWrites call_writes(const asm_ast::Program& prog, const NameSet& noreturn);

// What one run of a pass of the peephole sweep that reads the summaries
// keeps for the next run, which is the functions it left as they were
// and the summaries it ran under.
struct SummaryMemo {
  UnchangedFunctions unchanged;
  CallWrites summaries;
};

// Returns `call_writes(prog, noreturn)`. `memo` takes the result and
// forgets each function that calls a function whose summary differs from
// the one the last run took, since a function's rewrites follow from
// its callees' summaries.
CallWrites call_writes(const asm_ast::Program& prog, const NameSet& noreturn, SummaryMemo& memo);

// Narrows `promised`, the summaries that passes have read so far, by
// `summaries`, a later set of them. A function's entry keeps the
// locations that both hold, since a caller rewritten under either one
// relies on the function leaving every other byte alone. A function
// with no entry yet takes its summary from `summaries`.
void narrow_promises(CallWrites& promised, const CallWrites& summaries);

// Throws `InternalError` when an instruction of a function of `prog`
// writes a byte of a parameter slot (`__zpabi_`) that the function's
// entry in `promised` doesn't hold. That is, a pass after the summaries
// were read added a write that a caller's rewrite may have taken to be
// absent, which breaks the last convention at the top of this file.
void check_call_writes(const asm_ast::Program& prog, const CallWrites& promised);

// Throws `InternalError` when a call or tail call of a function `g`
// may find a byte of one of `g`'s parameter slots changed since the
// caller stored it. The check covers each byte of `g` that the caller
// stores anywhere in its body, other than a byte of a slot share
// (`ctx.share_users`). On every path to the call, the byte must
// have been stored after the last instruction that may write it, by
// `may_alias` with `slot_symbols` and the summaries of `prog`'s
// functions. That counts a store into another function's slot that
// `ctx.may_share_after_link` lets the linker put in the same byte, and
// a call whose summary writes such a slot. A store through a pointer
// counts as a write of the byte only when a function of `prog` other than
// `g` takes the address of the byte's parameter, since an address that
// `g` takes is valid only while `g` runs. The passes that drop the store
// of an argument a byte still holds, such as redundant_store, rest on
// these rules or stricter ones, so a write that a later pass adds, such
// as a local that slot_coalescing renames to a callee's slot, fails the
// check. A `JumpTable` goes to each of its targets, and a case comes
// back to its `return_to`. A call of an entry `<f>@in` isn't checked,
// since the entry stores the arguments itself. The check runs with the
// IR checks (`C6502_CHECK_IR=1`).
void check_call_args(const asm_ast::Program& prog, const AsmContext& ctx,
                     const SymbolAddrs& slot_symbols, const NameSet& noreturn);

}  // namespace c6502::passes
