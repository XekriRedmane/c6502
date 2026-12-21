#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"

namespace c6502::passes {

// Rewrites each move of an index from X into Y around a value that A
// holds, in the functions of `prog`, so that the move leaves A alone.
// The 6502 has no `TXY`, so the move goes through A, and the lowering of
// an indexed access through a pointer parks A around it when the value
// to store is in A and the index is in X. The move is one `Mov` between
// X and Y, which `asm_emit` writes as `TXA; TAY`, or those two
// transfers, and A is parked around it on the stack or in a byte s.
//
//     PHA; TXA; TAY; PLA        4 bytes, 11 cycles
//     STA s; TXA; TAY; LDA s    6 bytes, 10 cycles with s in zero page
//
// It becomes one of these, in the order of preference.
//
//     TXA; TAY; LDA v  when A holds a constant or the value of a byte v
//     (nothing)        when Y already holds X
//     LDY #k           when X holds the constant k
//     LDY m            when X holds the value of the byte m
//     STX t; LDY t     4 bytes, 6 cycles with t in zero page
//
// The first keeps the transfers for the passes that read them, such as
// `copied_y_index`, which indexes the accesses after them with X and
// drops them. In place of a `PHA` and `PLA` it takes an immediate v or a
// v in zero page, whose load keeps the size. `KnownStateAnalysis` gives what the registers hold. The
// byte t is the first of DPTR's two bytes that `mem_dead_after` finds
// dead after the move, so that s may leave the function's pool. Failing
// those it's s when A is parked in s, and otherwise the first of the
// function's own `__local_` slots that is dead after the move. s has to
// be dead after the move in every case, since the store into it goes. A
// move from Y into X is rewritten the same way with the registers
// exchanged.
//
// The forms after the first set N and Z from the index where the code
// they replace set them from A, so N and Z have to be dead after the
// move. A load of A from a byte of memory right before a `PHA` is left
// for `dead_pha_pla`, which moves the load after the transfer in 4
// bytes. `park_slot`, which runs after the last sweep, turns a parking
// in a slot that this pass leaves into a parking on the stack.
// `zp_slot_symbols`, which may be null, gives the address of each slot.
// The statics come back unchanged.
asm_ast::Program apply_index_move_scratch(asm_ast::Program prog, const AsmContext& ctx,
                                          const SymbolAddrs* zp_slot_symbols);

}  // namespace c6502::passes
