#pragma once

#include "passes/type_checking.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `tac` without each function of internal linkage that no call
// chain from a kept function reaches. A function is kept when it has
// external linkage, when its address is taken, or when it has a
// `section` or `address` attribute, which `symbols` holds. A program
// with nothing to drop comes back unchanged.
tac_ast::Program drop_dead_functions(tac_ast::Program tac, const SymbolTable& symbols);

}  // namespace c6502::passes
