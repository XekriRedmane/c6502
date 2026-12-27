#pragma once

#include <optional>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asdl/runtime.h"
#include "ordered_map.h"
#include "passes/abi_selection.h"
#include "passes/slot_sharing.h"
#include "tac_ast.h"

namespace c6502::passes {

// A function the unit defines. `params` are its zp_abi parameter
// slots, one per byte, `locals` its body-local slots, one per byte of
// its pool, `param_regs` the register of each parameter byte ("" for a
// slot), `pinned` the address of each byte of a `zeropage(addr)`
// parameter, and `changes` the parameter slots it assigns.
struct FunctionMeta {
  std::string name;
  std::vector<std::string> params;
  std::vector<std::string> locals;
  bool indirect = false;
  bool in_cycle = false;
  std::vector<std::string> param_regs;
  std::vector<std::optional<asdl::Int>> pinned;
  std::vector<std::string> changes;
  bool carry = false;
  // Whether the function returns its byte with N and Z set from it
  // (passes/nz_return.h).
  bool nz = false;
  // The registers ("X", "Y") the function gives back to its caller
  // (passes/register_promises.h).
  std::vector<std::string> preserves;
};

// A zp_abi function the unit declares without defining it.
struct ExternMeta {
  std::string name;
  std::vector<std::string> params;
  std::vector<std::string> param_regs;
  std::vector<std::optional<asdl::Int>> pinned;
  bool carry = false;
  bool nz = false;
  std::vector<std::string> preserves;
};

// A function or object the unit defines, with its section. `into` names
// the function that comes right after this one in the unit, which this
// one runs on into in place of a final `JMP` (passes/fall_through_order.h),
// so the linker has to keep the two together.
struct ItemMeta {
  std::string name;
  std::string section;
  bool local = false;
  bool zero = false;
  bool merge = false;
  std::optional<std::string> into;
  // The alignment of an object, which its address is a multiple of. The
  // record gives it only when it's above 1.
  asdl::Int align = 1;

  bool operator==(const ItemMeta&) const = default;
};

// An object the unit declares `extern` with an alignment above 1, from
// an alignment specifier or its type, and doesn't define. The linker
// stops when the object's definition has a weaker alignment, since a
// read of the object would then assume an alignment its address may not
// have (C23 §6.7.6p8 leaves this undefined).
struct ExternAlignMeta {
  std::string name;
  asdl::Int align = 1;

  bool operator==(const ExternAlignMeta&) const = default;
};

// A zero-page object of the unit. `at` is its address when it was
// declared with one, `init` its initial bytes as `LDA #` operands when
// the unit defines it, and `weight` set when `-O` promoted it into zero
// page.
struct ZpObjectMeta {
  std::string name;
  asdl::Int size = 0;
  std::optional<asdl::Int> at;
  bool defined = false;
  std::vector<std::string> init;
  std::optional<asdl::Int> weight;
  bool local = false;

  bool operator==(const ZpObjectMeta&) const = default;
};

// A table of `count` elements of `width` bytes that the unit reads, or
// defines, as `name`: the low byte of every element, then the next byte
// of every element, and so on. `table` is the table in C's layout, under
// its own name. The linker makes whichever of the two some unit names
// and no object defines from the other (`make_split_tables`).
struct SplitMeta {
  std::string name;
  std::string table;
  asdl::Int width = 0;
  asdl::Int count = 0;

  bool operator==(const SplitMeta&) const = default;
};

// A `[[c6502::keep]]` loop of function `function`, which runs from
// label `lo` to label `hi`, both `.` labels of the unit's text: from its
// first instruction to the end of its last one. The linker places the
// function so that `lo` and `hi` share a page (passes/keep_loops.h).
// `nth` is the loop's place among the `keep` loops written in the
// function, counted from 1 in source order, or 0 for one that `-O`
// inlined from another function. `label` is the label of the loop in
// the unit's `-S` text that names it in messages.
struct KeepMeta {
  std::string function;
  std::string lo;
  std::string hi;
  asdl::Int nth = 0;
  std::string label;

  bool operator==(const KeepMeta&) const = default;
};

// The weights of the conditional branches in the loops of function
// `function`, by which the linker orders functions so that the heavier
// branches don't cross a page (passes/branch_weights.h). `count` is the
// number of relative branches in the function's code, which the linker
// checks against the code, and `weights` pairs a branch's place among
// them, counted from 0 in address order, with its weight. A branch with
// no pair weighs nothing.
struct BranchMeta {
  std::string function;
  asdl::Int count = 0;
  std::vector<std::pair<asdl::Int, asdl::Int>> weights;

  bool operator==(const BranchMeta&) const = default;
};

struct LinkMetadata {
  std::vector<FunctionMeta> defs;
  std::vector<ExternMeta> externs;
  std::vector<std::pair<std::string, std::string>> calls;
  // The edges in `calls` whose every call saves the caller's values on
  // the hardware stack.
  std::vector<std::pair<std::string, std::string>> saved_calls;
  std::vector<ZpObjectMeta> zp_objects;
  std::optional<asdl::Int> hargs_size;
  std::optional<asdl::Int> hargs_need;
  std::vector<ItemMeta> items;
  std::vector<ExternAlignMeta> extern_aligns;
  std::vector<SlotShare> shares;
  std::vector<SplitMeta> splits;
  std::vector<KeepMeta> keeps;
  std::vector<BranchMeta> branches;
  // Whether the unit's code uses the soft stack (`uses_soft_stack` in
  // codegen.h), and the functions whose stack reset leaves SSP alone
  // because the unit's code doesn't use it. The linker rejects a program
  // that has both, in any of its units.
  bool soft_stack = false;
  std::vector<std::string> hardware_resets;
  // Whether the unit was compiled without -O, so that it calls every
  // function on the soft stack. The linker rejects a program with units
  // of both kinds.
  bool unoptimized = false;
};

// Returns the metadata block as lines of the output, each a comment
// that dasm skips, from `; @zp-link-meta-begin` to
// `; @zp-link-meta-end`. A `param_regs` list is written only when one
// entry isn't empty.
std::vector<std::string> format_metadata(const LinkMetadata& meta);

// Returns the metadata of the block in the UTF-8 text `asm_text` (a
// `.asm` file's text or an object's `.c6502.link` section), or an empty
// `LinkMetadata` when it holds no block. The lines end at `\n`, and a
// record's words are separated by ASCII spaces and tabs. A malformed
// block, which includes a record without a field it needs and a number
// that isn't digits, throws `CompileError("ValueError", ...)`.
LinkMetadata parse_metadata(std::string_view asm_text);

// Returns the records of `prog`'s functions, its zp_abi externs, and
// its call edges, from the TAC program and the allocators' results, run
// after `select_abi`, `allocate_zp_slots`, and
// `allocate_function_locals`. A defined function's `locals` are the
// slot symbols `slot_names_by_fn` gives its pool's bytes, which the
// linker reuses when it writes the program's `EQU` lines, or numeric
// names `__local_<fn>__<k>` for each byte of its pool when it has none.
// `changes` gives the parameter slots each function assigns, and `carry`
// names the functions that return a `bool` in the carry flag. Any of the
// three may be null. The defs and externs are by name, and the calls
// sorted.
LinkMetadata build_metadata(const tac_ast::Program& prog, const Abi& abi,
                            const OrderedMap<std::string, std::vector<asdl::Int>>& local_pools,
                            const OrderedMap<std::string, std::vector<std::string>>* slot_names_by_fn,
                            const OrderedMap<std::string, std::vector<std::string>>* changes,
                            const NameSet* carry);

}  // namespace c6502::passes
