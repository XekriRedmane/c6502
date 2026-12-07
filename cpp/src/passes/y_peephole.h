#pragma once

#include <string>
#include <vector>

namespace c6502::passes {

// Returns `lines`, the text `asm_emit` writes, with each `LDY #imm`
// dropped when Y already holds `imm` and written as `INY` or `DEY`
// when Y holds one less or one more. A `JSR`, `TAY`, or `LDY` of memory
// forgets what Y holds. At a `.` label that only branches and `JMP`s
// above it name, Y keeps a value that every way in carries, the fall
// through included. Code after a `JMP`, `RTS`, or `RTI` adds no way in,
// since nothing reaches it before the next label. At any other label,
// such as a function's entry, a loop's head, or a jump table's entry,
// Y is unknown.
std::vector<std::string> apply_y_peephole(const std::vector<std::string>& lines);

}  // namespace c6502::passes
