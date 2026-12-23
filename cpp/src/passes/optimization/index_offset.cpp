// The index of an `IndexedLoad` or `IndexedSymbolStore` is a byte, and
// the access reads `name + offset + index`. For an index `t = s + d`,
// with `d` from 1 to 255 once a subtraction is taken modulo 256, `t` is
// `s + d` when the byte add doesn't wrap and `s + d - 256` when it does.
// The fold reads `name + (offset + d) + s` when no value of `s` wraps,
// and `name + (offset + d - 256) + s` when every value of `s` wraps.
//
// The second form also holds when the add may not wrap, as long as
// every index that doesn't wrap lies outside the object. Such a `t` is
// from `d` to 255, and when `offset + d` is past the object's end, the
// access it makes is outside the object, which C leaves undefined (C99
// §6.5.6.8). This is the form of `a[i - 1]`, whose index `i - 1` is
// `i + 255` in a byte, in a loop whose range doesn't show `i >= 1`. The
// object's size is known only for a scalar or an array of scalars of
// known length, since a struct's layout isn't in the symbol table and
// `extern uint8_t a[];` gives no length.
//
// The size is also why the second form holds for the read of a byte
// of a static integer at a variable shift (`narrow_widened_arith`). A
// byte index at or past the integer's size stands for a shift by at
// least its width, which C leaves undefined (C99 §6.5.7.3). An
// automatic integer takes only the first form, and only when `offset +
// d` is inside the integer.
#include "passes/optimization/index_offset.h"

#include <functional>
#include <map>
#include <optional>
#include <string>
#include <string_view>
#include <utility>

#include "bit_precise.h"
#include "passes/optimization/strength_reduction.h"
#include "passes/optimization/value_range.h"
#include "passes/optimization/var_visit.h"
#include "passes/replace_pseudoregisters.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using asdl::Int;
using framework::PassContext;
using framework::RuleEnv;
using BK = ir::Kind_binary_operator;

bool is_byte(const ir::Var& v, const PassContext& ctx) {
  const Symbol* sym = ctx.symbols->find(v.name);
  return sym != nullptr && strength_reduction::scalar_int_size(sym->type) == 1;
}

// Returns `s` and `d` of an index `t = s + d` that `def` defines, with
// `d` from 1 to 255, for a byte add or subtract of an SSA name `s` and
// a constant.
std::optional<std::pair<ir::Var, Int>> byte_step(const ir::Type_instruction* def,
                                                 const PassContext& ctx) {
  const auto* b = def != nullptr ? std::get_if<ir::Binary>(def) : nullptr;
  if (b == nullptr || !(ir::kind(b->op) == BK::Add || ir::kind(b->op) == BK::Subtract)) {
    return std::nullopt;
  }
  const bool add = ir::kind(b->op) == BK::Add;
  const ir::Type_val* var_side = &b->src1;
  const ir::Type_val* const_side = &b->src2;
  if (add && std::holds_alternative<ir::Constant>(b->src1)) {
    std::swap(var_side, const_side);
  }
  const auto* s = std::get_if<ir::Var>(var_side);
  const auto* c = std::get_if<ir::Constant>(const_side);
  if (s == nullptr || c == nullptr || !ctx.is_ssa(s->name) || !is_byte(*s, ctx)) {
    return std::nullopt;
  }
  const auto k = bit_precise::raw_value(c->const_);
  if (!k) {
    return std::nullopt;
  }
  const Int d = asdl::floor_mod(add ? *k : -*k, 256);
  if (d == 0) {
    return std::nullopt;
  }
  return std::make_pair(*s, d);
}

// Returns the size in bytes of the object `name` when its type is a
// scalar or an array of scalars of known length, or none. An array of
// unknown length has the size 0 in the symbol table.
std::optional<Int> scalar_object_size(const std::string& name, const PassContext& ctx) {
  const Symbol* sym = ctx.symbols->find(name);
  if (sym == nullptr) {
    return std::nullopt;
  }
  const c99::Type_data_type* t = &sym->type;
  for (;;) {
    if (const auto* c = std::get_if<c99::Const>(t)) {
      t = &*c->referenced_type;
    } else if (const auto* v = std::get_if<c99::Volatile>(t)) {
      t = &*v->referenced_type;
    } else if (const auto* a = std::get_if<c99::Array>(t)) {
      if (a->size <= 0) {
        return std::nullopt;
      }
      t = &*a->element_type;
    } else {
      break;
    }
  }
  if (std::holds_alternative<c99::Structure>(*t) || std::holds_alternative<c99::Union>(*t)) {
    return std::nullopt;
  }
  return sizeof_type(sym->type, nullptr);
}

struct Fold {
  ir::Var index;
  Int offset = 0;
};

