#pragma once

#include <functional>
#include <set>
#include <string>

#include "passes/type_checking.h"
#include "tac_ast.h"

namespace c6502::passes {

// Removes the copies of a struct or union that comes back through the
// hidden sret pointer, as the comment at the top of sret_elision.cpp
// describes. `symbols` and `types` tell the locals from the other names
// and give their sizes. A returned local moves into the caller's storage
// only in a function named in `zp_functions`, the functions that keep
// their parameters in zero page, since a soft-stack function would load
// the pointer from its frame for each access. Without a symbol table
// (null) the program comes back unchanged.
tac_ast::Program elide_sret_copies(tac_ast::Program prog, const SymbolTable* symbols,
                                   const TypeTable* types,
                                   const std::set<std::string, std::less<>>& zp_functions);

}  // namespace c6502::passes
