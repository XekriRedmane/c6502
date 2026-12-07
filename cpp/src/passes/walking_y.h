#pragma once

#include <cstddef>
#include <optional>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/asm_liveness.h"

namespace c6502::passes {

// Keeps Y at 0 through each loop whose writes of Y all set it to 0, with
// one `LDY #0` in front of the loop, and then walks a pointer that the
// loop steps by one with Y, in every function of `prog`. The comment at
// the top of walking_y.cpp gives the shapes and the conditions.
// `zp_symbols` maps the compiler's zero-page slot symbols to their
// addresses, and may be null.
asm_ast::Program apply_walking_y(asm_ast::Program prog, const SymbolAddrs* zp_symbols);

// The queries about a pointer's bytes, for the passes that move its
// steps.
namespace walking_y {

// Returns the zero-page address of the byte `op` names, if it names one
// that `zp_symbols` resolves.
std::optional<asdl::Int> zp_byte(const asm_ast::Type_operand& op, const SymbolAddrs* zp_symbols);

// Returns whether `op` is a byte of a compiler slot (`__local_*`,
// `__zpabi_*`, or a `ZP` byte), whose value after a return doesn't
// matter.
bool is_slot_byte(const asm_ast::Type_operand& op);

// Returns whether both bytes of the pointer at `p` are dead at
// `instrs[start]`, or only its high byte with `high_only`.
bool pointer_dead_at(Instrs instrs, const LabelMap& labels, std::size_t start, asdl::Int p,
                     const SymbolAddrs* zp_symbols, bool high_only = false);

}  // namespace walking_y

}  // namespace c6502::passes
