#include "passes/optimization/static_indexed_access.h"

#include <map>
#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "passes/optimization/split_tables.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using asdl::Int;
using framework::Instrs;
using framework::PassContext;

std::optional<Int> const16(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr) {
    return std::nullopt;
  }
  using CK = ir::Kind_const;
  switch (ir::kind(c->const_)) {
    case CK::ConstChar:
    case CK::ConstUChar:
    case CK::ConstInt:
    case CK::ConstUInt:
    case CK::ConstLong:
    case CK::ConstULong:
      return asdl::floor_mod(*bit_precise::raw_value(c->const_), 0x10000);
    default:
      return std::nullopt;
  }
}

bool byte_type(const c99::Type_data_type& t) {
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
  return std::holds_alternative<c99::Char>(*p) || std::holds_alternative<c99::SChar>(*p) ||
         std::holds_alternative<c99::UChar>(*p);
}

struct StaticBase {
  std::string obj;
  ir::Type_val index;
  ir::Type_val g;
  ir::Type_val z;
  // The constant that `g` adds to `obj`'s address, from 0 to 0x7FFF.
  Int offset = 0;
};

// Returns the size in bytes of `t`, a scalar type that
// `split_tables::width` sizes or an array of such types, or none for an
// array of unknown size, a struct, a union, or any other type.
std::optional<Int> scalar_array_bytes(const c99::Type_data_type& t) {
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
    if (a->size < 1) {
      return std::nullopt;
    }
    const auto elem = scalar_array_bytes(*a->element_type);
    return elem ? std::optional<Int>(*elem * a->size) : std::nullopt;
  }
  const auto w = split_tables::width(*p);
  return w ? std::optional<Int>(*w) : std::nullopt;
}

// A static object's address plus a sum of byte terms and a constant.
// `index` is the first term, and `more` holds any others, which the
// rewrite adds to `index` in a byte.
struct Address {
  std::string obj;
  ir::Type_val index;
  Int offset = 0;
  std::vector<ir::Type_val> more;
  // Whether the terms are summed in a byte (`Walker::summed`). A
  // constant added to such an address must be from 0 to 255, since a
  // negative one would let the terms of an access inside `obj` sum
  // past 255.
  bool byte_sum = false;
};

class Walker {
 public:
  Walker(const ir::Function& fn, const PassContext& ctx) : ctx_(ctx), symbols_(*ctx.symbols) {
    for (const auto& ins : fn.instructions) {
      if (const auto name = framework::dst_name(ins); name && ctx.ssa_dsts->contains(*name)) {
        defs_.insert_or_assign(std::string(*name), &ins);
      }
    }
  }

  const ir::Type_instruction* def_of(const ir::Type_val& v) const {
    const auto* var = std::get_if<ir::Var>(&v);
    if (var == nullptr || !ctx_.ssa_dsts->contains(var->name)) {
      return nullptr;
    }
    const auto it = defs_.find(var->name);
    return it == defs_.end() ? nullptr : it->second;
  }

  bool one_byte(const ir::Type_val& v) const {
    if (const auto* c = std::get_if<ir::Constant>(&v)) {
      return std::holds_alternative<ir::ConstChar>(c->const_) ||
             std::holds_alternative<ir::ConstUChar>(c->const_);
    }
    const Symbol* sym = symbols_.find(std::get<ir::Var>(v).name);
    return sym != nullptr && byte_type(sym->type);
  }