// Returns the index and offset that read what `name + offset + index`
// reads at the instruction `at`, with the constant of `index` moved
// into the offset, or none.
std::optional<Fold> fold(const std::string& name, const ir::Type_val& index, Int offset,
                         std::size_t at, RuleEnv& env, const PassContext& ctx) {
  const auto* t = std::get_if<ir::Var>(&index);
  if (t == nullptr || !ctx.is_ssa(t->name)) {
    return std::nullopt;
  }
  const auto step = byte_step(env.def_of(index), ctx);
  if (!step) {
    return std::nullopt;
  }
  const auto& [s, d] = *step;
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    return env.def_of(ir::Type_val{v});
  };
  const value_range::Site site{.guards = &value_range::guards_of(env, ctx), .at = at};
  const auto r = value_range::range(s, def_of, ctx.symbols, ctx.ssa_dsts, &site);
  const auto size = scalar_object_size(name, ctx);
  const Symbol* sym = ctx.symbols->find(name);
  if (sym != nullptr && std::holds_alternative<LocalAttr>(sym->attrs)) {
    // An automatic object's offset has to stay inside it (tac.asdl),
    // and the second form's offset can be negative.
    if (r && r->lo >= 0 && r->hi + d <= 255 && size && offset + d < *size) {
      return Fold{.index = s, .offset = offset + d};
    }
    return std::nullopt;
  }
  if (r && r->lo >= 0 && r->hi + d <= 255) {
    return Fold{.index = s, .offset = offset + d};
  }
  if (r && r->lo >= 256 - d && r->hi <= 255) {
    return Fold{.index = s, .offset = offset + d - 256};
  }
  if (size && offset >= 0 && offset + d >= *size) {
    return Fold{.index = s, .offset = offset + d - 256};
  }
  return std::nullopt;
}

// Returns the fold of the access `instrs[k]` when it is an
// `IndexedLoad` or `IndexedSymbolStore` that reads `index` as its index
// only, or none.
std::optional<Fold> fold_at(const framework::Instrs& instrs, std::size_t k,
                            const ir::Type_val& index, RuleEnv& env, const PassContext& ctx) {
  if (const auto* load = std::get_if<ir::IndexedLoad>(&instrs[k])) {
    if (load->plane == 0 && load->index == index) {
      return fold(load->name, load->index, load->offset, k, env, ctx);
    }
  } else if (const auto* store = std::get_if<ir::IndexedSymbolStore>(&instrs[k])) {
    if (store->index == index && !(store->src == index)) {
      return fold(store->name, store->index, store->offset, k, env, ctx);
    }
  }
  return std::nullopt;
}

// Returns whether every instruction that reads `index` is an access
// that folds, and no other instruction computes the same sum, so that
// the add or subtract that computes `index` goes. An index that
// something else reads too, or a sum that a later pass would share
// with another copy of it (`which - 1` in a test and in `which--`),
// would keep both the sum and `s` live.
bool every_use_folds(const framework::Instrs& instrs, const ir::Type_val& index, RuleEnv& env,
                     const PassContext& ctx) {
  const std::string& name = std::get<ir::Var>(index).name;
  const auto* def = std::get_if<ir::Binary>(env.def_of(index));
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (const auto* b = std::get_if<ir::Binary>(&instrs[k]);
        b != nullptr && def != nullptr && !(b->dst == def->dst) &&
        ir::kind(b->op) == ir::kind(def->op) &&
        b->src1 == def->src1 && b->src2 == def->src2) {
      return false;
    }
    bool reads = false;
    for (const std::string_view u : uses_in(instrs[k])) {
      reads = reads || u == name;
    }
    if (reads && !fold_at(instrs, k, index, env, ctx)) {
      return false;
    }
  }
  return true;
}

}  // namespace

tac_ast::Function fold_index_offset(tac_ast::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  // Whether each index name's uses all fold, as `every_use_folds` finds
  // on the instructions `run_rules` reads, which it doesn't change.
  std::map<std::string, bool, std::less<>> folds;
  return framework::run_rules(
      std::move(fn),
      [&](const framework::Instrs& instrs, std::size_t i,
          RuleEnv& env) -> std::optional<std::pair<framework::Instrs, std::size_t>> {
        const ir::Type_val* index = nullptr;
        if (const auto* load = std::get_if<ir::IndexedLoad>(&instrs[i])) {
          index = &load->index;
        } else if (const auto* store = std::get_if<ir::IndexedSymbolStore>(&instrs[i])) {
          index = &store->index;
        }
        const auto* var = index != nullptr ? std::get_if<ir::Var>(index) : nullptr;
        if (var == nullptr) {
          return std::nullopt;
        }
        auto it = folds.find(var->name);
        if (it == folds.end()) {
          it = folds.emplace(var->name, every_use_folds(instrs, *index, env, ctx)).first;
        }
        if (!it->second) {
          return std::nullopt;
        }
        if (const auto* load = std::get_if<ir::IndexedLoad>(&instrs[i]);
            load != nullptr && load->plane == 0) {
          if (const auto f = fold(load->name, load->index, load->offset, i, env, ctx)) {
            ir::IndexedLoad out = *load;
            out.index = f->index;
            out.offset = f->offset;
            return std::make_pair(framework::Instrs{std::move(out)}, std::size_t{1});
          }
        }
        if (const auto* store = std::get_if<ir::IndexedSymbolStore>(&instrs[i])) {
          if (const auto f = fold(store->name, store->index, store->offset, i, env, ctx)) {
            ir::IndexedSymbolStore out = *store;
            out.index = f->index;
            out.offset = f->offset;
            return std::make_pair(framework::Instrs{std::move(out)}, std::size_t{1});
          }
        }
        return std::nullopt;
      });
}

}  // namespace c6502::passes
