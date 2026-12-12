#include "passes/optimization/reassoc_offset.h"

#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/optimization/cfg.h"
#include "passes/optimization/strength_reduction.h"
#include "passes/optimization/var_visit.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using framework::PassContext;
using BK = ir::Kind_binary_operator;

std::optional<int> width(const PassContext& ctx, const ir::Type_val& v) {
  const auto* var = std::get_if<ir::Var>(&v);
  if (var == nullptr) {
    return std::nullopt;
  }
  const Symbol* sym = ctx.symbols->find(var->name);
  if (sym == nullptr) {
    return std::nullopt;
  }
  if (asdl::isa<c99::Pointer>(sym->type)) {
    return 2;
  }
  return strength_reduction::scalar_int_size(sym->type);
}

// Returns whether no label or transfer of control lies between
// `instrs[from]` and `instrs[to]`.
bool same_block(const framework::Instrs& instrs, std::size_t from, std::size_t to) {
  if (from >= to) {
    return false;
  }
  for (std::size_t k = from + 1; k < to; ++k) {
    if (asdl::isa<ir::Label>(instrs[k]) || tac_cfg::is_terminator(instrs[k])) {
      return false;
    }
  }
  return true;
}

std::optional<std::pair<const ir::Type_val*, const ir::Type_val*>> split_const(
    const ir::Type_val& a, const ir::Type_val& b) {
  if (asdl::isa<ir::Constant>(a) && asdl::isa<ir::Var>(b)) {
    return std::make_pair(&a, &b);
  }
  if (asdl::isa<ir::Constant>(b) && asdl::isa<ir::Var>(a)) {
    return std::make_pair(&b, &a);
  }
  return std::nullopt;
}

void register_temp(const PassContext& ctx, const std::string& like, const std::string& name) {
  if (!ctx.symbols->contains(name)) {
    ctx.symbols->insert_or_assign(name,
                                  Symbol{.type = ctx.symbols->at(like).type, .attrs = LocalAttr{}});
  }
  ctx.ssa_dsts->insert(name);
}

// Returns whether `x`, read by `instrs[from]`, holds the same value at
// `instrs[to]`, where the rewrite reads it instead. An SSA-renamed name
// does. Any other name, such as a global or a local whose address is
// taken, does when no instruction in between writes it, calls, stores,
// or is a label, which a loop could bring control back to.
bool unchanged_between(const framework::Instrs& instrs, std::size_t from, std::size_t to,
                       const std::string& x, const PassContext& ctx) {
  if (ctx.is_ssa(x)) {
    return true;
  }
  if (from >= to) {
    return false;
  }
  for (std::size_t k = from + 1; k < to; ++k) {
    const auto& ins = instrs[k];
    if (asdl::isa<ir::Label, ir::FunctionCall, ir::IndirectCall, ir::Store, ir::IndexedStore,
                  ir::IndexedSymbolStore, ir::IndirectIndexedStore>(ins)) {
      return false;
    }
    for (const std::string_view d : defs_in(ins)) {
      if (d == x) {
        return false;
      }
    }
  }
  return true;
}

// Returns whether `v` is an SSA name defined by a ZeroExtend or a
// SignExtend of a 1-byte Var.
bool extends_byte(const ir::Type_val& v, const std::map<std::string, std::size_t, std::less<>>& defs,
                  const framework::Instrs& instrs, const PassContext& ctx) {
  const auto* var = std::get_if<ir::Var>(&v);
  if (var == nullptr) {
    return false;
  }
  const auto it = defs.find(var->name);
  if (it == defs.end()) {
    return false;
  }
  const ir::Type_val* src = nullptr;
  if (const auto* z = std::get_if<ir::ZeroExtend>(&instrs[it->second])) {
    src = &z->src;
  } else if (const auto* s = std::get_if<ir::SignExtend>(&instrs[it->second])) {
    src = &s->src;
  }
  const auto* src_var = src != nullptr ? std::get_if<ir::Var>(src) : nullptr;
  return src_var != nullptr && width(ctx, *src) == 1;
}

