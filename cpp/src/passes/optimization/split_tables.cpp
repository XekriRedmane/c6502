#include "passes/optimization/split_tables.h"

#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <utility>

#include "bit_precise.h"
#include "errors.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/var_visit.h"

namespace c6502::passes::split_tables {

namespace tac = ::c6502::tac_ast;

namespace {

void append_code_point(std::string& out, std::uint32_t cp) {
  if (cp < 0x80) {
    out += static_cast<char>(cp);
  } else {
    out += static_cast<char>(0xC0 | (cp >> 6));
    out += static_cast<char>(0x80 | (cp & 0x3F));
  }
}

}  // namespace

std::vector<tac::Type_static_init> plane_init(const std::vector<std::vector<ValueTree>>& planes) {
  std::vector<tac::Type_static_init> init;
  std::string run;
  asdl::Int run_bytes = 0;
  const auto flush = [&] {
    if (run_bytes != 0) {
      init.push_back(tac::StringInit{.str = run, .bytes = run_bytes});
      run.clear();
      run_bytes = 0;
    }
  };
  for (const auto& plane : planes) {
    for (const auto& c : plane) {
      if (c.kind == ValueTree::Kind::kInt) {
        if (c.integer < 0 || c.integer > 0xFF) {
          throw InternalError("plane_init: a cell that isn't a byte");
        }
        append_code_point(run, static_cast<std::uint32_t>(c.integer));
        ++run_bytes;
        continue;
      }
      flush();
      if (c.kind != ValueTree::Kind::kTacInit || !c.tac_init) {
        throw InternalError("plane_init: a cell that is neither a byte nor an initializer");
      }
      init.push_back(*c.tac_init);
    }
  }
  flush();
  return init;
}

std::optional<int> width(const c99_ast::Type_data_type& t) {
  using DK = c99_ast::Kind_data_type;
  switch (c99_ast::kind(t)) {
    case DK::Char:
    case DK::SChar:
    case DK::UChar:
    case DK::Bool:
      return 1;
    case DK::Int:
    case DK::UInt:
    case DK::Short:
    case DK::UShort:
    case DK::Pointer:
      return 2;
    case DK::Long:
    case DK::ULong:
    case DK::Float:
      return 4;
    case DK::LongLong:
    case DK::ULongLong:
    case DK::Double:
      return 8;
    case DK::BitInt:
      return static_cast<int>((std::get<c99_ast::BitInt>(t).width + 7) / 8);
    default:
      return std::nullopt;
  }
}

std::string split_name(const std::string& table) { return table + "@split"; }

std::optional<SplitOf> split_of(const std::string& name, const Symbol& sym) {
  constexpr std::string_view kSuffix = "@split";
  if (name.size() <= kSuffix.size() || !name.ends_with(kSuffix) ||
      !std::holds_alternative<StaticAttr>(sym.attrs)) {
    return std::nullopt;
  }
  const auto* planes = std::get_if<c99_ast::Array>(&sym.type);
  const auto* plane = planes == nullptr ? nullptr : std::get_if<c99_ast::Array>(&*planes->element_type);
  const auto* byte = plane == nullptr ? nullptr : std::get_if<c99_ast::Const>(&*plane->element_type);
  if (byte == nullptr || !std::holds_alternative<c99_ast::UChar>(*byte->referenced_type)) {
    return std::nullopt;
  }
  return SplitOf{.table = name.substr(0, name.size() - kSuffix.size()),
                 .width = static_cast<int>(planes->size),
                 .count = plane->size};
}

}  // namespace c6502::passes::split_tables

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using Instrs = std::vector<ir::Type_instruction>;

// A table the pass may split. A table with external linkage (`global`)
// keeps its layout for the other units, and its reads go to its copy in
// byte planes. `defined` is set when the unit defines the table, and
// `cells` then holds its bytes.
struct Table {
  int width = 0;
  int count = 0;
  std::vector<ValueTree> cells;
  bool global = false;
  bool defined = true;
};

