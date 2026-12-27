// `link_objects` runs the linker's functions on the objects in this
// order.
//
// 1. For each object, `object_items` lists its items and `without_init`
//    leaves out its `__zp_init`, which the linker replaces with one for
//    the whole program.
// 2. `runtime_library` adds the object of the runtime's helpers the
//    objects call, which no object defines and no `--defsym` gives, as
//    one more unit, `runtime.o`.
// 3. `rename_locals` gives the internal names that two units share, and
//    those in the initial values of zero-page objects, names of their
//    own, with `apply_renames` on each object's symbols.
// 4. `pointer_names` tells the placement of the zero-page objects which
//    of them a unit reaches as a pointer.
// 5. `reassemble` assembles a unit again from its `.c6502.asm` text
//    when a name it reached with zero-page addressing lands above $FF.
// 6. `share_init_names` makes the internal items that `__zp_init` names
//    global. It runs after `reassemble`, since the internal symbols of a
//    unit that `reassemble` rebuilds from its text are local again.
//    `ld::relax` runs on every section, and then `merge_identical`
//    keeps one copy of each table of row addresses, and of each stub
//    of an inline string (passes/string_stubs.h), that several units
//    make with the same bytes. `make_split_tables` then makes each
//    table, or its copy in byte planes, that a unit names and no object
//    defines from the other. It runs after `reassemble` too, since
//    `reassemble` would drop a section that `make_split_tables` added.
// 7. `unit` builds the layout's unit of each object, and `jump_targets`
//    gives the layout the pointers that `JMP (addr)` instructions read,
//    which the layout keeps off $xxFF. After the layout
//    `output_symbols` gives the executable's symbol table, which
//    `ld::executable` writes.
#include "passes/linker_objects.h"

#include <algorithm>
#include <functional>
#include <map>
#include <set>
#include <unordered_map>

#include "argparse.h"
#include "binutils/assembler.h"
#include "binutils/opcodes.h"
#include "errors.h"
#include "passes/branch_weights.h"
#include "passes/keep_loops.h"
#include "passes/linker_metadata.h"
#include "passes/runtime_library.h"
#include "passes/zp_globals.h"
#include "pyrepr.h"

namespace c6502::passes::linker {

namespace {

CompileError link_error(const std::string& message) { return CompileError("LinkError", message); }

bool is_item_label(const elf::Symbol& s) {
  return s.section != nullptr && (s.type == elf::STT_FUNC || s.type == elf::STT_OBJECT);
}

std::string repr_list(const std::vector<std::string>& names) {
  std::string out = "[";
  for (std::size_t i = 0; i < names.size(); ++i) {
    if (i != 0) out += ", ";
    out += pyrepr::string(names[i]);
  }
  return out + "]";
}

auto reloc_key(const Contents::Reloc& r) {
  return std::tie(r.offset, r.type, r.target.local, r.target.unit, r.target.name, r.addend);
}

bool reloc_less(const Contents::Reloc& a, const Contents::Reloc& b) {
  return reloc_key(a) < reloc_key(b);
}

struct ContentsLess {
  bool operator()(const Contents& a, const Contents& b) const {
    const auto key = [](const Contents& c) {
      return std::tie(c.name, c.type, c.flags, c.align, c.size, c.data);
    };
    if (key(a) != key(b)) return key(a) < key(b);
    if (a.mapping != b.mapping) return a.mapping < b.mapping;
    return std::lexicographical_compare(a.relocs.begin(), a.relocs.end(), b.relocs.begin(),
                                        b.relocs.end(), reloc_less);
  }
};

}  // namespace

std::optional<Library> runtime_library(const ld::Objects& objects, const ld::Names& defsyms) {
  const ld::Definitions d = ld::global_definitions(objects);
  NameSet defined;
  for (const auto& [name, _] : d.defs) defined.insert(name);
  for (const auto& [name, _] : d.absolute) defined.insert(name);
  for (const auto& [name, _] : defsyms) defined.insert(name);
  const std::vector<std::string> names = needed(objects, defined);
  if (names.empty()) return std::nullopt;
  elf::ElfFile obj = binutils::assembler::assemble(library_text(names), kLibraryName);
  const std::optional<std::string> text = obj.link_text();
  if (!text) throw InternalError("the runtime library's object has no link metadata");
  LinkMetadata meta = parse_metadata(*text);
  meta.items = object_items(meta, obj, kLibraryName);
  return Library{{kLibraryName, std::move(obj)}, std::move(meta)};
}

std::vector<ItemMeta> object_items(const LinkMetadata& meta, const elf::ElfFile& obj,
                                   const std::string& path) {
  OrderedMap<std::string, elf::SymbolPtr> defined;
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (is_item_label(*s)) defined.insert_or_assign(s->name, s);
  }
  if (!meta.items.empty()) {
    std::vector<std::string> missing;
    for (const ItemMeta& it : meta.items) {
      if (!defined.contains(it.name)) missing.push_back(it.name);
    }
    if (!missing.empty()) {
      std::sort(missing.begin(), missing.end());
      throw link_error(path + ": the link metadata lists " + repr_list(missing) +
                       ", which the object doesn't define");
    }
    return meta.items;
  }
  std::unordered_map<const elf::Section*, std::size_t> order;
  for (std::size_t i = 0; i < obj.sections.size(); ++i) order.emplace(obj.sections[i].get(), i);
  std::vector<elf::SymbolPtr> syms;
  for (const auto& [_, s] : defined) {
    if (!order.contains(s->section.get())) {
      throw InternalError("the section of the item `" + s->name +
                          "` isn't one of its object's");
    }
    syms.push_back(s);
  }
  std::stable_sort(syms.begin(), syms.end(), [&](const elf::SymbolPtr& a, const elf::SymbolPtr& b) {
    return order.at(a->section.get()) < order.at(b->section.get());
  });
  std::vector<ItemMeta> out;
  for (const elf::SymbolPtr& s : syms) {
    out.push_back(ItemMeta{.name = s->name,
                           .section = s->section->name,
                           .local = !s->is_global(),
                           .zero = s->section->type == elf::SHT_NOBITS});
  }
  return out;
}

