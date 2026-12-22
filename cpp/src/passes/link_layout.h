// The layout of a linked program: where each input section goes, by a
// linker script (link_script.h) or by the default script, which puts
// `.text`, `.rodata`, `.data`, and `.bss` one after another from the
// origin. The comment at the top of link_layout.cpp describes the
// layout, the symbols it defines, and the fall-through chains.
#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <set>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
#include <vector>

#include "binutils/elf.h"
#include "binutils/ld.h"
#include "ordered_map.h"
#include "passes/link_script.h"
#include "passes/zp_link_metadata.h"

namespace c6502::passes::link_layout {

namespace elf = ::c6502::binutils::elf;

inline constexpr std::int64_t kAddressSpace = 0x10000;

// Returns `n` as an address for a message: `$0800`, or `-$0001` for a
// negative one.
std::string address_text(asdl::Int n);

struct KeepSpan {
  // The section of the function the loop is in, and the loop's first
  // byte and the byte after its last, as offsets in that section.
  const elf::Section* section = nullptr;
  std::int64_t lo = 0;
  std::int64_t hi = 0;
  // How a message names the loop (`keep_loops::describe`).
  std::string what;
};

// A conditional branch in a loop, by the link metadata's `branches`
// records (passes/branch_weights.h): the section of its function, the
// offset of the byte after it and the offset of its target in that
// section, and its weight. A taken branch costs a cycle more when the
// two offsets land in different pages.
struct HotBranch {
  const elf::Section* section = nullptr;
  std::int64_t next = 0;
  std::int64_t target = 0;
  std::int64_t weight = 0;
};

// One input file of the link. `path` is its name, for messages and for
// the script's file patterns, which match it after its last `/` or `\`.
// `index` is its number in the link, which `Placed::unit` repeats.
// `items` are its functions and objects in the order of its link
// metadata. `sections` gives each item's input section, by the item's
// name, in the items' order, and several items may share a section.
// `tails` gives, for each function that ends in a `JMP` to a function,
// that function's name (`tail_jump`). `keeps` gives the bytes of each
// `[[c6502::keep]]` loop of its functions, and `hot` the branches with
// a weight. `fixed` says that the unit has no link metadata, as a
// hand-written `.asm` file has none, so nothing tells whether one of its
// functions runs on into the next. Its functions then keep their places
// in the script's order, and nothing goes between two that are neighbors
// there.
struct Unit {
  std::string path;
  int index = 0;
  std::vector<ItemMeta> items;
  OrderedMap<std::string, elf::SectionPtr> sections;
  OrderedMap<std::string, std::string> tails;
  std::vector<KeepSpan> keeps;
  std::vector<HotBranch> hot;
  bool fixed = false;
};

// An item for `fall_through`: its name, whether it's a function, the
// function its final `JMP` goes to, if it ends in one, and the function
// it runs on into with no `JMP` (`ItemMeta::into`). `fixed` says that
// the item is of a `fixed` unit, and `joined` that the item is a
// function and the next entry a function of the same `fixed` unit, which
// the first may run on into.
// `payload` is the caller's, which `fall_through` hands back unread.
struct Entry {
  std::string name;
  bool function = false;
  std::optional<std::string> tail;
  std::optional<std::string> into;
  bool fixed = false;
  bool joined = false;
  std::size_t payload = 0;
};

// The output sections, with every input section placed, and the symbols
// the layout defines, each section's bounds and each of the script's
// assignments, in order. `padding` is the number of zero bytes put in
// front of items to keep their `keep` loops in one page and the
// pointers that `JMP (addr)` instructions read off $xxFF.
struct Layout {
  std::vector<binutils::ld::OutputSection> outputs;
  OrderedMap<std::string, std::int64_t> symbols;
  std::int64_t padding = 0;
};

// The value of a symbol that the script names and the layout doesn't
// define, such as an absolute symbol of a unit or a name the linker
// placed, or none.
using Lookup = std::function<std::optional<std::int64_t>(const std::string&)>;

// The offsets in each input section that some `JMP (addr)` reads its
// target from, by section.
using JumpOperands = std::unordered_map<const elf::Section*, std::set<std::int64_t>>;

// Returns the name of the function `sec` jumps to at its end, when the
// function's last instruction is `JMP name` (no offset) and no label or
// data follows it, else none. `symbols` are the symbols of the object
// that holds `sec`, which are compared with `sec` by pointer.
std::optional<std::string> tail_jump(const elf::SectionPtr& sec,
                                     const std::vector<elf::SymbolPtr>& symbols);

// Returns `entries` (in the script's order) with each function that
// ends by jumping to another function of `entries` moved right before
// it, paired with true when its jump is dropped, so the first runs into
// the second. With `reorder` false, only a function already right
// before its target loses its jump, and nothing moves. A function with
// an `into` goes right before that function whatever `reorder` is, and
// is paired with false, since it has no jump to drop. The `fixed`
// entries keep their order and their places among the others, and no
// function moves between two `joined` ones. The comment in
// link_layout.cpp gives the rules. Throws
// `CompileError("LayoutError", ...)` when an `into` names no function
// of `entries`, or when two of them name one function or close a loop.
std::vector<std::pair<Entry, bool>> fall_through(const std::vector<Entry>& entries,
                                                 bool reorder = true);

// Returns the part of a section's symbols named after it: the name
// without its leading dots, with each character other than an ASCII
// letter, digit, or `_` made `_` (`.text.boot` gives `text_boot`).
std::string section_symbol(const std::string& section);

// Returns `__<symbol>_size`, the absolute symbol holding the size in
// bytes of the output section whose `section_symbol` is `symbol`. It
// isn't an address, so the disassembler names no operand after it.
std::string size_symbol(const std::string& symbol);

// Returns whether `name` has the form `size_symbol` gives.
bool is_size_symbol(std::string_view name);

// Returns the script a link without `-T` uses: `.text` from `origin`,
// then `.rodata`, `.data`, `.bss`, and then each other section name
// the units use, in the order they first appear, each right after the
// one before.
link_script::Script default_script(const std::vector<Unit>& units, std::int64_t origin);

// Places every item of `units` by `script`. `lookup` gives the value of
// a symbol the script names that the layout doesn't define, and an
// empty one gives none for every name. In a section without
// `(NOREORDER)`, chains of functions move among their neighbors so that
// less of the weight of the units' `hot` branches crosses a page (the
// comment in link_layout.cpp gives the rules). A section with offsets in
// `jumps` moves up, with the chain of functions it's in, past
// addresses that put one of them at $xxFF, unless the script fixes its
// address. Throws
// `CompileError("LayoutError", ...)` for an item
// no output section takes, an item that a NOLOAD section can't hold, a
// section with nowhere to go, one that runs past the end of its region,
// one whose run or load bytes lie outside $0000-$FFFF, an expression
// the layout can't evaluate, and a `keep` loop that can't lie in one
// page (the comment in link_layout.cpp gives the cases). A value past
// the 128 bits the evaluator computes in, or an address past 64 bits,
// throws `InternalError`.
Layout lay_out(const link_script::Script& script, const std::vector<Unit>& units,
               const Lookup& lookup = {}, const JumpOperands& jumps = {});

// Returns the number, among `script.output_sections()`, of the output
// section that takes an item of input section `section` from the input
// file `path`, or none when no section takes it. `lay_out` places the
// item there.
std::optional<std::size_t> output_for(const link_script::Script& script, const std::string& path,
                                      const std::string& section);

// Returns the lines of `__zp_init` code that copy each relocated output
// section of `script` outside every `OVERLAY` to its run address and
// clear each NOLOAD one, or none when there are none. With `member`,
// returns instead the lines that clear each NOLOAD section whose
// innermost member is `member`, for the member's `__init_` routine.
std::vector<std::string> startup_lines(const link_script::Script& script,
                                       const link_script::MemberRef* member = nullptr);

}  // namespace c6502::passes::link_layout