using Tables = OrderedMap<std::string, Table>;

ValueTree byte_cell(asdl::Int v) {
  ValueTree t;
  t.kind = ValueTree::Kind::kInt;
  t.integer = v;
  return t;
}

ValueTree init_cell(ir::Type_static_init init) {
  ValueTree t;
  t.kind = ValueTree::Kind::kTacInit;
  t.tac_init = std::move(init);
  return t;
}

std::optional<std::vector<ValueTree>> init_cells(const std::vector<ir::Type_static_init>& init) {
  std::vector<ValueTree> out;
  const auto num = [&](asdl::Int v, int n) {
    v &= (asdl::Int(1) << (8 * n)) - 1;
    for (int k = 0; k < n; ++k) {
      out.push_back(byte_cell((v >> (8 * k)) & 0xFF));
    }
  };
  using K = ir::Kind_static_init;
  for (const auto& item : init) {
    switch (ir::kind(item)) {
      case K::CharInit:
        num(std::get<ir::CharInit>(item).value, 1);
        break;
      case K::UCharInit:
        num(std::get<ir::UCharInit>(item).value, 1);
        break;
      case K::IntInit:
        num(std::get<ir::IntInit>(item).value, 2);
        break;
      case K::UIntInit:
        num(std::get<ir::UIntInit>(item).value, 2);
        break;
      case K::LongInit:
        num(std::get<ir::LongInit>(item).value, 4);
        break;
      case K::ULongInit:
        num(std::get<ir::ULongInit>(item).value, 4);
        break;
      case K::LongLongInit:
        num(std::get<ir::LongLongInit>(item).value, 8);
        break;
      case K::ULongLongInit:
        num(std::get<ir::ULongLongInit>(item).value, 8);
        break;
      case K::FloatInit:
        num(std::get<ir::FloatInit>(item).bits, 4);
        break;
      case K::DoubleInit:
        num(std::get<ir::DoubleInit>(item).bits, 8);
        break;
      case K::AddressInit: {
        const auto& a = std::get<ir::AddressInit>(item);
        out.push_back(init_cell(ir::AddressByteInit{.name = a.name, .offset = a.offset, .high = false}));
        out.push_back(init_cell(ir::AddressByteInit{.name = a.name, .offset = a.offset, .high = true}));
        break;
      }
      case K::ZeroInit: {
        const asdl::Int n = std::get<ir::ZeroInit>(item).bytes;
        for (asdl::Int k = 0; k < n; ++k) {
          out.push_back(byte_cell(0));
        }
        break;
      }
      default:
        return std::nullopt;
    }
  }
  return out;
}

// Returns the element width and count of `sym` when it's a table the
// pass may split: a static outside zero page, at no fixed address and of
// no alignment above 1, that is an array of 2 to 256 `const`,
// non-volatile scalars of at least 2 bytes. Splitting an aligned table
// would give its byte planes no alignment, since each plane is a table
// of its own that the linker places with an alignment of 1.
std::optional<std::pair<int, int>> table_shape(const Symbol& sym) {
  const auto* attrs = std::get_if<StaticAttr>(&sym.attrs);
  if (attrs == nullptr || attrs->zeropage || attrs->address || attrs->align > 1) {
    return std::nullopt;
  }
  const auto* arr = std::get_if<c99::Array>(&sym.type);
  if (arr == nullptr || arr->size < 2 || arr->size > 256) {
    return std::nullopt;
  }
  const auto* c = std::get_if<c99::Const>(&*arr->element_type);
  if (c == nullptr) {
    return std::nullopt;
  }
  const c99::Type_data_type& elem = *c->referenced_type;
  if (std::holds_alternative<c99::Volatile>(elem)) {
    return std::nullopt;
  }
  const auto w = split_tables::width(elem);
  if (!w || *w < 2) {
    return std::nullopt;
  }
  return std::pair{*w, static_cast<int>(arr->size)};
}

