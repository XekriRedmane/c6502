// What the 6502 code for one asm instruction reads and writes among A,
// X, Y, and the flags N, Z, C, and V, as `asm_to_asm2` and `asm_emit`
// write it. The emitter routes some instructions through registers
// their operands don't name: a store of a constant or of a memory byte
// goes through A (`LDA #k; STA m`), a store of X or Y to the soft stack
// or through a pointer through A (`TXA; STA (zp),Y`), a move between X
// and Y through A (`TXA; TAY`), and an operand with an `LDY #off` setup
// through Y. A pass that asks what an instruction changes asks here.
#pragma once

#include <cstdint>

#include "asm_ast.h"

namespace c6502::passes {

// A set of registers and flags, one bit each.
using Locs = std::uint8_t;
inline constexpr Locs kLocA = 1;
inline constexpr Locs kLocX = 2;
inline constexpr Locs kLocY = 4;
inline constexpr Locs kLocN = 8;
inline constexpr Locs kLocZ = 16;
inline constexpr Locs kLocC = 32;
inline constexpr Locs kLocV = 64;
inline constexpr Locs kLocNZ = kLocN | kLocZ;
inline constexpr Locs kLocAll = 127;

struct Effects {
  // The registers and flags whose values on entry the code reads, before
  // it writes them. A call, a tail call, and a return also read the
  // registers and the carry that pass an argument or a result
  // (`reg_args`, `save_a`, `save_x`, `save_y`, `save_c`), and a `Phi`
  // reads its register sources.
  Locs reads = 0;
  // The registers and flags the code writes. A `Call` writes every one
  // but the registers it preserves (`call_preserves`). A `Jump`, a
  // `Return`, and a `Ret` write none, since control leaves the function
  // at them or goes to a label.
  Locs writes = 0;
  // The registers whose final values N and Z are set from: the register
  // an `LDA`, `LDX`, `LDY`, `PLA`, transfer, ALU operation, shift of A,
  // `INX` / `INY` / `DEX` / `DEY`, or compare with 0 sets them from,
  // with the registers a transfer copied that value to. Empty when the
  // code sets N and Z from anything else (a compare, `BIT`, a step or
  // shift of memory, or a call), and when the last writer of N and Z
  // is the `LDY #off` of an operand's setup, which `y_peephole` drops
  // when Y already holds the offset and which then leaves N and Z as
  // the code before it set them.
  Locs nz = 0;
};

// Returns the effects of `instr`. A `Pseudo` operand counts as a byte
// of `Data`, without the `LDY` setup that a pseudo which becomes a frame
// slot gets. An operand form the emitter rejects counts as reading and
// writing everything.
Effects effects(const asm_ast::Type_instruction& instr);

// Return whether the code for `instr` may write A, X, or Y.
bool writes_a(const asm_ast::Type_instruction& instr);
bool writes_x(const asm_ast::Type_instruction& instr);
bool writes_y(const asm_ast::Type_instruction& instr);

// Returns whether N and Z hold the value of the register `reg` (one of
// `kLocA`, `kLocX`, `kLocY`) after `instr`, given whether they held it
// before. An instruction that writes neither N nor Z keeps the answer,
// unless it writes the register.
bool nz_from_after(const asm_ast::Type_instruction& instr, Locs reg, bool before);

}  // namespace c6502::passes