elf::SymbolPtr item_symbol(const elf::ElfFile& obj, const std::string& name) {
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (s->name == name && is_item_label(*s)) return s;
  }
  throw InternalError("the object defines no item `" + name + "`");
}

elf::ElfFile without_init(const elf::ElfFile& obj) {
  elf::SymbolPtr sym;
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (s->name == kZpInitFunction && s->section != nullptr && s->type == elf::STT_FUNC) {
      sym = s;
      break;
    }
  }
  if (sym == nullptr) return obj;
  const elf::SectionPtr sec = sym->section;
  elf::ElfFile out;
  out.type = obj.type;
  out.entry = obj.entry;
  out.flags = obj.flags;
  for (const elf::SectionPtr& s : obj.sections) {
    if (s != sec) out.sections.push_back(s);
  }
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (s->section != sec) out.symbols.push_back(s);
  }
  return out;
}

link_layout::Unit unit(int k, const std::string& path, const elf::ElfFile& obj,
                       const std::vector<ItemMeta>& items, const std::vector<KeepMeta>& keeps,
                       const std::vector<BranchMeta>& branches) {
  link_layout::Unit u;
  u.path = path;
  u.index = k;
  u.items = items;
  for (const ItemMeta& it : items)
    u.sections.insert_or_assign(it.name, item_symbol(obj, it.name)->section);
  const auto label = [&](const std::string& name) {
    for (const elf::SymbolPtr& s : obj.symbols) {
      if (s->name == name && s->section != nullptr) return s;
    }
    throw CompileError("LinkError", path + ": the link metadata names the label " + name +
                                        ", which the object doesn't define");
  };
  for (const KeepMeta& keep : keeps) {
    const elf::SymbolPtr lo = label(keep.lo);
    const elf::SymbolPtr hi = label(keep.hi);
    if (lo->section != hi->section || hi->value < lo->value) {
      throw CompileError("LinkError", path + ": the labels " + keep.lo + " and " + keep.hi +
                                          " of a `keep` loop aren't in order in one section");
    }
    u.keeps.push_back(link_layout::KeepSpan{.section = lo->section.get(),
                                            .lo = lo->value,
                                            .hi = hi->value,
                                            .what = keep_loops::describe(keep)});
  }
  std::set<std::string> weighed;
  for (const BranchMeta& record : branches) {
    const elf::SectionPtr* sec = u.sections.find(record.function);
    const auto bad = [&](const std::string& why) {
      return CompileError("LinkError", path + ": the link metadata weighs the branches of `" +
                                           record.function + "`, " + why);
    };
    if (sec == nullptr || ((*sec)->flags & elf::SHF_EXECINSTR) == 0) {
      throw bad("which isn't a function of the object");
    }
    if (!weighed.insert(record.function).second) throw bad("in two records");
    const std::vector<ld::Branch> found = ld::relative_branches(**sec, obj.symbols);
    if (asdl::Int(found.size()) != record.count) {
      throw bad("and counts " + pyrepr::integer(record.count) + " of them where its code has " +
                pyrepr::integer(asdl::Int(found.size())));
    }
    std::set<asdl::Int> numbers;
    for (const auto& [nth, weight] : record.weights) {
      if (nth < 0 || nth >= record.count) {
        throw bad("and weighs branch " + pyrepr::integer(nth) + " of " +
                  pyrepr::integer(record.count));
      }
      if (!numbers.insert(nth).second) {
        throw bad("and weighs branch " + pyrepr::integer(nth) + " twice");
      }
      if (weight <= 0 || weight > branch_weights::kMaxWeight) {
        throw bad("and gives branch " + pyrepr::integer(nth) + " the weight " +
                  pyrepr::integer(weight));
      }
      const ld::Branch& b = found[static_cast<std::size_t>(nth)];
      if (!b.target) {
        throw bad("and weighs branch " + pyrepr::integer(nth) +
                  ", whose target a relocation gives");
      }
      u.hot.push_back(link_layout::HotBranch{.section = sec->get(),
                                             .next = b.next,
                                             .target = *b.target,
                                             .weight = static_cast<std::int64_t>(weight)});
    }
  }
  for (const ItemMeta& it : items) {
    const elf::SectionPtr& sec = u.sections.at(it.name);
    if ((sec->flags & elf::SHF_EXECINSTR) != 0) {
      if (std::optional<std::string> target = link_layout::tail_jump(sec, obj.symbols)) {
        u.tails.insert_or_assign(it.name, *target);
      }
    }
  }
  return u;
}

