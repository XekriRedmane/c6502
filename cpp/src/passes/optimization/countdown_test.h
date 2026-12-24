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
// compared with 0, whose `x - 1` the block has already computed. An
// unsigned compare that sets apart the same one value counts as the
// compare for equality, and a `JumpIfTrue` or `JumpIfFalse` of a byte
// as its compare with 0.
std::optional<framework::Instrs> countdown_test_at(const framework::Instrs& instrs, std::size_t i,
                                                   framework::RuleEnv& env,
                                                   const framework::PassContext& ctx);

}  // namespace c6502::passes::countdown_test

namespace c6502::passes {

// Returns `fn` with each loop that steps its byte counter down at the
// top and ends when the counter reaches 0 (`do { x--; ... } while (x !=
// 0);`) stepping it at the bottom instead, where its end is a test of bit
// 7, when `value_range` puts the counter from 1 to 128 at the top. The
// counter's Phi then starts one lower. A loop whose counter is read
// after it or tested for 0 in its body, or that runs its body once,
// stays as it is. The pass does nothing without a symbol table or SSA
// names.
tac_ast::Function move_countdown_steps_down(tac_ast::Function fn,
                                           const framework::PassContext& ctx);

// Returns `fn` with each read of a byte counter that `value_range` puts
// at -1 where it's read replaced by -1, which is 255 in an unsigned
// byte, as a counter that counts down through 0 holds after its loop. It
// does nothing without a symbol table or SSA names.
tac_ast::Function fold_counter_exit_values(tac_ast::Function fn,
                                          const framework::PassContext& ctx);

}  // namespace c6502::passes
