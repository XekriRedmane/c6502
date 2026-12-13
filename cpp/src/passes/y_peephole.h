#pragma once

#include <string>
#include <vector>

namespace c6502::passes {

// Returns `lines`, the text `asm_emit` writes, with each `LDY #imm`
// dropped when Y already holds `imm` and no code after it can read the
// N and Z it sets, and written as `INY` or `DEY` when Y holds one less
// or one more. Y is unknown after a `JSR`, a
// `TAY`, or any other `LDY`. At a `.` label that its function defines
// once and that only branches and `JMP`s above it name, Y keeps a value
// that every way in carries, the fall through included. A branch after
// a `JMP`, `RTS`, or `RTI` and before the next label adds no way in,
// since no run reaches it. At any other label, such as a function's
// entry, a loop's head, or a jump table's entry, Y is unknown.
std::vector<std::string> apply_y_peephole(const std::vector<std::string>& lines);

}  // namespace c6502::passes