// Returns the tables the pass may split. A table with internal linkage
// must be defined in the unit, and one with external linkage may be only
// declared. A table the unit defines must have an initializer that
// `init_cells` reads, so that the unit can define its byte planes.
Tables candidates(const ir::Program& prog, const SymbolTable& symbols) {
  Tables out;
  OrderedMap<std::string, const ir::StaticVariable*> defined;
  for (const auto& tl : prog.top_level) {
    if (const auto* sv = std::get_if<ir::StaticVariable>(&tl)) {
      defined.insert_or_assign(sv->name, sv);
    }
  }
  for (const auto& [name, sym] : symbols) {
    const auto* attrs = std::get_if<StaticAttr>(&sym.attrs);
    const auto shape = table_shape(sym);
    if (attrs == nullptr || !shape || name.find('@') != std::string::npos) {
      continue;
    }
    const auto [w, count] = *shape;
    const ir::StaticVariable* const* sv = defined.find(name);
    if (sv == nullptr) {
      if (attrs->is_global) {
        out.insert_or_assign(name,
                             Table{.width = w, .count = count, .global = true, .defined = false});
      }
      continue;
    }
    auto cells = init_cells((*sv)->init);
    if (!cells || static_cast<asdl::Int>(cells->size()) != w * count) {
      continue;
    }
    out.insert_or_assign(name, Table{.width = w,
                                     .count = count,
                                     .cells = std::move(*cells),
                                     .global = (*sv)->is_global});
  }
  return out;
}

struct Read {
  std::string function;
  std::string table;
  std::size_t at = 0;
  ir::Type_val index;
  ir::Type_val dst;
  asdl::Int element = 0;
  std::vector<std::string> chain;
};

using Plans = OrderedMap<std::string, std::optional<std::vector<Read>>>;

std::vector<int> block_starts(const Instrs& instrs) {
  std::vector<int> out;
  out.reserve(instrs.size());
  int block = 0;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto& ins = instrs[k];
    if (std::holds_alternative<ir::Label>(ins) && k != 0) {
      ++block;
    }
    out.push_back(block);
    if (std::holds_alternative<ir::Jump>(ins) || std::holds_alternative<ir::JumpIfTrue>(ins) ||
        std::holds_alternative<ir::JumpIfFalse>(ins) || std::holds_alternative<ir::JumpIfCmp>(ins) ||
        std::holds_alternative<ir::JumpIfMasked>(ins) || std::holds_alternative<ir::Ret>(ins)) {
      ++block;
    }
  }
  return out;
}

bool is_byte(const ir::Type_val& v, const SymbolTable& symbols, bool unsigned_) {
  const auto* var = std::get_if<ir::Var>(&v);
  if (var == nullptr) {
    return false;
  }
  const Symbol* sym = symbols.find(var->name);
  if (sym == nullptr) {
    return false;
  }
  const c99::Type_data_type* t = &sym->type;
  if (std::holds_alternative<c99::Volatile>(*t)) {
    return false;
  }
  if (const auto* c = std::get_if<c99::Const>(t);
      c != nullptr && std::holds_alternative<c99::Volatile>(*c->referenced_type)) {
    return false;
  }
  while (const auto* c = std::get_if<c99::Const>(t)) {
    t = &*c->referenced_type;
  }
  if (std::holds_alternative<c99::Char>(*t) || std::holds_alternative<c99::UChar>(*t) ||
      std::holds_alternative<c99::Bool>(*t)) {
    return true;
  }
  return !unsigned_ && std::holds_alternative<c99::SChar>(*t);
}

std::optional<asdl::Int> const_of(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  return c == nullptr ? std::nullopt : bit_precise::raw_value(c->const_);
}

