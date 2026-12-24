// Linking is where c6502 does its whole-program optimization. Each unit
// leaves its zero-page slots, its zero-page objects, and the runtime's
// block to the linker, which places them for the program as a whole.
// `link_objects` runs these steps in this order.
//
//  1. For each object, `parse_metadata`, `object_items`, and
//     `without_init`, which leaves out the unit's `__zp_init`.
//  2. `runtime_library`, which adds `runtime.o` after the units, and
//     `global_definitions` for the absolute names.
//  3. `rename_locals`, with `rename_meta` inside it.
//  4. `merge`, `add_hand_written_calls`, `validate_eligibility`, and
//     `drop_unused_locals`.
//  5. `merge_zp_objects`, `startup_lines` and `member_init_parts` under a script,
//     `choose_layout`, and `place_zp_objects`.
//  6. `link_shares`.
//  7. `synthesize`, `allocate_zp_slots`, `allocate_function_locals`,
//     `build_local_slot_symbols`, and `bind_extern_params`.
//  8. `reassemble`, which assembles a unit again from its `.c6502.asm`
//     when a name it reached in zero page lands above $FF.
//  9. `ld::relax` on every section, `merge_identical`, and
//     `make_split_tables`.
// 10. The assembly of the linker's own code (`init_lines` for `__zp_init`
//     and for each OVERLAY member's `__init_` routine, `__spill`,
//     and `data_lines` for a promoted object put back in the data
//     segment).
// 11. `jump_targets`, `lay_out`, the `Resolver`, and `output_symbols`.
// 12. `format_metadata` and `ld::executable`.
#include "passes/linker.h"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <initializer_list>
#include <map>
#include <optional>
#include <set>
#include <unordered_map>
#include <string>
#include <vector>
#include <utility>

#include "argparse.h"
#include "asm_emit.h"
#include "binutils/assembler.h"
#include "binutils/nm.h"
#include "binutils/opcodes.h"
#include "errors.h"
#include "passes/link_layout.h"
#include "passes/linker_metadata.h"
#include "passes/linker_objects.h"
#include "passes/optimization/pool.h"
#include "passes/runtime_library.h"
#include "passes/zp_globals.h"
#include "passes/zp_local_allocation.h"
#include "passes/zp_slot_allocation.h"
#include "pyrepr.h"

