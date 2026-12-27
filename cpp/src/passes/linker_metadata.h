// The linker's functions that work on the link metadata: the merge of
// every unit's metadata and its checks, the synthetic program the
// allocators run on, the renames of internal names, the placement of the
// zero-page objects and of the runtime's block, the shares across units,
// the binding of each declaration's parameter slots, and the text of the
// linker's own code. `link_objects` calls them in the order the comment
// at the top of linker_metadata.cpp gives. Every `LinkError` is a
// `CompileError("LinkError", ...)`.
#pragma once

#include <cstddef>
#include <functional>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "asdl/runtime.h"
#include "binutils/elf.h"
#include "ordered_map.h"
#include "passes/abi_selection.h"
#include "passes/asm_context.h"
#include "passes/slot_sharing.h"
#include "passes/zp_globals.h"
#include "passes/zp_link_metadata.h"
#include "tac_ast.h"

namespace c6502::passes::linker {

namespace elf = ::c6502::binutils::elf;

// The objects of a link, each with the name it goes by, in the order of
// the link. A function that renames symbols changes the objects' own
// symbols, which every relocation names by pointer.
using Objects = std::vector<std::pair<std::string, elf::ElfFile>>;

// A unit's renames, from each old name to its new one, in the order
// `rename_locals` made them.
using Renames = OrderedMap<std::string, std::string>;

// Every unit's records of each zero-page object, by name, in the order
// the units list the objects (the result of `merge_zp_objects`).
using ZpObjects = OrderedMap<std::string, std::vector<ZpObjectMeta>>;

// The program's runtime layout: "SSP", "FP", "HARGS", and "DPTR" with
// their addresses, then "HARGS size", in that order.
using LayoutDict = OrderedMap<std::string, asdl::Int>;

using SymbolAddrs = OrderedMap<std::string, asdl::Int>;

// Where each parameter byte of a `def` or `ext` record arrives: its
// register ("" for none) and its zero-page address (none for none).
using Arrivals = std::vector<std::pair<std::string, std::optional<asdl::Int>>>;

// Returns every unit's metadata as one. The defs and the externs are
// sorted by name, the call edges and the saved edges are the units'
// edges once each, sorted, and the shares are every unit's in order. An
// extern that several units declare is the first unit's record. The
// records are copies, and `link_objects` changes only the merged records
// after this (`drop_unused_locals`). Throws LinkError for a declaration
// whose parameters arrive differently from another's or from the
// definition's, for units that disagree on a carry return, for a
// function two units define, and for an extern whose parameter bytes
// differ between units, in that order.
LinkMetadata merge(const std::vector<LinkMetadata>& metas);

// Returns the message for units that disagree on whether `name` returns
// its `bool` in the carry flag.
std::string carry_conflict(std::string_view name);

// Returns the message of the link error for units that disagree on
// whether `name` returns its byte with N and Z set from it.
std::string nz_conflict(std::string_view name);

// Returns the message of the link error for units that disagree on the
// registers `name` gives back (`preserves_x` and `preserves_y`).
std::string preserves_conflict(std::string_view name);

// Returns the message of the link error for units that disagree on
// whether `name` takes an `[[c6502::inline_arg(text)]]` parameter.
std::string inline_string_conflict(std::string_view name);

Arrivals arrivals(const FunctionMeta& meta);
Arrivals arrivals(const ExternMeta& meta);
Arrivals arrivals(std::size_t param_bytes, const std::vector<std::string>& param_regs,
                  const std::vector<std::optional<asdl::Int>>& pinned);

// Throws LinkError unless every function `merged` defines can have a
// private pool: one with an `IndirectCall`, one on a cycle in its own
// unit that isn't a cycle of calls that all save on the hardware stack,
// and one that calls a name no unit defines or declares zp_abi.
void validate_eligibility(const LinkMetadata& merged);

struct Synthesized {
  tac_ast::Program prog;
  Abi abi;
  OrderedMap<std::string, asdl::Int> local_bytes;
};

// Returns the program the allocators run on for `merged`: a function for
// each def, with a call of each callee its call edges give, the ABI of
// each def and of each extern no unit defines, from the slot symbols of
// the metadata, and each def's number of local bytes.
Synthesized synthesize(const LinkMetadata& merged);

// Returns the names whose addresses the initial values of the
// zero-page objects `meta` defines hold.
NameSet init_names(const LinkMetadata& meta);

// Gives each internal item and internal zero-page object whose name
// another unit also uses, or that `taken` holds, the name `name.k` in
// unit `k`, in the unit's metadata and its object's symbols, with the
// slots of a renamed function, and returns each unit's renames. An
// internal item in the unit's `init_names` is always renamed, since the
// linker's own code names it, and a name with the unit's number can't
// be taken for a name that another unit leaves undefined.
// `objects` and `metas` are in the order of the link, one metadata for
// each object. Throws LinkError when two units define one external name.
std::vector<Renames> rename_locals(Objects& objects, std::vector<LinkMetadata>& metas,
                                   const NameSet& taken);

// Applies `renames` to every function, slot, item, and zero-page object
// name in `meta`, and to the names in initial values.
void rename_meta(LinkMetadata& meta, const Renames& renames);

// Returns every unit's records of each zero-page object. Throws
// LinkError when the units disagree on an object's size or address, two
// define it, or none defines one that has no address.
ZpObjects merge_zp_objects(const std::vector<LinkMetadata>& metas);

// Returns whether zero-page objects `a` and `b` may share bytes, because
// no code that uses one runs while the other holds a value.
using ZpMayShare = std::function<bool(const std::string& a, const std::string& b)>;

// Returns the address of each zero-page object, in the order they were
// placed, and the promoted objects that didn't fit, which go back in the
// data segment. Two objects share a byte only when `may_share` allows
// it, and never when it's empty. Throws LinkError on an overlap or a
// full range.
std::pair<SymbolAddrs, std::vector<std::string>> place_zp_objects(
    const ZpObjects& objects, const LayoutDict& layout,
    const std::set<asdl::Int>& param_bytes = {}, const NameSet& pointers = {},
    const ZpMayShare& may_share = {});

// Returns the program's runtime layout, from every unit's HARGS need
// and the bytes of the zero-page objects with addresses and of
// `param_bytes`. A unit without a need takes the classic block's 32
// bytes, and the need is at least `startup_need`. Throws LinkError when
// the block doesn't fit.
LayoutDict choose_layout(const std::vector<LinkMetadata>& metas, const ZpObjects& objects,
                         asdl::Int startup_need, const std::set<asdl::Int>& param_bytes = {});

// Returns the bytes of SSP, FP, DPTR, and HARGS in `layout`.
std::set<asdl::Int> runtime_bytes(const LayoutDict& layout);

// Returns every unit's shares joined into the program's, with each
// declaration's spelling of a slot replaced by the definition's, and
// checked against the program's call graph. Throws LinkError with the
// message of `merge_shares` or `check_linked_shares`.
std::vector<SlotShare> link_shares(const LinkMetadata& merged,
                                   const std::vector<LinkMetadata>& metas);

// Adds to `symbols` the address of each parameter slot symbol of each
// of `externs` (every unit's declarations, in order), that of the
// definition's slot in the same position. A function that no unit
// defines takes the first declaration's symbols. Throws LinkError for a
// declaration with a different number of parameter bytes or different
// registers, and for a symbol that would name two bytes. A canonical
// slot that `symbols` lacks throws `InternalError`.
void bind_extern_params(const LinkMetadata& merged, const std::vector<ExternMeta>& externs,
                        SymbolAddrs& symbols);

// Leaves out of each def's `locals` in `merged` the slots that no
// relocation of `objects` names, unless a relocation takes the address
// of one of them.
void drop_unused_locals(LinkMetadata& merged, const Objects& objects);

// Returns the lines of the function `function`, the program's
// `__zp_init` or an `OVERLAY` member's `__init_` routine: `startup`
// (link_layout's `startup_lines`), then the stores of every object's
// initial bytes, each value loaded once, zero first. Empty when there's
// nothing to store and no startup code, unless `always`, which gives a
// function that only returns.
std::vector<std::string> init_lines(const std::vector<ZpObjectMeta>& objects,
                                    const std::vector<std::string>& startup = {},
                                    std::string_view function = kZpInitFunction,
                                    bool always = false);

// Returns the lines of a promoted object put back in the data segment,
// with its initial bytes.
std::vector<std::string> data_lines(const ZpObjectMeta& record);

std::vector<std::string> regs(const std::vector<std::string>& param_regs, std::size_t count);

}  // namespace c6502::passes::linker