std::optional<ir::Type_val> scaled_by(const ir::Type_instruction& ins, int width) {
  const auto* b = std::get_if<ir::Binary>(&ins);
  if (b == nullptr) {
    return std::nullopt;
  }
  int shift = -1;
  for (int w = width; w != 0; w >>= 1) {
    ++shift;
  }
  if (std::holds_alternative<ir::LeftShift>(b->op) && const_of(b->src2) == asdl::Int(shift)) {
    return b->src1;
  }
  if (std::holds_alternative<ir::Multiply>(b->op)) {
    if (const_of(b->src2) == asdl::Int(width)) {
      return b->src1;
    }
    if (const_of(b->src1) == asdl::Int(width)) {
      return b->src2;
    }
  }
  return std::nullopt;
}

std::optional<int> dst_width(const ir::Type_val& v, const SymbolTable& symbols) {
  const auto* var = std::get_if<ir::Var>(&v);
  if (var == nullptr) {
    return std::nullopt;
  }
  const Symbol* sym = symbols.find(var->name);
  if (sym == nullptr) {
    return std::nullopt;
  }
  const c99::Type_data_type* t = &sym->type;
  while (const auto* c = std::get_if<c99::Const>(t)) {
    t = &*c->referenced_type;
  }
  return split_tables::width(*t);
}

struct FunctionFacts {
  const Instrs& instrs;
  std::map<std::string, std::vector<std::size_t>, std::less<>> defs;
  std::vector<int> blocks;
  OrderedMap<std::string, std::size_t> uses;
  std::vector<std::vector<std::size_t>> succs;
  std::vector<std::vector<std::size_t>> preds;
  NameSet address_taken;

  explicit FunctionFacts(const Instrs& in)
      : instrs(in), blocks(block_starts(in)), uses(count_uses(in)), succs(in.size()),
        preds(in.size()) {
    std::map<std::string, std::size_t, std::less<>> labels;
    for (std::size_t k = 0; k < in.size(); ++k) {
      for (const auto d : defs_in(in[k])) {
        defs[std::string(d)].push_back(k);
      }
      if (const auto* l = std::get_if<ir::Label>(&in[k])) {
        labels.emplace(l->name, k);
      }
      if (const auto* g = std::get_if<ir::GetAddress>(&in[k])) {
        if (const auto* o = std::get_if<ir::Var>(&g->operand)) {
          address_taken.insert(o->name);
        }
      }
    }
    for (std::size_t k = 0; k < in.size(); ++k) {
      const std::string* target = tac_cfg::jump_target(in[k]);
      const bool falls_through =
          !std::holds_alternative<ir::Ret>(in[k]) && !std::holds_alternative<ir::Jump>(in[k]);
      if (falls_through && k + 1 < in.size()) {
        succs[k].push_back(k + 1);
      }
      if (target != nullptr) {
        const auto it = labels.find(*target);
        if (it == labels.end()) {
          throw InternalError("split_tables: a jump to the missing label " + *target);
        }
        succs[k].push_back(it->second);
      }
      for (const std::size_t s : succs[k]) {
        preds[s].push_back(k);
      }
    }
  }

  std::size_t use_count(const std::string& name) const {
    const std::size_t* n = uses.find(name);
    return n == nullptr ? 0 : *n;
  }

  std::optional<std::size_t> single_def(const ir::Type_val& v) const {
    const auto* var = std::get_if<ir::Var>(&v);
    if (var == nullptr) {
      return std::nullopt;
    }
    const auto it = defs.find(var->name);
    if (it == defs.end() || it->second.size() != 1) {
      return std::nullopt;
    }
    return it->second.front();
  }