namespace c6502::passes::linker {

namespace {

using asdl::Int;

CompileError link_error(const std::string& message) { return CompileError("LinkError", message); }

// Throws when a unit's function resets only the hardware stack, which
// `-O` chooses when the unit's own code never moves SSP, and another
// unit's code moves SSP. Each restart would then leave SSP where the
// abandoned calls had moved it, and the soft stack would run down
// through memory. `metas[i]` is the metadata of `inputs[i]`.
void check_stack_resets(const ld::Objects& inputs, const std::vector<LinkMetadata>& metas) {
  const std::string* reset = nullptr;
  std::size_t reset_unit = 0;
  std::optional<std::size_t> soft_unit;
  for (std::size_t i = 0; i < metas.size(); ++i) {
    if (reset == nullptr && !metas[i].hardware_resets.empty()) {
      reset = &metas[i].hardware_resets.front();
      reset_unit = i;
    }
    if (!soft_unit && metas[i].soft_stack) {
      soft_unit = i;
    }
  }
  if (reset != nullptr && soft_unit) {
    throw link_error(pyrepr::string(*reset) + " in " + inputs[reset_unit].first +
                     " starts with __c6502_reset_stack(), and resets only the hardware stack, "
                     "since nothing in its unit uses the soft stack, but " +
                     inputs[*soft_unit].first +
                     " uses the soft stack, whose pointer a restart has to reset too. Make "
                     "every function of " +
                     inputs[*soft_unit].first +
                     " qualify for zp_abi, or compile every unit without -O, where the reset "
                     "sets SSP as well");
  }
}

// Throws when a compiled unit defines a function, static or not, with
// the name of a runtime helper. The helper's calls in that unit, and in
// every unit when the function isn't static, would reach the function,
// which takes its arguments where C puts them, and the helper's callers
// put them elsewhere. An assembled file may define a helper, which then
// replaces the library's. `compiled[i]` is whether `inputs[i]` was
// compiled.
void check_helper_names(const ld::Objects& inputs, const std::vector<bool>& compiled) {
  const NameSet helpers = helper_names();
  for (std::size_t i = 0; i < inputs.size(); ++i) {
    if (!compiled[i]) continue;
    for (const elf::SymbolPtr& s : inputs[i].second.symbols) {
      if (s->section != nullptr && s->type == elf::STT_FUNC && helpers.contains(s->name)) {
        throw link_error(inputs[i].first + " defines a function `" + s->name +
                         "`, which has the name of the runtime helper `" + s->name +
                         "` that the compiler calls, so the compiled calls of the helper would "
                         "reach the function. Rename the function");
      }
    }
  }
}

// Throws when one compiled unit was compiled with -O and another without
// it. Without -O a unit calls every function on the soft stack, and
// under -O it gives each function that qualifies zp_abi, from the
// declaration alone, so a call between the two would pass its arguments
// and its result in bytes that the other side doesn't read. `compiled[i]`
// is whether `inputs[i]` holds link metadata, which a hand-written
// `.asm` file doesn't, and `metas[i]` is its metadata.
void check_one_convention(const ld::Objects& inputs, const std::vector<LinkMetadata>& metas,
                          const std::vector<bool>& compiled) {
  std::optional<std::size_t> with_o;
  std::optional<std::size_t> without_o;
  for (std::size_t i = 0; i < metas.size(); ++i) {
    if (!compiled[i]) continue;
    std::optional<std::size_t>& first = metas[i].unoptimized ? without_o : with_o;
    if (!first) first = i;
  }
  if (with_o && without_o) {
    throw link_error(inputs[*without_o].first + " was compiled without -O and " +
                     inputs[*with_o].first +
                     " with -O, and a program's units have to be compiled the same way. Under "
                     "-O a function that qualifies for zp_abi takes its arguments in registers "
                     "and zero-page bytes, and may return a flag, while a unit compiled without "
                     "-O passes every call's arguments on the soft stack, so a call from one "
                     "unit to the other would pass its arguments and result in bytes that the "
                     "other side doesn't read. Compile every unit with -O, or every unit "
                     "without it");
  }
}

// The graph of what a call of a hand-written routine can run. An
// assembled file carries no link metadata, so without it the call graph
// would show a compiled function `f` that calls an assembled `cb`, which
// calls the compiled `g` back, as never running at the same time as `g`,
// and the linker would give `g` the bytes that `f` keeps its values in.
//
// The graph is made of the pieces of the assembled files. Each section
// of a file holds one label's bytes, since c6502's assembler gives every
// label a section of its own. A piece runs from a function symbol (a
// label with `SUBROUTINE`) to the next one in its section, or is a whole
// section that holds none, which covers a label without `SUBROUTINE` and
// a section of data. Code before the first function symbol of a section
// is a piece that every piece of the file reaches, since nothing shows
// what runs it.
//
// The sections of one name keep their order in the link (link_layout's
// `fixed`), so a file's pieces of one name lie one after another, and a
// piece may run on into the next. A piece reaches the next one unless
// its code, decoded from its start, ends exactly at its end with an
// `RTS`, an `RTI`, or a `JMP`. An address with an addend, such as
// `JSR r-4`, is the piece at that place in the run, and an address
// outside the run may be any piece of the file.
//
// The operand of a `JSR`, a `JMP`, or a branch, found by the same
// decoding, is a call or jump from its piece. Every other relocation
// takes an address, such as `LDA #<g`, `DC.W g`, or `STA cb+1`, and any
// routine of the program may later call through it, so what it refers
// to counts for every piece. A piece whose decoding doesn't end at its
// end, because it holds data, counts every relocation it holds as one
// that takes an address. A call or jump to the program's `main` counts
// only when the routine called reaches it without a taken address, since
// a taken address of the program's start, such as one in a table of
// vectors, would otherwise make every routine reach `main`. So a call
// of `main` through a taken address isn't found.
class HandWrittenGraph {
 public:
  // `compiled[k]` is whether `objects[k]` was compiled, and `defs` the
  // functions that the compiled units define.
  HandWrittenGraph(const ld::Objects& objects, const std::vector<bool>& compiled, const NameSet& defs)
      : defs_(defs) {
    taken_ = add_piece();
    for (std::size_t k = 0; k < objects.size() && k < compiled.size(); ++k) {
      if (!compiled[k]) add_file(objects[k].second);
    }
    for (const Pending& p : pending_) {
      if (p.name == "main") {
        if (p.direct) pieces_[p.from].calls_main = true;
      } else if (defs_.contains(p.name)) {
        pieces_[p.direct ? p.from : taken_].calls.insert(p.name);
      } else if (const auto g = globals_.find(p.name); g != globals_.end()) {
        const std::size_t to = files_[g->second.file].at(g->second.section, g->second.offset + p.addend);
        pieces_[p.direct ? p.from : taken_].to.push_back(to);
      }
    }
  }

  // Returns the compiled functions that a call of the assembled routine
  // `name` can run, or none when no assembled file defines `name`.
  std::optional<std::set<std::string>> reaches(const std::string& name) const {
    const auto g = globals_.find(name);
    if (g == globals_.end()) return std::nullopt;
    const std::size_t start = files_[g->second.file].at(g->second.section, g->second.offset);
    // Each piece is visited at most once before the walk passes the
    // piece of taken addresses and at most once after, since a call of
    // main counts only before.
    std::vector<bool> seen[2] = {std::vector<bool>(pieces_.size()), std::vector<bool>(pieces_.size())};
    std::vector<std::pair<std::size_t, bool>> work{{start, false}};
    seen[0][start] = true;
    std::set<std::string> out;
    while (!work.empty()) {
      const auto [i, after] = work.back();
      work.pop_back();
      const Piece& p = pieces_[i];
      out.insert(p.calls.begin(), p.calls.end());
      if (p.calls_main && !after) out.insert("main");
      const bool next_after = after || i == taken_;
      for (const std::size_t q : p.to) {
        if (!seen[next_after][q]) {
          seen[next_after][q] = true;
          work.emplace_back(q, next_after);
        }
      }
    }
    return out;
  }

 private:
  // The pieces a piece reaches directly, and the compiled functions it
  // calls or jumps to, with `main` apart.
  struct Piece {
    std::vector<std::size_t> to;
    NameSet calls;
    bool calls_main = false;
  };

  // A file's pieces, each with the section that holds it and the offsets
  // it starts and ends at, where each section starts in the run of the
  // sections of its name, and the piece that reaches every piece of the
  // file (`any`).
  struct File {
    struct Span {
      const elf::Section* section;
      std::int64_t begin;
      std::int64_t end;
      std::size_t piece;
    };
    std::map<std::string, std::vector<Span>> runs;
    std::unordered_map<const elf::Section*, std::int64_t> base;
    std::size_t any = 0;

    // Returns the piece at `offset` from the start of `sec`, or the
    // piece that reaches every piece of the file when the place is
    // outside the run of `sec`'s name.
    std::size_t at(const elf::Section* sec, std::int64_t offset) const {
      const auto b = base.find(sec);
      if (b == base.end()) return any;
      const std::int64_t place = b->second + offset;
      for (const Span& s : runs.at(sec->name)) {
        const std::int64_t from = base.at(s.section) + s.begin;
        if (from <= place && place < from + (s.end - s.begin)) return s.piece;
      }
      return any;
    }
  };

