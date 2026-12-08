#pragma once

#include "asm_ast.h"

namespace c6502::passes {

// Shares, in each function of the program, the longest repeated run of
// instructions before two jumps to the same place, or before two
// returns that leave the same registers and carry live when the run is
// 3 instructions and 5 bytes or more, until no such pair is left. A
// copy of any length that only the fall-through of a branch over it
// reaches goes with its jump, and the branch, inverted, goes to the
// other copy. The labels it adds are `.xjump@N`, numbered across the
// program from one more than the largest already there.
asm_ast::Program apply_cross_jump(asm_ast::Program prog);

}  // namespace c6502::passes
