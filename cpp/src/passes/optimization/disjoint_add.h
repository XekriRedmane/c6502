#pragma once

#include "passes/optimization/framework.h"
#include "tac_ast.h"

namespace c6502::passes {

// Returns `fn` with each sum of integer terms that share no bit that may
// be one (`value_range::possible_bits`) made an OR of the terms, or `fn`
// itself when none is. No carry can come out of any bit of such a sum,
// so the two give the same value, and the 6502 does an OR without the
// `CLC` and without carrying into the higher bytes.
//
// A sum is an add and the adds whose results only it reads, taken
// apart into their terms, so that `p + a + b + c` for a pointer `p` is
// `p + (a | b | c)` with one add, where C adds each term to the pointer
// in turn. When `p` is the address of an object at a fixed address
// whose bits are clear in every term, the address is a term too, and
// the pointer is a copy of `a | addr | b | c`. A later sum reads such a
// copy as the OR it copies, so `HGR1 + a` is rewritten on its own where
// another add reads it, and each OR is where its add was. A constant
// added straight to the address of any other object stays with it,
// since it joins the address. Every integer term must have the type of
// the others. A term is read where the last add was, so it must be a
// constant or an SSA name, and a Phi's value isn't read past the
// definition of one of its arguments. A sum with the term 1, or with an
// ordering compare's result, stays an add, since the 6502 adds those
// with an increment or the carry, and so does a byte added to a fixed
// address, which is an index. So does an add with the operands of an
// `AddOverflow` or `AddCarry`, whose flags the code generator takes
// from the add's own chain. Outside SSA form, or without a symbol
// table, it returns `fn`. A rewrite with more than two terms, or of a
// fixed address, adds the temporaries `<dst>.or<k>` to the symbols and
// the SSA names.
tac_ast::Function or_disjoint_adds(tac_ast::Function fn, const framework::PassContext& ctx);

}  // namespace c6502::passes
