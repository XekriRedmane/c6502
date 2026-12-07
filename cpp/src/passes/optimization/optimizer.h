#pragma once

#include "passes/optimization/driver.h"
#include "passes/type_checking.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns the TAC optimizer's driver, with its lists of passes in the
// order they run.
const framework::PhaseDriver& tac_driver();

// Returns `fn` after the driver: SSA construction, the fixed point, and
// SSA destruction. Without a symbol table (null) the SSA conversion is
// skipped, since the renaming needs the table to give the new names
// their types, and the passes that work in SSA form do nothing.
// `address_taken` is `framework::PassContext::address_taken`.
tac_ast::Function optimize_function(tac_ast::Function fn, SymbolTable* symbols,
                                    const NameSet* address_taken = nullptr);

// Returns the names that a `GetAddress` of `prog`, or an address in a
// static's initializer, takes the address of.
NameSet statics_address_taken(const tac_ast::Program& prog);

// Returns `prog` with `optimize_function` of each `Function`, given the
// `statics_address_taken` of `prog`. The `StaticVariable`s pass through
// unchanged.
tac_ast::Program optimize_program(tac_ast::Program prog, SymbolTable* symbols);

}  // namespace c6502::passes
