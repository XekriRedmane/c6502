#include "passes/optimization/static_const_fold.h"

#include <map>
#include <optional>
#include <string>
#include <utility>

#include "c99_to_tac.h"
#include "passes/optimization/var_visit.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using TK = c99::Kind_data_type;

const c99::Type_data_type* scalar_type(const c99::Type_data_type& type) {
  bool has_const = false;
  const c99::Type_data_type* inner = &type;
  for (;;) {
    if (asdl::isa<c99::Volatile>(*inner)) {
      return nullptr;
    }
    if (const auto* c = std::get_if<c99::Const>(inner)) {
      has_const = true;
      inner = &*c->referenced_type;
      continue;
    }
    break;
  }
  if (!has_const) {
    return nullptr;
  }
  switch (c99::kind(*inner)) {
    case TK::Char:
    case TK::SChar:
    case TK::UChar:
    case TK::Int:
    case TK::UInt:
    case TK::Long:
    case TK::ULong:
    case TK::LongLong:
    case TK::ULongLong:
    case TK::Float:
    case TK::Double:
    case TK::Pointer:
    case TK::BitInt:
      return inner;
    default:
      return nullptr;
  }
}

std::map<std::string, ir::Constant, std::less<>> build_cache(const SymbolTable& symbols) {
  std::map<std::string, ir::Constant, std::less<>> cache;
  for (const auto& [name, sym] : symbols) {
    const auto* attrs = std::get_if<StaticAttr>(&sym.attrs);
    if (attrs == nullptr) {
      continue;
    }
    const auto* initial = std::get_if<Initial>(&attrs->initial_value);
    if (initial == nullptr) {
      continue;
    }
    const ValueTree& v = initial->value;
    if (v.kind != ValueTree::Kind::kInt) {
      continue;
    }
    const c99::Type_data_type* t = scalar_type(sym.type);
    if (t == nullptr) {
      continue;
    }
    ir::Type_const c;
    if (asdl::isa<c99::Float>(*t)) {
      c = ir::ConstFloat{v.integer};
    } else if (asdl::isa<c99::Double>(*t)) {
      c = ir::ConstDouble{v.integer};
    } else {
      c = c99_to_tac::tac_const_for(*t, v.integer);
    }
    cache.insert_or_assign(name, ir::Constant{.const_ = std::move(c)});
  }
  return cache;
}

// A `const` pointer static whose initializer is the address of a static
// object plus a constant, and its pointer type.
struct ConstAddress {
  AddressInit address;
  c99::Type_data_type type;
};

std::map<std::string, ConstAddress, std::less<>> build_addresses(const SymbolTable& symbols) {
  std::map<std::string, ConstAddress, std::less<>> out;
  for (const auto& [name, sym] : symbols) {
    const auto* attrs = std::get_if<StaticAttr>(&sym.attrs);
    const auto* initial = attrs != nullptr ? std::get_if<Initial>(&attrs->initial_value) : nullptr;
    if (initial == nullptr || initial->value.kind != ValueTree::Kind::kAddress) {
      continue;
    }
    const c99::Type_data_type* t = scalar_type(sym.type);
    const Symbol* target = symbols.find(initial->value.address.name);
    if (t == nullptr || !asdl::isa<c99::Pointer>(*t) || target == nullptr ||
        !std::holds_alternative<StaticAttr>(target->attrs)) {
      continue;
    }
    out.insert_or_assign(name, ConstAddress{initial->value.address, *t});
  }
  return out;
}

// Returns a name for a new SSA temporary of `type`, entered in the symbol
// table and in the SSA names.
std::string fresh_temp(const std::string& base, const c99::Type_data_type& type,
                       const framework::PassContext& ctx) {
  std::string name = base;
  for (int n = 1; ctx.symbols->contains(name); ++n) {
    name = base + std::to_string(n);
  }
  ctx.symbols->insert_or_assign(name, Symbol{.type = type, .attrs = LocalAttr{}});
  ctx.ssa_dsts->insert(name);
  return name;
}

// Replaces each read of a `const` pointer static that holds a static
// object's address with that address, computed by a `GetAddress` (and
// an add of the constant) just before the read. The later passes then
// read and write through the pointer with absolute operands, as they do
// through `&obj` itself. A `Phi` keeps reading the static, since nothing
// can go before it.
ir::Function fold_const_addresses(ir::Function fn, const framework::PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr) {
    return fn;
  }
  const auto addresses = build_addresses(*ctx.symbols);
  if (addresses.empty()) {
    return fn;
  }
  framework::Instrs out;
  out.reserve(fn.instructions.size());
  bool changed = false;
  for (const auto& ins : fn.instructions) {
    if (std::holds_alternative<ir::Phi>(ins)) {
      out.push_back(ins);
      continue;
    }
    std::map<std::string, ir::Var, std::less<>> made;
    const std::optional<ir::Type_instruction> rewritten =
        rewrite_uses_in(ins, [&](const ir::Type_val& v) -> std::optional<ir::Type_val> {
          const auto* var = std::get_if<ir::Var>(&v);
          const auto it = var != nullptr ? addresses.find(var->name) : addresses.end();
          if (it == addresses.end()) {
            return std::nullopt;
          }
          if (const auto m = made.find(var->name); m != made.end()) {
            return m->second;
          }
          const auto& [address, type] = it->second;
          ir::Var value{.name = fresh_temp(var->name + ".addr", type, ctx)};
          out.push_back(ir::GetAddress{.operand = ir::Var{.name = address.name}, .dst = value});
          const asdl::Int offset = asdl::floor_mod(address.offset, 0x10000);
          if (offset != 0) {
            const ir::Var sum{.name = fresh_temp(var->name + ".addr", type, ctx)};
            ir::Type_const k = offset < 0x8000 ? ir::Type_const{ir::ConstInt{offset}}
                                               : ir::Type_const{ir::ConstUInt{offset}};
            out.push_back(ir::Binary{.op = ir::Add{},
                                     .src1 = value,
                                     .src2 = ir::Constant{.const_ = std::move(k)},
                                     .dst = sum});
            value = sum;
          }
          made.insert_or_assign(var->name, value);
          return value;
        });
    if (rewritten) {
      out.push_back(*rewritten);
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

}  // namespace

tac_ast::Function fold_static_const_reads(tac_ast::Function fn,
                                          const framework::PassContext& ctx) {
  if (ctx.symbols == nullptr) {
    return fn;
  }
  fn = fold_const_addresses(std::move(fn), ctx);
  const auto cache = build_cache(*ctx.symbols);
  return framework::run_operand_rewrite(
      std::move(fn), [&](const ir::Type_val& v) -> std::optional<ir::Type_val> {
        const auto* var = std::get_if<ir::Var>(&v);
        if (var == nullptr) {
          return std::nullopt;
        }
        const auto it = cache.find(var->name);
        if (it == cache.end()) {
          return std::nullopt;
        }
        return it->second;
      });
}

}  // namespace c6502::passes