  struct Global {
    std::size_t file;
    const elf::Section* section;
    std::int64_t offset;
  };

  // A relocation that refers to a name the file doesn't define.
  struct Pending {
    std::size_t from;
    std::string name;
    std::int64_t addend;
    bool direct;
  };

  std::size_t add_piece() {
    pieces_.emplace_back();
    return pieces_.size() - 1;
  }

  // The decoding of a piece's bytes: the offsets of the operands of its
  // `JSR`s, `JMP`s, and branches, whether the decoding ended at the
  // piece's end (`exact`), and whether its last instruction is an `RTS`,
  // an `RTI`, or a `JMP`, which never goes on to the next byte (`stops`).
  struct Decoded {
    std::set<std::int64_t> direct;
    bool exact = false;
    bool stops = false;
  };

  static Decoded decode(const elf::Section& sec, std::int64_t begin, std::int64_t end) {
    Decoded d;
    if (sec.type == elf::SHT_NOBITS) return d;
    std::int64_t at = begin;
    const binutils::opcodes::Entry* last = nullptr;
    while (at < end) {
      last = binutils::opcodes::decode(static_cast<std::uint8_t>(sec.data[at]));
      if (last == nullptr) return d;
      const std::string_view m = last->mnemonic;
      if (m == "JSR" || (m == "JMP" && last->mode == binutils::opcodes::Mode::kAbs) ||
          last->mode == binutils::opcodes::Mode::kRel) {
        d.direct.insert(at + 1);
      }
      at += binutils::opcodes::size(last->mode);
    }
    d.exact = at == end;
    d.stops = d.exact && last != nullptr &&
              (last->mnemonic == "RTS" || last->mnemonic == "RTI" || last->mnemonic == "JMP");
    return d;
  }

  void add_file(const elf::ElfFile& file) {
    const std::size_t index = files_.size();
    File& f = files_.emplace_back();
    f.any = add_piece();
    // The pieces of code before a function symbol, and the other pieces.
    std::vector<std::size_t> loose;
    std::vector<std::size_t> others;
    for (const elf::SectionPtr& sec : file.sections) {
      if ((sec->flags & elf::SHF_ALLOC) == 0) continue;
      std::vector<File::Span>& run = f.runs[sec->name];
      f.base[sec.get()] = run.empty() ? 0 : f.base.at(run.back().section) + run.back().section->size();
      std::vector<std::int64_t> starts;
      if ((sec->flags & elf::SHF_EXECINSTR) != 0) {
        for (const elf::SymbolPtr& s : file.symbols) {
          if (s->section == sec && s->type == elf::STT_FUNC) starts.push_back(s->value);
        }
      }
      std::sort(starts.begin(), starts.end());
      starts.erase(std::unique(starts.begin(), starts.end()), starts.end());
      const bool code_before = !starts.empty() && starts.front() != 0;
      if (starts.empty() || code_before) starts.insert(starts.begin(), 0);
      for (std::size_t i = 0; i < starts.size(); ++i) {
        const std::int64_t end = i + 1 < starts.size() ? starts[i + 1] : sec->size();
        run.push_back({sec.get(), starts[i], end, add_piece()});
        (i == 0 && code_before ? loose : others).push_back(run.back().piece);
      }
    }
    // Each piece runs on into the next of its run unless it stops, and
    // reaches the pieces whose addresses are taken.
    std::unordered_map<std::size_t, Decoded> of_piece;
    for (const auto& [name, run] : f.runs) {
      for (std::size_t i = 0; i < run.size(); ++i) {
        const File::Span& s = run[i];
        Decoded d = decode(*s.section, s.begin, s.end);
        if (!d.stops && i + 1 < run.size()) pieces_[s.piece].to.push_back(run[i + 1].piece);
        pieces_[s.piece].to.push_back(taken_);
        pieces_[f.any].to.push_back(s.piece);
        of_piece.emplace(s.piece, std::move(d));
      }
    }
    for (const std::size_t p : others) {
      for (const std::size_t l : loose) pieces_[p].to.push_back(l);
    }
    for (const elf::SymbolPtr& s : file.symbols) {
      if (s->is_global() && s->section != nullptr) {
        globals_[s->name] = Global{index, s->section.get(), s->value};
      }
    }
    for (const elf::SectionPtr& sec : file.sections) {
      if ((sec->flags & elf::SHF_ALLOC) == 0) continue;
      for (const elf::Reloc& r : sec->relocs) {
        const std::size_t from = f.at(sec.get(), r.offset);
        const auto d = of_piece.find(from);
        const bool direct = d != of_piece.end() && d->second.exact && d->second.direct.contains(r.offset);
        if (r.symbol->section != nullptr) {
          pieces_[direct ? from : taken_].to.push_back(f.at(r.symbol->section.get(), r.symbol->value + r.addend));
        } else if (!r.symbol->defined()) {
          pending_.push_back({from, r.symbol->name, r.addend, direct});
        }
      }
    }
  }