  std::optional<StaticBase> static_base(const ir::Type_val& v) const {
    const ir::Type_instruction* d = def_of(v);
    const auto* add = d != nullptr ? std::get_if<ir::Binary>(d) : nullptr;
    if (add == nullptr || !std::holds_alternative<ir::Add>(add->op)) {
      return std::nullopt;
    }
    const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
        {&add->src1, &add->src2}, {&add->src2, &add->src1}};
    for (const auto& [g, z] : orders) {
      const ir::Type_instruction* zd = def_of(*z);
      const auto* ze = zd != nullptr ? std::get_if<ir::ZeroExtend>(zd) : nullptr;
      if (ze == nullptr || !one_byte(ze->src)) {
        continue;
      }
      if (auto base = constant_address(*g)) {
        base->index = ze->src;
        base->g = *g;
        base->z = *z;
        return base;
      }
    }
    return std::nullopt;
  }

  // Returns `v` as a static object's address plus a constant, with
  // `index`, `g`, and `z` set to `v` for the caller to replace. A nonzero
  // constant is taken only for an object outside zero page, since
  // `obj+k,X` adds the index in 16 bits there, as `(p),Y` does, where
  // `zp,X` wraps inside zero page.
  std::optional<StaticBase> constant_address(const ir::Type_val& v) const {
    const ir::Type_instruction* d = def_of(v);
    Int offset = 0;
    if (const auto* add = d != nullptr ? std::get_if<ir::Binary>(d) : nullptr;
        add != nullptr && std::holds_alternative<ir::Add>(add->op)) {
      const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
          {&add->src1, &add->src2}, {&add->src2, &add->src1}};
      for (const auto& [a, k] : orders) {
        const auto off = const16(*k);
        if (off && *off != 0) {
          auto base = constant_address(*a);
          if (!base || base->offset != 0 || !outside_zero_page(base->obj) ||
              !absolute_operand(base->obj, *off)) {
            return std::nullopt;
          }
          base->offset = *off;
          return base;
        }
      }
      return std::nullopt;
    }
    const auto* ga = d != nullptr ? std::get_if<ir::GetAddress>(d) : nullptr;
    if (ga == nullptr || !std::holds_alternative<ir::Var>(ga->operand)) {
      return std::nullopt;
    }
    const std::string& obj = std::get<ir::Var>(ga->operand).name;
    const Symbol* sym = symbols_.find(obj);
    if (sym == nullptr || !std::holds_alternative<StaticAttr>(sym->attrs)) {
      return std::nullopt;
    }
    return StaticBase{.obj = obj, .index = v, .g = v, .z = v, .offset = offset};
  }

  // Returns whether `obj+off`, written as the operand of `obj+off,X`,
  // gives the linker an address no greater than 0xFFFF, which is the
  // most it takes. `const16` gives a negative constant as 0x10000 plus
  // the constant, so an offset from 0x8000 up is refused. Written as a
  // negative offset instead, it could take the sum for an object outside
  // zero page below 0x100, where the assembler or the linker makes the
  // operand a `zp,X`, which wraps inside zero page.
  bool absolute_operand(const std::string& obj, Int off) const {
    if (off < 0 || off >= 0x8000) {
      return false;
    }
    const Symbol* sym = symbols_.find(obj);
    const auto* attr = sym != nullptr ? std::get_if<StaticAttr>(&sym->attrs) : nullptr;
    return attr == nullptr || !attr->address || *attr->address + off <= 0xFFFF;
  }

  bool outside_zero_page(const std::string& obj) const {
    const Symbol* sym = symbols_.find(obj);
    const auto* attr = sym != nullptr ? std::get_if<StaticAttr>(&sym->attrs) : nullptr;
    return attr != nullptr && !attr->zeropage && !attr->zp_address && !attr->planes &&
           !(attr->address && *attr->address < 0x100);
  }

  // Returns `v` as `GetAddress(o) + ZeroExtend(b1) + ... + ZeroExtend(bn)`
  // for n from 2 to 4, grouped as `o[r][c]` and `&o[i] + j` give it, with
  // the address in the innermost add. `o` is static and spans at most
  // 256 bytes, and each `bi` is a 1-byte constant or SSA value, since
  // the rewrite reads it at the access. Every byte of `o` lies within
  // 255 bytes of its start, and C defines an access only inside the
  // object (C99 §6.5.6.8), so the terms of any access the program may
  // make sum to at most 255, and the sum taken in a byte is exact.
  std::optional<Address> summed(const ir::Type_val& v) const {
    std::vector<ir::Type_val> terms;
    const ir::Type_val* cur = &v;
    for (int n = 0; n < 3; ++n) {
      const ir::Type_instruction* d = def_of(*cur);
      const auto* add = d != nullptr ? std::get_if<ir::Binary>(d) : nullptr;
      if (add == nullptr || !std::holds_alternative<ir::Add>(add->op)) {
        return std::nullopt;
      }
      const ir::ZeroExtend* term = nullptr;
      const ir::Type_val* rest = nullptr;
      const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
          {&add->src1, &add->src2}, {&add->src2, &add->src1}};
      for (const auto& [r, z] : orders) {
        const ir::Type_instruction* zd = def_of(*z);
        const auto* ze = zd != nullptr ? std::get_if<ir::ZeroExtend>(zd) : nullptr;
        if (ze != nullptr && one_byte(ze->src)) {
          term = ze;
          rest = r;
          break;
        }
      }
      if (term == nullptr) {
        return std::nullopt;
      }
      terms.push_back(term->src);
      cur = rest;
      auto base = static_base(*cur);
      if (!base) {
        continue;
      }
      const Symbol* sym = symbols_.find(base->obj);
      const auto size = sym != nullptr ? scalar_array_bytes(sym->type) : std::nullopt;
      // A base past the object's first 256 bytes, or before its start,
      // leaves no bound on the terms' sum in a byte.
      if (!size || *size > 256 || base->offset > 0xFF) {
        return std::nullopt;
      }
      terms.push_back(base->index);
      Address out{.obj = std::move(base->obj),
                  .index = ir::Constant{.const_ = ir::ConstUChar{.value = 0}},
                  .offset = base->offset,
                  .byte_sum = true};
      bool have_index = false;
      for (auto& t : terms) {
        if (const auto* c = std::get_if<ir::Constant>(&t)) {
          out.offset += asdl::floor_mod(*bit_precise::raw_value(c->const_), 256);
        } else if (!ctx_.ssa_dsts->contains(std::get<ir::Var>(t).name)) {
          return std::nullopt;
        } else if (!have_index) {
          out.index = std::move(t);
          have_index = true;
        } else {
          out.more.push_back(std::move(t));
        }
      }
      return out;
    }
    return std::nullopt;
  }

  std::optional<Address> address(const ir::Type_val& v) const {
    if (auto base = static_base(v)) {
      return Address{std::move(base->obj), std::move(base->index), base->offset};
    }
    if (auto s = summed(v)) {
      return s;
    }
    const ir::Type_instruction* d = def_of(v);
    const auto* add = d != nullptr ? std::get_if<ir::Binary>(d) : nullptr;
    if (add != nullptr && std::holds_alternative<ir::Add>(add->op)) {
      const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
          {&add->src1, &add->src2}, {&add->src2, &add->src1}};
      for (const auto& [a, k] : orders) {
        const auto off = const16(*k);
        if (!off) {
          continue;
        }
        if (auto base = static_base(*a)) {
          const Int total = asdl::floor_mod(base->offset + *off, 0x10000);
          if (!absolute_operand(base->obj, total)) {
            return std::nullopt;
          }
          return Address{std::move(base->obj), std::move(base->index), total};
        }
        // A constant added after the terms is taken only from 0 to 255, as
        // `Address::byte_sum` explains. `const16` gives a negative k as
        // 0x10000 + k.
        if (auto s = summed(*a); s && *off <= 0xFF) {
          s->offset += *off;
          return s;
        }
      }
    }
    return std::nullopt;
  }

  // Returns the index of `hit`, after appending to `out` the byte adds
  // of its other terms into temporaries named after `addr`, the Var
  // that `address` matched. An add that `sums` already holds is reused
  // instead, so that the load and the store of `a[i][j] |= v` share one
  // index. Every term is a constant or an SSA value, so a reused sum
  // holds the same value, and the caller empties `sums` at each label,
  // jump, and return, so that every add it holds was made earlier in the
  // same block.
  ir::Type_val index_of(const Address& hit, const ir::Type_val& addr, Instrs& out,
                        std::map<std::string, ir::Var, std::less<>>& sums) const {
    const std::string& like = std::get<ir::Var>(addr).name;
    ir::Type_val index = hit.index;
    for (const auto& t : hit.more) {
      std::string key = asdl::dump(index) + '\x1f' + asdl::dump(t);
      if (const auto it = sums.find(key); it != sums.end()) {
        index = it->second;
        continue;
      }
      std::string name = like + ".sum";
      for (int n = 1; ctx_.symbols->contains(name); ++n) {
        name = like + ".sum" + std::to_string(n);
      }
      ctx_.symbols->insert_or_assign(name, Symbol{.type = c99::UChar{}, .attrs = LocalAttr{}});
      ctx_.ssa_dsts->insert(name);
      const ir::Var sum{.name = name};
      out.push_back(ir::Binary{.op = ir::Add{}, .src1 = index, .src2 = t, .dst = sum});
      sums.insert_or_assign(std::move(key), sum);
      index = sum;
    }
    return index;
  }

  std::optional<Instrs> reassociate(const ir::Binary& ins) const {
    const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
        {&ins.src1, &ins.src2}, {&ins.src2, &ins.src1}};
    for (const auto& [a, k] : orders) {
      const auto off = const16(*k);
      if (!off || *off == 0) {
        continue;
      }
      const auto base = static_base(*a);
      if (!base) {
        continue;
      }
      const auto* d = std::get_if<ir::Var>(&ins.dst);
      const Symbol* sym = d != nullptr ? ctx_.symbols->find(d->name) : nullptr;
      if (sym == nullptr) {
        return std::nullopt;
      }
      Symbol copy = *sym;
      std::string name = d->name + ".base";
      for (int n = 1; ctx_.symbols->contains(name); ++n) {
        name = d->name + ".base" + std::to_string(n);
      }
      ctx_.symbols->insert_or_assign(name, std::move(copy));
      ctx_.ssa_dsts->insert(name);
      const ir::Var t{.name = name};
      Instrs out;
      out.push_back(ir::Binary{.op = ir::Add{}, .src1 = base->g, .src2 = *k, .dst = t});
      out.push_back(ir::Binary{.op = ir::Add{}, .src1 = t, .src2 = base->z, .dst = ins.dst});
      return out;
    }
    return std::nullopt;
  }

 private:
  const PassContext& ctx_;
  const SymbolTable& symbols_;
  std::map<std::string, const ir::Type_instruction*, std::less<>> defs_;
};

}  // namespace

