#pragma once

#include <cstddef>
#include <optional>

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes::countdown_test {

// Returns the jump at `instrs[i]` as a `JumpIfMasked` of bit 7, or none,
// when it tests a byte for its end value as it counts down. The byte is
// either one that `value_range::countdown_range` puts from -1 to 127,
// compared with 255 (-1 for a signed byte), or one from 0 to 128
// compared with 0, whose `x - 1` the block has already computed. An unsigned compare that sets
// apart the same one value counts as the compare for equality, and a
// `JumpIfTrue` or `JumpIfFalse` of a byte as its compare with 0.
std::optional<framework::Instrs> countdown_test_at(const framework::Instrs& instrs, std::size_t i,
                                                   framework::RuleEnv& env,
                                                   const framework::PassContext& ctx);

}  // namespace c6502::passes::countdown_test
