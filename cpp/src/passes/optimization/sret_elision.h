#pragma once

#include "passes/type_checking.h"
#include "tac_ast.h"

namespace c6502::passes {

// Removes the copies of a struct or union that comes back through the
// hidden sret pointer, as the comment at the top of sret_elision.cpp
// describes. `symbols` and `types` tell the locals from the other names
// and give their sizes. Without a symbol table (null) the program comes
// back unchanged.
tac_ast::Program elide_sret_copies(tac_ast::Program prog, const SymbolTable* symbols,
                                   const TypeTable* types);

}  // namespace c6502::passes
