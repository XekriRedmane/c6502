// The lowering of the pseudos of an asm SSA function that the register
// allocation colored to their zero-page bytes or to X and Y.
#pragma once

#include <cstddef>
#include <optional>
#include <vector>

#include "asdl/runtime.h"
#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/asm_effects.h"
#include "passes/optimization/register_allocation.h"

namespace c6502::passes {

// Returns `fn` with every pseudo in `coloring.assignments` lowered to its
// byte, `ZP(address, 0)`, and every pseudo in
// `coloring.hwreg_assignments` lowered to `Reg(X)` or `Reg(Y)`.
//
// With `local_pool`, the function's private pool, a colored byte that
// lies in the pool becomes `Data(__local_<fn>_..., 0)` (named by
// `local_slot_names`) in place of the numeric `ZP`. The emitter writes
// an `EQU` for each such name beside the `__zpabi_*` block, and dasm
// picks zero-page or absolute addressing from its value, so a pool that
// spilled above $FF makes no difference to the body. The symbolic form
// lets the linker allocate the body locals of several units again over
// the whole program, since a unit's IR holds slot indices and no
// addresses. A function without a pool keeps the numeric form, and so
// does a colored byte outside its pool, which the allocator, given the
// pool as its `allowed_range`, never produces.
//
// When something is pinned to X or Y, the chains of transfers that the
// substitution leaves before an indexed access are then removed (see
// `rewrite_redundant_transfers`). `frame_names` are the pseudos that
// `replace_pseudoregisters` may put in the soft-stack frame, as
// `color_graph` takes them. The spilled pseudos go there too, and every
// other pseudo goes to an absolute address. Without `frame_names`, any
// pseudo may be in the frame, so each access to one counts as a write
// of Y.
asm_ast::Function apply_coloring(asm_ast::Function fn, const Coloring& coloring,
                                 const std::vector<asdl::Int>* local_pool = nullptr,
                                 const NameSet* frame_names = nullptr);

// The match of a chain of two transfers, the letters of its source and
// destination registers.
struct TransferChain {
  char src;
  char dst;
};

// Matches the chain `Mov(Reg(R'), A); Mov(A, Reg(R))` at
// `instrs[start]`, where R and R' are X or Y. R == R' is a transfer
// through A and back, which does nothing but is still matched, and the
// caller handles it.
std::optional<TransferChain> match_transfer_chain(
    const std::vector<asm_ast::Type_instruction>& instrs, std::size_t start);

// Returns `instrs` without the chains of transfers that the pinning of a
// pseudo to X or Y leaves in the setup of an `IndexedData`'s index, with
// each pseudo left in the homes that `homes` gives. The comment at its
// definition gives the rules.
std::vector<asm_ast::Type_instruction> rewrite_redundant_transfers(
    const std::vector<asm_ast::Type_instruction>& instrs, const PseudoHomes& homes = {});

}  // namespace c6502::passes
