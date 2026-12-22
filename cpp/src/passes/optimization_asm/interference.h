#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/optimization/interference.h"
#include "passes/optimization_asm/liveness.h"

namespace c6502::passes {

// Returns the interference graph of `fn` from its `liveness`, leaving
// out the names in `statics`, the parameters, the names whose address
// is taken, and the names a `LoadAddress` takes the address of. Most
// nodes are 1 byte wide. A `LoadAddress` destination is a node of
// width 2, and a name read or written at several byte offsets a node as
// wide as its highest offset plus one, since the allocator has to find
// contiguous bytes for each. A value live across a call sets its node's
// `lives_across_call` unless the callee is in `pool_safe_callees`
// (`optimizer::pool_safe_callees`). A pseudo that a volatile `Mov`
// reads and that only volatile `Mov`s name, which is a volatile local,
// interferes with every other node.
InterferenceGraph build_interference(const asm_ast::Function& fn, const Liveness& liveness,
                                     const NameSet& statics = {},
                                     const NameSet& pool_safe_callees = {});

}  // namespace c6502::passes
