// Placing a function that ends in a tail call right before the function
// it calls, so that it runs on into that function with no `JMP`, as
// hand-written 6502 code falls from one routine into the next.
#pragma once

#include <string>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/sections.h"

namespace c6502::passes {

// Each function that runs on into the next one, paired with that one.
using FallThroughs = std::vector<std::pair<std::string, std::string>>;

// Returns `prog` with the chosen functions that end in `JMP g`, for a
// function `g` of `prog` in the same section (`function_section` of
// `sections`), placed right before `g` with the `JMP` dropped, and
// appends each such pair to `*falls`. `merged` names the functions that
// the linker may replace with an identical one of another unit, which
// take part in no pair, and neither does `__zp_init`. The comment in
// fall_through_order.cpp gives the choice among several functions that
// end by jumping to one, and how a loop of such functions is broken.
asm_ast::Program apply_fall_through_order(asm_ast::Program prog, const SectionInfos& sections,
                                          const NameSet& merged, FallThroughs* falls);

}  // namespace c6502::passes