// Returns whether `v` is an SSA name defined by an ordering compare, or
// by a ZeroExtend of one.
bool compare_result(const ir::Type_val& v,
                    const std::map<std::string, std::size_t, std::less<>>& defs,
                    const framework::Instrs& instrs) {
  for (const ir::Type_val* cur = &v;;) {
    const auto* var = std::get_if<ir::Var>(cur);
    const auto it = var != nullptr ? defs.find(var->name) : defs.end();
    if (it == defs.end()) {
      return false;
    }
    const auto& def = instrs[it->second];
    if (const auto* z = std::get_if<ir::ZeroExtend>(&def)) {
      cur = &z->src;
      continue;
    }
    const auto* b = std::get_if<ir::Binary>(&def);
    if (b == nullptr) {
      return false;
    }
    switch (ir::kind(b->op)) {
      case BK::LessThan:
      case BK::GreaterThan:
      case BK::LessOrEqual:
      case BK::GreaterOrEqual:
        return true;
      default:
        return false;
    }
  }
}

// Returns whether `v` is an address known when linking, which is a
// Constant, a `GetAddress`, or a short chain of Copies from one of them.
bool fixed_address(const ir::Type_val& v, const std::map<std::string, std::size_t, std::less<>>& defs,
                   const framework::Instrs& instrs) {
  const ir::Type_val* cur = &v;
  for (int hop = 0; hop < 5; ++hop) {
    const auto* var = std::get_if<ir::Var>(cur);
    if (var == nullptr) {
      return true;
    }
    const auto it = defs.find(var->name);
    if (it == defs.end()) {
      return false;
    }
    const auto& def = instrs[it->second];
    if (std::holds_alternative<ir::GetAddress>(def)) {
      return true;
    }
    const auto* copy = std::get_if<ir::Copy>(&def);
    if (copy == nullptr) {
      return false;
    }
    cur = &copy->src;
  }
  return false;
}

}  // namespace

