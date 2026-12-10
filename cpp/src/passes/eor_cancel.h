#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Merges two `EOR #imm` of A in one block, with nothing between them
// that reads or writes A or branches, into one `EOR` of the two
// immediates XORed together, at the second one's place. Two equal
// immediates cancel, and when N and Z are dead after the second `EOR`
// both go.
asm_ast::Program apply_eor_cancel(asm_ast::Program prog);

}  // namespace c6502::passes