  // Returns a flag for each instruction that lies on some path from
  // `from` to `to` that doesn't pass `from` again, which includes `to`
  // only when `to` is in a loop that leaves `from` out. Returns none when
  // a path from the function's start reaches `to` without passing
  // `from`, so that the value `from` defines may not be the one `to`
  // reads.
  std::optional<std::vector<bool>> between(std::size_t from, std::size_t to) const {
    const std::size_t n = instrs.size();
    if (to == 0 && from != 0) {
      return std::nullopt;
    }
    const auto walk = [&](std::size_t start, const std::vector<std::vector<std::size_t>>& edges,
                          std::vector<bool>& seen) {
      std::vector<std::size_t> work;
      for (const std::size_t e : edges[start]) {
        if (e != from && !seen[e]) {
          seen[e] = true;
          work.push_back(e);
        }
      }
      while (!work.empty()) {
        const std::size_t k = work.back();
        work.pop_back();
        for (const std::size_t e : edges[k]) {
          if (e != from && !seen[e]) {
            seen[e] = true;
            work.push_back(e);
          }
        }
      }
    };
    std::vector<bool> forward(n);
    std::vector<bool> backward(n);
    walk(from, succs, forward);
    walk(to, preds, backward);
    if (from != 0 && backward[0]) {
      return std::nullopt;
    }
    std::vector<bool> out(n);
    for (std::size_t k = 0; k < n; ++k) {
      out[k] = forward[k] && backward[k];
    }
    return out;
  }

  // Returns whether `v` is an automatic variable whose address isn't
  // taken, which nothing but its own definitions can change.
  bool is_private(const ir::Type_val& v, const SymbolTable& symbols) const {
    const auto* var = std::get_if<ir::Var>(&v);
    if (var == nullptr) {
      return false;
    }
    const Symbol* sym = symbols.find(var->name);
    return sym != nullptr && std::holds_alternative<LocalAttr>(sym->attrs) &&
           !address_taken.contains(var->name);
  }
};

// Returns whether `var` holds the same value at `end` as at `start`, on
// every path between them, and whether `start` comes before `end` on
// every path from the function's start.
bool unchanged(const FunctionFacts& f, std::size_t start, std::size_t end, const std::string& var,
               const SymbolTable& symbols) {
  const auto region = f.between(start, end);
  if (!region) {
    return false;
  }
  const Symbol* sym = symbols.find(var);
  const bool automatic = sym != nullptr && !std::holds_alternative<StaticAttr>(sym->attrs) &&
                         !f.address_taken.contains(var);
  const Instrs& instrs = f.instrs;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (!(*region)[k]) {
      continue;
    }
    const auto& ins = instrs[k];
    for (const auto d : defs_in(ins)) {
      if (d == var) {
        return false;
      }
    }
    if (automatic) {
      continue;
    }
    if (std::holds_alternative<ir::FunctionCall>(ins) ||
        std::holds_alternative<ir::IndirectCall>(ins) || std::holds_alternative<ir::Store>(ins) ||
        std::holds_alternative<ir::IndexedStore>(ins) ||
        std::holds_alternative<ir::IndexedSymbolStore>(ins) ||
        std::holds_alternative<ir::IndirectIndexedStore>(ins)) {
      return false;
    }
  }
  return true;
}

const std::string& var_name(const ir::Type_val& v) { return std::get<ir::Var>(v).name; }

std::optional<Read> indexed_read(const ir::Function& fn, const FunctionFacts& f, std::size_t k,
                                 const ir::IndexedLoad& ins, const Table& table,
                                 const SymbolTable& symbols) {
  const int width = table.width;
  if (ins.is_volatile || ins.plane != 0 || ins.offset % width != 0) {
    return std::nullopt;
  }
  if (dst_width(ins.dst, symbols) != width) {
    return std::nullopt;
  }
  const asdl::Int element = ins.offset / width;
  if (const auto c = const_of(ins.index)) {
    if (*c % width != 0) {
      return std::nullopt;
    }
    return Read{.function = fn.name,
                .table = ins.name,
                .at = k,
                .index = ir::Constant{.const_ = ir::ConstUChar{.value = 0}},
                .dst = ins.dst,
                .element = element + *c / width,
                .chain = {}};
  }
  const auto s = f.single_def(ins.index);
  if (!s || !f.is_private(ins.index, symbols)) {
    return std::nullopt;
  }
  const auto i = scaled_by(f.instrs[*s], width);
  if (!i || !is_byte(*i, symbols, false)) {
    return std::nullopt;
  }
  if (!unchanged(f, *s, k, var_name(*i), symbols)) {
    return std::nullopt;
  }
  return Read{.function = fn.name,
              .table = ins.name,
              .at = k,
              .index = *i,
              .dst = ins.dst,
              .element = element,
              .chain = {var_name(ins.index)}};
}

