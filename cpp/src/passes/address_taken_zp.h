#pragma once

#include <set>
#include <string>
#include <string_view>

#include "asdl/runtime.h"
#include "asm_ast.h"
#include "ordered_map.h"
#include "passes/optimization/register_allocation.h"
#include "passes/type_checking.h"
#include "passes/zp_local_allocation.h"

namespace c6502::passes {

// The colorings of the asm optimizer, by function.
using ColoringsByFunction = OrderedMap<std::string, Coloring>;

// The address of the first byte of each address-taken local, by
// function and then by pseudo name.
using AddressTakenAssignments = OrderedMap<std::string, OrderedMap<std::string, asdl::Int>>;

// The slot symbol of each address-taken local, by function and then by
// pseudo name.
using AddressTakenSymbols = OrderedMap<std::string, OrderedMap<std::string, std::string>>;

// Returns, for every function of `prog`, the first zero-page byte of
// each of its address-taken locals that fits in the bytes of its pool
// (`local_pools`) that its coloring leaves free. A local that doesn't
// fit is left out, and `replace_pseudoregisters` gives it a frame slot.
// A function without a pool gets an empty map, so its address-taken
// locals stay on the soft stack. `symbols` and `types` size each local
// and may be null. Throws `InternalError` when a local of a function
// whose coloring keeps a value in Y doesn't fit.
AddressTakenAssignments compute_address_taken_assignments(const asm_ast::Program& prog,
                                                          const LocalPools& local_pools,
                                                          const ColoringsByFunction& colorings,
                                                          const SymbolTable* symbols,
                                                          const TypeTable* types);

// Returns the size in bytes of the address-taken locals that don't fit
// in the pool bytes their function's coloring leaves free, for each
// function of `prog` with a pool in `local_pools` and such a local. A
// pool is sized from the first run of the optimizer, which colors a
// function's values in the caller-saved and callee-saved ranges.
// Coloring them in the pool alone, as the run with the pool does, can
// take more bytes (one more in `f4` of `calls` seed 70224).
OrderedMap<std::string, asdl::Int> address_taken_shortfalls(const asm_ast::Program& prog,
                                                            const LocalPools& local_pools,
                                                            const ColoringsByFunction& colorings,
                                                            const SymbolTable* symbols,
                                                            const TypeTable* types);

namespace address_taken_zp {

// Returns the slot symbol of each pseudo in `assignments`, a function's
// address-taken locals: `__local_<fn>__<source>`, where `<source>` is
// the source name `parse_pseudo_name` recovers, or
// `__local_<fn>__addr_<pseudo>` for a compiler temporary. Two locals of
// one function can have the same source name, as two compound literals
// or a name declared again in an inner block do, so the second takes
// `@2` after its name, the third `@3`, and so on, since `@` can't occur
// in a C identifier. A name in `taken`, which holds the names of the
// function's colored pool bytes (`local_slot_names`), is skipped the
// same way, since `apply_coloring` has already written those names into
// the code for other bytes.
OrderedMap<std::string, std::string> slot_symbols(std::string_view fn_name,
                                                  const OrderedMap<std::string, asdl::Int>& assignments,
                                                  const SymbolTable* symbols, const TypeTable* types,
                                                  const std::set<std::string>* taken = nullptr);

}  // namespace address_taken_zp

}  // namespace c6502::passes
