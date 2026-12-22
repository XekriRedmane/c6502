#pragma once

#include <memory>
#include <optional>
#include <set>
#include <string_view>
#include <vector>

#include "asm_ast.h"
#include "passes/asm_context.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/call_writes.h"

namespace c6502::passes {

// The default range of the asm-level register allocator's pool,
// `[kDefaultPoolLo, kDefaultPoolHi)`.
inline constexpr int kDefaultPoolLo = 0x80;
inline constexpr int kDefaultPoolHi = 0x100;

struct MayAliasOptions {
  asdl::Int pool_lo = kDefaultPoolLo;
  asdl::Int pool_hi = kDefaultPoolHi;
  // The slot-name to zero-page-address map (`__local_foo__bar` to
  // $8A), or null. With it, `Data("__local_..._1")` at $8A aliases
  // `ZP($8A)` exactly. Without it, any `Data` that names a slot may
  // alias any `ZP` byte.
  const SymbolAddrs* zp_slot_symbols = nullptr;
  // The calling function's `__local_<f>__` prefix, or empty, and the
  // names whose address it takes (`collect_address_taken_names` in
  // asm_dead_store.h), or null. With both, neither a pointer nor a
  // direct `Call` reaches the function's own slots outside
  // `address_taken`.
  std::string_view local_prefix;
  const NameSet* address_taken = nullptr;
  // The bytes the unit's functions may write when called, or null. With
  // it, a direct call of a function that has a summary writes only the
  // bytes its summary names, by the conventions in call_writes.h.
  const CallWrites* call_writes = nullptr;
};

// Returns whether the two operands may name the same byte, which is
// true unless the rules in the comment at the top of asm_aliasing.cpp
// prove them apart. `ctx` gives the user zero-page globals, the
// runtime's layout, and the pointer proof installed by the pass.
bool may_alias(const asm_ast::Type_operand& a, const asm_ast::Type_operand& b,
               const AsmContext& ctx, const MayAliasOptions& options = {});

// Returns whether the location `loc` (asm_effects.h) may hold a byte
// that the memory operand `op` names, by the rules of `may_alias` and
// those for the other kinds of location at the top of
// asm_aliasing.cpp. Returns false when `op` is a register or an
// immediate.
bool may_alias(const MemLoc& loc, const asm_ast::Type_operand& op, const AsmContext& ctx,
               const MayAliasOptions& options = {});

// Returns whether the code of `instr` may write or read a byte that the
// memory operand `op` names, from `memory_effects`.
bool writes_memory(const asm_ast::Type_instruction& instr, const asm_ast::Type_operand& op,
                   const AsmContext& ctx, const MayAliasOptions& options = {});
bool reads_memory(const asm_ast::Type_instruction& instr, const asm_ast::Type_operand& op,
                  const AsmContext& ctx, const MayAliasOptions& options = {});

// Returns whether the code of `instr` writes the `ZP` or `Data` byte
// `op` whenever it runs, which is whether `memory_effects` lists `op`'s
// byte among the writes.
bool overwrites(const asm_ast::Type_instruction& instr, const asm_ast::Type_operand& op);

// Returns whether the code of `instr` may change which byte the memory
// operand `op` names: whether it may write a byte the address is read
// from (`address_bytes`), such as FP for a `Frame` byte, or the index
// register of an indexed form.
bool moves_address(const asm_ast::Type_instruction& instr, const asm_ast::Type_operand& op,
                   const AsmContext& ctx, const MayAliasOptions& options = {});

// Returns the `Data` names of `prog` that no pointer can point to,
// since nothing in the unit takes their address (no `LoadAddress` of
// them, no `#<name` or `#>name`, and no static initialized with their
// address). A `static` object qualifies, and so does a zero-page slot
// `__local_F__*` or `__zpabi_F__*` of a function `F` defined in the
// unit, unless another function's name could own it too. No byte of a
// parameter qualifies when any of its bytes is taken, or when an
// operand reaches its bytes through another byte's symbol
// (`whole_objects`).
NameSet unreachable_by_pointer(const asm_ast::Program& prog);

// Keeps the pointer proof of the last program it was given.
class PointerProofs {
 public:
  // Returns `unreachable_by_pointer(prog)`.
  std::shared_ptr<const NameSet> of(const asm_ast::Program& prog);

 private:
  std::optional<asm_ast::Program> program_;
  std::shared_ptr<const NameSet> proof_;
};

// The names a function's instructions call, take the address of, and
// name in `Data` operands, which `unreachable_by_pointer` reads, and
// the objects of the parameter slots they name through another byte's
// symbol (`note_slots_reached_by_offset`).
struct FunctionNames {
  NameSet called;
  NameSet taken;
  NameSet seen;
  NameSet reached;
};
FunctionNames function_names(Instrs instrs);

// Adds to `objects` the object (`slot_object`) of each parameter slot
// that `ins` names with an offset or an index. Such an operand names
// the first byte's symbol and reaches the bytes after it, which have
// symbols of their own, so a pass that follows those bytes by name
// can't see the access.
void note_slots_reached_by_offset(const asm_ast::Type_instruction& ins, NameSet& objects);

// Returns `taken` with each name of `names` added whose object
// (`slot_object`) is the object of a name in `taken` or one of
// `objects`. A pointer to one byte of a parameter reaches its other
// bytes, so when one byte's address is taken, every byte's is.
NameSet whole_objects(NameSet taken, const NameSet& objects, const NameSet& names);

// Returns every operand of `ins`, in field order, including those in a
// list (a `DecimalArith`'s) and the sources of a `Phi`'s arguments.
std::vector<asm_ast::Type_operand> instruction_operands(
    const asm_ast::Type_instruction& ins);

// Returns whether `ins` reads or writes through a `(zp),Y` pointer
// (`IndirectZp`, `IndirectZpY`) with a byte at one of `slot_addrs`, the
// addresses of the unit's `__zpabi_*` and `__local_*` slots. Such an
// instruction can't be moved into another function.
bool through_slot_pointer(const asm_ast::Type_instruction& ins,
                          const std::set<asdl::Int>& slot_addrs);

// Returns the addresses of both bytes of every `(zp),Y` pointer that an
// instruction of `instrs` reads or writes through.
std::set<asdl::Int> pointer_byte_addresses(Instrs instrs);

// Returns whether the `Data` or `ZP` byte `op` is one of
// `pointer_addrs` (from `pointer_byte_addresses`). A `Data` operand's
// symbol is resolved through `zp_symbol_addrs`, which may be null, and
// a compiler slot or runtime byte it doesn't resolve counts as a
// pointer byte whenever the function has a pointer.
bool is_pointer_byte(const asm_ast::Type_operand& op,
                     const std::set<asdl::Int>& pointer_addrs,
                     const SymbolAddrs* zp_symbol_addrs);

// Returns whether `name` is a symbol that resolves to a zero-page byte
// through an EQU line: a runtime symbol (SSP, FP, HARGS, DPTR), a
// zp_abi parameter slot (`__zpabi_*`), or a body-local slot
// (`__local_*`).
bool is_zp_symbol(std::string_view name);

// Returns the address of each runtime zero-page symbol in the layout of
// the compile, by name.
SymbolAddrs runtime_zp_addrs(const AsmContext& ctx);

}  // namespace c6502::passes