void apply_renames(elf::ElfFile& obj, const Renames& renames) {
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (const std::string* to = renames.find(s->name);
        to != nullptr && !(s->is_global() && s->defined())) {
      s->name = *to;
    }
  }
}

NameSet pointer_names(const ld::Objects& objects) {
  NameSet out;
  for (const auto& [_, obj] : objects) {
    for (const elf::SectionPtr& sec : obj.sections) {
      for (const elf::Reloc& r : sec->relocs) {
        if (r.type != elf::R_MOS_ADDR8 || r.offset == 0) continue;
        const std::int64_t at = r.offset - 1;
        if (at < 0 || at >= static_cast<std::int64_t>(sec->data.size())) {
          throw InternalError("a relocation is outside its section");
        }
        const binutils::opcodes::Entry* op = binutils::opcodes::decode(
            static_cast<std::uint8_t>(sec->data[static_cast<std::size_t>(at)]));
        if (op != nullptr && (op->mode == binutils::opcodes::Mode::kIndx ||
                              op->mode == binutils::opcodes::Mode::kIndy)) {
          out.insert(r.symbol->name);
        }
      }
    }
  }
  return out;
}

JumpTargets jump_targets(const ld::Objects& objects) {
  JumpTargets out;
  const ld::Definitions definitions = ld::global_definitions(objects);
  for (const auto& [_, obj] : objects) {
    for (const elf::SectionPtr& sec : obj.sections) {
      for (const elf::Reloc* r : ld::indirect_jumps(*sec, obj.symbols)) {
        const elf::Symbol* sym = r->symbol.get();
        if (!sym->defined()) {
          if (const auto* d = definitions.defs.find(sym->name)) sym = d->second.get();
        }
        if (!sym->defined()) {
          out.names.emplace_back(sym->name, r->addend);
        } else if (!sym->is_absolute() && sym->section) {
          out.sections[sym->section.get()].insert(sym->value + r->addend);
        }
      }
    }
  }
  return out;
}