ir::Function static_indexed_access(ir::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  const Walker w(fn, ctx);
  Instrs out;
  out.reserve(fn.instructions.size());
  bool changed = false;
  using IK = ir::Kind_instruction;
  std::map<std::string, ir::Var, std::less<>> sums;
  for (const auto& ins : fn.instructions) {
    std::optional<ir::Type_instruction> repl;
    switch (ir::kind(ins)) {
      case IK::Label:
      case IK::Jump:
      case IK::JumpIfTrue:
      case IK::JumpIfFalse:
      case IK::JumpIfCmp:
      case IK::JumpIfMasked:
      case IK::Ret:
        sums.clear();
        break;
      case IK::Load: {
        const auto& i = std::get<ir::Load>(ins);
        if (auto hit = w.address(i.src_ptr)) {
          repl = ir::IndexedLoad{.name = hit->obj,
                                 .index = w.index_of(*hit, i.src_ptr, out, sums),
                                 .dst = i.dst,
                                 .is_volatile = i.is_volatile,
                                 .offset = hit->offset};
        }
        break;
      }
      case IK::Store: {
        const auto& i = std::get<ir::Store>(ins);
        if (auto hit = w.address(i.dst_ptr)) {
          repl = ir::IndexedSymbolStore{.name = hit->obj,
                                        .index = w.index_of(*hit, i.dst_ptr, out, sums),
                                        .src = i.src,
                                        .is_volatile = i.is_volatile,
                                        .offset = hit->offset};
        }
        break;
      }
      case IK::IndirectIndexedLoad: {
        const auto& i = std::get<ir::IndirectIndexedLoad>(ins);
        const auto j = const16(i.index);
        if (!j) {
          break;
        }
        if (auto hit = w.address(i.ptr); hit && !(hit->byte_sum && *j > 0xFF)) {
          repl = ir::IndexedLoad{.name = hit->obj,
                                 .index = w.index_of(*hit, i.ptr, out, sums),
                                 .dst = i.dst,
                                 .is_volatile = i.is_volatile,
                                 .offset = hit->offset + *j};
        }
        break;
      }
      case IK::IndirectIndexedStore: {
        const auto& i = std::get<ir::IndirectIndexedStore>(ins);
        const auto j = const16(i.index);
        if (!j) {
          break;
        }
        if (auto hit = w.address(i.ptr); hit && !(hit->byte_sum && *j > 0xFF)) {
          repl = ir::IndexedSymbolStore{.name = hit->obj,
                                        .index = w.index_of(*hit, i.ptr, out, sums),
                                        .src = i.src,
                                        .is_volatile = i.is_volatile,
                                        .offset = hit->offset + *j};
        }
        break;
      }
      case IK::Binary: {
        const auto& i = std::get<ir::Binary>(ins);
        if (!std::holds_alternative<ir::Add>(i.op)) {
          break;
        }
        if (auto pair = w.reassociate(i)) {
          for (auto& x : *pair) {
            out.push_back(std::move(x));
          }
          changed = true;
          continue;
        }
        break;
      }
      default:
        break;
    }
    if (repl) {
      out.push_back(std::move(*repl));
      changed = true;
    } else {
      out.push_back(ins);
    }
  }
  if (!changed) {
    return fn;
  }
  return framework::with_instructions(fn, std::move(out));
}

}  // namespace c6502::passes