std::optional<Read> load_read(const ir::Function& fn, const FunctionFacts& f, std::size_t k,
                              const ir::Load& ins, const Tables& tables,
                              const SymbolTable& symbols) {
  if (ins.is_volatile || !std::holds_alternative<ir::Var>(ins.src_ptr)) {
    return std::nullopt;
  }
  if (f.use_count(var_name(ins.src_ptr)) != 1) {
    return std::nullopt;
  }
  // The address may be computed in another block that every path to
  // the load passes, such as the preheader of a loop whose body reads an
  // element the loop doesn't change. Each intermediate is private and
  // defined once, so it holds the same value at the load, and
  // `unchanged` checks the byte the extend reads.
  const auto p = f.single_def(ins.src_ptr);
  if (!p || !f.between(*p, k) || !f.is_private(ins.src_ptr, symbols)) {
    return std::nullopt;
  }
  const auto* add = std::get_if<ir::Binary>(&f.instrs[*p]);
  if (add == nullptr || !std::holds_alternative<ir::Add>(add->op)) {
    return std::nullopt;
  }
  const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
      {&add->src1, &add->src2}, {&add->src2, &add->src1}};
  for (const auto& [a_val, s_val] : orders) {
    const auto a = f.single_def(*a_val);
    if (!a || !f.is_private(*a_val, symbols) || !f.between(*a, k)) {
      continue;
    }
    const auto* get = std::get_if<ir::GetAddress>(&f.instrs[*a]);
    if (get == nullptr) {
      continue;
    }
    const auto* operand = std::get_if<ir::Var>(&get->operand);
    if (operand == nullptr || !tables.contains(operand->name)) {
      continue;
    }
    const std::string& name = operand->name;
    const int width = tables.at(name).width;
    if (dst_width(ins.dst, symbols) != width) {
      return std::nullopt;
    }
    // The extend may be in another block, such as the header of a loop
    // whose body reads the table, since `unchanged` checks that every
    // path to the load passes it and that no path from it to the load
    // writes the byte it extends.
    const auto s = f.single_def(*s_val);
    if (!s || !f.between(*s, *p) || !f.is_private(*s_val, symbols)) {
      return std::nullopt;
    }
    const auto z_val = scaled_by(f.instrs[*s], width);
    const auto z = z_val ? f.single_def(*z_val) : std::nullopt;
    if (!z || !f.is_private(*z_val, symbols)) {
      return std::nullopt;
    }
    const auto* ext = std::get_if<ir::ZeroExtend>(&f.instrs[*z]);
    if (ext == nullptr) {
      return std::nullopt;
    }
    if (!is_byte(ext->src, symbols, true)) {
      return std::nullopt;
    }
    if (!f.between(*z, *s) || !unchanged(f, *z, k, var_name(ext->src), symbols)) {
      return std::nullopt;
    }
    return Read{.function = fn.name,
                .table = name,
                .at = k,
                .index = ext->src,
                .dst = ins.dst,
                .element = 0,
                .chain = {var_name(*a_val), var_name(ins.src_ptr), var_name(*s_val),
                          var_name(*z_val)}};
  }
  return std::nullopt;
}