void reassemble(ld::Objects& objects, const std::vector<Renames>& renames, const ld::Names& placed,
                const NameSet& outside) {
  OrderedMap<std::string, std::optional<asdl::Int>> values;
  for (const std::string& name : outside) values.insert_or_assign(name, std::nullopt);
  for (const auto& [name, addr] : placed) values.insert_or_assign(name, asdl::Int(addr));
  for (std::size_t k = 0; k < objects.size(); ++k) {
    const auto& [path, obj] = objects[k];
    bool clash = false;
    for (const elf::SectionPtr& sec : obj.sections) {
      for (const elf::Reloc& r : sec->relocs) {
        if (r.type != elf::R_MOS_ADDR8 || r.symbol->defined()) continue;
        const std::int64_t* at = placed.find(r.symbol->name);
        if (outside.contains(r.symbol->name) ||
            asdl::Int(at != nullptr ? *at : 0) + r.addend > 0xFF) {
          clash = true;
        }
      }
    }
    const std::optional<std::string> text = obj.source_text();
    if (!clash || !text) continue;
    std::map<std::string, std::string> back;
    for (const auto& [old_name, new_name] : renames.at(k)) back[new_name] = old_name;
    OrderedMap<std::string, std::optional<asdl::Int>> unit_values;
    for (const auto& [name, v] : values) {
      const auto it = back.find(name);
      unit_values.insert_or_assign(it != back.end() ? it->second : name, v);
    }
    std::string filename = path;
    for (const elf::SymbolPtr& s : obj.symbols) {
      if (s->type == elf::STT_FILE) {
        filename = s->name;
        break;
      }
    }
    binutils::assembler::LinkSymbols link_symbols(unit_values.begin(), unit_values.end());
    elf::ElfFile fresh;
    try {
      fresh = binutils::assembler::assemble(*text, filename, &link_symbols);
    } catch (const CompileError& e) {
      if (e.python_type() != "AssemblerError") throw;
      throw link_error(path +
                       ": assembling it again with the program's zero-page addresses: " + e.what());
    }
    fresh = without_init(fresh);
    apply_renames(fresh, renames.at(k));
    objects[k].second = std::move(fresh);
  }
}

std::vector<ld::OutputSymbol> output_symbols(
    const ld::Objects& objects, const std::vector<ld::OutputSection>& outputs,
    const ld::PlacedBySection& addr_of, const ld::Names& placed_names,
    const OrderedMap<std::string, std::vector<ZpObjectMeta>>& zp_objects,
    const ld::Names& layout_symbols, const ld::Names& defsyms) {
  std::unordered_map<const elf::Section*, int> output_of;
  for (std::size_t i = 0; i < outputs.size(); ++i) {
    for (const ld::Placed& p : outputs[i].parts) output_of[p.section.get()] = static_cast<int>(i);
  }
  std::vector<ld::OutputSymbol> out;
  std::set<std::string, std::less<>> seen_abs;
  const auto absolute = [](std::string name, std::int64_t value, std::int64_t size,
                           std::uint8_t bind, std::uint8_t type) {
    auto s = std::make_shared<elf::Symbol>();
    s->name = std::move(name);
    s->value = value;
    s->size = size;
    s->bind = bind;
    s->type = type;
    s->shndx = elf::SHN_ABS;
    return ld::OutputSymbol{s, -1};
  };
  for (const auto& [path, obj] : objects) {
    out.push_back(absolute(argparse::path_name(path), 0, 0, elf::STB_LOCAL, elf::STT_FILE));
    for (const elf::SymbolPtr& s : obj.symbols) {
      if (s->type == elf::STT_FILE || !s->defined()) continue;
      if (s->section == nullptr) {
        if (s->is_absolute() && s->is_global() && !seen_abs.contains(s->name)) {
          seen_abs.insert(s->name);
          out.push_back(absolute(s->name, s->value, 0, elf::STB_GLOBAL, elf::STT_NOTYPE));
        }
        continue;
      }
      const auto pit = addr_of.find(s->section.get());
      if (pit == addr_of.end()) continue;
      const ld::Placed& p = pit->second;
      const bool item = s->type == elf::STT_FUNC || s->type == elf::STT_OBJECT;
      // A label on a final `JMP` that the layout or the compiler dropped
      // has the address of the next function's first instruction. It's
      // left out so that the listing names that address by the
      // function, since the label belongs to the `SUBROUTINE` scope of
      // the function before.
      const bool past_end = !item && s->value >= p.size;
      if (past_end) continue;
      const auto oit = output_of.find(s->section.get());
      if (oit == output_of.end()) {
        throw InternalError("a placed section is in no output section");
      }
      auto sym = std::make_shared<elf::Symbol>();
      sym->name = s->name;
      sym->value = p.addr + s->value;
      sym->size = item ? p.size : s->size;
      sym->bind = s->bind;
      sym->type = s->type;
      sym->other = s->other;
      out.push_back(ld::OutputSymbol{sym, oit->second});
    }
  }
  std::map<std::string, std::int64_t, std::less<>> sizes;
  for (const auto& [name, records] : zp_objects) {
    sizes[name] = static_cast<std::int64_t>(records.at(0).size);
  }
  for (const ld::Names* table : {&placed_names, &layout_symbols, &defsyms}) {
    std::vector<std::pair<std::string, std::int64_t>> items(table->begin(), table->end());
    std::stable_sort(items.begin(), items.end(),
                     [](const auto& a, const auto& b) { return a.second < b.second; });
    for (const auto& [name, value] : items) {
      if (seen_abs.contains(name)) continue;
      seen_abs.insert(name);
      const auto size = sizes.find(name);
      out.push_back(absolute(name, value & 0xFFFF, size != sizes.end() ? size->second : 0,
                             elf::STB_GLOBAL,
                             size != sizes.end() ? elf::STT_OBJECT : elf::STT_NOTYPE));
    }
  }
  return out;
}