tac_ast::Function reassoc_offset_constant(tac_ast::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  const framework::Instrs& instrs = fn.instructions;
  std::map<std::string, std::size_t, std::less<>> defs;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const auto d = framework::dst_name(instrs[i]);
    if (d && ctx.is_ssa(*d)) {
      defs.insert_or_assign(std::string(*d), i);
    }
  }
  const auto uses = count_uses(instrs);
  // The number of adds of each byte index `e` to a base `x` or to
  // `x + k`, keyed by the names of `e` and `x`.
  std::map<std::pair<std::string, std::string>, int> index_sums;
  const auto base_of = [&](const ir::Type_val& v) -> std::string {
    const auto& name = std::get<ir::Var>(v).name;
    const auto it = defs.find(name);
    if (it != defs.end()) {
      if (const auto* b = std::get_if<ir::Binary>(&instrs[it->second]);
          b != nullptr && ir::kind(b->op) == BK::Add) {
        if (const auto split = split_const(b->src1, b->src2)) {
          return std::get<ir::Var>(*split->second).name;
        }
      }
    }
    return name;
  };
  for (const auto& ins : instrs) {
    const auto* b = std::get_if<ir::Binary>(&ins);
    if (b == nullptr || ir::kind(b->op) != BK::Add || !asdl::isa<ir::Var>(b->src1) ||
        !asdl::isa<ir::Var>(b->src2)) {
      continue;
    }
    if (extends_byte(b->src1, defs, instrs, ctx)) {
      ++index_sums[{std::get<ir::Var>(b->src1).name, base_of(b->src2)}];
    } else if (extends_byte(b->src2, defs, instrs, ctx)) {
      ++index_sums[{std::get<ir::Var>(b->src2).name, base_of(b->src1)}];
    }
  }
  std::map<std::size_t, framework::Instrs> rewrites;
  std::set<std::size_t> dropped;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const auto* instr = std::get_if<ir::Binary>(&instrs[i]);
    if (instr == nullptr) {
      continue;
    }
    const BK op = ir::kind(instr->op);
    if (op != BK::Add && op != BK::Subtract) {
      continue;
    }
    const auto* dst = std::get_if<ir::Var>(&instr->dst);
    if (dst == nullptr || !ctx.is_ssa(dst->name)) {
      continue;
    }
    // A subtract takes the constant out of its left operand only, as
    // `(x + k) - p` => `(x - p) + k`.
    std::vector<std::pair<const ir::Type_val*, const ir::Type_val*>> orders = {
        {&instr->src2, &instr->src1}};
    if (op == BK::Add) {
      orders.insert(orders.begin(), {&instr->src1, &instr->src2});
    }
    for (const auto& [p, off] : orders) {
      const auto* off_var = std::get_if<ir::Var>(off);
      if (!asdl::isa<ir::Var>(*p) || off_var == nullptr || !ctx.is_ssa(off_var->name)) {
        continue;
      }
      const std::size_t* n = uses.find(off_var->name);
      if (n == nullptr || *n != 1) {
        continue;
      }
      const auto j = defs.find(off_var->name);
      if (j == defs.end() || dropped.contains(j->second)) {
        continue;
      }
      const auto* inner = std::get_if<ir::Binary>(&instrs[j->second]);
      if (inner == nullptr) {
        continue;
      }
      // `x - k` moves its constant out as a subtract.
      const BK inner_op = ir::kind(inner->op);
      std::optional<std::pair<const ir::Type_val*, const ir::Type_val*>> split;
      if (inner_op == BK::Add) {
        split = split_const(inner->src1, inner->src2);
      } else if (inner_op == BK::Subtract && asdl::isa<ir::Constant>(inner->src2) &&
                 asdl::isa<ir::Var>(inner->src1)) {
        split = std::make_pair(&inner->src2, &inner->src1);
      }
      if (!split) {
        continue;
      }
      const auto& [k, x] = *split;
      const std::optional<int> w = width(ctx, instr->dst);
      if (!w || w != width(ctx, *p) || w != width(ctx, *off)) {
        continue;
      }
      // The forms with a subtract gain only when `p` is the result of an
      // ordering compare, whose carry then meets k in one `ADC #k` or
      // `SBC #k`. Elsewhere they save nothing, and they would take k
      // away from a compare's result in `x`. That fold stays in a block,
      // and across blocks the rewrite would pull `x ± k` back into a
      // loop that LICM hoisted it out of.
      if ((op != BK::Add || inner_op != BK::Add) &&
          (!compare_result(*p, defs, instrs) || !same_block(instrs, j->second, i))) {
        continue;
      }
      const auto* x_var = std::get_if<ir::Var>(x);
      if (width(ctx, *x) != w || x_var == nullptr ||
          !unchanged_between(instrs, j->second, i, x_var->name, ctx)) {
        continue;
      }
      // In `ext(i) + (x + k)`, with `x` a pointer computed at run time,
      // recognize_indirect_indexed makes `x + k` the pointer of `(p),Y`
      // with `i` in Y, and `x + k` can be computed once outside a loop
      // over `i`. Moving `k` out would add `i` to `x` in 16 bits at each
      // access. `k` is still moved out when `x` is a fixed address, since
      // `x+k,X` needs no pointer, and when another access adds `i` to `x`
      // too, as `t[b]` and `t[b + 128]` do, since `x + i` is then worth
      // computing once.
      if (extends_byte(*p, defs, instrs, ctx) && !extends_byte(*x, defs, instrs, ctx) &&
          !fixed_address(*x, defs, instrs) &&
          index_sums[{std::get<ir::Var>(*p).name, x_var->name}] == 1) {
        continue;
      }
      const std::string tmp = dst->name + ".ra";
      register_temp(ctx, dst->name, tmp);
      framework::Instrs rep;
      if (op == BK::Add) {
        rep.push_back(ir::Binary{.op = ir::Add{}, .src1 = *p, .src2 = *x, .dst = ir::Var{tmp}});
      } else {
        rep.push_back(
            ir::Binary{.op = ir::Subtract{}, .src1 = *x, .src2 = *p, .dst = ir::Var{tmp}});
      }
      rep.push_back(ir::Binary{.op = inner->op, .src1 = ir::Var{tmp}, .src2 = *k, .dst = *dst});
      rewrites.insert_or_assign(i, std::move(rep));
      dropped.insert(j->second);
      break;
    }
  }
  if (rewrites.empty()) {
    return fn;
  }
  framework::Instrs out;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (dropped.contains(i)) {
      continue;
    }
    const auto it = rewrites.find(i);
    if (it == rewrites.end()) {
      out.push_back(instrs[i]);
    } else {
      for (auto& r : it->second) {
        out.push_back(std::move(r));
      }
    }
  }
  return framework::with_instructions(fn, std::move(out));
}

}  // namespace c6502::passes
