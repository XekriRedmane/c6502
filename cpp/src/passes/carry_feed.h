#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Keeps a carry in the flag where the code turns it into the byte 0 or
// 1 and reads the byte back, in every function. The consumers of the
// byte are an `ADC` that adds it, an `SBC` that subtracts its
// complement, with any constant added to the byte folded into the
// operand, and a test that sets the carry from it again. It also folds
// a byte plus the carry, widened to two bytes, plus another byte into
// one `ADC`, and keeps a loop's carry from one pass to the next in
// the flag, and compares the 9-bit sum of two bytes with a byte by its
// carry and its low byte. `zp_slot_symbols`, which may be null, is passed to
// `mem_dead_after`.
asm_ast::Program apply_carry_feed(asm_ast::Program prog, const AsmContext& ctx,
                                  const SymbolAddrs* zp_slot_symbols = nullptr);

}  // namespace c6502::passes
