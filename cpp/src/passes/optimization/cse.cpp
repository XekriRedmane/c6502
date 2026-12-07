#include "passes/optimization/cse.h"

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/split_tables.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using framework::PassContext;
using tac_cfg::Cfg;
using K = ir::Kind_instruction;
using BK = ir::Kind_binary_operator;
using Table = std::map<std::string, std::string, std::less<>>;

// A value that reads memory, by a load or by a computation from a
// static. `objects` are the named objects it reads, and
// `through_pointer` is set when it reads through a pointer or at a
// constant address, which any write may change. `past_write` is set
// once a write to another object has left it in the table.
struct LoadEntry {
  std::string name;
  std::vector<std::string> objects;
  bool through_pointer = false;
  bool past_write = false;
};
using LoadTable = std::map<std::string, LoadEntry, std::less<>>;

constexpr char kSep = '\x1f';

const ir::Type_val* dst_field(const ir::Type_instruction& instr) {
  switch (ir::kind(instr)) {
    case K::SignExtend:
      return &std::get<ir::SignExtend>(instr).dst;
    case K::ZeroExtend:
      return &std::get<ir::ZeroExtend>(instr).dst;
    case K::Truncate:
      return &std::get<ir::Truncate>(instr).dst;
    case K::IntToFloat:
      return &std::get<ir::IntToFloat>(instr).dst;
    case K::IntToDouble:
      return &std::get<ir::IntToDouble>(instr).dst;
    case K::FloatToInt:
      return &std::get<ir::FloatToInt>(instr).dst;
    case K::DoubleToInt:
      return &std::get<ir::DoubleToInt>(instr).dst;
    case K::FloatToDouble:
      return &std::get<ir::FloatToDouble>(instr).dst;
    case K::DoubleToFloat:
      return &std::get<ir::DoubleToFloat>(instr).dst;
    case K::GetAddress:
      return &std::get<ir::GetAddress>(instr).dst;
    case K::Load:
      return &std::get<ir::Load>(instr).dst;
    case K::IndexedLoad:
      return &std::get<ir::IndexedLoad>(instr).dst;
    case K::IndexedConstLoad:
      return &std::get<ir::IndexedConstLoad>(instr).dst;
    case K::IndirectIndexedLoad:
      return &std::get<ir::IndirectIndexedLoad>(instr).dst;
    case K::Unary:
      return &std::get<ir::Unary>(instr).dst;
    case K::Binary:
      return &std::get<ir::Binary>(instr).dst;
    case K::Copy:
      return &std::get<ir::Copy>(instr).dst;
    case K::Phi:
      return &std::get<ir::Phi>(instr).dst;
    case K::FunctionCall: {
      const auto& d = std::get<ir::FunctionCall>(instr).dst;
      return d ? &*d : nullptr;
    }
    case K::IndirectCall: {
      const auto& d = std::get<ir::IndirectCall>(instr).dst;
      return d ? &*d : nullptr;
    }
    default:
      return nullptr;
  }
}

bool is_volatile(const ir::Type_instruction& instr) {
  switch (ir::kind(instr)) {
    case K::Load:
      return std::get<ir::Load>(instr).is_volatile;
    case K::Store:
      return std::get<ir::Store>(instr).is_volatile;
    case K::IndexedLoad:
      return std::get<ir::IndexedLoad>(instr).is_volatile;
    case K::IndexedStore:
      return std::get<ir::IndexedStore>(instr).is_volatile;
    case K::IndexedSymbolStore:
      return std::get<ir::IndexedSymbolStore>(instr).is_volatile;
    case K::IndexedConstLoad:
      return std::get<ir::IndexedConstLoad>(instr).is_volatile;
    case K::IndirectIndexedLoad:
      return std::get<ir::IndirectIndexedLoad>(instr).is_volatile;
    case K::IndirectIndexedStore:
      return std::get<ir::IndirectIndexedStore>(instr).is_volatile;
    default:
      return false;
  }
}

bool is_commutative(BK op) {
  switch (op) {
    case BK::Add:
    case BK::Multiply:
    case BK::BitwiseAnd:
    case BK::BitwiseOr:
    case BK::BitwiseXor:
    case BK::Equal:
    case BK::NotEqual:
      return true;
    default:
      return false;
  }
}

