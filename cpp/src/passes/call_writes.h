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
//   * The passes that run after the summaries were taken add no write
//     to a function that its callers' rewrites depend on.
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

}  // namespace c6502::passes
