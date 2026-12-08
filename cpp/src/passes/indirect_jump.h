#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Rewrites each tail call through a function pointer, the `Jump` to the
// runtime's `icall` trampoline that `apply_tail_call` makes of `JSR
// icall; RTS`, as `JumpIndirect` through DPTR, the `JMP (DPTR)` that
// `icall` runs. When the instructions after the last label before the
// jump do nothing but copy two consecutive bytes of zero page, or of
// an object at a fixed address, into DPTR, the jump goes through those
// bytes, and the copy is dropped. A callee reached through a pointer
// takes its arguments on the soft stack and reads neither A, X, Y, nor
// DPTR on entry, so the copy has no other reader.
//
// The NMOS 6502's `JMP ($xxFF)` reads the target's high byte from
// $xx00, so a pointer whose low byte would be at $xxFF keeps the copy.
// So does a pointer in an object that the unit doesn't place itself,
// since the assembler that takes the -S text places it and nothing
// keeps it off $xxFF there.
//
// The region runs it after `apply_short_jumps`, the last pass that
// follows liveness or flags, and before `apply_shared_tails` and
// `apply_outline_runs`, which would otherwise split the copy from its
// jump. `apply_shared_tails` takes a `JumpIndirect` to end a segment,
// as a `Jump` does, and `apply_outline_runs` leaves it out of the runs
// it moves.
asm_ast::Program apply_indirect_jumps(asm_ast::Program prog, const AsmContext& ctx);

}  // namespace c6502::passes