void share_init_names(ld::Objects& objects, const std::vector<LinkMetadata>& metas) {
  const std::size_t n = std::min(objects.size(), metas.size());
  for (std::size_t k = 0; k < n; ++k) {
    const NameSet names = init_names(metas[k]);
    for (const elf::SymbolPtr& s : objects[k].second.symbols) {
      if (is_item_label(*s) && names.contains(s->name)) s->bind = elf::STB_GLOBAL;
    }
  }
}

void merge_identical(ld::Objects& objects, std::vector<LinkMetadata>& metas,
                     const ItemResidence& residence) {
  std::map<Contents, std::vector<std::pair<link_script::Residence, elf::SymbolPtr>>, ContentsLess>
      kept;
  const std::size_t n = std::min(objects.size(), metas.size());
  for (std::size_t k = 0; k < n; ++k) {
    elf::ElfFile& obj = objects[k].second;
    LinkMetadata& meta = metas[k];
    std::set<std::string, std::less<>> merged;
    for (const ItemMeta& it : meta.items) {
      if (!it.merge) continue;
      const elf::SymbolPtr sym = item_symbol(obj, it.name);
      std::optional<Contents> key = contents(static_cast<int>(k), obj, sym);
      if (!key) continue;
      link_script::Residence where = residence ? residence(k, it) : link_script::Residence{};
      auto& copies = kept[std::move(*key)];
      const auto found = std::find_if(copies.begin(), copies.end(), [&](const auto& c) {
        return link_script::resident_with(where, c.first);
      });
      if (found == copies.end()) {
        copies.emplace_back(std::move(where), sym);
        continue;
      }
      const elf::SymbolPtr first = found->second;
      first->bind = elf::STB_GLOBAL;
      const elf::SectionPtr sec = sym->section;
      const auto at = std::find(obj.sections.begin(), obj.sections.end(), sec);
      if (at == obj.sections.end()) {
        throw InternalError("the section of the merged item `" + it.name +
                            "` isn't one of its object's");
      }
      obj.sections.erase(at);
      // The section's mapping symbols go with it.
      std::erase_if(obj.symbols,
                    [&](const elf::SymbolPtr& s) { return s->section == sec && s != sym; });
      sym->name = first->name;
      sym->section = nullptr;
      sym->shndx = elf::SHN_UNDEF;
      sym->value = 0;
      sym->size = 0;
      sym->bind = elf::STB_GLOBAL;
      sym->type = elf::STT_NOTYPE;
      merged.insert(it.name);
    }
    if (!merged.empty()) {
      std::erase_if(meta.items, [&](const ItemMeta& it) { return merged.contains(it.name); });
      std::erase_if(meta.branches,
                    [&](const BranchMeta& b) { return merged.contains(b.function); });
    }
  }
}

