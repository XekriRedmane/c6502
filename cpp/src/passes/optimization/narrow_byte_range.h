#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` with these rewrites made, or `fn` itself when none
// applies. Outside SSA form, or without a symbol table, it returns `fn`.
//
// - Each wide `/`, `%`, `>>`, `<<`, and `*` whose operands
//   `value_range::max_value` bounds by 255 is done on bytes.
// - Each wide `+` and `-` whose result `value_range` puts from 0 to 255
//   is done on bytes.
// - Each compare whose operands' ranges decide it is folded, and each
//   wide compare whose operands lie from 0 to 255 compares bytes.
// - Each sign extend of a value `value_range` proves nonnegative is a
//   zero extend, and a pointer add of a sign extend reads a new zero
//   extend when the value is nonnegative at the add.
//
// Each rewrite adds temporaries named `<name>.lo<k>`, `<name>.nb<k>`,
// `<name>.nw<k>`, and `<name>.ze<k>` to the symbols and the SSA names.
tac_ast::Function narrow_byte_range(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