void find_reads(const ir::Function& fn, const Tables& tables, const SymbolTable& symbols,
                Plans& plans) {
  const Instrs& instrs = fn.instructions;
  const FunctionFacts f(instrs);
  const auto disqualify = [&](const std::string& name) { plans.find(name)->reset(); };
  const auto add = [&](Read read) {
    auto& plan = *plans.find(read.table);
    if (plan) {
      plan->push_back(std::move(read));
    }
  };
  std::map<std::string, std::size_t, std::less<>> covered;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (const auto* ins = std::get_if<ir::IndexedLoad>(&instrs[k])) {
      const Table* table = tables.find(ins->name);
      if (table == nullptr) {
        continue;
      }
      auto read = indexed_read(fn, f, k, *ins, *table, symbols);
      if (!read) {
        disqualify(ins->name);
      } else {
        add(std::move(*read));
      }
      continue;
    }
    if (const auto* ins = std::get_if<ir::Load>(&instrs[k])) {
      auto read = load_read(fn, f, k, *ins, tables, symbols);
      if (read) {
        ++covered[read->chain.front()];
        add(std::move(*read));
      }
    }
  }
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto& ins = instrs[k];
    if (const auto* g = std::get_if<ir::GetAddress>(&ins)) {
      const auto* operand = std::get_if<ir::Var>(&g->operand);
      if (operand != nullptr && tables.contains(operand->name)) {
        const auto* d = std::get_if<ir::Var>(&g->dst);
        bool ok = false;
        if (d != nullptr && f.single_def(g->dst) == k) {
          const auto it = covered.find(d->name);
          const std::size_t n = it == covered.end() ? 0 : it->second;
          ok = n == f.use_count(d->name) && f.use_count(d->name) > 0;
        }
        if (!ok) {
          disqualify(operand->name);
        }
        continue;
      }
    }
    if (std::holds_alternative<ir::IndexedLoad>(ins)) {
      continue;
    }
    for (const auto u : uses_in(ins)) {
      if (tables.contains(std::string(u))) {
        disqualify(std::string(u));
      }
    }
    for (const auto d : defs_in(ins)) {
      if (tables.contains(std::string(d))) {
        disqualify(std::string(d));
      }
    }
    if (const auto* st = std::get_if<ir::IndexedSymbolStore>(&ins);
        st != nullptr && tables.contains(st->name)) {
      disqualify(st->name);
    }
  }
}

ir::Function rewrite_function(ir::Function fn, const std::vector<const Read*>& reads,
                              const Tables& tables) {
  Instrs instrs = std::move(fn.instructions);
  std::set<std::string, std::less<>> chain_names;
  for (const Read* r : reads) {
    const Table& table = tables.at(r->table);
    ir::Type_val index = r->index;
    asdl::Int offset = r->element;
    if (std::holds_alternative<ir::Constant>(index)) {
      index = ir::Constant{.const_ = ir::ConstUChar{.value = offset}};
      offset = 0;
    }
    instrs[r->at] = ir::IndexedLoad{.name = table.global ? split_tables::split_name(r->table)
                                                         : r->table,
                                    .index = std::move(index),
                                    .dst = r->dst,
                                    .is_volatile = false,
                                    .offset = offset,
                                    .plane = table.count};
    chain_names.insert(r->chain.begin(), r->chain.end());
  }
  while (true) {
    const auto uses = count_uses(instrs);
    Instrs keep;
    keep.reserve(instrs.size());
    for (auto& ins : instrs) {
      bool dead = false;
      for (const auto d : defs_in(ins)) {
        if (!chain_names.contains(d)) {
          continue;
        }
        const std::size_t* n = uses.find(std::string(d));
        if (n == nullptr || *n == 0) {
          dead = true;
          break;
        }
      }
      if (!dead) {
        keep.push_back(std::move(ins));
      }
    }
    const bool same = keep.size() == instrs.size();
    instrs = std::move(keep);
    if (same) {
      break;
    }
  }
  fn.instructions = std::move(instrs);
  return fn;
}

// Returns the type of a table's copy in byte planes,
// `const unsigned char[width][count]`, one row per plane.
c99::Type_data_type split_type(const Table& table) {
  c99::Type_data_type plane = c99::Array{
      .element_type = c99::Const{.referenced_type = c99::UChar{}}, .size = table.count};
  return c99::Array{.element_type = std::move(plane), .size = table.width};
}

}  // namespace

