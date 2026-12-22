// Weighs the conditional branches in each function's loops for the
// linker, which orders the functions it may reorder so that the heavier
// branches don't cross a page (passes/link_layout.cpp). A taken branch
// whose target is on another page than the instruction after it takes a
// cycle more.
//
// No profile is read, so a branch's weight is an estimate, made from the
// loops around the branch, of how often it's taken. The branch's depth
// is the number of loops that hold both the branch and its target, so a
// branch that leaves a loop counts at the depth of the loop it goes to.
// A branch at depth 0 is taken at most once a call and weighs nothing.
// Each level of nesting counts 8 times the level outside it, as if every
// loop made 8 passes. A backward branch, which a loop takes on every
// pass but its last, counts twice a forward one, which skips part of a
// pass. So a forward branch at depth 1 weighs 1, a backward one 2, and a
// backward one at depth 3 weighs 128. The depth stops counting at 6, so
// that no weight passes 2^16.
#pragma once

#include <cstdint>
#include <vector>

#include "asm2_ast.h"
#include "passes/keep_loops.h"
#include "passes/zp_link_metadata.h"

namespace c6502::passes::branch_weights {

// The weight of a backward branch at depth 6 or more, which no weight
// passes.
constexpr std::int64_t kMaxWeight = std::int64_t{2} << 15;

// Returns the weight of each instruction of a function's `nodes` that
// `branch` flags as a conditional branch, and 0 for every other one.
std::vector<std::int64_t> weights(const std::vector<keep_loops::Node>& nodes,
                                  const std::vector<bool>& branch);

// Returns a record for each function of `prog` that has a branch with a
// weight, in the order of the functions.
std::vector<BranchMeta> records(const asm2_ast::Program& prog);

}  // namespace c6502::passes::branch_weights