  const NameSet& defs_;
  std::vector<Piece> pieces_;
  std::vector<File> files_;
  std::unordered_map<std::string, Global> globals_;
  std::vector<Pending> pending_;
  // The piece that reaches everything whose address an assembled file
  // takes.
  std::size_t taken_ = 0;
};

// Adds to `merged.calls` the compiled functions that a call of a
// hand-written routine can reach (`HandWrittenGraph`). `compiled[k]` is
// whether `objects[k]` was compiled.
void add_hand_written_calls(const ld::Objects& objects, const std::vector<bool>& compiled,
                            LinkMetadata& merged) {
  NameSet defs;
  for (const FunctionMeta& d : merged.defs) defs.insert(d.name);
  const HandWrittenGraph graph(objects, compiled, defs);
  std::set<std::pair<std::string, std::string>> have(merged.calls.begin(), merged.calls.end());
  const std::vector<std::pair<std::string, std::string>> calls = merged.calls;
  for (const auto& [caller, callee] : calls) {
    if (defs.contains(callee)) continue;
    const std::optional<std::set<std::string>> reached = graph.reaches(callee);
    if (!reached) continue;
    for (const std::string& g : *reached) {
      if (have.insert({caller, g}).second) merged.calls.emplace_back(caller, g);
    }
  }
}

constexpr Int kSpillStandIn = 0xF000;
constexpr const char* kSpill = "__spill";

// Returns the `OVERLAY` members that hold each item of the objects, by
// the item's name, for the items that `script` puts in a member.
// `metas[k]` is the metadata of `objects[k]`.
OrderedMap<std::string, link_script::Residence> item_residences(
    const link_script::Script& script, const ld::Objects& objects,
    const std::vector<LinkMetadata>& metas) {
  OrderedMap<std::string, link_script::Residence> out;
  const std::vector<const link_script::OutputSection*> secs = script.output_sections();
  bool any = false;
  for (const link_script::OutputSection* sec : secs) any = any || !sec->residence.empty();
  if (!any) return out;
  for (std::size_t k = 0; k < objects.size() && k < metas.size(); ++k) {
    for (const ItemMeta& it : metas[k].items) {
      const std::optional<std::size_t> at =
          link_layout::output_for(script, objects[k].first, it.section);
      if (at && !secs[*at]->residence.empty()) out.insert_or_assign(it.name, secs[*at]->residence);
    }
  }
  return out;
}

// Returns the `OVERLAY` members that are in memory whenever a unit that
// names each zero-page object runs, for the objects that some member
// holds. A unit runs while any of its items is in memory, so the
// members of a unit are those that hold all of its items, and those of
// an object are the ones its units have in common.
OrderedMap<std::string, link_script::Residence> zp_object_residences(
    const link_script::Script& script, const ld::Objects& objects,
    const std::vector<LinkMetadata>& metas) {
  const std::vector<const link_script::OutputSection*> secs = script.output_sections();
  OrderedMap<std::string, std::optional<link_script::Residence>> of_object;
  for (std::size_t k = 0; k < objects.size() && k < metas.size(); ++k) {
    std::optional<link_script::Residence> unit;
    for (const ItemMeta& it : metas[k].items) {
      const std::optional<std::size_t> at =
          link_layout::output_for(script, objects[k].first, it.section);
      const link_script::Residence r = at ? secs[*at]->residence : link_script::Residence{};
      unit = unit ? link_script::common(*unit, r) : r;
    }
    if (!unit) continue;
    for (const ZpObjectMeta& z : metas[k].zp_objects) {
      std::optional<link_script::Residence>* seen = of_object.find(z.name);
      if (seen == nullptr) {
        of_object.insert_or_assign(z.name, unit);
      } else {
        *seen = link_script::common(**seen, *unit);
      }
    }
  }
  OrderedMap<std::string, link_script::Residence> out;
  for (const auto& [name, r] : of_object) {
    if (!r->empty()) out.insert_or_assign(name, *r);
  }
  return out;
}

// An `OVERLAY` member's `__init_` routine: its name, and the lines that
// clear the member's NOLOAD sections (link_layout's `startup_lines`).
struct MemberInit {
  link_script::MemberRef member;
  std::string function;
  std::vector<std::string> startup;
};

// Returns the routine of each member of `script`'s `OVERLAY`s, in the
// order the members begin. Throws for two members of one name, whose
// routines would have one name.
std::vector<MemberInit> member_init_parts(const link_script::Script& script) {
  std::vector<MemberInit> out;
  NameSet names;
  for (const link_script::Statement& s : script.statements) {
    const auto* mark = std::get_if<link_script::OverlayMark>(&s);
    if (mark == nullptr || mark->kind != link_script::OverlayMark::Kind::Member) continue;
    if (!names.insert(mark->member.name).second) {
      throw link_error("two OVERLAY members are named `" + mark->member.name +
                       "`, so their routines that set their initial values would both be `" +
                       kMemberInitPrefix + mark->member.name + "`");
    }
    out.push_back(MemberInit{mark->member, kMemberInitPrefix + mark->member.name,
                             link_layout::startup_lines(script, &mark->member)});
  }
  return out;
}

// Returns how a message names the `OVERLAY` members `r` stands for.
std::string residence_text(const link_script::Residence& r) {
  if (r.empty()) return "outside every OVERLAY";
  std::string out = "in OVERLAY member `" + r.back().name + "`";
  for (std::size_t i = r.size() - 1; i-- > 0;) out += " of member `" + r[i].name + "`";
  return out;
}

// Throws when a section of the program refers to a symbol defined in a
// section that may not be in memory with it: one in another member of
// an `OVERLAY` that holds both, or one in a member that the referring
// section is outside of. Also throws when `__spill`, whose bytes every
// function may use, is in a member. `outputs` are the sections of
// `script` in its order.
void check_residence(const link_script::Script& script,
                     const std::vector<ld::OutputSection>& outputs, const ld::Objects& objects,
                     const ld::Definitions& definitions) {
  const std::vector<const link_script::OutputSection*> secs = script.output_sections();
  bool any = false;
  for (const link_script::OutputSection* sec : secs) any = any || !sec->residence.empty();
  if (!any) return;
  std::unordered_map<const elf::Section*, std::size_t> output_of;
  for (std::size_t i = 0; i < outputs.size(); ++i) {
    for (const ld::Placed& p : outputs[i].parts) output_of.emplace(p.section.get(), i);
  }
  for (std::size_t i = 0; i < outputs.size(); ++i) {
    const link_script::Residence& from = secs[i]->residence;
    for (const ld::Placed& p : outputs[i].parts) {
      const std::string& path = objects[static_cast<std::size_t>(p.unit)].first;
      if (!from.empty()) {
        for (const elf::SymbolPtr& s : objects[static_cast<std::size_t>(p.unit)].second.symbols) {
          if (s->section == p.section && s->name == kSpill) {
            throw link_error(std::string(kSpill) +
                             ", which holds the zero-page bytes that don't fit in zero page "
                             "for functions throughout the program, is in output section " +
                             outputs[i].name + " " + residence_text(from) +
                             ". Place it in a section outside every OVERLAY");
          }
        }
      }
      for (const elf::Reloc& r : p.section->relocs) {
        const elf::Section* target = r.symbol->section.get();
        if (target == nullptr) {
          const auto* def = definitions.defs.find(r.symbol->name);
          if (def == nullptr) continue;
          target = def->second->section.get();
        }
        const auto it = output_of.find(target);
        if (it == output_of.end()) continue;
        const link_script::Residence& to = secs[it->second]->residence;
        if (link_script::resident_with(from, to)) continue;
        const std::string why =
            link_script::exclusive(from, to)
                ? "The two members are never in memory together"
                : "Code " + residence_text(from) + " can't assume that the member is loaded";
        throw link_error(path + " refers to `" + r.symbol->name + "` from output section " +
                         outputs[i].name + " " + residence_text(from) + ", and output section " +
                         outputs[it->second].name + ", which holds `" + r.symbol->name +
                         "`, is " + residence_text(to) + ". " + why);
      }
    }
  }
}

bool is_runtime_name(const std::string& name) {
  return name == "SSP" || name == "FP" || name == "HARGS" || name == "DPTR";
}

std::int64_t to_int64(Int v) {
  if (v < Int(INT64_MIN) || v > Int(INT64_MAX)) {
    throw InternalError("a linker address " + asdl::int_to_string(v) +
                        " is past the 64 bits binutils/ld.h holds");
  }
  return static_cast<std::int64_t>(v);
}

ld::Names to_names(const SymbolAddrs& table) {
  ld::Names out;
  for (const auto& [name, v] : table) out.insert_or_assign(name, to_int64(v));
  return out;
}

}  // namespace

elf::ElfFile link_objects(ld::Objects inputs, const std::optional<link_script::Script>& script,
                          Int origin, const ld::Names& defsyms) {
  if (inputs.empty()) throw link_error("linking needs at least one object");
  if (!script && !(Int(0) <= origin && origin < Int(link_layout::kAddressSpace))) {
    throw link_error("the origin " + link_layout::address_text(origin) +
                     " is outside the 6502's address space ($0000-$FFFF)");
  }
  std::vector<LinkMetadata> metas;
  std::vector<bool> compiled;
  ld::Objects objects;
  for (auto& [path, obj] : inputs) {
    if (obj.type != elf::ET_REL) throw link_error(path + " isn't a relocatable object");
    const std::optional<std::string> text = obj.link_text();
    LinkMetadata meta;
    compiled.push_back(text && !text->empty());
    if (compiled.back()) {
      try {
        meta = parse_metadata(*text);
      } catch (const CompileError& e) {
        if (e.python_type() != "ValueError") throw;
        throw link_error(path + ": " + e.what());
      }
    }
    meta.items = object_items(meta, obj, path);
    objects.emplace_back(path, without_init(obj));
    std::erase_if(meta.items, [](const ItemMeta& it) { return it.name == kZpInitFunction; });
    std::erase_if(meta.branches,
                  [](const BranchMeta& b) { return b.function == kZpInitFunction; });
    metas.push_back(std::move(meta));
  }
  check_one_convention(inputs, metas, compiled);
  check_stack_resets(inputs, metas);
  check_helper_names(inputs, compiled);
  if (std::optional<Library> library = runtime_library(objects, defsyms)) {
    objects.push_back(std::move(library->object));
    metas.push_back(std::move(library->meta));
  }
  NameSet fixed;
  for (const auto& [name, _] : ld::global_definitions(objects).absolute) fixed.insert(name);
  const std::vector<Renames> renames = rename_locals(objects, metas, fixed);
  LinkMetadata merged = merge(metas);
  add_hand_written_calls(objects, compiled, merged);
  validate_eligibility(merged);
  drop_unused_locals(merged, objects);
  const ZpObjects zp_objects = merge_zp_objects(metas);
  std::vector<std::string> startup;
  if (script) startup = link_layout::startup_lines(*script);
  std::vector<MemberInit> member_inits;
  if (script) member_inits = member_init_parts(*script);
  const bool clears = std::any_of(member_inits.begin(), member_inits.end(),
                                  [](const MemberInit& m) { return !m.startup.empty(); });
  std::set<Int> param_bytes;
  for (const LinkMetadata& m : metas) {
    for (const FunctionMeta& r : m.defs) {
      for (const auto& a : r.pinned) {
        if (a) param_bytes.insert(*a);
      }
    }
    for (const ExternMeta& r : m.externs) {
      for (const auto& a : r.pinned) {
        if (a) param_bytes.insert(*a);
      }
    }
  }
  const LayoutDict layout =
      choose_layout(metas, zp_objects, startup.empty() && !clears ? 0 : 4, param_bytes);
  const OrderedMap<std::string, link_script::Residence> zp_residences =
      script ? zp_object_residences(*script, objects, metas)
             : OrderedMap<std::string, link_script::Residence>{};
  ZpMayShare zp_may_share;
  if (!zp_residences.empty()) {
    zp_may_share = [&zp_residences](const std::string& a, const std::string& b) {
      const link_script::Residence* ra = zp_residences.find(a);
      const link_script::Residence* rb = zp_residences.find(b);
      return ra != nullptr && rb != nullptr && link_script::exclusive(*ra, *rb);
    };
  }
  const NameSet pointers = pointer_names(objects);
  const auto [zp_addrs, demoted] =
      place_zp_objects(zp_objects, layout, param_bytes, pointers, zp_may_share);
  std::set<Int> zp_bytes = param_bytes;
  for (const auto& [name, addr] : zp_addrs) {
    const Int size = zp_objects.at(name).at(0).size;
    for (Int b = addr; b < addr + size; ++b) zp_bytes.insert(b);
  }
  // MSVC's `stable_sort` can't take an element with a 128-bit member,
  // whose alignment is past `max_align_t`'s, so the positions are sorted.
  const std::vector<std::pair<std::string, Int>> zp_items(zp_addrs.begin(), zp_addrs.end());
  std::vector<std::size_t> by_addr(zp_items.size());
  for (std::size_t i = 0; i < by_addr.size(); ++i) by_addr[i] = i;
  std::stable_sort(by_addr.begin(), by_addr.end(), [&](std::size_t a, std::size_t b) {
    return zp_items[a].second < zp_items[b].second;
  });
  merged.zp_objects.clear();
  for (const std::size_t i : by_addr) {
    const auto& [name, addr] = zp_items[i];
    const std::vector<ZpObjectMeta>& records = zp_objects.at(name);
    ZpObjectMeta record;
    record.name = name;
    record.size = records.at(0).size;
    record.at = addr;
    for (const ZpObjectMeta& r : records) {
      if (r.defined) {
        record.defined = true;
        record.init = r.init;
        break;
      }
    }
    merged.zp_objects.push_back(std::move(record));
  }
  merged.hargs_size = layout.at("HARGS size");
  merged.hargs_need.reset();
  for (const LinkMetadata& m : metas) {
    if (m.hargs_need && (!merged.hargs_need || *m.hargs_need > *merged.hargs_need)) {
      merged.hargs_need = m.hargs_need;
    }
  }
  merged.shares = link_shares(merged, metas);
  const Synthesized synthesized = synthesize(merged);
  ZpAllocationOptions options;
  const Pool pool;
  options.window = Range{pool.start, 0x100, 1};
  options.fallback = Range{0, pool.start, 1};
  options.reserved = zp_bytes;
  for (Int b : runtime_bytes(layout)) options.reserved.insert(b);
  options.shares = merged.shares;
  for (const FunctionMeta& d : merged.defs) {
    if (std::any_of(d.locals.begin(), d.locals.end(),
                    [&](const std::string& l) { return pointers.contains(l); })) {
      options.pointer_pools.insert(d.name);
    }
  }
  const OrderedMap<std::string, link_script::Residence> residences =
      script ? item_residences(*script, objects, metas) : OrderedMap<std::string, link_script::Residence>{};
  if (!residences.empty()) {
    options.apart = [&residences](const std::string& a, const std::string& b) {
      static const link_script::Residence outside;
      const link_script::Residence* ra = residences.find(a);
      const link_script::Residence* rb = residences.find(b);
      const link_script::Residence& x = ra == nullptr ? outside : *ra;
      const link_script::Residence& y = rb == nullptr ? outside : *rb;
      return x != y && !link_script::exclusive(x, y);
    };
  }
  if (script) {
    options.spill_start = kSpillStandIn;
    options.spill_end = 0x10000;
  }
  const auto [abi, zp_sym_to_addr] =
      allocate_zp_slots(synthesized.prog, synthesized.abi, options);
  const LocalPools local_pools =
      allocate_function_locals(synthesized.prog, abi, synthesized.local_bytes, options);
  OrderedMap<std::string, std::vector<std::string>> slot_names_by_fn;
  for (const FunctionMeta& d : merged.defs) slot_names_by_fn.insert_or_assign(d.name, d.locals);
  const OrderedMap<std::string, Int> local_sym_to_addr =
      build_local_slot_symbols(local_pools, &slot_names_by_fn);
  SymbolAddrs runtime;
  for (const auto& [name, v] : layout) {
    if (is_runtime_name(name)) runtime.insert_or_assign(name, v);
  }
  SymbolAddrs placed_names;
  for (const SymbolAddrs* table : std::initializer_list<const SymbolAddrs*>{
           &runtime, &zp_sym_to_addr, &local_sym_to_addr, &zp_addrs}) {
    for (const auto& [name, v] : *table) placed_names.insert_or_assign(name, v);
  }
  std::vector<ExternMeta> externs;
  for (const LinkMetadata& m : metas) externs.insert(externs.end(), m.externs.begin(), m.externs.end());
  bind_extern_params(merged, externs, placed_names);
  SymbolAddrs spilled;
  if (script) {
    for (const auto& [name, addr] : placed_names) {
      if (addr >= kSpillStandIn) spilled.insert_or_assign(name, addr - kSpillStandIn);
    }
  }
  for (const auto& [name, _] : spilled) placed_names.erase(name);

  NameSet outside(demoted.begin(), demoted.end());
  for (const auto& [name, _] : spilled) outside.insert(name);
  reassemble(objects, renames, to_names(placed_names), outside);

  {
    const ld::Definitions definitions = ld::global_definitions(objects);
    const ld::Names placed = to_names(placed_names);
    const auto known = [&](const elf::SymbolPtr& sym) -> std::optional<std::int64_t> {
      if (sym->defined()) {
        if (sym->is_absolute()) return sym->value;
        return std::nullopt;
      }
      if (definitions.defs.contains(sym->name)) return std::nullopt;
      if (const std::int64_t* v = placed.find(sym->name)) return *v;
      if (const std::int64_t* v = definitions.absolute.find(sym->name)) return *v;
      if (const std::int64_t* v = defsyms.find(sym->name)) return *v;
      return std::nullopt;
    };
    for (auto& [_, obj] : objects) {
      for (const elf::SectionPtr& sec : obj.sections) ld::relax(sec, obj.symbols, known);
    }
  }

  ItemResidence item_residence;
  if (!residences.empty()) {
    item_residence = [&](std::size_t k, const ItemMeta& it) {
      const std::optional<std::size_t> at =
          link_layout::output_for(*script, objects[k].first, it.section);
      return at ? script->output_sections()[*at]->residence : link_script::Residence{};
    };
  }
  merge_identical(objects, metas, item_residence);
  make_split_tables(objects, metas);

  // A member's zero-page objects may share bytes with another member's,
  // so `__zp_init` writes none of them, as it copies none of a member's
  // sections. The `__init_` routine of the innermost member that holds
  // every unit naming an object writes it, each time the member starts.
  std::vector<ZpObjectMeta> initialized;
  OrderedMap<std::string, std::vector<ZpObjectMeta>> member_objects;
  for (const ZpObjectMeta& z : merged.zp_objects) {
    const link_script::Residence* r = zp_residences.find(z.name);
    if (r == nullptr) {
      initialized.push_back(z);
    } else if (z.defined && !z.init.empty()) {
      member_objects[r->back().name].push_back(z);
    }
  }
  std::vector<std::string> own_lines = init_lines(initialized, startup);
  // Each routine goes in a section `.text.<routine>` of an object of its
  // own with the path of the first unit that names it, so that a script
  // pattern for that unit's `.text.*` puts the routine with its caller,
  // and a pattern that names the section can put it elsewhere. A member
  // with nothing to set gets a routine only when some unit names it.
  std::vector<std::pair<std::size_t, std::vector<std::string>>> routine_lines;
  for (const MemberInit& m : member_inits) {
    std::optional<std::size_t> caller;
    for (std::size_t k = 0; k < objects.size() && !caller; ++k) {
      for (const elf::SectionPtr& s : objects[k].second.sections) {
        if (std::any_of(s->relocs.begin(), s->relocs.end(),
                        [&](const elf::Reloc& r) { return r.symbol->name == m.function; })) {
          caller = k;
          break;
        }
      }
    }
    static const std::vector<ZpObjectMeta> none;
    const std::vector<ZpObjectMeta>* objs = member_objects.find(m.member.name);
    if (objs == nullptr) objs = &none;
    if (!caller) {
      if (objs->empty() && m.startup.empty()) continue;
      std::string what;
      for (const ZpObjectMeta& z : *objs) what += (what.empty() ? "`" : ", `") + z.name + "`";
      what = what.empty() ? "NOLOAD sections"
                          : "zero-page objects with initial values (" + what + ")" +
                                (m.startup.empty() ? "" : " and NOLOAD sections");
      throw link_error("OVERLAY member `" + m.member.name + "` has " + what +
                       ", which loading the member doesn't set, and no unit calls `" + m.function +
                       "`, the routine the linker writes to set them. Call it where the member "
                       "starts");
    }
    std::vector<std::string> lines{"; @zp-link-meta-begin",
                                   "; item " + m.function + " section=.text." + m.function +
                                       " local=false zero=false",
                                   "; @zp-link-meta-end"};
    for (std::string& line : init_lines(*objs, m.startup, m.function, true)) {
      lines.push_back(std::move(line));
    }
    routine_lines.emplace_back(*caller, std::move(lines));
  }
  Int spill_size = 0;
  for (const auto& [_, offset] : spilled) spill_size = std::max(spill_size, offset + 1);
  if (spill_size != 0) {
    own_lines.push_back("");
    own_lines.push_back(std::string(kSpill) + ":");
    own_lines.push_back(asm_emit::instr_line("DS.B", asdl::int_to_string(spill_size)));
  }
  // A demoted object of a member goes in an object of its own with the
  // path of the unit that defines it, so that the script's pattern for
  // that unit puts it in the member. Every other one goes in the
  // linker's own code.
  OrderedMap<std::size_t, std::vector<std::string>> unit_lines;
  for (const std::string& name : demoted) {
    const ZpObjectMeta* record = nullptr;
    std::optional<std::size_t> definer;
    for (std::size_t k = 0; k < metas.size() && !record; ++k) {
      for (const ZpObjectMeta& r : metas[k].zp_objects) {
        if (r.name == name && r.defined) {
          record = &r;
          definer = k;
          break;
        }
      }
    }
    if (record == nullptr) {
      throw InternalError("the demoted object `" + name + "` has no definition");
    }
    std::vector<std::string>& lines =
        zp_residences.contains(name) ? unit_lines[*definer] : own_lines;
    lines.push_back("");
    for (std::string& line : data_lines(*record)) lines.push_back(std::move(line));
  }
  std::vector<link_layout::Unit> units;
  for (std::size_t k = 0; k < objects.size() && k < metas.size(); ++k) {
    units.push_back(unit(static_cast<int>(k), objects[k].first, objects[k].second, metas[k].items,
                         metas[k].keeps, metas[k].branches));
    units.back().fixed = k < compiled.size() && !compiled[k];
  }
  binutils::assembler::LinkSymbols link_symbols;
  {
    SymbolAddrs table = runtime;
    for (const auto& [name, v] : zp_addrs) table.insert_or_assign(name, v);
    for (const auto& [name, v] : table) link_symbols.emplace_back(name, v);
  }
  // Adds the object assembled from `lines` as one more unit at `path`.
  const auto add_unit = [&](const std::vector<std::string>& lines, const std::string& path) {
    std::string text;
    for (const std::string& line : lines) text += line + "\n";
    elf::ElfFile obj;
    try {
      obj = binutils::assembler::assemble(text, path, &link_symbols);
    } catch (const CompileError& e) {
      if (e.python_type() != "AssemblerError") throw;
      throw link_error(std::string("the linker's own code: ") + e.what());
    }
    const std::vector<ItemMeta> items = object_items(LinkMetadata{}, obj, path);
    objects.emplace_back(path, obj);
    units.push_back(unit(static_cast<int>(units.size()), path, obj, items));
  };
  for (const auto& [k, lines] : unit_lines) {
    const std::string path = objects[k].first;
    add_unit(lines, path);
  }
  for (const auto& [k, lines] : routine_lines) {
    const std::string path = objects[k].first;
    add_unit(lines, path);
  }
  if (!own_lines.empty()) add_unit(own_lines, "the linker");

  ld::Names placed = to_names(placed_names);
  JumpTargets jumps = jump_targets(objects);
  if (!spilled.empty()) {
    const elf::SectionPtr* spill_section = units.back().sections.find(kSpill);
    for (const auto& [name, addend] : jumps.names) {
      if (const Int* offset = spilled.find(name); offset != nullptr && spill_section != nullptr) {
        jumps.sections[spill_section->get()].insert(to_int64(*offset) + addend);
      }
    }
  }
  link_layout::Layout placement;
  {
    const ld::Definitions definitions = ld::global_definitions(objects);
    const auto lookup = [&](const std::string& name) -> std::optional<std::int64_t> {
      if (const std::int64_t* v = placed.find(name)) return *v;
      if (const std::int64_t* v = definitions.absolute.find(name)) return *v;
      if (const std::int64_t* v = defsyms.find(name)) return *v;
      return std::nullopt;
    };
    try {
      placement = link_layout::lay_out(
          script ? *script
                 : link_layout::default_script(units, static_cast<std::int64_t>(origin)),
          units, lookup, jumps.sections);
    } catch (const CompileError& e) {
      if (e.python_type() != "LayoutError") throw;
      throw link_error(e.what());
    }
  }
  std::vector<ld::Placed> parts;
  ld::PlacedBySection addr_of;
  for (const ld::OutputSection& out : placement.outputs) {
    for (const ld::Placed& p : out.parts) {
      parts.push_back(p);
      addr_of.insert_or_assign(p.section.get(), p);
    }
  }
  if (!spilled.empty()) {
    const elf::SectionPtr* spill_section = units.back().sections.find(kSpill);
    const auto it = spill_section == nullptr ? addr_of.end() : addr_of.find(spill_section->get());
    if (it == addr_of.end()) {
      throw InternalError("the layout placed no `__spill`");
    }
    const std::int64_t base = it->second.addr;
    for (const auto& [name, offset] : spilled) {
      placed.insert_or_assign(name, base + to_int64(offset));
    }
  }
  ld::Names extra = placed;
  for (const ld::Names* table :
       std::initializer_list<const ld::Names*>{&placement.symbols, &defsyms}) {
    for (const auto& [name, v] : *table) extra.insert_or_assign(name, v);
  }
  const ld::Resolver resolver(objects, parts, std::move(extra));
  if (script) check_residence(*script, placement.outputs, objects, resolver.definitions());
  const std::vector<ld::OutputSymbol> symbols = output_symbols(
      objects, placement.outputs, addr_of, placed, zp_objects, placement.symbols, defsyms);
  std::int64_t entry = 0;
  if (const auto* main = resolver.definitions().defs.find("main")) {
    entry = resolver.value(*main->second, main->first);
  }
  std::string link_text;
  for (const std::string& line : format_metadata(merged)) link_text += line + "\n";
  if (link_text.empty()) link_text = "\n";
  return ld::executable(objects, placement.outputs, resolver, symbols, entry, link_text);
}

void link_files(const std::vector<std::string>& input_paths, const std::string& output_path,
                const std::optional<std::string>& script_path, std::int64_t origin,
                const ld::Names& defsyms) {
  ld::Objects inputs;
  for (const std::string& path : input_paths) {
    std::string data;
    try {
      data = binutils::nm::read_path(path);
    } catch (const binutils::nm::FileError& e) {
      const std::string shown = ": " + pyrepr::string(argparse::path_str(path));
      std::string reason = e.message;
      if (const std::size_t at = reason.find("] "); reason.starts_with("[Errno ") &&
                                                     at != std::string::npos &&
                                                     reason.ends_with(shown)) {
        reason = reason.substr(at + 2, reason.size() - shown.size() - at - 2);
      }
      throw link_error(path + ": " + reason);
    }
    try {
      inputs.emplace_back(path, elf::read(data, path));
    } catch (const CompileError& e) {
      if (e.python_type() != "ElfError") throw;
      throw link_error(e.what());
    }
  }
  std::optional<link_script::Script> script;
  if (script_path) script = link_script::read_script(*script_path);
  const std::string bytes = elf::write(link_objects(std::move(inputs), script, origin, defsyms));
  std::ofstream out(std::filesystem::path(std::u8string(output_path.begin(), output_path.end())),
                    std::ios::binary);
  out.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
  if (!out) {
    throw InternalError("the executable couldn't be written to " + output_path);
  }
}

}  // namespace c6502::passes::linker