class Keys {
 public:
  Keys(const NameSet& ssa, const SymbolTable& symbols, const ir::Function& fn)
      : ssa_(ssa), symbols_(symbols) {
    for (const auto& instr : fn.instructions) {
      if (const ir::Type_val* d = dst_field(instr)) {
        if (const auto* v = std::get_if<ir::Var>(d); v != nullptr && ssa_.contains(v->name)) {
          defs_.insert_or_assign(v->name, &instr);
        }
      }
      const auto* ga = std::get_if<ir::GetAddress>(&instr);
      const auto* obj = ga != nullptr ? std::get_if<ir::Var>(&ga->operand) : nullptr;
      const auto* dst = ga != nullptr ? std::get_if<ir::Var>(&ga->dst) : nullptr;
      if (obj == nullptr || dst == nullptr || !ssa_.contains(dst->name)) {
        continue;
      }
      const Symbol* sym = symbols_.find(obj->name);
      if (sym != nullptr && (std::holds_alternative<StaticAttr>(sym->attrs) ||
                             std::holds_alternative<FunAttr>(sym->attrs))) {
        address_of_.insert_or_assign(dst->name, "&" + obj->name);
      }
    }
  }

  // Returns the key of `v`, or none for a name that isn't an SSA value.
  // An SSA value that holds the address of a static object or a
  // function is keyed by the object's name, since the address is the
  // same wherever it's taken. The `GetAddress(T)` of the read `T[a]`
  // and the one of a later store to `T[a]` then give `&T + a` one key.
  // The `GetAddress`es themselves aren't merged, since a link-time
  // address costs nothing to name again and a merged one would be held
  // in a register or zero page.
  // A static that isn't volatile is keyed by its name too, when `reads`
  // is given, and the name is added to `reads`, since the value is then
  // the same only until a write that may reach the static.
  std::optional<std::string> operand(const ir::Type_val& v,
                                     std::vector<std::string>* reads = nullptr) const {
    if (const auto* var = std::get_if<ir::Var>(&v)) {
      if (const auto it = address_of_.find(var->name); it != address_of_.end()) {
        return it->second;
      }
      if (!ssa_.contains(var->name)) {
        if (reads == nullptr || !plain_static(var->name)) {
          return std::nullopt;
        }
        reads->push_back(var->name);
        return "@" + var->name;
      }
      if (const auto it = same_.find(var->name); it != same_.end()) {
        return asdl::dump(ir::Var{.name = it->second});
      }
    }
    return asdl::dump(v);
  }

  // Returns whether a repeat of `instr` is left in place to read memory
  // again, which costs no more than keeping the first result in a slot.
  // That is the case for a conversion of a static, such as
  // `ZeroExtend(PY)`, and for a load that the table kept across a write
  // (`past_write`). The caller records the repeat with `same`, so that
  // the work computed from it, such as `PY * 11`, still matches the
  // first.
  bool rereads(const ir::Type_instruction& instr, bool past_write) const {
    switch (ir::kind(instr)) {
      case K::Load:
      case K::IndexedLoad:
      case K::IndexedConstLoad:
      case K::IndirectIndexedLoad:
        return past_write;
      default:
        break;
    }
    const ir::Type_val* src = nullptr;
    if (const auto* z = std::get_if<ir::ZeroExtend>(&instr)) {
      src = &z->src;
    } else if (const auto* s = std::get_if<ir::SignExtend>(&instr)) {
      src = &s->src;
    } else if (const auto* t = std::get_if<ir::Truncate>(&instr)) {
      src = &t->src;
    } else {
      return false;
    }
    const auto* var = std::get_if<ir::Var>(src);
    return var != nullptr && !ssa_.contains(var->name);
  }

  // Records that the SSA value `name` equals the SSA value `first`.
  void same(const std::string& name, const std::string& first) {
    const auto it = same_.find(first);
    same_.insert_or_assign(name, it != same_.end() ? it->second : first);
  }