namespace {

// Returns a section with the name, type, flags, and alignment of `sym`'s
// that holds the `size` bytes at `sym`, the byte at offset p moved to
// `to(p)`, with their relocations. A 2-byte
// address becomes a relocation for each of its bytes, since the two
// bytes no longer sit side by side. `what` names the source in errors.
elf::SectionPtr permuted(const elf::Symbol& sym, std::int64_t size,
                         const std::function<std::int64_t(std::int64_t)>& to,
                         const std::string& what) {
  const elf::Section& src = *sym.section;
  if (sym.value < 0 || sym.value + size > src.size()) {
    throw link_error(what + " has " + std::to_string(src.size() - sym.value) +
                     " bytes, and the units read " + std::to_string(size) + " of it in byte planes");
  }
  auto out = std::make_shared<elf::Section>();
  out->name = src.name;
  out->type = src.type;
  out->flags = src.flags;
  out->align = src.align;
  if (src.type == elf::SHT_NOBITS) {
    out->nobits_size = size;
  } else {
    out->data.assign(static_cast<std::size_t>(size), '\0');
    for (std::int64_t p = 0; p < size; ++p) {
      out->data[static_cast<std::size_t>(to(p))] = src.data[static_cast<std::size_t>(sym.value + p)];
    }
  }
  for (const elf::Reloc& r : src.relocs) {
    const std::int64_t p = r.offset - sym.value;
    if (p < 0 || p >= size) continue;
    switch (r.type) {
      case elf::R_MOS_IMM8:
      case elf::R_MOS_ADDR8:
      case elf::R_MOS_ADDR16_LO:
      case elf::R_MOS_ADDR16_HI:
        out->relocs.push_back(
            elf::Reloc{.offset = to(p), .type = r.type, .symbol = r.symbol, .addend = r.addend});
        break;
      case elf::R_MOS_ADDR16:
        if (p + 1 < size) {
          out->relocs.push_back(elf::Reloc{
              .offset = to(p), .type = elf::R_MOS_ADDR16_LO, .symbol = r.symbol, .addend = r.addend});
          out->relocs.push_back(elf::Reloc{.offset = to(p + 1),
                                           .type = elf::R_MOS_ADDR16_HI,
                                           .symbol = r.symbol,
                                           .addend = r.addend});
          break;
        }
        [[fallthrough]];
      default:
        throw link_error(what + " holds a relocation at offset " + std::to_string(p) +
                         " that can't be split into byte planes");
    }
  }
  std::stable_sort(out->relocs.begin(), out->relocs.end(),
                   [](const elf::Reloc& a, const elf::Reloc& b) { return a.offset < b.offset; });
  return out;
}

// Makes `name` from the `size` bytes at `source`, rearranged by `to`.
// With `replace`, and when the source's section holds the source alone,
// the source becomes `name`, and otherwise `name` is a section of its
// own after the source's.
void make_from(ld::Objects& objects, std::vector<LinkMetadata>& metas,
               const std::pair<int, elf::SymbolPtr>& source, const std::string& name,
               std::int64_t size, const std::function<std::int64_t(std::int64_t)>& to,
               bool replace) {
  const auto k = static_cast<std::size_t>(source.first);
  const elf::SymbolPtr& sym = source.second;
  elf::ElfFile& obj = objects[k].second;
  std::vector<ItemMeta>& items = metas[k].items;
  const elf::SectionPtr from = sym->section;
  elf::SectionPtr made = permuted(*sym, size, to, "`" + sym->name + "` in " + objects[k].first);
  auto item = std::find_if(items.begin(), items.end(), [&](const ItemMeta& it) {
    return item_symbol(obj, it.name)->section == from;
  });
  bool alone = sym->value == 0 && from->size() == size;
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (s->section == from && s != sym) alone = false;
  }
  if (replace && alone) {
    *from = std::move(*made);
    if (item != items.end() && item->name == sym->name) item->name = name;
    sym->name = name;
    return;
  }
  obj.sections.insert(std::find(obj.sections.begin(), obj.sections.end(), from) + 1, made);
  elf::SymbolPtr def;
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (s->name == name && !s->defined()) def = s;
  }
  if (def == nullptr) {
    def = std::make_shared<elf::Symbol>();
    def->name = name;
    obj.symbols.push_back(def);
  }
  def->value = 0;
  def->size = size;
  def->bind = elf::STB_GLOBAL;
  def->type = elf::STT_OBJECT;
  def->section = made;
  ItemMeta made_item{.name = name, .section = from->name, .zero = from->type == elf::SHT_NOBITS};
  if (item != items.end()) {
    made_item.section = item->section;
    made_item.zero = item->zero;
    items.insert(item + 1, std::move(made_item));
  } else {
    items.push_back(std::move(made_item));
  }
}

}  // namespace

