#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Shortens the jumps of every function of the program, as the comment
// at the top of short_jumps.cpp describes: a jump to a stub that only
// tail-calls another function goes there itself, a jump to an `RTS`
// becomes one, the stubs nothing reaches go, a `JMP` where a flag's
// value is known becomes a branch on that flag when its label is in
// reach, a branch around an `RTS` goes to another `RTS` in reach on the
// opposite condition, a branch over a branch on the opposite condition
// goes, and a `JMP` into a loop's test of the byte just stored, or into
// a loop's test that is a lone branch, becomes a branch past the test.
// `promised` and
// `noreturn` are those that `check_nz_returns` (nz_return.h) is given
// later, and the branches don't change that check's verdict on the
// program.
asm_ast::Program apply_short_jumps(asm_ast::Program prog, const NameSet& promised = {},
                                   const NameSet& noreturn = {});

}  // namespace c6502::passes
