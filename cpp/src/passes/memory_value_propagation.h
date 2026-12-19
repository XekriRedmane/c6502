#pragma once

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/call_writes.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

// What one run of the pass keeps for the next in a peephole sweep,
// which is the functions it left as they were and the call summaries it
// ran under.
struct MemoryValueMemo {
  UnchangedFunctions unchanged;
  CallWrites summaries;
};

// Rewrites operands by what `KnownStateAnalysis` gives for each byte of
// memory. An access through DPTR or a zero-page pointer whose bytes copy
// another pointer or hold a label's address goes through that pointer
// or to the label, and a read of a byte whose value is an immediate, a
// fixed byte, or an element reads that instead. The comment at the top
// of memory_value_propagation.cpp gives the rules.
//
// `zp_symbol_addrs`, which may be null, adds the zero-page addresses of
// `Data` names (the `__zpabi_*` and `__local_*` slots and the zero-page
// objects) to the runtime's. `noreturn` names the functions that never
// return, whose calls add nothing to what a call may write (call_writes.h).
// `memo`, which may be null, carries the functions earlier runs left as
// they were and the summaries those runs took.
asm_ast::Program apply_memory_value_propagation(asm_ast::Program prog,
                                                const AsmContext& ctx,
                                                const SymbolAddrs* zp_symbol_addrs,
                                                const NameSet& noreturn,
                                                MemoryValueMemo* memo = nullptr);

}  // namespace c6502::passes
