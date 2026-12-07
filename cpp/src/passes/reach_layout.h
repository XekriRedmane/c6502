#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Returns the program with code that nothing falls into moved out of
// the way of branches, or in after them, wherever that brings a branch
// within reach, as the comment at the top of reach_layout.cpp
// describes. Each function comes out no larger once
// `expand_long_branches` has run on it.
asm_ast::Program apply_reach_layout(asm_ast::Program prog);

}  // namespace c6502::passes