  // Returns the static object or function that the pointer `v` points
  // into, when `v` is its address plus or minus integers and every value
  // on the way is a pointer. C keeps such a pointer inside the object or
  // one past its end (C99 §6.5.6p8). Returns none otherwise.
  std::optional<std::string> pointee_object(const ir::Type_val& v, int depth = 0) const {
    const auto* var = std::get_if<ir::Var>(&v);
    if (var == nullptr) {
      return std::nullopt;
    }
    if (const auto it = address_of_.find(var->name); it != address_of_.end()) {
      return it->second.substr(1);
    }
    const auto def = defs_.find(var->name);
    if (depth > 8 || def == defs_.end() || !pointer_type(var->name)) {
      return std::nullopt;
    }
    if (const auto* c = std::get_if<ir::Copy>(def->second)) {
      return pointee_object(c->src, depth + 1);
    }
    const auto* b = std::get_if<ir::Binary>(def->second);
    if (b == nullptr) {
      return std::nullopt;
    }
    const BK op = ir::kind(b->op);
    if (op != BK::Add && op != BK::Subtract) {
      return std::nullopt;
    }
    const auto left = pointee_object(b->src1, depth + 1);
    const auto right = pointee_object(b->src2, depth + 1);
    if (left && !right && !pointer_val(b->src2)) {
      return left;
    }
    if (op == BK::Add && right && !left && !pointer_val(b->src1)) {
      return right;
    }
    return std::nullopt;
  }

  bool pointer_val(const ir::Type_val& v) const {
    const auto* var = std::get_if<ir::Var>(&v);
    return var != nullptr && pointer_type(var->name);
  }

  bool pointer_type(std::string_view name) const {
    const Symbol* sym = symbols_.find(name);
    if (sym == nullptr) {
      return false;
    }
    const c99::Type_data_type* p = &sym->type;
    while (const auto* c = std::get_if<c99::Const>(p)) {
      p = &*c->referenced_type;
    }
    return std::holds_alternative<c99::Pointer>(*p);
  }

  // Returns whether `name` is a static whose type isn't volatile.
  bool plain_static(std::string_view name) const {
    const Symbol* sym = symbols_.find(name);
    return sym != nullptr && std::holds_alternative<StaticAttr>(sym->attrs) && !volatile_type(sym->type);
  }

  static bool volatile_type(const c99::Type_data_type& t) {
    const c99::Type_data_type* p = &t;
    for (;;) {
      if (std::holds_alternative<c99::Volatile>(*p)) {
        return true;
      }
      const auto* c = std::get_if<c99::Const>(p);
      if (c == nullptr) {
        return false;
      }
      p = &*c->referenced_type;
    }
  }

  // Returns whether a write to the object `a` may change a byte of the
  // object `b`. Two different objects declared without a fixed address
  // don't overlap (C99 §6.2.4). Two objects at fixed addresses overlap
  // when their bytes do, or when the size of either is unknown. One at a
  // fixed address may sit on any object the linker places or on a local.
  bool may_overlap(std::string_view a, std::string_view b) const {
    if (a == b) {
      return true;
    }
    const auto pa = placement(a);
    const auto pb = placement(b);
    if (!pa || !pb) {
      return true;
    }
    if (!pa->start && !pb->start) {
      return false;
    }
    if (pa->start && pb->start && pa->size && pb->size) {
      return *pa->start < *pb->start + *pb->size && *pb->start < *pa->start + *pa->size;
    }
    return true;
  }

  // Returns whether `v` is a constant or the address of a static object
  // or a function.
  bool link_time(const ir::Type_val& v) const {
    const auto* var = std::get_if<ir::Var>(&v);
    return var == nullptr || address_of_.contains(var->name);
  }

  const std::string& type(const std::string& name) {
    const auto it = types_.find(name);
    if (it != types_.end()) {
      return it->second;
    }
    const Symbol* sym = symbols_.find(name);
    return types_.emplace(name, sym != nullptr ? asdl::dump(sym->type) : std::string("-")).first->second;
  }

