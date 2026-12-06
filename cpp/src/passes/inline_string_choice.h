// The choice, under `-O`, of the `static` functions that take their
// string after the JSR without `[[c6502::inline_string]]`
// (docs/optimizations/inline_string_choice.md).
#pragma once

#include "c99_ast.h"

namespace c6502::passes {

// Gives the marker `inline_string::kInferredMarker` to the parameter of
// each `static` function of `prog` that it chooses, in every
// declaration of the function. A function is chosen when it's defined
// here, isn't `main`, has no inline-string parameter already, has a
// parameter of a pointer to a const character type that every call
// passes a string literal without a NUL before its end, isn't named
// anywhere but as a callee, and saves bytes by the estimate in the
// document. Runs on the type-checked program, before `c99_to_tac`.
void choose_inline_strings(c99_ast::Program& prog);

}  // namespace c6502::passes
