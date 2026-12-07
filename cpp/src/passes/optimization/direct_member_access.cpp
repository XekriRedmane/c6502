#include "passes/optimization/direct_member_access.h"

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using asdl::Int;
using framework::PassContext;

const c99::Type_data_type& strip(const c99::Type_data_type& t) {
  const c99::Type_data_type* p = &t;
  for (;;) {
    if (const auto* c = std::get_if<c99::Const>(p)) {
      p = &*c->referenced_type;
    } else if (const auto* v = std::get_if<c99::Volatile>(p)) {
      p = &*v->referenced_type;
    } else {
      return *p;
    }
  }
}

bool is_aggregate(const c99::Type_data_type& t) {
  return std::holds_alternative<c99::Structure>(t) || std::holds_alternative<c99::Union>(t) ||
         std::holds_alternative<c99::Array>(t);
}

std::optional<Int> const_value(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr) {
    return std::nullopt;
  }
  return bit_precise::raw_value(c->const_);
}

struct Base {
  std::string obj;
  Int offset = 0;
};

// Where an access reads or writes: byte `offset + index` of `obj`.
struct Target {
  std::string obj;
  ir::Type_val index;
  Int offset = 0;
};

}  // namespace

ir::Function direct_member_access(ir::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  const SymbolTable& symbols = *ctx.symbols;
  const std::set<std::string, std::less<>> params(fn.params.begin(), fn.params.end());

  const auto eligible_object = [&](const std::string& name) {
    const Symbol* sym = symbols.find(name);
    if (sym == nullptr || std::holds_alternative<c99::FunType>(sym->type)) {
      return false;
    }
    if (std::holds_alternative<StaticAttr>(sym->attrs)) {
      return true;
    }
    return !params.contains(name) && is_aggregate(strip(sym->type));
  };

  const auto is_scalar = [&](const ir::Type_val& v) {
    if (std::holds_alternative<ir::Constant>(v)) {
      return true;
    }
    const Symbol* sym = symbols.find(std::get<ir::Var>(v).name);
    return sym != nullptr && !is_aggregate(strip(sym->type));
  };

  std::map<std::string, Base, std::less<>> base;
  std::vector<const ir::Binary*> adds;
  for (const auto& instr : fn.instructions) {
    if (const auto* ga = std::get_if<ir::GetAddress>(&instr)) {
      const auto* operand = std::get_if<ir::Var>(&ga->operand);
      const auto* dst = std::get_if<ir::Var>(&ga->dst);
      if (operand != nullptr && dst != nullptr && ctx.ssa_dsts->contains(dst->name) &&
          eligible_object(operand->name)) {
        base.insert_or_assign(dst->name, Base{operand->name, 0});
      }
    } else if (const auto* b = std::get_if<ir::Binary>(&instr)) {
      const auto* dst = std::get_if<ir::Var>(&b->dst);
      if (std::holds_alternative<ir::Add>(b->op) && dst != nullptr &&
          ctx.ssa_dsts->contains(dst->name)) {
        adds.push_back(b);
      }
    }
  }
  for (const ir::Binary* add : adds) {
    const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
        {&add->src1, &add->src2}, {&add->src2, &add->src1}};
    for (const auto& [ptr, off] : orders) {
      const auto k = const_value(*off);
      const auto* p = std::get_if<ir::Var>(ptr);
      if (!k || p == nullptr) {
        continue;
      }
      const auto it = base.find(p->name);
      if (it == base.end()) {
        continue;
      }
      Base b{it->second.obj, it->second.offset + *k};
      base.insert_or_assign(std::get<ir::Var>(add->dst).name, std::move(b));
      break;
    }
  }

  // A byte past the first 256 of a static object goes in the access's
  // `offset`, since the byte's address is a constant for any offset. An
  // object in the frame is reached through Y, so its index stays a byte.
  const auto target = [&](const ir::Type_val& ptr, Int extra) -> std::optional<Target> {
    const auto* p = std::get_if<ir::Var>(&ptr);
    if (p == nullptr) {
      return std::nullopt;
    }
    const auto it = base.find(p->name);
    if (it == base.end()) {
      return std::nullopt;
    }
    const Int k = it->second.offset + extra;
    const ir::Type_val zero = ir::Constant{.const_ = ir::ConstUChar{.value = 0}};
    if (0 <= k && k <= 255) {
      return Target{it->second.obj, ir::Constant{.const_ = ir::ConstUChar{.value = k}}};
    }
    const Symbol* sym = symbols.find(it->second.obj);
    if (0 <= k && k <= 0xFFFF && sym != nullptr &&
        std::holds_alternative<StaticAttr>(sym->attrs)) {
      return Target{it->second.obj, zero, k};
    }
    return std::nullopt;
  };

  bool changed = false;
  framework::Instrs out;
  out.reserve(fn.instructions.size());
  for (const auto& instr : fn.instructions) {
    std::optional<ir::Type_instruction> repl;
    switch (ir::kind(instr)) {
      case ir::Kind_instruction::Load: {
        const auto& i = std::get<ir::Load>(instr);
        const auto t = target(i.src_ptr, 0);
        if (t && is_scalar(i.dst)) {
          repl = ir::IndexedLoad{.name = t->obj,
                                 .index = t->index,
                                 .dst = i.dst,
                                 .is_volatile = i.is_volatile,
                                 .offset = t->offset};
        }
        break;
      }
      case ir::Kind_instruction::Store: {
        const auto& i = std::get<ir::Store>(instr);
        const auto t = target(i.dst_ptr, 0);
        if (t && is_scalar(i.src)) {
          repl = ir::IndexedSymbolStore{.name = t->obj,
                                        .index = t->index,
                                        .src = i.src,
                                        .is_volatile = i.is_volatile,
                                        .offset = t->offset};
        }
        break;
      }
      case ir::Kind_instruction::IndirectIndexedLoad: {
        const auto& i = std::get<ir::IndirectIndexedLoad>(instr);
        const auto j = const_value(i.index);
        const auto t = j ? target(i.ptr, *j) : std::nullopt;
        if (t && is_scalar(i.dst)) {
          repl = ir::IndexedLoad{.name = t->obj,
                                 .index = t->index,
                                 .dst = i.dst,
                                 .is_volatile = i.is_volatile,
                                 .offset = t->offset};
        }
        break;
      }
      case ir::Kind_instruction::IndirectIndexedStore: {
        const auto& i = std::get<ir::IndirectIndexedStore>(instr);
        const auto j = const_value(i.index);
        const auto t = j ? target(i.ptr, *j) : std::nullopt;
        if (t && is_scalar(i.src)) {
          repl = ir::IndexedSymbolStore{.name = t->obj,
                                        .index = t->index,
                                        .src = i.src,
                                        .is_volatile = i.is_volatile,
                                        .offset = t->offset};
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
      out.push_back(instr);
    }
  }
  if (!changed) {
    return fn;
  }
  return framework::with_instructions(fn, std::move(out));
}

}  // namespace c6502::passes
