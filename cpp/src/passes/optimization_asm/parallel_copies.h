// The ordering of a parallel copy, which SSA destruction uses for the
// moves on an edge and `tac_to_asm` for the arguments of a call that go
// in the callee's slots.
#pragma once

#include <set>
#include <string>
#include <vector>

#include "asm_ast.h"

namespace c6502::passes {

// Returns `movs` ordered so that no move's destination is read by a
// later move. A cycle of moves is broken by copying one destination's
// value into a new Pseudo, `.<fn_name>@asm_cycle_tmp@<N>`, and reading
// the copy in its place. `cycle_counter` counts the temporaries made,
// across calls that share it: each temporary takes the number after
// it, which is stored back. Operands are compared by the storage they
// name (`storage_key`), so two distinct names that the coloring put at
// one byte count as one.
std::vector<asm_ast::Mov> order_parallel_copies(std::vector<asm_ast::Mov> movs,
                                                const std::string& fn_name, int& cycle_counter);

// Returns `movs`, in an order `order_parallel_copies` gave, reordered so
// that no move that loads Y with a slot's offset comes between the
// edge's start and a move that reads Y, or between the move that writes
// Y and the edge's end. A move loads Y when it has a `Frame`, `Stack`,
// `Indirect`, or `IndirectZp` operand, or a `Pseudo` that will become a
// `Frame` byte, which is one in `frame` or a temporary of
// `order_parallel_copies`. The move that writes Y goes after the last
// move that loads Y, and each move that reads Y goes before the first
// move that loads Y. Where a move in between writes the source of the
// first or reads the destination of the second, the value goes through
// a new temporary, named as `order_parallel_copies` names one. The moves
// that read Y and are blocked so share one copy of Y, made just before
// the first move that loads Y, since the copy's own move loads Y.
std::vector<asm_ast::Mov> keep_y_through_copies(std::vector<asm_ast::Mov> movs,
                                                const std::set<std::string, std::less<>>& frame,
                                                const std::string& fn_name, int& cycle_counter);

}  // namespace c6502::passes
