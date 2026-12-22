// Finds the `[[c6502::keep]]` loops of a function's code and marks the
// bytes each one runs in, so that the linker can keep them in one page.
// The comment at the top of keep_loops.cpp describes how a loop is found.
#pragma once

#include <cstddef>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <vector>

#include "asm2_ast.h"
#include "asm_ast.h"
#include "passes/zp_link_metadata.h"

namespace c6502::passes::keep_loops {

// Returns the loop that `label` marks, as the label up to and including
// the number after `c99_to_tac::kKeepLoopMark` (`.loop@1_keep2`), when
// it's the start or continue label of a `keep` loop, or a label made
// from one, which lie inside the loop. Returns none for any other label,
// the loop's break label among them, which lies after the loop.
std::optional<std::string> anchor_loop(std::string_view label);

// An instruction as the search for loops sees it: the label it defines,
// if it's one, the `.` labels it can go to, and whether it can go on to
// the next instruction.
struct Node {
  std::string label;
  std::vector<std::string> targets;
  bool falls = true;
};

std::vector<Node> nodes(const std::vector<asm_ast::Type_instruction>& instrs);
std::vector<Node> nodes(const std::vector<asm2_ast::Type_instruction>& instrs);

// Returns every loop of a function's `nodes` that the first instruction
// reaches, as the set of the instructions it runs, flagged by index. The
// loops form a nesting forest (keep_loops.cpp gives the method), so two
// loops are either disjoint or one holds the other.
std::vector<std::vector<bool>> loops(const std::vector<Node>& nodes);

// A `keep` loop, by `anchor_loop`'s name, and the first and last of
// the instructions it runs, by their index in the function.
struct Loop {
  std::string id;
  std::size_t first = 0;
  std::size_t last = 0;
};

// Returns the `keep` loops of a function's `nodes`, in the order of
// their first instructions. A `keep` loop whose labels lie on no cycle,
// such as one the optimizer reduced to a single pass, is left out.
std::vector<Loop> find(const std::vector<Node>& nodes);

// Returns, for each instruction of `instrs`, whether it lies between
// the first and last instructions of a `keep` loop, which a pass that
// moves code elsewhere leaves where it is.
std::vector<bool> inside(const std::vector<asm_ast::Type_instruction>& instrs);

// Returns the `keep` loops that the labels of `instrs` mark.
std::set<std::string> anchored(const std::vector<asm_ast::Type_instruction>& instrs);

// Returns, for each function of `prog`, the `keep` loops its labels
// mark.
std::vector<std::pair<std::string, std::set<std::string>>> anchored(const asm_ast::Program& prog);

// Throws `InternalError` when a function of `final` lost the label of
// a `keep` loop that it had in `before` (`anchored`), which a pass of
// `pipeline` would have dropped or renamed. A function that `final`
// doesn't have is left out.
void check_anchors(const std::vector<std::pair<std::string, std::set<std::string>>>& before,
                   const asm_ast::Program& final, const std::string& pipeline);

// Puts a label `.keep@<n>_lo` before the first instruction of each
// `keep` loop of `prog` and `.keep@<n>_hi` after its last one, numbered
// across the program, and returns a record of each for the link
// metadata.
std::vector<KeepMeta> mark(asm2_ast::Program& prog);

// Returns how a message names the loop of `keep`: "the 2nd `keep` loop
// of `f`", or, for one that `-O` inlined, by its label.
std::string describe(const KeepMeta& keep);

}  // namespace c6502::passes::keep_loops