  // A computation's key. A `kLoad` reads the named objects in `objects`,
  // and may read any memory when `through_pointer` is set.
  enum Kind { kPure, kLoad };
  struct Key {
    Kind kind;
    std::string text;
    std::vector<std::string> objects;
    bool through_pointer = false;
  };
  std::optional<Key> of(const ir::Type_instruction& instr) {
    const ir::Type_val* dst = dst_field(instr);
    const auto* dst_var = dst != nullptr ? std::get_if<ir::Var>(dst) : nullptr;
    if (dst_var == nullptr || !ssa_.contains(dst_var->name)) {
      return std::nullopt;
    }
    std::vector<std::string> reads;
    const auto computed = [&](std::string text) {
      const Kind kind = reads.empty() ? kPure : kLoad;
      return Key{kind, std::move(text), std::move(reads)};
    };
    std::string key = std::to_string(static_cast<int>(ir::kind(instr)));
    key += kSep;
    const auto add = [&](const std::string& part) {
      key += part;
      key += kSep;
    };
    switch (ir::kind(instr)) {
      case K::Binary: {
        const auto& b = std::get<ir::Binary>(instr);
        std::optional<std::string> a = operand(b.src1, &reads);
        std::optional<std::string> c = operand(b.src2, &reads);
        if (!a || !c) {
          return std::nullopt;
        }
        // Each use names a link-time sum such as `&player + 22` as
        // `player+22` at no cost, and a merged one would be held in zero
        // page and read through `(zp),Y`.
        if (link_time(b.src1) && link_time(b.src2)) {
          return std::nullopt;
        }
        // An access through a static pointer plus an offset, such as
        // `p + 6`, goes through `(p),Y`, and a merged sum would be held in
        // a slot.
        if (!reads.empty() && pointer_type(dst_var->name)) {
          return std::nullopt;
        }
        const BK op = ir::kind(b.op);
        if (is_commutative(op) && *c < *a) {
          std::swap(a, c);
        }
        if (op == BK::LeftShift || op == BK::RightShift) {
          if (const auto* k = std::get_if<ir::Constant>(&b.src2)) {
            if (const auto value = bit_precise::raw_value(k->const_)) {
              c = "count:" + asdl::int_to_string(*value);
            }
          }
        }
        add(std::to_string(static_cast<int>(op)));
        add(*a);
        add(*c);
        add(type(dst_var->name));
        return computed(std::move(key));
      }
      case K::Copy: {
        // A Copy from an SSA value to a different C type is matched, since
        // copy propagation keeps one that changes signedness, and each
        // subscript `T[i]` with a `uint16_t i` converts `i` to `int` in a
        // Copy of its own. A Copy of a constant or of an address isn't
        // matched, since copy propagation would then forward the earlier
        // name in place of the value.
        const auto* src = std::get_if<ir::Var>(&std::get<ir::Copy>(instr).src);
        if (src == nullptr || !ssa_.contains(src->name) || address_of_.contains(src->name) ||
            type(src->name) == type(dst_var->name)) {
          return std::nullopt;
        }
        add(asdl::dump(*src));
        add(type(dst_var->name));
        return computed(std::move(key));
      }
      case K::Unary:
      case K::ZeroExtend:
      case K::SignExtend:
      case K::Truncate: {
        const ir::Type_val* src = nullptr;
        std::string op = "None";
        if (const auto* u = std::get_if<ir::Unary>(&instr)) {
          src = &u->src;
          op = std::to_string(static_cast<int>(ir::kind(u->op)));
        } else if (const auto* z = std::get_if<ir::ZeroExtend>(&instr)) {
          src = &z->src;
        } else if (const auto* s = std::get_if<ir::SignExtend>(&instr)) {
          src = &s->src;
        } else {
          src = &std::get<ir::Truncate>(instr).src;
        }
        const std::optional<std::string> s = operand(*src, &reads);
        if (!s) {
          return std::nullopt;
        }
        add(op);
        add(*s);
        add(type(dst_var->name));
        return computed(std::move(key));
      }
      case K::Load:
      case K::IndexedLoad:
      case K::IndexedConstLoad:
      case K::IndirectIndexedLoad: {
        if (is_volatile(instr)) {
          return std::nullopt;
        }
        std::vector<std::optional<std::string>> ops;
        bool through_pointer = true;
        const auto pointee = [&](const ir::Type_val& ptr) {
          if (auto o = pointee_object(ptr)) {
            reads.push_back(std::move(*o));
            through_pointer = false;
          }
        };
        if (const auto* l = std::get_if<ir::Load>(&instr)) {
          ops = {operand(l->src_ptr)};
          pointee(l->src_ptr);
        } else if (const auto* il = std::get_if<ir::IndexedLoad>(&instr)) {
          ops = {asdl::dump(ir::Var{.name = il->name}), operand(il->index), asdl::int_to_string(il->offset),
                 asdl::int_to_string(il->plane)};
          reads.push_back(il->name);
          through_pointer = false;
        } else if (const auto* cl = std::get_if<ir::IndexedConstLoad>(&instr)) {
          ops = {asdl::int_to_string(cl->address), operand(cl->index)};
        } else {
          const auto& l2 = std::get<ir::IndirectIndexedLoad>(instr);
          ops = {operand(l2.ptr), operand(l2.index)};
          pointee(l2.ptr);
        }
        for (const auto& o : ops) {
          if (!o) {
            return std::nullopt;
          }
          add(*o);
        }
        add(type(dst_var->name));
        return Key{kLoad, std::move(key), std::move(reads), through_pointer};
      }
      default:
        return std::nullopt;
    }
  }

