// What the 6502 code for one asm instruction reads and writes among A,
// X, Y, and the flags N, Z, C, and V, as `asm_to_asm2` and `asm_emit`
// write it. The emitter routes some instructions through registers
// their operands don't name: a store of a constant or of a memory byte
// goes through A (`LDA #k; STA m`), a store of X or Y to the soft stack
// or through a pointer through A (`TXA; STA (zp),Y`), a move between X
// and Y through A (`TXA; TAY`), and an operand with an `LDY #off` setup
// through Y.
#pragma once

#include <cstdint>
#include <vector>

#include "asm_ast.h"
#include "ordered_map.h"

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
  // reads its register sources. A `Ret` with a frame and `save_x` also
  // reads A, which its teardown pushes with X and whose pull sets N and
  // Z last.
  Locs reads = 0;
  // The registers and flags the code writes. A `Call` writes every one
  // but the registers it preserves (`call_preserves`). A `Ret` with a
  // frame writes every one but those its teardown restores from the
  // hardware stack and doesn't change again before the `RTS`. A `Jump`,
  // a `Return`, and a `Ret` with no frame write none, since their code
  // is a lone `JMP` or `RTS`.
  Locs writes = 0;
  // The registers that hold the value N and Z were last set from, such
  // as the register of a load, an ALU operation, or a compare with 0,
  // and every register a transfer copied that value to. Empty when N
  // and Z come from anything else, such as another compare, `BIT`, a
  // step or shift of memory, or a call, and when their last writer is
  // the `LDY #off` of an operand's setup. `y_peephole` drops that `LDY`
  // when Y already holds the offset, and N and Z then keep what the
  // code before it set.
  Locs nz = 0;
};

// Returns the location of a register, or of the register `op` names,
// and 0 when `op` isn't a register.
Locs loc_of(const asm_ast::Type_reg& reg);
Locs loc_of(const asm_ast::Type_operand& op);

// Returns the effects of `instr`. A `Pseudo` operand counts as a byte
// of `Data`, without the `LDY` setup that a pseudo which becomes a frame
// slot gets. Code before register allocation takes its effects from the
// overload that takes `PseudoHomes`. An operand form the emitter rejects
// counts as reading and writing everything.
Effects effects(const asm_ast::Type_instruction& instr);

// Returns the registers and flags `instr` writes without reading them
// first, from its effects `e`. A `Call` kills every register and flag it
// writes, even one that passes an argument, since the callee reads the
// argument before anything after the call can.
Locs kills(const asm_ast::Type_instruction& instr, const Effects& e);

// Where the register allocator may put a pseudo: a byte that `LDA` and
// `STA` reach with zero-page or absolute addressing (`ZP`, or `Data` for
// a slot or a static), a slot in the soft-stack frame, whose every
// access the emitter writes after an `LDY #off`, or X or Y. Only a
// pseudo of one byte at offset 0 goes in X or Y.
using Homes = std::uint8_t;
inline constexpr Homes kHomeAbsolute = 1;
inline constexpr Homes kHomeFrame = 2;
inline constexpr Homes kHomeX = 4;
inline constexpr Homes kHomeY = 8;
inline constexpr Homes kHomesInMemory = kHomeAbsolute | kHomeFrame;
inline constexpr Homes kHomesAny = kHomesInMemory | kHomeX | kHomeY;

// The homes each pseudo of a function may take. A pass before the
// allocation, which has no coloring to go by, takes the default, a
// byte of memory for every pseudo, since the IR is written for that
// coloring, and the allocator puts a pseudo in X or Y only where its
// own checks show that the register's code differs from the memory's in
// nothing that's live.
struct PseudoHomes {
  Homes others = kHomesInMemory;
  OrderedMap<std::string, Homes> named;

  // Returns the homes of `p`, without X and Y for a byte at an offset.
  Homes of(const asm_ast::Pseudo& p) const;
};

// The effects of an instruction before register allocation, over every
// coloring of its pseudos that `PseudoHomes` allows and the emitter
// takes. A coloring the emitter rejects is left out, since a compile
// that makes it fails and runs no code. With no pseudo, these are the
// effects of the one form, with the kills of `kills`.
struct EffectsBeforeAllocation {
  // The registers and flags some coloring reads before writing them.
  Locs reads = 0;
  // The registers and flags some coloring writes.
  Locs writes = 0;
  // The registers and flags every coloring kills.
  Locs kills = 0;
  // The registers whose value N and Z reflect in every coloring.
  Locs nz = 0;