ir::Program apply_split_tables(ir::Program prog, SymbolTable* symbols) {
  if (symbols == nullptr) {
    return prog;
  }
  const Tables tables = candidates(prog, *symbols);
  if (tables.empty()) {
    return prog;
  }
  Plans plans;
  for (const auto& [name, _] : tables) {
    plans.insert_or_assign(name, std::vector<Read>{});
  }
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = std::get_if<ir::Function>(&tl)) {
      find_reads(*fn, tables, *symbols, plans);
    } else if (const auto* sv = std::get_if<ir::StaticVariable>(&tl)) {
      for (const auto& item : sv->init) {
        const std::string* name = nullptr;
        if (const auto* a = std::get_if<ir::AddressInit>(&item)) {
          name = &a->name;
        } else if (const auto* b = std::get_if<ir::AddressByteInit>(&item)) {
          name = &b->name;
        }
        if (name != nullptr) {
          if (auto* plan = plans.find(*name)) {
            plan->reset();
          }
        }
      }
    }
  }
  NameSet chosen;
  for (const auto& [name, reads] : plans) {
    if (reads && !reads->empty()) {
      chosen.insert(name);
    }
  }
  if (chosen.empty()) {
    return prog;
  }
  for (auto& tl : prog.top_level) {
    if (auto* fn = std::get_if<ir::Function>(&tl)) {
      std::vector<const Read*> reads;
      for (const auto& name : chosen) {
        for (const auto& r : **plans.find(name)) {
          if (r.function == fn->name) {
            reads.push_back(&r);
          }
        }
      }
      if (!reads.empty()) {
        *fn = rewrite_function(std::move(*fn), reads, tables);
      }
    } else if (auto* sv = std::get_if<ir::StaticVariable>(&tl); sv != nullptr && chosen.contains(sv->name)) {
      const Table& table = tables.at(sv->name);
      std::vector<std::vector<ValueTree>> planes(static_cast<std::size_t>(table.width));
      for (int k = 0; k < table.width; ++k) {
        for (int e = 0; e < table.count; ++e) {
          planes[static_cast<std::size_t>(k)].push_back(
              table.cells[static_cast<std::size_t>(e * table.width + k)]);
        }
      }
      sv->init = split_tables::plane_init(planes);
      ValueTree values;
      values.kind = ValueTree::Kind::kTuple;
      for (auto& plane : planes) {
        for (auto& c : plane) {
          values.items.push_back(std::move(c));
        }
      }
      const Symbol& old = symbols->at(sv->name);
      StaticAttr attrs;
      attrs.initial_value = Initial{.value = values};
      attrs.is_global = table.global;
      attrs.section = std::get<StaticAttr>(old.attrs).section;
      if (table.global) {
        // Every reference to the table in the unit is a read that now
        // goes to the copy, so the unit defines only the copy. The linker
        // makes the table from the copy when another unit names the table.
        sv->name = split_tables::split_name(sv->name);
        symbols->insert_or_assign(sv->name, Symbol{.type = split_type(table), .attrs = attrs});
        continue;
      }
      sv->is_global = false;
      Symbol sym{.type = c99::Array{.element_type = c99::Const{.referenced_type = c99::UChar{}},
                                    .size = static_cast<asdl::Int>(values.items.size())},
                 .attrs = std::move(attrs)};
      symbols->insert_or_assign(sv->name, std::move(sym));
    }
  }
  for (const auto& name : chosen) {
    const Table& table = tables.at(name);
    if (!table.defined) {
      symbols->insert_or_assign(
          split_tables::split_name(name),
          Symbol{.type = split_type(table),
                 .attrs = StaticAttr{.initial_value = NoInitializer{}, .is_global = true}});
    }
  }
  return prog;
}

}  // namespace c6502::passes