  // Drops from `loads` each value that `instr` may change. A write to one
  // named object drops the values read through a pointer and those that
  // read an object it may overlap, and marks the rest `past_write`. Any
  // other write to memory, such as a store through a pointer that
  // `pointee_object` can't place, a call, or a volatile access, drops
  // every value.
  void kill(const ir::Type_instruction& instr, LoadTable& loads) const {
    const std::optional<std::string> object = written_object(instr);
    if (!object) {
      if (writes_memory(instr)) {
        loads.clear();
      }
      return;
    }
    std::erase_if(loads, [&](auto& entry) {
      LoadEntry& e = entry.second;
      if (e.through_pointer) {
        return true;
      }
      for (const auto& o : e.objects) {
        if (may_overlap(*object, o)) {
          return true;
        }
      }
      e.past_write = true;
      return false;
    });
  }

  // Returns the one object that `instr` writes, when it writes a single
  // named object that isn't volatile. That object is the destination of
  // a computation that isn't an SSA value, the array of an
  // `IndexedSymbolStore`, or the `pointee_object` of a store's pointer.
  std::optional<std::string> written_object(const ir::Type_instruction& instr) const {
    std::string name;
    if (const auto* s = std::get_if<ir::IndexedSymbolStore>(&instr)) {
      if (s->is_volatile) {
        return std::nullopt;
      }
      name = s->name;
    } else if (const auto* st = std::get_if<ir::Store>(&instr)) {
      auto o = st->is_volatile ? std::nullopt : pointee_object(st->dst_ptr);
      if (!o) {
        return std::nullopt;
      }
      name = std::move(*o);
    } else if (const auto* ist = std::get_if<ir::IndirectIndexedStore>(&instr)) {
      auto o = ist->is_volatile ? std::nullopt : pointee_object(ist->ptr);
      if (!o) {
        return std::nullopt;
      }
      name = std::move(*o);
    } else {
      if (!computes(instr) || is_volatile(instr)) {
        return std::nullopt;
      }
      const ir::Type_val* dst = dst_field(instr);
      const auto* var = dst != nullptr ? std::get_if<ir::Var>(dst) : nullptr;
      if (var == nullptr || ssa_.contains(var->name)) {
        return std::nullopt;
      }
      name = var->name;
    }
    const Symbol* sym = symbols_.find(name);
    if (sym == nullptr || volatile_type(sym->type)) {
      return std::nullopt;
    }
    return name;
  }

  bool writes_memory(const ir::Type_instruction& instr) const {
    if (!computes(instr) || is_volatile(instr)) {
      return true;
    }
    const ir::Type_val* dst = dst_field(instr);
    const auto* var = dst != nullptr ? std::get_if<ir::Var>(dst) : nullptr;
    return var != nullptr && !ssa_.contains(var->name);
  }

  // Returns whether `instr` writes nothing in memory but its destination.
  static bool computes(const ir::Type_instruction& instr) {
    switch (ir::kind(instr)) {
      case K::Binary:
      case K::Unary:
      case K::ZeroExtend:
      case K::SignExtend:
      case K::Truncate:
      case K::Load:
      case K::IndexedLoad:
      case K::IndexedConstLoad:
      case K::IndirectIndexedLoad:
      case K::Copy:
      case K::GetAddress:
      case K::Label:
      case K::Phi:
      case K::Jump:
      case K::JumpIfTrue:
      case K::JumpIfFalse:
      case K::JumpIfCmp:
      case K::JumpIfMasked:
      case K::Ret:
        return true;
      default:
        return false;
    }
  }

 private:
  struct Placement {
    std::optional<asdl::Int> start;
    std::optional<asdl::Int> size;
  };

