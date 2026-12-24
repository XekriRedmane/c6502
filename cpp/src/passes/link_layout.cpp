/*
Laying a linked program out: where each input section goes, by a
linker script (`compile.py -T script.ld`, whose language link_script.cpp
describes) or by the default script, which puts `.text`, `.rodata`,
`.data`, and `.bss` one after another from the origin.

Each unit's items (its functions and objects, the `item` lines of its
link metadata, passes/sections.h) are its input sections, one each in
the object. `lay_out` walks the script's statements in order, keeping
each memory region's next free address, and places the items each
output section takes, unit by unit in the order the units were given,
and in each unit in the order it lists them. Since every section's
size is known, each address is a number, computed here.

Every output section `.name` defines `__name_start` and `__name_end`
(its run addresses), `__name_load` and `__name_load_end` (where its
bytes are in memory before the startup code copies them, which are the
run addresses unless the section has `AT>` or `AT(...)`), and
`__name_size`. Dots and other characters that can't be in a symbol
become underscores (`.text.boot` gives `__text_boot_start`). `ADDR`,
`LOADADDR`, and `SIZEOF` in the script give those values. `. = expr`
inside a section skips to `expr`, with zero bytes in a section that's
loaded.

Inside a section, a function that ends with a `JMP` to another of its
functions goes right before that one, and the `JMP` is dropped
(`fall_through`), as hand-written 6502 code falls from one routine
into the next. A section marked `(NOREORDER)` keeps its order, and
only a function already in front of its target loses the `JMP`.
Nothing moves across an assignment in the section, since one marks an
address. Under `-O` the compiler has already done the same inside each
unit (passes/fall_through_order.h), and the link metadata's `into`
names the function each such function runs on into. `fall_through`
keeps each such pair together, with or without `(NOREORDER)`. Both
functions of a pair are always in the same run of entries, since they
have the same unit and section, and nothing comes between them in the
unit's order.

A unit with no link metadata, such as a hand-written `.asm` file, gives
no `into`, and any of its functions may run on into the next with no
`JMP`, as `a1: LDX #2` runs into `b1: INX`. So its functions (a `fixed`
unit's) keep their order and their places among the other entries, and
nothing goes between two that are neighbors. A function of another unit
that jumps to the first of them moves in front of them and loses its
jump, and the last of them loses a jump to a function that may move,
which then follows it.

A taken branch whose target is on another page than the instruction
after it takes a cycle more. Under `-O` the link metadata weighs the
branches of each function's loops (passes/branch_weights.h), and in a
section that may be reordered, `reorder` changes the order of the
chains of functions (`Chain`) so that less of that weight crosses a
page. It moves a chain only among a run of chains of functions that
follow one another and come from one input statement. An object, a
chain that has a `keep` loop, a `JMP (addr)` pointer, or a function of
a `fixed` unit, and the first chain of the section or after an
assignment, end a run, so the run's bytes start and end where they did
and nothing outside the run moves. The chains stay whole, so every
dropped jump stays dropped, and no byte is added. The order of a run
depends only on its chains, on the order they had, and on where in a
page the run starts, so a change elsewhere in the program reorders only
the runs that it moves or changes.

A `[[c6502::keep]]` loop, such as a delay loop, takes the same number
of cycles wherever it's placed only when none of its branches crosses a
page, since a taken branch to another page than the instruction after
it costs one more cycle. The compiler marks the bytes of each such loop
(passes/keep_loops.h), and the layout puts zero bytes in front of the
function that holds one, the fewest from 0 to 255, so that the loop's
bytes and the address after its last instruction share a page. A chain
of functions that run into one another moves as one. Nothing moves the
first item of an output section or the first after an assignment,
since the script fixes its address, so a loop there that crosses a page
is an error. So is a loop of 256 bytes or more, and a chain whose loops
can't each lie in a page at once. The padding counts in the section's
size, and a message about a section that runs past its region or a `.
= ...` that moves back gives it.

The same padding moves an item that some unit's `JMP (name+k)` reads
its target from, when `name+k` would have the low byte $FF, since the
NMOS 6502 reads the target's high byte from the start of that page.
The fewest zero bytes that meet both rules go in front of the chain,
or, when no number of bytes meets both, the fewest that keep the loops
in their pages. An item the script fixes stays where it is, and `ld::relocate` rejects
the jump if its pointer lands on $xxFF.

An object with an alignment above 1 (`alignas`, the `align` of its
`item` line, which the assembler makes its section's `sh_addralign`)
gets the fewest zero bytes in front of it that put its run address at
a multiple of the alignment. Its load address isn't aligned, since
the program reads it only where it runs. An output section that
continues from the one before it takes the padding at its start. An
output section with an address of its own, and an item after an
assignment, stay where the script puts them, so an aligned object
there at an address that isn't a multiple is an error.

A section that runs past the end of its region, or whose load bytes
run past the end of its load region, is an error, and so is one whose
run or load bytes lie outside the 6502's 64K of address space
($0000-$FFFF, `kAddressSpace`). An empty section may start at $10000,
the end of the address space, as the sections after one that fills
memory to the top do.

`startup_lines` is code for `__zp_init`, which the boot code calls
before `main`. It copies each `AT>` section from its load address to
its run address and clears each `NOLOAD` section, using `DPTR` and the
first four bytes of `HARGS`, which hold nothing yet then. Given an
`OVERLAY` member, it's code for the member's `__init_` routine that
clears the member's own `NOLOAD` sections, with `HARGS`, which is
caller-saved at the routine's call.

The script's file patterns match an input's name after its last `/` or
`\` with `fnmatch::fnmatchcase` (src/fnmatch.h), and so do its section
patterns. The evaluator computes in 128 bits, throwing `InternalError`
for a value of more than 125 bits, and for an address or a symbol's
value past 64 bits, which the layout keeps them in.
*/
#include "passes/link_layout.h"

#include <algorithm>
#include <map>
#include <set>
#include <tuple>

#include "asm_emit.h"
#include "errors.h"
#include "fnmatch.h"
#include "lark_lexer.h"
#include "pyrepr.h"