  bool operator==(const EffectsBeforeAllocation&) const = default;
};

// Returns the effects of `instr` before register allocation. A `Phi`
// counts as the move from each argument's source to its destination
// that `from_ssa` puts on the edge, and kills nothing, since the moves
// lie on the edges and a cycle among them goes through a temporary. When
// the emitter rejects every coloring, or `instr` has more than 256
// colorings, `instr` reads and writes everything and kills nothing.
EffectsBeforeAllocation effects(const asm_ast::Type_instruction& instr, const PseudoHomes& homes);

// Returns whether the code for `instr` may write A, X, or Y.
bool writes_a(const asm_ast::Type_instruction& instr);
bool writes_x(const asm_ast::Type_instruction& instr);
bool writes_y(const asm_ast::Type_instruction& instr);

// Returns whether N and Z hold the value of the register `reg` (one of
// `kLocA`, `kLocX`, `kLocY`) after `instr`, given whether they held it
// before. An instruction that writes neither N nor Z keeps the answer,
// unless it writes the register.
bool nz_from_after(const asm_ast::Type_instruction& instr, Locs reg, bool before);

// Bytes of memory that the code of an instruction reads or writes.
// Each location is given by the state at the instruction's start, so a
// `Frame` byte is FP plus its offset for the value FP has before the
// code runs, even where the code moves FP.
struct MemLoc {
  enum class Kind : std::uint8_t {
    // The byte `op` names, which is a `Data`, `Pseudo`, `ZP`, `Frame`,
    // `Stack`, `Indirect`, `IndirectY`, `IndirectZp`, or `IndirectZpY`
    // operand, or the byte an `IndexedData` operand reaches with the
    // index register's value at the start. A `ZP` byte has its offset
    // folded into its address, so `ZP($80)+1` and `ZP($81)` are written
    // alike. A `Frame` byte is FP plus the offset and a `Stack` byte SSP
    // plus the offset, so a negative offset names a byte below them.
    kOperand,
    // Any byte of the object that `op`, a `Data`, names.
    kObject,
    // A byte of the hardware stack, page 1.
    kHardwareStack,
    // A byte that the function `op` names may read (`kCallRead`) or
    // write (`kCallWrite`) when called. The top of asm_aliasing.cpp
    // gives the bytes it can't reach.
    kCallRead,
    kCallWrite,
    // Any byte.
    kAny,
  };
  Kind kind = Kind::kAny;
  asm_ast::Type_operand op = asm_ast::Imm{};

  bool operator==(const MemLoc&) const = default;
};

// The memory the code of an instruction reads and writes, from its
// start until control reaches the next instruction or leaves the
// function. A `Call` takes in the called function, which runs before
// control comes back. A `Jump` out of the function, a `Return`, and a
// `Ret` leave the function, so the bytes that the code after them reads
// aren't listed. A pass that follows control flow takes those from
// where the control goes, as it does at a return.
struct MemEffects {
  // The bytes read, including the hidden ones: FP for a `Frame` byte,
  // SSP for a `Stack` byte, DPTR for `Indirect` and `IndirectY`, and the
  // pointer's two zero-page bytes for `IndirectZp` and `IndirectZpY`.
  std::vector<MemLoc> reads;
  std::vector<MemLoc> writes;
};

// Returns the memory effects of `instr`. An operand form the emitter
// rejects counts as reading and writing any byte, as `effects` counts
// it as reading and writing every register.
MemEffects memory_effects(const asm_ast::Type_instruction& instr);

// Returns the bytes that the address of the memory operand `op` is
// read from, such as FP for a `Frame` byte, and none for a byte with a
// fixed address. The index register of an `IndexedData`, `IndirectY`,
// or `IndirectZpY` operand is a register that `effects` follows.
std::vector<MemLoc> address_bytes(const asm_ast::Type_operand& op);

// Returns the location of the byte the memory operand `op` names, with
// a `ZP` operand's offset folded into its address, and a parameter
// byte reached by an offset named by its own symbol (`slot_byte_data`).
MemLoc operand_loc(const asm_ast::Type_operand& op);

}  // namespace c6502::passes
