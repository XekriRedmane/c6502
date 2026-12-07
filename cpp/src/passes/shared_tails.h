#pragma once

#include <set>
#include <string>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/sections.h"

namespace c6502::passes {

// A function that `apply_shared_tails`, `apply_outline_runs`, or
// `apply_string_stubs` made, and the function whose symbol it copies,
// for the caller to add the copy to its symbol table with internal
// linkage. `merge` marks a function the linker may keep one copy of
// among the units' identical ones (`linker::merge_identical`).
struct NewFunction {
  std::string name;
  std::string owner;
  bool merge = false;
  bool operator==(const NewFunction&) const = default;
};

// Returns `prog` with each segment that several functions end with in
// a function of its own, `<owner>@tail<n>`, which each of them jumps
// to, as the comment at the top of shared_tails.cpp describes.
// `zp_names` names the zero-page bytes, which take one-byte operands,
// for the segments' sizes (`sim::instruction_size`), and may be null.
// `slot_addrs` holds the addresses of the unit's `__zpabi_*` and
// `__local_*` slots, whose bytes no `(zp),Y` pointer in a segment may
// have. Each function made is appended to `new_functions` when it isn't
// null. `sections` gives each function's section (`function_section`),
// and only functions of one section share a segment.
asm_ast::Program apply_shared_tails(asm_ast::Program prog,
                                    const NameSet* zp_names = nullptr,
                                    const std::set<asdl::Int>& slot_addrs = {},
                                    std::vector<NewFunction>* new_functions = nullptr,
                                    const SectionInfos* sections = nullptr);

}  // namespace c6502::passes