namespace c6502::passes::link_layout {

namespace {

namespace ls = ::c6502::passes::link_script;
using ls::Expr;

[[noreturn]] void layout_error(const std::string& message) {
  throw CompileError("LayoutError", message);
}

const asdl::Int kLimit = asdl::Int(1) << 125;

[[noreturn]] void too_wide() {
  throw InternalError("a linker script's value takes more than 125 bits");
}

asdl::Int bounded(asdl::Int v) {
  if (v > kLimit || v < -kLimit) too_wide();
  return v;
}

asdl::Int magnitude(asdl::Int v) { return v < 0 ? -v : v; }

std::int64_t to_i64(asdl::Int v) {
  if (v > asdl::Int(INT64_MAX) || v < asdl::Int(INT64_MIN)) {
    throw InternalError("a linker script's address or symbol takes more than 64 bits");
  }
  return static_cast<std::int64_t>(v);
}

// Returns `e` as a linker script spells it, with each binary operation
// in parentheses.
std::string expr_text(const Expr& e) {
  switch (e.kind) {
    case Expr::Kind::Num:
      return pyrepr::integer(e.value);
    case Expr::Kind::Sym:
      return e.name;
    case Expr::Kind::Dot:
      return ".";
    case Expr::Kind::Unary:
      return e.op + expr_text(e.args[0]);
    case Expr::Kind::Binary:
      return "(" + expr_text(e.args[0]) + " " + e.op + " " + expr_text(e.args[1]) + ")";
    case Expr::Kind::Call: {
      std::string out = e.fn + "(";
      for (std::size_t i = 0; i < e.args.size(); ++i) {
        if (i > 0) out += ", ";
        out += expr_text(e.args[i]);
      }
      return out + ")";
    }
  }
  return "?";
}

asdl::Int align(asdl::Int base, asdl::Int n) {
  if (n <= 1) return base;
  return bounded(base + n - 1) & ~(n - 1);
}

asdl::Int binary_op(const std::string& op, asdl::Int a, asdl::Int b) {
  if (op == "+") return bounded(a + b);
  if (op == "-") return bounded(a - b);
  if (op == "*") {
    if (a != 0 && magnitude(b) > kLimit / magnitude(a)) too_wide();
    return a * b;
  }
  if (op == "/") {
    if (b == 0) layout_error("division by zero in the linker script");
    return asdl::floor_div(a, b);
  }
  if (op == "&") return a & b;
  if (op == "|") return a | b;
  if (op == "^") return a ^ b;
  if ((op == "<<" || op == ">>") && b < 0) {
    layout_error("a shift by a negative count in the linker script");
  }
  if (op == "<<") {
    if (a == 0) return 0;
    if (b > 125 || magnitude(a) > (kLimit >> static_cast<int>(b))) too_wide();
    return a * (asdl::Int(1) << static_cast<int>(b));
  }
  if (op == ">>") {
    if (b > 126) return a < 0 ? -1 : 0;
    return a >> static_cast<int>(b);
  }
  layout_error("unknown operator " + op + " in the linker script");
}

class Evaluator {
 public:
  Evaluator(const ls::Script& script, const OrderedMap<std::string, std::int64_t>& symbols,
            const Lookup& lookup)
      : script_(script), symbols_(symbols), lookup_(lookup) {}

  asdl::Int operator()(const Expr& e, std::optional<asdl::Int> dot) const {
    switch (e.kind) {
      case Expr::Kind::Num:
        return e.value;
      case Expr::Kind::Sym: {
        if (const std::int64_t* v = symbols_.find(e.name)) return *v;
        const std::optional<std::int64_t> v = lookup_ ? lookup_(e.name) : std::nullopt;
        if (!v) layout_error("the script uses `" + e.name + "` before it has a value");
        return *v;
      }
      case Expr::Kind::Dot:
        if (!dot) layout_error("`.` isn't defined here");
        return *dot;
      case Expr::Kind::Unary: {
        const asdl::Int v = (*this)(e.args[0], dot);
        return e.op == "-" ? -v : ~v;
      }
      case Expr::Kind::Binary: {
        const asdl::Int a = (*this)(e.args[0], dot);
        const asdl::Int b = (*this)(e.args[1], dot);
        return binary_op(e.op, a, b);
      }
      case Expr::Kind::Call:
        return call(e, dot);
    }
    layout_error("can't use `" + expr_text(e) + "` in a linker script expression");
  }

 private:
  asdl::Int call(const Expr& e, std::optional<asdl::Int> dot) const {
    if (e.fn == "ALIGN") {
      asdl::Int base;
      const Expr* n;
      if (e.args.size() == 1) {
        if (!dot) layout_error("`ALIGN(n)` needs `.`");
        base = *dot;
        n = &e.args[0];
      } else {
        base = (*this)(e.args[0], dot);
        n = &e.args[1];
      }
      if (n->kind != Expr::Kind::Num || (n->value & (n->value - 1)) != 0) {
        layout_error("ALIGN takes a power of two written as a number");
      }
      return align(base, n->value);
    }
    const bool one_name = e.args.size() == 1 && e.args[0].kind == Expr::Kind::Sym;
    if (one_name && (e.fn == "ORIGIN" || e.fn == "LENGTH")) {
      const std::string& name = e.args[0].name;
      const ls::Region* region = script_.regions.find(name);
      if (region == nullptr) layout_error(e.fn + "(" + name + ") names no region");
      return e.fn == "ORIGIN" ? region->origin : region->length;
    }
    if (one_name && (e.fn == "ADDR" || e.fn == "LOADADDR" || e.fn == "SIZEOF")) {
      const std::string& name = e.args[0].name;
      const std::string key = e.fn == "ADDR" ? "start" : e.fn == "LOADADDR" ? "load" : "size";
      const std::string sym = "__" + section_symbol(name) + "_" + key;
      const std::int64_t* v = symbols_.find(sym);
      if (v == nullptr) {
        layout_error(e.fn + "(" + name + ") comes before section " + name + " is laid out");
      }
      return *v;
    }
    layout_error("can't use `" + expr_text(e) + "` in a linker script expression");
  }

