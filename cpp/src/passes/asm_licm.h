#pragma once

#include <optional>
#include <string>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

// Moves to just before each loop its invariant constant stores, its
// copies of stable bytes, and its stores of an X or Y that the loop
// leaves unchanged, repeating on each function until nothing more
// moves. A loop is the instructions from a label to a later branch or
// jump back to it, and a `keep` loop is left alone. `zp_cells` maps the
// compiler's zero-page slot symbols and the zero-page globals to their
// addresses, and `zp_slot_symbols` maps the slot symbols alone. With
// `zp_slot_symbols`, the slots at one address count as one byte. Either
// may be null.
asm_ast::Program apply_licm(asm_ast::Program prog, const AsmContext& ctx,
                            const SymbolAddrs* zp_cells = nullptr,
                            const SymbolAddrs* zp_slot_symbols = nullptr);

namespace asm_licm {

// Returns the target of a `Jump` or `Branch`, or nothing for any other
// instruction.
std::optional<std::string> branch_or_jump_target(
    const asm_ast::Type_instruction& inst);

// Returns whether the only label in `instrs[begin..end]` (inclusive)
// that an instruction outside that range jumps or branches to is
// `header_name`.
bool is_single_entry(Instrs instrs, std::size_t begin, std::size_t end,
                     const std::string& header_name);

}  // namespace asm_licm

}  // namespace c6502::passes
