#pragma once

#include <cstddef>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "passes/abi_selection.h"
#include "passes/asm_context.h"
#include "passes/asm_liveness.h"
#include "passes/call_writes.h"
#include "passes/slot_sharing.h"

namespace c6502::passes {

// Each function's calling convention as the pass reads it: a
// `ZpLayout`, or nothing for a soft-stack function.
using AbiLayouts = std::vector<std::pair<std::string, std::optional<ZpLayout>>>;

// The slots each function now writes, by function, in the order of the
// program.
using WrittenSlots = std::vector<std::pair<std::string, std::vector<std::string>>>;

// Returns `prog` with the zero-page locals renamed to the parameter
// slots they copy, as the comment at the top of slot_coalescing.cpp
// describes, and the slots each function now writes. `slot_symbols`
// gives each slot symbol's address. `promised`, which may be null, gives
// the call summaries that callers were rewritten under, and a function
// with an entry there gets a local renamed only to the parameter bytes
// that its entry counts as written. `kept`, which may be null, gives
// parameter bytes that no local is renamed to.
std::pair<asm_ast::Program, WrittenSlots> apply_slot_coalescing(
    asm_ast::Program prog, const AbiLayouts& abi,
    const std::vector<SlotShare>& shares, const SymbolAddrs& slot_symbols,
    const CallWrites* promised = nullptr, const NameSet* kept = nullptr);

// The helpers that ret_slot_coalescing shares.
namespace slot_coalescing {

// Returns the names an instruction of `instrs` refers to in a way the
// pass doesn't follow: at an offset other than 0, by `IndexedData`, in
// a `LoadAddress`, in a volatile access, or in an instruction of a kind
// it doesn't model.
NameSet excluded(Instrs instrs, const NameSet& names);

// Returns the indices of the instructions that can run right after
// `instrs[k]`, as the pass's liveness sees them: none after a return or
// a jump out of the function (or one with register arguments), the
// target after a jump, and the next instruction and the target after a
// branch.
std::vector<std::size_t> successors(Instrs instrs, std::size_t k,
                                    const LabelMap& label_at);

// Returns, for each instruction that writes one of `names` with the
// value of another, the other's name, by the instruction's index.
// Which register holds which name's value is followed forward through
// the function, and at a label it's what is the same on every path into
// it.
std::map<std::size_t, std::string> copy_sources(Instrs instrs,
                                                const NameSet& names);

// Returns the parameter bytes of the function `fn_name` that an
// instruction of its body `instrs` copies into one of its locals or
// from one, by `copy_sources`. The pass may give such a byte's local
// the byte's own slot, which adds writes of the slot, and it gives no
// other parameter byte a local. call_writes.h counts these bytes as
// written by the function.
NameSet copied_params(Instrs instrs, std::string_view fn_name);

}  // namespace slot_coalescing

}  // namespace c6502::passes