  // Returns the fixed address and size of a static declared at one, and
  // no start for a local or a static the linker places. Returns none for
  // a name that isn't an object.
  std::optional<Placement> placement(std::string_view name) const {
    const Symbol* sym = symbols_.find(name);
    if (sym == nullptr) {
      return std::nullopt;
    }
    if (std::holds_alternative<LocalAttr>(sym->attrs)) {
      return Placement{};
    }
    const auto* attr = std::get_if<StaticAttr>(&sym->attrs);
    if (attr == nullptr) {
      return std::nullopt;
    }
    Placement out;
    out.start = attr->address ? attr->address : attr->zp_address;
    if (out.start) {
      out.size = object_bytes(sym->type);
    }
    return out;
  }

  // Returns the size of `t` when it's a scalar or an array of scalars.
  static std::optional<asdl::Int> object_bytes(const c99::Type_data_type& t) {
    const c99::Type_data_type* p = &t;
    for (;;) {
      if (const auto* c = std::get_if<c99::Const>(p)) {
        p = &*c->referenced_type;
      } else if (const auto* v = std::get_if<c99::Volatile>(p)) {
        p = &*v->referenced_type;
      } else {
        break;
      }
    }
    if (const auto* a = std::get_if<c99::Array>(p)) {
      const auto elem = object_bytes(*a->element_type);
      return elem && a->size >= 1 ? std::optional<asdl::Int>(*elem * a->size) : std::nullopt;
    }
    const auto w = split_tables::width(*p);
    return w ? std::optional<asdl::Int>(*w) : std::nullopt;
  }

  const NameSet& ssa_;
  const SymbolTable& symbols_;
  std::map<std::string, std::string, std::less<>> types_;
  std::map<std::string, std::string, std::less<>> address_of_;
  std::map<std::string, const ir::Type_instruction*, std::less<>> defs_;
  std::map<std::string, std::string, std::less<>> same_;
};

}  // namespace

tac_ast::Function eliminate_common_subexpressions(tac_ast::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  Cfg cfg = tac_cfg::build_cfg(fn);
  const OrderedMap<int, int> idom = tac_cfg::immediate_dominators(cfg);
  const OrderedMap<int, std::vector<int>> children = tac_cfg::dominator_tree_children(idom);
  Keys keys(*ctx.ssa_dsts, *ctx.symbols, fn);
  bool changed = false;

  struct Entry {
    int bid;
    Table pure;
    LoadTable loads;
  };
  std::vector<Entry> stack;
  stack.push_back(Entry{tac_cfg::kEntryId, {}, {}});
  while (!stack.empty()) {
    Entry e = std::move(stack.back());
    stack.pop_back();
    auto& instrs = cfg.blocks.find(e.bid)->instructions;
    for (auto& instr : instrs) {
      if (auto k = keys.of(instr)) {
        const std::string* prev = nullptr;
        bool past_write = false;
        if (k->kind == Keys::kPure) {
          const auto it = e.pure.find(k->text);
          prev = it != e.pure.end() ? &it->second : nullptr;
        } else {
          const auto it = e.loads.find(k->text);
          prev = it != e.loads.end() ? &it->second.name : nullptr;
          past_write = it != e.loads.end() && it->second.past_write;
        }
        if (prev != nullptr && keys.rereads(instr, past_write)) {
          keys.same(std::get<ir::Var>(*dst_field(instr)).name, *prev);
          continue;
        }
        if (prev != nullptr) {
          instr = ir::Copy{.src = ir::Var{.name = *prev}, .dst = *dst_field(instr)};
          changed = true;
          continue;
        }
        std::string name = std::get<ir::Var>(*dst_field(instr)).name;
        if (k->kind == Keys::kPure) {
          e.pure.emplace(std::move(k->text), std::move(name));
        } else {
          e.loads.emplace(std::move(k->text),
                          LoadEntry{std::move(name), std::move(k->objects), k->through_pointer});
        }
      }
      keys.kill(instr, e.loads);
    }
    if (const std::vector<int>* kids = children.find(e.bid)) {
      for (const int child : *kids) {
        const auto& preds = cfg.blocks.at(child).predecessors;
        const bool only_pred = preds.size() == 1 && preds.front() == e.bid;
        stack.push_back(Entry{child, e.pure, only_pred ? e.loads : LoadTable{}});
      }
    }
  }
  if (!changed) {
    return fn;
  }
  return tac_cfg::cfg_to_function(fn, cfg);
}

}  // namespace c6502::passes
