#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` without the paths into C23's `unreachable()`, and
// without its calls. c99_to_tac lowers `unreachable()` to a call of
// `__c6502_unreachable` and a `Ret`, so the block it starts has no
// successor, and the passes before this one read the conditional jump
// into it as a bound on the paths past the jump (value_range.h's
// `Guards`). Reaching the call is undefined behavior, so a conditional
// jump to a block that starts with the call is dropped, and one that
// falls into such a block becomes a `Jump` to its target. The call is
// dropped wherever it is left, and the `Ret` after it stays.
tac_ast::Function drop_unreachable_paths(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