  const ls::Script& script_;
  const OrderedMap<std::string, std::int64_t>& symbols_;
  const Lookup& lookup_;
};

std::string file_name(const std::string& path) {
  const std::size_t at = path.find_last_of("/\\");
  return at == std::string::npos ? path : path.substr(at + 1);
}

// A `keep` loop of a chain of functions that run into one another, with
// its bytes as offsets from the chain's first byte.
struct ChainSpan {
  std::int64_t lo = 0;
  std::int64_t hi = 0;
  const KeepSpan* keep = nullptr;
  const Unit* unit = nullptr;
};

std::string named(const ChainSpan& s) { return s.keep->what + " (" + s.unit->path + ")"; }

constexpr std::int64_t kPage = 0x100;

const char* const kPageRule =
    "A `keep` loop has to lie in one page, with the address after its last instruction, so "
    "that none of its branches takes the extra cycle of crossing a page";

// Returns the number of zero bytes to put in front of a chain of
// functions that would start at `pc`, so that each of its `keep` loops
// lies in one page and no offset of `jumps` lands on an address whose
// low byte is $FF. That's the fewest, from 0 to 255, that meet both
// rules, else the fewest that meet the first. `pinned` says the chain
// starts where the script fixes an address, at the start of output
// section `section` or after an assignment, and `first` names its first
// item. A pinned chain moves for neither rule.
//
// A chain of an object with an alignment above 1, `align`, which has no
// `keep` loops and no `JMP (addr)` pointers, gets the fewest bytes that
// put it at a multiple of `align`. `align_pinned` says the script fixes
// the chain's address, which then has to be a multiple of `align`.
// That's so after an assignment and at the start of an output section
// with an address of its own, while a section that follows the one
// before it, or starts at its region's next free address, takes the
// padding at its start.
std::int64_t chain_padding(asdl::Int pc, const std::vector<ChainSpan>& spans,
                           const std::set<std::int64_t>& jumps, std::int64_t align, bool pinned,
                           bool align_pinned, const std::string& section,
                           const std::string& first) {
  if (align > 1) {
    const std::int64_t base = to_i64((align - pc % align) % align);
    if (base != 0 && align_pinned) {
      layout_error("`" + first + "` has the alignment " + pyrepr::integer(align) +
                   ", and the linker can't move it from " + address_text(pc) +
                   ", where it starts output section " + section +
                   " or follows an assignment, to a multiple of " + pyrepr::integer(align) +
                   ". Give the section an aligned address, or put something else in front of "
                   "it in the script");
    }
    return base;
  }
  for (const ChainSpan& s : spans) {
    if (s.hi - s.lo >= kPage) {
      layout_error(named(s) + " takes " + pyrepr::integer(s.hi - s.lo) +
                   " bytes from its first instruction to the end of its last. " + kPageRule +
                   ", which leaves room for 255 bytes");
    }
  }
  const auto fits = [&](std::int64_t p) {
    for (const ChainSpan& s : spans) {
      if (((pc + p + s.lo) >> 8) != ((pc + p + s.hi) >> 8)) return false;
    }
    return true;
  };
  const auto clear = [&](std::int64_t p) {
    for (const std::int64_t o : jumps) {
      if (((pc + p + o) & 0xFF) == 0xFF) return false;
    }
    return true;
  };
  if (fits(0) && (pinned || clear(0))) return 0;
  if (pinned) {
    for (const ChainSpan& s : spans) {
      if (((pc + s.lo) >> 8) == ((pc + s.hi) >> 8)) continue;
      layout_error(named(s) + " runs from " + address_text(pc + s.lo) + " to " +
                   address_text(pc + s.hi) + ", across a page, and the linker can't move `" +
                   first + "` from " + address_text(pc) + ", where it starts output section " +
                   section + " or follows an assignment. " + kPageRule +
                   ". Put something else in front of it in the script");
    }
  }
  for (std::int64_t p = 1; p < kPage; ++p) {
    if (fits(p) && clear(p)) return p;
  }
  for (std::int64_t p = 0; p < kPage; ++p) {
    if (fits(p)) return p;
  }
  std::string loops;
  for (std::size_t i = 0; i < spans.size(); ++i) {
    loops += (i == 0 ? "" : i + 1 == spans.size() ? " and " : ", ") + named(spans[i]);
  }
  layout_error(loops + " can't each lie in one page, wherever `" + first + "` goes. " + kPageRule);
}

// Entries `first` to `last` of the order that `fall_through` gives. Each
// but the last runs on into the next, so they move as one. `size` counts
// the chain's bytes without the dropped jumps, and `spans`, `jumps`, and
// `hot` give its `keep` loops, its pointers of `JMP (addr)`
// instructions, and its weighted branches (with no section), by offsets
// from its first byte. `code` says whether every entry is a function,
// `fixed` whether some entry is an item of a `fixed` unit, and `input`
// is the input statement of the first entry, by its place in the output
// section. `crossing` gives the weight of the branches that cross a
// page, by the low byte of the address the chain starts at, and is
// empty when `hot` is. `align` is the alignment of the first entry's
// input section, which is above 1 only for an object.
struct Chain {
  std::size_t first = 0;
  std::size_t last = 0;
  std::int64_t size = 0;
  std::int64_t align = 1;
  std::vector<ChainSpan> spans;
  std::set<std::int64_t> jumps;
  std::vector<HotBranch> hot;
  bool code = false;
  bool fixed = false;
  std::size_t input = 0;
  std::vector<std::int64_t> crossing;
};

void weigh_crossings(Chain& c) {
  if (c.hot.empty()) return;
  c.crossing.assign(kPage, 0);
  for (std::int64_t addr = 0; addr < kPage; ++addr) {
    for (const HotBranch& b : c.hot) {
      if (((addr + b.next) >> 8) != ((addr + b.target) >> 8)) c.crossing[addr] += b.weight;
    }
  }
}

// Returns the weight of the branches of `c` that cross a page when `c`
// starts at `addr`.
std::int64_t crossing(const Chain& c, std::int64_t addr) {
  return c.crossing.empty() ? 0 : c.crossing[static_cast<std::size_t>(addr & (kPage - 1))];
}

// The most moves `reorder` makes in one run of chains. Each lowers the
// weight that crosses a page, so the search ends without it, and the
// cap only bounds the link's time on a long run.
constexpr int kMaxMoves = 64;

// Returns `order`, chains laid down one after another from `start`,
// reordered so that no more weight of branches crosses a page than
// before. The chains take the same number of bytes in any order, so
// nothing before or after them moves.
//
// The search is greedy, so its result may not be the least weight
// possible. It starts from the order given, and while some move that it
// tries lowers the weight, it makes the best one. A move takes one chain
// out and puts it back elsewhere. Only a move that changes the address
// of a chain whose branches cross a page can lower the weight, and the
// search tries moving each such chain to every place and every other
// chain to the place of such a chain. It doesn't try moving another
// chain past such a chain to a place farther on. A move changes only the
// addresses of the chains from one of its two places to the other. The
// best move lowers the weight most, then moves a chain over the fewest
// others, then takes the chain from, and then puts it at, the earliest
// place, so that the result is the same on every platform. With m
// chains, of which h have weighted branches, finding each move takes
// O(m * h^2), since `crossing` looks the weight up in a table.
std::vector<std::size_t> reorder(std::int64_t start, std::vector<std::size_t> order,
                                 const std::vector<Chain>& chains) {
  const std::size_t m = order.size();
  if (m < 2) return order;
  for (int move = 0; move < kMaxMoves; ++move) {
    std::vector<std::int64_t> addr(m + 1, start);
    std::vector<std::size_t> hot;
    std::vector<std::int64_t> cost(m, 0);
    for (std::size_t p = 0; p < m; ++p) {
      const Chain& c = chains[order[p]];
      addr[p + 1] = addr[p] + c.size;
      if (c.hot.empty()) continue;
      hot.push_back(p);
      cost[p] = crossing(c, addr[p]);
    }
    // Returns how much moving the chain at `i` to place `j` changes the
    // weight that crosses a page.
    const auto change = [&](std::size_t i, std::size_t j) {
      const Chain& moved = chains[order[i]];
      const std::size_t lo = std::min(i, j);
      const std::size_t hi = std::max(i, j);
      const std::int64_t shift = i < j ? -moved.size : moved.size;
      const std::int64_t to = i < j ? addr[j + 1] - moved.size : addr[j];
      std::int64_t delta = crossing(moved, to) - cost[i];
      for (const std::size_t p : hot) {
        if (p < lo || p > hi || p == i) continue;
        delta += crossing(chains[order[p]], addr[p] + shift) - cost[p];
      }
      return delta;
    };
    std::int64_t best = 0;
    std::size_t best_i = 0;
    std::size_t best_j = 0;
    const auto consider = [&](std::size_t i, std::size_t j) {
      if (i == j) return;
      const std::int64_t delta = change(i, j);
      const auto key = [](std::int64_t d, std::size_t a, std::size_t b) {
        return std::make_tuple(d, a < b ? b - a : a - b, a, b);
      };
      if (delta < 0 && (best == 0 || key(delta, i, j) < key(best, best_i, best_j))) {
        best = delta;
        best_i = i;
        best_j = j;
      }
    };
    for (const std::size_t p : hot) {
      if (cost[p] == 0) continue;
      for (std::size_t q = 0; q < m; ++q) {
        consider(p, q);
        consider(q, p);
      }
    }
    if (best == 0) break;
    const std::size_t moved = order[best_i];
    order.erase(order.begin() + static_cast<std::ptrdiff_t>(best_i));
    order.insert(order.begin() + static_cast<std::ptrdiff_t>(best_j), moved);
  }
  return order;
}

// Throws when two output sections' bytes share an address, at their run
// addresses or at the load addresses of two sections with `AT` or
// `AT>`, unless they're in two members of one `OVERLAY`. `outputs` are
// the sections of `script`, in its order.
void check_overlaps(const link_script::Script& script,
                    const std::vector<binutils::ld::OutputSection>& outputs) {
  const std::vector<const link_script::OutputSection*> secs = script.output_sections();
  const auto range = [](std::int64_t start, std::int64_t size) {
    return address_text(start) + "-" + address_text(start + size - 1);
  };
  for (std::size_t i = 0; i < outputs.size(); ++i) {
    for (std::size_t j = i + 1; j < outputs.size(); ++j) {
      const binutils::ld::OutputSection& a = outputs[i];
      const binutils::ld::OutputSection& b = outputs[j];
      if (a.size == 0 || b.size == 0) continue;
      if (link_script::exclusive(secs[i]->residence, secs[j]->residence)) continue;
      const bool a_moved = secs[i]->at || secs[i]->load_region;
      const bool b_moved = secs[j]->at || secs[j]->load_region;
      const std::pair<std::int64_t, std::int64_t> starts[] = {{a.addr, b.addr},
                                                              {a.load_addr, b.load_addr}};
      for (std::size_t k = 0; k < 2; ++k) {
        if (k == 1 && !(a_moved && b_moved)) continue;
        const auto [x, y] = starts[k];
        if (std::max(x, y) >= std::min(x + a.size, y + b.size)) continue;
        layout_error(std::string("output sections ") + a.name + " (" + range(x, a.size) +
                     ") and " + b.name + " (" + range(y, b.size) + ") overlap" +
                     (k == 1 ? " at their load addresses" : "") +
                     ". Only the sections of two members of one OVERLAY, which are never in "
                     "memory together, may share addresses");
      }
    }
  }
}

}  // namespace

std::string address_text(asdl::Int n) {
  return n >= 0 ? "$" + pyrepr::hex(n, 4) : "-$" + pyrepr::hex(-n, 4);
}

std::optional<std::string> tail_jump(const elf::SectionPtr& sec,
                                     const std::vector<elf::SymbolPtr>& symbols) {
  const std::int64_t size = sec->size();
  if (sec->type == elf::SHT_NOBITS || size < 3 ||
      static_cast<unsigned char>(sec->data[static_cast<std::size_t>(size - 3)]) != 0x4C) {
    return std::nullopt;
  }
  const elf::Reloc* r = nullptr;
  for (const elf::Reloc& rel : sec->relocs) {
    if (rel.offset == size - 2) {
      r = &rel;
      break;
    }
  }
  if (r == nullptr || r->type != elf::R_MOS_ADDR16 || r->addend != 0) return std::nullopt;
  if (r->symbol->name.starts_with(".")) return std::nullopt;
  std::optional<std::pair<std::int64_t, std::string>> mapping;
  for (const elf::SymbolPtr& s : symbols) {
    if (s->section != sec) continue;
    if (s->value > size - 3 && s->type != elf::STT_FUNC) {
      return std::nullopt;
    }
    if ((s->name == "$c" || s->name == "$d") && s->value <= size - 3) {
      if (!mapping || s->value >= mapping->first) mapping = std::make_pair(s->value, s->name);
    }
  }
  if (mapping && mapping->second == "$d") return std::nullopt;
  return r->symbol->name;
}

// The pairs that the units' `into`s make come first, since the compiler
// has already dropped their jumps, and so do the pairs of `joined`
// entries, whose first loses its jump when the jump goes to the second.
// Then a function is the target of at most one pair, the first of the
// functions jumping to it in `entries`, and a pair that would close a
// loop is left out. A chain of pairs that holds `fixed` entries is laid
// down where the first of them is, and any other chain where its first
// entry is, so no `fixed` entry moves among the others. Two chains that
// both hold `fixed` entries join only when the last `fixed` entry of the
// first comes before the first `fixed` entry of the second in `entries`,
// and every entry between those is in one of the two chains, since a
// `fixed` entry could otherwise move past an entry of another chain.
// This goes by the pairs made so far, so a jump stays when only a later
// pair takes away the last entry between them. Every entry in no pair
// keeps its place. Dropping the jump keeps any label on it, which then
// names the target's first instruction, the address the jump went to.
std::vector<std::pair<Entry, bool>> fall_through(const std::vector<Entry>& entries,
                                                 bool reorder) {
  std::map<std::string, std::size_t, std::less<>> index;
  for (std::size_t i = 0; i < entries.size(); ++i) {
    if (entries[i].function) index.insert_or_assign(entries[i].name, i);
  }
  std::map<std::size_t, std::size_t> after;
  std::map<std::size_t, std::size_t> before;
  const auto closes_loop = [&](std::size_t i, std::size_t j) {
    std::size_t end = j;
    while (after.contains(end)) end = after.at(end);
    return end == i;
  };
  for (std::size_t i = 0; i < entries.size(); ++i) {
    const Entry& e = entries[i];
    if (!e.into) continue;
    const auto it = index.find(*e.into);
    if (!e.function || it == index.end()) {
      layout_error("`" + e.name + "` runs on into `" + *e.into +
                   "`, which isn't a function in the same output section");
    }
    const std::size_t j = it->second;
    if (before.contains(j) || j == i || closes_loop(i, j)) {
      layout_error("`" + e.name + "` runs on into `" + *e.into +
                   "`, which another function runs on into, or which leads back to it");
    }
    after.emplace(i, j);
    before.emplace(j, i);
  }
  std::set<std::size_t> dropped;
  for (std::size_t i = 0; i < entries.size(); ++i) {
    const Entry& e = entries[i];
    if (!e.joined) continue;
    if (i + 1 == entries.size() || !entries[i + 1].fixed) {
      throw InternalError("`" + e.name + "` is joined to no entry of its unit after it");
    }
    after.emplace(i, i + 1);
    before.emplace(i + 1, i);
    if (e.function && e.tail == entries[i + 1].name) dropped.insert(i);
  }
  // Returns whether the rule above for `fixed` entries lets the chain
  // that ends in entry `i` join the one that starts with entry `j`.
  const auto may_join = [&](std::size_t i, std::size_t j) {
    std::set<std::size_t> members;
    std::optional<std::size_t> last;
    for (std::optional<std::size_t> n = i; n;) {
      members.insert(*n);
      if (!last && entries[*n].fixed) last = *n;
      const auto it = before.find(*n);
      n = it == before.end() ? std::nullopt : std::optional<std::size_t>(it->second);
    }
    std::optional<std::size_t> first;
    for (std::optional<std::size_t> n = j; n;) {
      members.insert(*n);
      if (!first && entries[*n].fixed) first = *n;
      const auto it = after.find(*n);
      n = it == after.end() ? std::nullopt : std::optional<std::size_t>(it->second);
    }
    if (!last || !first) return true;
    if (*first < *last) return false;
    for (std::size_t n = *last; n < *first; ++n) {
      if (!members.contains(n)) return false;
    }
    return true;
  };
  std::map<std::size_t, std::size_t> jumps;
  for (std::size_t i = 0; i < entries.size(); ++i) {
    const Entry& e = entries[i];
    if (!e.function || !e.tail || e.into || e.joined) continue;
    const auto it = index.find(*e.tail);
    if (it == index.end()) continue;
    const std::size_t j = it->second;
    if (j == i || (!reorder && j != i + 1)) continue;
    jumps.emplace(i, j);
  }
  for (const auto& [i, j] : jumps) {
    if (before.contains(j) || closes_loop(i, j)) continue;
    if (!may_join(i, j)) continue;
    after.emplace(i, j);
    before.emplace(j, i);
    dropped.insert(i);
  }
  // Each chain, by the entry it's laid down at: its first `fixed` entry,
  // or else its first entry.
  std::map<std::size_t, std::vector<std::size_t>> chains;
  for (std::size_t i = 0; i < entries.size(); ++i) {
    if (before.contains(i)) continue;
    std::vector<std::size_t> chain;
    std::optional<std::size_t> anchor;
    std::optional<std::size_t> n = i;
    while (n) {
      chain.push_back(*n);
      if (!anchor && entries[*n].fixed) anchor = *n;
      const auto it = after.find(*n);
      n = it == after.end() ? std::nullopt : std::optional<std::size_t>(it->second);
    }
    chains.emplace(anchor.value_or(i), std::move(chain));
  }
  std::vector<std::pair<Entry, bool>> out;
  for (const auto& [_, chain] : chains) {
    for (const std::size_t n : chain) out.emplace_back(entries[n], dropped.contains(n));
  }
  return out;
}

std::string size_symbol(const std::string& symbol) { return "__" + symbol + "_size"; }

bool is_size_symbol(std::string_view name) {
  return name.starts_with("__") && name.ends_with("_size");
}

std::string section_symbol(const std::string& section) {
  std::size_t start = 0;
  while (start < section.size() && section[start] == '.') ++start;
  std::string out;
  for (const char32_t c : lark::decode_utf8(std::string_view(section).substr(start))) {
    const bool keep = (c >= U'A' && c <= U'Z') || (c >= U'a' && c <= U'z') ||
                      (c >= U'0' && c <= U'9') || c == U'_';
    out += keep ? static_cast<char>(c) : '_';
  }
  return out;
}

link_script::Script default_script(const std::vector<Unit>& units, std::int64_t origin) {
  const std::vector<std::string> std_names = {".text", ".rodata", ".data", ".bss"};
  std::vector<std::string> names = std_names;
  const auto is_std = [&](const std::string& name) {
    for (const auto& n : std_names) {
      if (name == n) return true;
    }
    return false;
  };
  for (const Unit& u : units) {
    for (const ItemMeta& it : u.items) {
      const std::string& base = it.section;
      bool standard = false;
      for (const auto& n : std_names) {
        if (base == n || base.starts_with(n + ".")) standard = true;
      }
      bool listed = false;
      for (const auto& n : names) {
        if (base == n) listed = true;
      }
      if (!standard && !listed) names.push_back(base);
    }
  }
  link_script::Script script;
  for (std::size_t k = 0; k < names.size(); ++k) {
    link_script::OutputSection sec;
    sec.name = names[k];
    if (k == 0) {
      Expr e;
      e.kind = Expr::Kind::Num;
      e.value = origin;
      sec.address = e;
    }
    link_script::Input in;
    in.patterns = is_std(names[k]) ? std::vector<std::string>{names[k], names[k] + ".*"}
                                   : std::vector<std::string>{names[k]};
    sec.contents.emplace_back(std::move(in));
    script.statements.emplace_back(std::move(sec));
  }
  return script;
}

Layout lay_out(const link_script::Script& script, const std::vector<Unit>& units,
               const Lookup& lookup, const JumpOperands& jumps) {
  Layout layout;
  auto& sym = layout.symbols;
  const Evaluator ev(script, sym, lookup);
  std::set<std::pair<int, std::string>> placed;
  OrderedMap<std::string, asdl::Int> cursor;
  for (const auto& [name, r] : script.regions) cursor.insert_or_assign(name, r.origin);
  std::optional<asdl::Int> prev_end;
  // Each member of an `OVERLAY` starts from the regions' next free
  // addresses as they were where the `OVERLAY` begins, and after it
  // each region's next free address is the highest any member left.
  struct Frame {
    OrderedMap<std::string, asdl::Int> cursor;
    std::optional<asdl::Int> prev_end;
    OrderedMap<std::string, asdl::Int> highest;
    std::optional<asdl::Int> highest_end;
  };
  std::vector<Frame> frames;
  const auto fold = [&](Frame& f) {
    for (const auto& [name, at] : cursor) {
      const asdl::Int* h = f.highest.find(name);
      if (h == nullptr || at > *h) f.highest.insert_or_assign(name, at);
    }
    if (prev_end && (!f.highest_end || *prev_end > *f.highest_end)) f.highest_end = prev_end;
  };
  for (const link_script::Statement& stmt : script.statements) {
    if (const auto* mark = std::get_if<link_script::OverlayMark>(&stmt)) {
      using Kind = link_script::OverlayMark::Kind;
      if (mark->kind == Kind::Begin) {
        frames.push_back(Frame{cursor, prev_end, cursor, prev_end});
      } else if (mark->kind == Kind::Member) {
        fold(frames.back());
        cursor = frames.back().cursor;
        prev_end = frames.back().prev_end;
      } else {
        fold(frames.back());
        cursor = frames.back().highest;
        prev_end = frames.back().highest_end;
        frames.pop_back();
      }
      continue;
    }
    if (const auto* assign = std::get_if<link_script::Assign>(&stmt)) {
      if (assign->symbol == ".") layout_error("`.` can only be set inside a section");
      const std::int64_t v = to_i64(ev(assign->expr, prev_end));
      sym.insert_or_assign(assign->symbol, v);
      continue;
    }
    const auto& sec = std::get<link_script::OutputSection>(stmt);
    const std::string s = section_symbol(sec.name);
    asdl::Int vma;
    if (sec.address) {
      vma = ev(*sec.address, prev_end);
    } else if (sec.region) {
      vma = cursor.at(*sec.region);
    } else if (prev_end) {
      vma = *prev_end;
    } else {
      layout_error("output section " + sec.name + " has no address and no region");
    }
    if (sec.align) {
      if (sec.align->kind != Expr::Kind::Num) {
        layout_error("ALIGN on " + sec.name + " has to be a number");
      }
      const asdl::Int n = sec.align->value;
      if ((n & (n - 1)) != 0) layout_error("ALIGN on " + sec.name + " takes a power of two");
      vma = align(vma, n);
    }
    const bool relocated = sec.at.has_value() || sec.load_region.has_value();
    asdl::Int lma;
    if (sec.at) {
      lma = ev(*sec.at, prev_end);
    } else if (sec.load_region) {
      lma = cursor.at(*sec.load_region);
    } else {
      lma = vma;
    }
    binutils::ld::OutputSection out;
    out.name = sec.name;
    out.addr = to_i64(vma);
    out.load_addr = to_i64(lma);
    out.noload = sec.noload;
    sym.insert_or_assign("__" + s + "_start", to_i64(vma));
    if (relocated) sym.insert_or_assign("__" + s + "_load", to_i64(lma));
    asdl::Int pc = vma;
    std::vector<Entry> run;
    std::vector<std::pair<const Unit*, elf::SectionPtr>> payloads;

    // The input statement of each payload, by its place in the section.
    std::vector<std::size_t> inputs;

    std::int64_t padding = 0;
    bool jump_padding = false;
    bool loop_padding = false;
    bool align_padding = false;
    bool after_assignment = false;
    const auto flush = [&]() {
      const std::vector<std::pair<Entry, bool>> ordered = fall_through(run, sec.reorder);
      std::vector<Chain> chains;
      for (std::size_t i = 0; i < ordered.size();) {
        Chain c{.first = i, .last = i, .code = true, .input = inputs[ordered[i].first.payload]};
        while (c.last + 1 < ordered.size() &&
               (ordered[c.last].second || ordered[c.last].first.into ||
                ordered[c.last].first.joined)) {
          ++c.last;
        }
        for (std::size_t k = c.first; k <= c.last; ++k) {
          const auto& [unit, it_section] = payloads[ordered[k].first.payload];
          for (const KeepSpan& keep : unit->keeps) {
            if (keep.section == it_section.get()) {
              c.spans.push_back(ChainSpan{c.size + keep.lo, c.size + keep.hi, &keep, unit});
            }
          }
          if (const auto it = jumps.find(it_section.get()); it != jumps.end()) {
            for (const std::int64_t o : it->second) c.jumps.insert(c.size + o);
          }
          for (const HotBranch& b : unit->hot) {
            if (b.section == it_section.get()) {
              c.hot.push_back(HotBranch{nullptr, c.size + b.next, c.size + b.target, b.weight});
            }
          }
          if (!ordered[k].first.function) c.code = false;
          if (ordered[k].first.fixed) c.fixed = true;
          if (k == c.first) c.align = std::max<std::int64_t>(1, it_section->align);
          c.size += it_section->size() - (ordered[k].second ? 3 : 0);
        }
        i = c.last + 1;
        weigh_crossings(c);
        chains.push_back(std::move(c));
      }
      // Returns whether the reordering may move chain `k`. The first
      // chain stays, since the script fixes its address, and so does
      // one with `keep` loops or `JMP (addr)` pointers, since its
      // padding depends on its address, and one with items of a `fixed`
      // unit.
      const auto movable = [&](std::size_t k) {
        return sec.reorder && k != 0 && chains[k].code && !chains[k].fixed &&
               chains[k].spans.empty() && chains[k].jumps.empty();
      };
      for (std::size_t k = 0; k < chains.size();) {
        std::vector<std::size_t> order = {k};
        if (movable(k)) {
          while (k + order.size() < chains.size() && movable(k + order.size()) &&
                 chains[k + order.size()].input == chains[k].input) {
            order.push_back(k + order.size());
          }
          order = reorder(to_i64(pc), std::move(order), chains);
        }
        k += order.size();
        for (const std::size_t n : order) {
          const Chain& c = chains[n];
          const std::int64_t pad =
              c.spans.empty() && c.jumps.empty() && c.align == 1
                  ? 0
                  : chain_padding(pc, c.spans, c.jumps, c.align, n == 0,
                                  n == 0 && (sec.address.has_value() || after_assignment),
                                  sec.name, ordered[c.first].first.name);
          pc = bounded(pc + pad);
          padding += pad;
          if (pad != 0 && c.align > 1) {
            align_padding = true;
          } else if (pad != 0) {
            loop_padding = true;
          }
          if (pad != 0 && !c.jumps.empty()) jump_padding = true;
          for (std::size_t e = c.first; e <= c.last; ++e) {
            const auto& [entry, dropped] = ordered[e];
            const auto& [unit, it_section] = payloads[entry.payload];
            const std::int64_t size = it_section->size() - (dropped ? 3 : 0);
            out.parts.push_back(binutils::ld::Placed{unit->index, it_section, to_i64(pc), size});
            if ((it_section->flags & elf::SHF_EXECINSTR) != 0) out.executable = true;
            pc = bounded(pc + size);
          }
        }
      }
      run.clear();
      payloads.clear();
      inputs.clear();
    };
    // What the messages about the end of the section add when padding
    // moved it.
    const auto padded = [&]() {
      if (padding == 0) return std::string();
      const std::string aligned = "align objects";
      if (!loop_padding) {
        return ", with " + pyrepr::integer(padding) + " bytes of padding that " + aligned;
      }
      return ", with " + pyrepr::integer(padding) +
             " bytes of padding that keep `keep` loops in one page" +
             (jump_padding ? " or `JMP (addr)` pointers off $xxFF" : "") +
             (align_padding ? " or " + aligned : "");
    };

    for (std::size_t input = 0; input < sec.contents.size(); ++input) {
      const link_script::Content& c = sec.contents[input];
      if (const auto* a = std::get_if<link_script::Assign>(&c)) {
        flush();
        after_assignment = true;
        if (a->symbol == ".") {
          const asdl::Int target = ev(a->expr, pc);
          if (target < pc) {
            layout_error("`. = ...` in " + sec.name + " moves the location back from $" +
                         pyrepr::hex(pc, 4) + " to $" + pyrepr::hex(target, 4) + padded());
          }
          pc = target;
        } else {
          sym.insert_or_assign(a->symbol, to_i64(ev(a->expr, pc)));
        }
        continue;
      }
      const auto& in = std::get<link_script::Input>(c);
      for (const Unit& unit : units) {
        if (!fnmatch::fnmatchcase(file_name(unit.path), in.file)) continue;
        for (const ItemMeta& it : unit.items) {
          if (placed.contains({unit.index, it.name})) continue;
          bool matches = false;
          for (const std::string& p : in.patterns) {
            if (fnmatch::fnmatchcase(it.section, p)) {
              matches = true;
              break;
            }
          }
          if (!matches) continue;
          if (sec.noload && !it.zero) {
            layout_error("`" + it.name + "` (section " + it.section + ", " + unit.path +
                         ") has initial bytes, so the NOLOAD output section " + sec.name +
                         " can't hold it");
          }
          placed.insert({unit.index, it.name});
          const elf::SectionPtr& it_section = unit.sections.at(it.name);
          Entry entry;
          entry.name = it.name;
          entry.function = (it_section->flags & elf::SHF_EXECINSTR) != 0;
          if (const std::string* tail = unit.tails.find(it.name)) entry.tail = *tail;
          entry.into = it.into;
          entry.fixed = unit.fixed;
          if (unit.fixed && entry.function && !run.empty() && run.back().function &&
              payloads.back().first == &unit) {
            run.back().joined = true;
          }
          entry.payload = payloads.size();
          payloads.emplace_back(&unit, it_section);
          inputs.push_back(input);
          run.push_back(std::move(entry));
        }
      }
    }
    flush();
    const asdl::Int size = bounded(pc - vma);
    out.size = to_i64(size);
    const asdl::Int end = pc;
    sym.insert_or_assign("__" + s + "_end", to_i64(end));
    sym.insert_or_assign(size_symbol(s), to_i64(size));
    if (relocated) {
      sym.insert_or_assign("__" + s + "_load_end", to_i64(bounded(lma + size)));
    } else {
      sym.insert_or_assign("__" + s + "_load", to_i64(vma));
      sym.insert_or_assign("__" + s + "_load_end", to_i64(end));
    }
    const std::pair<const std::optional<std::string>*, asdl::Int> checks[] = {
        {&sec.region, end}, {&sec.load_region, bounded(lma + size)}};
    for (const auto& [region, last] : checks) {
      if (!*region) continue;
      const link_script::Region& r = script.regions.at(**region);
      if (last > r.end()) {
        layout_error("section " + sec.name + " runs past the end of region " + **region +
                     " by " + pyrepr::integer(last - r.end()) + " bytes" + padded());
      }
      cursor.insert_or_assign(**region, last);
    }
    const std::pair<const char*, asdl::Int> starts[] = {{"runs at", vma}, {"loads at", lma}};
    for (const auto& [what, start] : starts) {
      if (start < 0 || start + size > kAddressSpace) {
        layout_error("section " + sec.name + " " + what + " " + address_text(start) + " with " +
                     pyrepr::integer(size) + " bytes, outside the 6502's address space " +
                     "($0000-$FFFF)");
      }
    }
    layout.outputs.push_back(std::move(out));
    layout.padding += padding;
    prev_end = end;
  }
  check_overlaps(script, layout.outputs);
  std::string unplaced;
  for (const Unit& unit : units) {
    for (const ItemMeta& it : unit.items) {
      if (placed.contains({unit.index, it.name})) continue;
      if (!unplaced.empty()) unplaced += ", ";
      unplaced += "`" + it.name + "` (section " + it.section + ", " + unit.path + ")";
    }
  }
  if (!unplaced.empty()) layout_error("no output section in the script takes " + unplaced);
  return layout;
}

std::optional<std::size_t> output_for(const link_script::Script& script, const std::string& path,
                                      const std::string& section) {
  const std::vector<const link_script::OutputSection*> secs = script.output_sections();
  for (std::size_t k = 0; k < secs.size(); ++k) {
    for (const link_script::Content& c : secs[k]->contents) {
      const auto* in = std::get_if<link_script::Input>(&c);
      if (in == nullptr || !fnmatch::fnmatchcase(file_name(path), in->file)) continue;
      for (const std::string& p : in->patterns) {
        if (fnmatch::fnmatchcase(section, p)) return k;
      }
    }
  }
  return std::nullopt;
}

std::vector<std::string> startup_lines(const link_script::Script& script,
                                       const link_script::MemberRef* member) {
  using asm_emit::instr_line;
  std::vector<std::string> out;
  const auto add = [&](std::initializer_list<std::string> lines) {
    out.insert(out.end(), lines.begin(), lines.end());
  };
  const auto secs = script.output_sections();
  for (std::size_t k = 0; k < secs.size(); ++k) {
    const link_script::OutputSection& sec = *secs[k];
    const bool relocated = member == nullptr && (sec.at.has_value() || sec.load_region.has_value());
    if (!(relocated || sec.noload)) continue;
    if (member == nullptr ? !sec.residence.empty()
                          : sec.residence.empty() || sec.residence.back() != *member) {
      continue;
    }
    const std::string s = section_symbol(sec.name);
    const std::string size = size_symbol(s);
    const std::string n = std::to_string(k);
    if (relocated) {
      add({instr_line("LDA", "#<__" + s + "_load"), instr_line("STA", "DPTR"),
           instr_line("LDA", "#>__" + s + "_load"), instr_line("STA", "DPTR+1")});
    }
    add({instr_line("LDA", "#<__" + s + "_start"), instr_line("STA", "HARGS"),
         instr_line("LDA", "#>__" + s + "_start"), instr_line("STA", "HARGS+1"),
         instr_line("LDA", "#<" + size), instr_line("STA", "HARGS+2"),
         instr_line("LDA", "#>" + size), instr_line("STA", "HARGS+3"),
         instr_line("LDY", "#$00"), ".start" + n + ":", instr_line("LDA", "HARGS+2"),
         instr_line("ORA", "HARGS+3"), instr_line("BEQ", ".done" + n)});
    if (relocated) {
      add({instr_line("LDA", "(DPTR),Y"), instr_line("STA", "(HARGS),Y"),
           instr_line("INC", "DPTR"), instr_line("BNE", ".src" + n), instr_line("INC", "DPTR+1"),
           ".src" + n + ":"});
    } else {
      add({instr_line("LDA", "#$00"), instr_line("STA", "(HARGS),Y")});
    }
    add({instr_line("INC", "HARGS"), instr_line("BNE", ".dst" + n), instr_line("INC", "HARGS+1"),
         ".dst" + n + ":", instr_line("LDA", "HARGS+2"), instr_line("BNE", ".low" + n),
         instr_line("DEC", "HARGS+3"), ".low" + n + ":", instr_line("DEC", "HARGS+2"),
         instr_line("JMP", ".start" + n), ".done" + n + ":"});
  }
  return out;
}

}  // namespace c6502::passes::link_layout