void make_split_tables(ld::Objects& objects, std::vector<LinkMetadata>& metas) {
  OrderedMap<std::string, SplitMeta> splits;
  for (const LinkMetadata& m : metas) {
    for (const SplitMeta& s : m.splits) {
      if (const SplitMeta* seen = splits.find(s.name)) {
        if (!(*seen == s)) {
          throw link_error("the units read `" + s.name + "` as different tables: `" + seen->table +
                           "` of " + asdl::int_to_string(seen->count) + " elements of " +
                           asdl::int_to_string(seen->width) + " bytes, and `" + s.table + "` of " +
                           asdl::int_to_string(s.count) + " elements of " +
                           asdl::int_to_string(s.width) + " bytes");
        }
        continue;
      }
      splits.insert_or_assign(s.name, s);
    }
  }
  if (splits.empty()) return;
  NameSet named;
  for (const LinkMetadata& m : metas) {
    for (const std::string& name : init_names(m)) named.insert(name);
  }
  for (const auto& [_, obj] : objects) {
    for (const elf::SectionPtr& sec : obj.sections) {
      for (const elf::Reloc& r : sec->relocs) {
        if (!r.symbol->defined() || r.symbol->is_global()) named.insert(r.symbol->name);
      }
    }
  }
  for (const auto& [name, s] : splits) {
    const ld::Definitions defs = ld::global_definitions(objects);
    const auto* copy = defs.defs.find(s.name);
    const auto* table = defs.defs.find(s.table);
    const auto width = static_cast<std::int64_t>(s.width);
    const auto count = static_cast<std::int64_t>(s.count);
    const std::int64_t size = width * count;
    // Byte k of element e is at e * width + k in the table and at
    // k * count + e in the copy.
    if (copy == nullptr && named.contains(s.name)) {
      if (table == nullptr) {
        const std::string why = defs.absolute.contains(s.table)
                                    ? "`" + s.table + "` is at a fixed address"
                                    : "no object defines `" + s.table + "`";
        throw link_error("`" + s.name + "`, the copy of `" + s.table +
                         "` in byte planes that a unit reads, can't be made, since " + why);
      }
      make_from(objects, metas, *table, s.name, size,
                [&](std::int64_t p) { return (p % width) * count + p / width; },
                !named.contains(s.table));
    } else if (table == nullptr && copy != nullptr && named.contains(s.table)) {
      make_from(objects, metas, *copy, s.table, size,
                [&](std::int64_t q) { return (q % count) * width + q / count; }, false);
    }
  }
}

std::optional<Contents> contents(int k, const elf::ElfFile& obj, const elf::SymbolPtr& sym) {
  const elf::SectionPtr& sec = sym->section;
  std::vector<std::pair<std::int64_t, std::string>> mapping;
  for (const elf::SymbolPtr& s : obj.symbols) {
    if (s->section != sec || s == sym) continue;
    if (!s->is_global() && (s->name == "$c" || s->name == "$d")) {
      mapping.emplace_back(s->value, s->name);
      continue;
    }
    return std::nullopt;
  }
  std::sort(mapping.begin(), mapping.end());
  Contents out{.name = sec->name,
               .type = sec->type,
               .flags = sec->flags,
               .align = sec->align,
               .size = sec->size(),
               .data = sec->data};
  for (const elf::Reloc& r : sec->relocs) {
    const elf::Symbol& s = *r.symbol;
    const bool local = s.defined() && !s.is_global();
    out.relocs.push_back(Contents::Reloc{.offset = r.offset,
                                         .type = r.type,
                                         .target = Target{local, local ? k : 0, s.name},
                                         .addend = r.addend});
  }
  std::sort(out.relocs.begin(), out.relocs.end(), reloc_less);
  out.mapping = std::move(mapping);
  return out;
}

}  // namespace c6502::passes::linker
