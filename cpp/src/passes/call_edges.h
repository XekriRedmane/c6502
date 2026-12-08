#pragma once

#include <vector>

#include "tac_ast.h"

namespace c6502::passes {

// Returns whether `instr` is a direct call to a `[[noreturn]]` function
// that passes no arguments, which isn't an edge of the call graph.
bool abandons_caller(const tac_ast::Type_instruction& instr);

// Returns the call `instr` is when it's an edge of the call graph, which
// every `FunctionCall` is but those that abandon their caller and those
// of the status builtins (builtin_functions.h), which call nothing.
// Returns null otherwise.
const tac_ast::FunctionCall* graph_call(const tac_ast::Type_instruction& instr);

// Returns the calls of `fn` that `graph_call` gives, in order. The
// pointers are into `fn`, which has to outlive them.
std::vector<const tac_ast::FunctionCall*> graph_calls(const tac_ast::Function& fn);

}  // namespace c6502::passes
