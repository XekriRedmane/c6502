#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Rewrites each tail call through a function pointer, the `Jump` to the
// runtime's `icall` trampoline that `apply_tail_call` makes of `JSR
// icall; RTS`, as `JumpIndirect` through DPTR, the `JMP (DPTR)` that
// `icall` runs. When the run of copies right before the jump leaves in
// DPTR two consecutive bytes of zero page, or of an object at a fixed
// address, the jump goes through those bytes, and the copies are
// dropped. A callee reached through a pointer
// takes its arguments on the soft stack and reads neither A, X, Y, nor
// DPTR on entry, so the copy has no other reader.
//
// The NMOS 6502's `JMP ($xxFF)` reads the target's high byte from
// $xx00, so a pointer whose low byte would be at $xxFF keeps the copy.
// So does a pointer in an object whose final address could be at $xxFF:
// a promoted object, which the linker can put back in the data segment,
// an `extern` one, or an ordinary static. c6502's linker refuses a
// function that calls through a pointer under -O
// (`validate_eligibility`), so the unit links only through its -S text
// and another assembler, which places those objects, and nothing keeps
// them off $xxFF there. An address that the declaration gives is final,
// and a zero-page object that the unit defines without one lies below
// $80 wherever the unit or a linker places it.
//
// The region runs it after `apply_short_jumps`, the last pass that
// follows liveness or flags, and before `apply_shared_tails` and
// `apply_outline_runs`, which would otherwise split the copy from its
// jump. `apply_shared_tails` takes a `JumpIndirect` to end a segment,
// as a `Jump` does, and `apply_outline_runs` leaves it out of the runs
// it moves.
asm_ast::Program apply_indirect_jumps(asm_ast::Program prog, const AsmContext& ctx);

}  // namespace c6502::passes
