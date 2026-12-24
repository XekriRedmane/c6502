#include "passes/optimization/recognize_indirect_indexed.h"

#include <algorithm>
#include <map>
#include <set>
#include <tuple>

#include "bit_precise.h"
#include "passes/optimization/extend_add_chain.h"
#include "passes/optimization/licm.h"
#include "passes/optimization/narrow_widened_arith.h"
#include "passes/optimization/split_tables.h"
#include "passes/optimization/value_range.h"
#include "passes/optimization/var_visit.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using asdl::Int;
using framework::DefUseEnv;
using framework::DefUseRewrite;
using framework::Instrs;
using framework::PassContext;

struct Access {
  const ir::Load* load = nullptr;
  const ir::Store* store = nullptr;
  const ir::Var* addr = nullptr;
  std::size_t at = 0;
};

bool is_var(const ir::Type_val& v, const ir::Var& var) {
  const auto* p = std::get_if<ir::Var>(&v);
  return p != nullptr && p->name == var.name;
}

bool is_1_byte_dst(const ir::Type_val& v, const SymbolTable* symbols) {
  const auto* var = std::get_if<ir::Var>(&v);
  return var != nullptr && is_1_byte_var(*var, symbols);
}

std::optional<Int> int_constant(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr) {
    return std::nullopt;
  }
  return bit_precise::raw_value(c->const_);
}

std::optional<int> access_width(const ir::Type_val& v, const SymbolTable* symbols) {
  if (const auto* c = std::get_if<ir::Constant>(&v)) {
    using CK = ir::Kind_const;
    switch (ir::kind(c->const_)) {
      case CK::ConstChar:
      case CK::ConstUChar:
        return 1;
      case CK::ConstInt:
      case CK::ConstUInt:
        return 2;
      case CK::ConstLong:
      case CK::ConstULong:
      case CK::ConstFloat:
        return 4;
      case CK::ConstLongLong:
      case CK::ConstULongLong:
      case CK::ConstDouble:
        return 8;
      default:
        return std::nullopt;
    }
  }
  const auto& var = std::get<ir::Var>(v);
  if (symbols == nullptr) {
    return std::nullopt;
  }
  const Symbol* sym = symbols->find(var.name);
  if (sym == nullptr) {
    return std::nullopt;
  }
  const c99::Type_data_type* t = &sym->type;
  for (;;) {
    if (const auto* c = std::get_if<c99::Const>(t)) {
      t = &*c->referenced_type;
    } else if (const auto* vol = std::get_if<c99::Volatile>(t)) {
      t = &*vol->referenced_type;
    } else {
      break;
    }
  }
  return split_tables::width(*t);
}

bool fits_constant_offset(const ir::Type_val& index, const ir::Type_val& v,
                          const SymbolTable* symbols) {
  const auto k = int_constant(index);
  if (!k) {
    return false;
  }
  const auto w = access_width(v, symbols);
  return w && *w > 1 && *k + *w - 1 <= 0xFF;
}

bool resolves_to_constant(const ir::Var& v, const DefUseEnv& env, const PassContext& ctx) {
  std::set<std::string, std::less<>> seen;
  const ir::Var* cur = &v;
  for (;;) {
    if (seen.contains(cur->name) || !ctx.is_ssa(cur->name)) {
      return false;
    }
    seen.insert(cur->name);
    const auto it = env.def_idx.find(cur->name);
    if (it == env.def_idx.end()) {
      return false;
    }
    const auto& d = env.instructions[it->second];
    const auto* copy = d ? std::get_if<ir::Copy>(&*d) : nullptr;
    if (copy == nullptr) {
      return false;
    }
    if (std::holds_alternative<ir::Constant>(copy->src)) {
      return true;
    }
    cur = &std::get<ir::Var>(copy->src);
  }
}

std::size_t reads_of(const ir::Type_instruction& instr, std::string_view name) {
  std::size_t n = 0;
  for (const auto u : uses_in(instr)) {
    if (u == name) {
      ++n;
    }
  }
  return n;
}

std::optional<std::ptrdiff_t> offset_access(const ir::Type_instruction& instr,
                                            const ir::Var& addr, const DefUseEnv& env,
                                            const PassContext& ctx, const UseCounts& uses) {
  const auto* binary = std::get_if<ir::Binary>(&instr);
  if (binary == nullptr || !std::holds_alternative<ir::Add>(binary->op)) {
    return std::nullopt;
  }
  const ir::Type_val& other = is_var(binary->src1, addr) ? binary->src2 : binary->src1;
  const auto value = int_constant(other);
  if (!value || (0 <= *value && *value <= 0xFF)) {
    return std::nullopt;
  }
  const auto* dst = std::get_if<ir::Var>(&binary->dst);
  if (dst == nullptr || !ctx.is_ssa(dst->name) || use_count(uses, dst->name) != 1) {
    return std::nullopt;
  }
  for (std::size_t i = 0; i < env.instructions.size(); ++i) {
    const auto& entry = env.instructions[i];
    if (!entry || reads_of(*entry, dst->name) == 0) {
      continue;
    }
    if (const auto* load = std::get_if<ir::Load>(&*entry); load && is_var(load->src_ptr, *dst)) {
      if (is_1_byte_dst(load->dst, ctx.symbols)) {
        return static_cast<std::ptrdiff_t>(i);
      }
      return std::nullopt;
    }
    if (const auto* store = std::get_if<ir::Store>(&*entry);
        store && is_var(store->dst_ptr, *dst)) {
      if (!is_var(store->src, *dst) && is_1_byte_val(store->src, ctx.symbols)) {
        return static_cast<std::ptrdiff_t>(i);
      }
      return std::nullopt;
    }
    return std::nullopt;
  }
  return -1;
}

bool all_byte_accesses(const ir::Var& addr, const ir::Type_val& ptr, const DefUseEnv& env,
                       const PassContext& ctx, const UseCounts& uses, bool offsets,
                       const ir::Type_val* index) {
  const auto add_it = env.def_idx.find(addr.name);
  if (add_it == env.def_idx.end()) {
    return false;
  }
  const std::size_t add_idx = add_it->second;
  const auto* ptr_var = std::get_if<ir::Var>(&ptr);
  std::size_t seen = 0;
  for (std::size_t i = 0; i < env.instructions.size(); ++i) {
    const auto& entry = env.instructions[i];
    if (!entry) {
      continue;
    }
    const std::size_t reads = reads_of(*entry, addr.name);
    if (reads == 0) {
      continue;
    }
    bool ok = false;
    const auto* load = std::get_if<ir::Load>(&*entry);
    const auto* store = std::get_if<ir::Store>(&*entry);
    if (load != nullptr && is_var(load->src_ptr, addr)) {
      ok = is_1_byte_dst(load->dst, ctx.symbols) ||
           (index != nullptr && fits_constant_offset(*index, load->dst, ctx.symbols));
    } else if (store != nullptr && is_var(store->dst_ptr, addr)) {
      ok = !is_var(store->src, addr) &&
           (is_1_byte_val(store->src, ctx.symbols) ||
            (index != nullptr && fits_constant_offset(*index, store->src, ctx.symbols)));
    } else if (offsets) {
      const auto at = offset_access(*entry, addr, env, ctx, uses);
      ok = at.has_value();
      if (ok && *at >= 0 && ptr_var != nullptr &&
          !var_unchanged(*ptr_var, add_idx, static_cast<std::size_t>(*at), env, ctx)) {
        return false;
      }
    }
    if (!ok || reads != 1) {
      return false;
    }
    if (ptr_var != nullptr && !var_unchanged(*ptr_var, add_idx, i, env, ctx)) {
      return false;
    }
    ++seen;
  }
  return seen > 0;
}

std::optional<ExtendAddChain> shared_extend_add_chain(const ir::Var& addr, const DefUseEnv& env,
                                                      const PassContext& ctx,
                                                      const UseCounts& uses) {
  if (use_count(uses, addr.name) < 2) {
    return std::nullopt;
  }
  auto chain = recognize_extend_add_chain(addr, env, ctx, uses, false);
  if (!chain || !ctx.is_ssa(chain->idx_var.name)) {
    return std::nullopt;
  }
  if (!all_byte_accesses(addr, chain->base, env, ctx, uses, true, nullptr)) {
    return std::nullopt;
  }
  return chain;
}

struct Moved {
  ir::Type_val ptr;
  ir::Type_val index;
  Instrs pre;
};

std::optional<Moved> offset_from_extend_chain(const Access& m, const DefUseEnv& env,
                                              const PassContext& ctx, const UseCounts& uses) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const ir::Var& addr = *m.addr;
  if (!ctx.is_ssa(addr.name) || use_count(uses, addr.name) != 1) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = env.def_of(addr);
  const auto* outer = def != nullptr ? std::get_if<ir::Binary>(def) : nullptr;
  if (outer == nullptr || !std::holds_alternative<ir::Add>(outer->op)) {
    return std::nullopt;
  }
  const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
      {&outer->src1, &outer->src2}, {&outer->src2, &outer->src1}};
  for (const auto& [qv, kv] : orders) {
    const auto* q = std::get_if<ir::Var>(qv);
    if (q == nullptr || !std::holds_alternative<ir::Constant>(*kv) || !ctx.is_ssa(q->name)) {
      continue;
    }
    const auto value = int_constant(*kv);
    if (!value) {
      continue;
    }
    if (0 <= *value && *value <= 0xFF) {
      continue;
    }
    std::optional<ExtendAddChain> chain;
    if (use_count(uses, q->name) >= 2) {
      chain = shared_extend_add_chain(*q, env, ctx, uses);
    } else {
      chain = recognize_extend_add_chain(*q, env, ctx, uses);
      if (chain && !ctx.is_ssa(chain->idx_var.name)) {
        chain.reset();
      }
    }
    if (!chain) {
      continue;
    }
    const auto* base = std::get_if<ir::Var>(&chain->base);
    if (base == nullptr || resolves_to_constant(*base, env, ctx)) {
      continue;
    }
    const auto q_it = env.def_idx.find(q->name);
    if (q_it == env.def_idx.end() || !var_unchanged(*base, q_it->second, m.at, env, ctx)) {
      continue;
    }
    const std::string name = addr.name + ".base";
    narrow_widened_arith::register_temp(ctx, base->name, name);
    const ir::Var t{.name = name};
    Instrs pre;
    pre.push_back(ir::Binary{.op = ir::Add{}, .src1 = *base, .src2 = *kv, .dst = t});
    return Moved{.ptr = t, .index = chain->idx_var, .pre = std::move(pre)};
  }
  return std::nullopt;
}

std::optional<std::pair<ir::Type_val, ir::Type_val>> const_offset_chain(const ir::Var& addr,
                                                                        const DefUseEnv& env,
                                                                        const PassContext& ctx,
                                                                        const UseCounts& uses) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr || !ctx.is_ssa(addr.name)) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = env.def_of(addr);
  const auto* binary = def != nullptr ? std::get_if<ir::Binary>(def) : nullptr;
  if (binary == nullptr || !std::holds_alternative<ir::Add>(binary->op)) {
    return std::nullopt;
  }
  const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
      {&binary->src1, &binary->src2}, {&binary->src2, &binary->src1}};
  for (const auto& [ptr, k] : orders) {
    if (!std::holds_alternative<ir::Constant>(*k) || std::holds_alternative<ir::Constant>(*ptr)) {
      continue;
    }
    const auto value = int_constant(*k);
    if (!value || !(0 <= *value && *value <= 0xFF)) {
      continue;
    }
    const ir::Type_val index = ir::Constant{.const_ = ir::ConstUChar{.value = *value}};
    if (use_count(uses, addr.name) != 1 &&
        !all_byte_accesses(addr, *ptr, env, ctx, uses, false, &index)) {
      return std::nullopt;
    }
    return std::pair{*ptr, index};
  }
  return std::nullopt;
}

Int byte_max(const ir::Type_val& v, const DefUseEnv& env, int depth = 0) {
  if (const auto* c = std::get_if<ir::Constant>(&v)) {
    const auto value = bit_precise::raw_value(c->const_);
    return value ? asdl::floor_mod(*value, 256) : Int(0xFF);
  }
  const auto* var = std::get_if<ir::Var>(&v);
  if (var == nullptr || depth > 8) {
    return 0xFF;
  }
  const ir::Type_instruction* d = env.def_of(*var);
  if (d == nullptr) {
    return 0xFF;
  }
  if (const auto* copy = std::get_if<ir::Copy>(d)) {
    return byte_max(copy->src, env, depth + 1);
  }
  const auto* binary = std::get_if<ir::Binary>(d);
  if (binary == nullptr || !std::holds_alternative<ir::Constant>(binary->src2)) {
    return 0xFF;
  }
  const auto k = int_constant(binary->src2);
  const bool is_and = std::holds_alternative<ir::BitwiseAnd>(binary->op);
  if (!k || !(0 <= *k && *k < 8)) {
    if (is_and && k) {
      return asdl::floor_mod(*k, 256);
    }
    return 0xFF;
  }
  const int shift = static_cast<int>(*k);
  if (std::holds_alternative<ir::LeftShift>(binary->op)) {
    return (0xFF << shift) & 0xFF;
  }
  if (std::holds_alternative<ir::RightShift>(binary->op)) {
    return 0xFF >> shift;
  }
  if (is_and) {
    return *k;
  }
  return 0xFF;
}

// The index sums that several accesses share, by name, each with the
// pointer after whose definition it goes.
using SharedSums = std::map<std::string, std::pair<std::string, ir::Type_instruction>, std::less<>>;

std::optional<Moved> byte_index_sum(const ir::Type_val& ptr_val, const ir::Type_val& k,
                                    const Access& m, const DefUseEnv& env, const PassContext& ctx,
                                    const UseCounts& uses, SharedSums& shared) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const auto* ptr = std::get_if<ir::Var>(&ptr_val);
  if (ptr == nullptr || !ctx.is_ssa(ptr->name)) {
    return std::nullopt;
  }
  const Int kv = std::get<ir::ConstUChar>(std::get<ir::Constant>(k).const_).value;
  if (kv == 0 || use_count(uses, ptr->name) != 1) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = env.def_of(*ptr);
  const auto* add = def != nullptr ? std::get_if<ir::Binary>(def) : nullptr;
  if (add == nullptr || !std::holds_alternative<ir::Add>(add->op)) {
    return std::nullopt;
  }
  const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {
      {&add->src1, &add->src2}, {&add->src2, &add->src1}};
  for (const auto& [bv, ev] : orders) {
    const auto* base = std::get_if<ir::Var>(bv);
    const auto* ext = std::get_if<ir::Var>(ev);
    if (base == nullptr || ext == nullptr || !ctx.is_ssa(ext->name)) {
      continue;
    }
    const ir::Type_instruction* zd = env.def_of(*ext);
    const auto* z = zd != nullptr ? std::get_if<ir::ZeroExtend>(zd) : nullptr;
    const auto* b = z != nullptr ? std::get_if<ir::Var>(&z->src) : nullptr;
    if (b == nullptr || !ctx.is_ssa(b->name) || !is_1_byte_var(*b, ctx.symbols)) {
      continue;
    }
    if (byte_max(*b, env) + kv > 0xFF) {
      continue;
    }
    const auto add_it = env.def_idx.find(ptr->name);
    if (add_it == env.def_idx.end() || !var_unchanged(*base, add_it->second, m.at, env, ctx)) {
      continue;
    }
    const std::string name = ptr->name + ".y" + asdl::int_to_string(kv);
    const ir::Var t{.name = name};
    ir::Type_instruction sum = ir::Binary{.op = ir::Add{}, .src1 = *b, .src2 = k, .dst = t};
    if (use_count(uses, m.addr->name) > 1) {
      // The address has other accesses, such as the store of `p[i+1]
      // &= 6` after its load, which take the same name. The sum goes
      // once, after `ptr`'s definition, which comes before every use of
      // the address.
      if (!shared.contains(name)) {
        narrow_widened_arith::register_temp(ctx, b->name, name);
        shared.emplace(name, std::pair{ptr->name, std::move(sum)});
      }
      return Moved{.ptr = *base, .index = t, .pre = {}};
    }
    narrow_widened_arith::register_temp(ctx, b->name, name);
    Instrs pre;
    pre.push_back(std::move(sum));
    return Moved{.ptr = *base, .index = t, .pre = std::move(pre)};
  }
  return std::nullopt;
}

std::optional<DefUseRewrite> finish(const Access& m, const PassContext& ctx,
                                    const ir::Type_val& ptr, const ir::Type_val& index,
                                    std::vector<std::string> drop, Instrs pre,
                                    const DefUseEnv& env) {
  const auto* ptr_var = std::get_if<ir::Var>(&ptr);
  if (ptr_var == nullptr) {
    return std::nullopt;
  }
  if (resolves_to_constant(*ptr_var, env, ctx)) {
    return std::nullopt;
  }
  ir::Type_instruction replacement;
  if (m.load != nullptr) {
    if (!(is_1_byte_dst(m.load->dst, ctx.symbols) ||
          fits_constant_offset(index, m.load->dst, ctx.symbols))) {
      return std::nullopt;
    }
    replacement = ir::IndirectIndexedLoad{
        .ptr = *ptr_var, .index = index, .dst = m.load->dst, .is_volatile = m.load->is_volatile};
  } else {
    if (!(is_1_byte_val(m.store->src, ctx.symbols) ||
          fits_constant_offset(index, m.store->src, ctx.symbols))) {
      return std::nullopt;
    }
    replacement = ir::IndirectIndexedStore{
        .ptr = *ptr_var, .index = index, .src = m.store->src, .is_volatile = m.store->is_volatile};
  }
  if (pre.empty()) {
    return DefUseRewrite::dropping(std::move(replacement), std::move(drop));
  }
  DefUseRewrite r;
  r.replacement = std::move(pre);
  r.replacement.push_back(std::move(replacement));
  r.is_list = true;
  r.is_rewrite = true;
  r.drop_defs = std::move(drop);
  return r;
}

bool is_pointer_var(const ir::Var& v, const SymbolTable* symbols) {
  const Symbol* sym = symbols != nullptr ? symbols->find(v.name) : nullptr;
  if (sym == nullptr) {
    return false;
  }
  const auto* c = std::get_if<c99::Const>(&sym->type);
  return asdl::isa<c99::Pointer>(c != nullptr ? *c->referenced_type : sym->type);
}

// Returns the access through `p` with Y = 0 when the address is `%t =
// Copy(p)`, used once, of a pointer `p` that nothing writes between the
// Copy and the access.
// Constant folding makes such a Copy from `p + 0`, and copy propagation
// leaves it when SSA didn't rename `p`, as for a pointer whose address
// is taken.
std::optional<DefUseRewrite> through_copy(const Access& m, const DefUseEnv& env,
                                          const PassContext& ctx, const UseCounts& uses) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const ir::Var& addr = *m.addr;
  if (!ctx.is_ssa(addr.name) || use_count(uses, addr.name) != 1) {
    return std::nullopt;
  }
  const auto it = env.def_idx.find(addr.name);
  if (it == env.def_idx.end()) {
    return std::nullopt;
  }
  const auto& d = env.instructions[it->second];
  const auto* copy = d ? std::get_if<ir::Copy>(&*d) : nullptr;
  const auto* p = copy != nullptr ? std::get_if<ir::Var>(&copy->src) : nullptr;
  if (p == nullptr || !is_pointer_var(*p, ctx.symbols) ||
      !var_unchanged(*p, it->second, m.at, env, ctx)) {
    return std::nullopt;
  }
  const ir::Type_val index = ir::Constant{.const_ = ir::ConstUChar{.value = 0}};
  return finish(m, ctx, *p, index, {addr.name}, {}, env);
}

// Returns the rewrite of access `m`, and adds the `<addr>.base` pointer
// that the rewrite computes, if there is one, to `bases`.
std::optional<DefUseRewrite> rewrite_access(const Access& m, const DefUseEnv& env,
                                            const PassContext& ctx, const UseCounts& uses,
                                            NameSet& bases, SharedSums& shared) {
  const ir::Var& addr = *m.addr;
  const auto chain = recognize_extend_add_chain(addr, env, ctx, uses);
  if (chain) {
    return finish(m, ctx, chain->base, chain->idx_var, chain->drop_defs(), {}, env);
  }
  if (const auto common = shared_extend_add_chain(addr, env, ctx, uses)) {
    return finish(m, ctx, common->base, common->idx_var, {}, {}, env);
  }
  if (auto moved = offset_from_extend_chain(m, env, ctx, uses)) {
    const std::string base = std::get<ir::Var>(moved->ptr).name;
    auto r = finish(m, ctx, moved->ptr, moved->index, {}, std::move(moved->pre), env);
    if (r) {
      bases.insert(base);
    }
    return r;
  }
  const auto const_chain = const_offset_chain(addr, env, ctx, uses);
  if (!const_chain) {
    return through_copy(m, env, ctx, uses);
  }
  const auto& [ptr, index] = *const_chain;
  std::vector<std::string> drop;
  if (use_count(uses, addr.name) == 1) {
    drop.push_back(addr.name);
  }
  if (auto folded = byte_index_sum(ptr, index, m, env, ctx, uses, shared)) {
    return finish(m, ctx, folded->ptr, folded->index, std::move(drop), std::move(folded->pre),
                  env);
  }
  return finish(m, ctx, ptr, index, std::move(drop), {}, env);
}

// A byte `dst = x + c` with a constant `c` from 1 to 255.
struct PlusConstant {
  std::string dst;
  Int c = 0;
  std::size_t at = 0;
};

std::optional<std::pair<std::string, PlusConstant>> plus_constant(const ir::Type_instruction& instr,
                                                                  std::size_t at,
                                                                  const SymbolTable* symbols) {
  const auto* b = std::get_if<ir::Binary>(&instr);
  if (b == nullptr || !std::holds_alternative<ir::Add>(b->op) ||
      !is_1_byte_dst(b->dst, symbols)) {
    return std::nullopt;
  }
  for (const auto& [xv, cv] : {std::pair{&b->src1, &b->src2}, std::pair{&b->src2, &b->src1}}) {
    const auto* x = std::get_if<ir::Var>(xv);
    const auto c = int_constant(*cv);
    if (x != nullptr && c && 0 < *c && *c <= 0xFF && is_1_byte_var(*x, symbols)) {
      return std::pair{x->name,
                       PlusConstant{.dst = std::get<ir::Var>(b->dst).name, .c = *c, .at = at}};
    }
  }
  return std::nullopt;
}

// Returns the pointer and the index of an indirect indexed access.
std::optional<std::pair<const ir::Type_val*, const ir::Type_val*>> indirect_access(
    const ir::Type_instruction& instr) {
  if (const auto* l = std::get_if<ir::IndirectIndexedLoad>(&instr)) {
    return std::pair{&l->ptr, &l->index};
  }
  if (const auto* s = std::get_if<ir::IndirectIndexedStore>(&instr)) {
    return std::pair{&s->ptr, &s->index};
  }
  return std::nullopt;
}

// Rebases a pointer that a loop steps by a constant, so that its
// accesses `p[x]` read `(p - c)[x + c]` and share the index `x + c`
// that another access in the block already reads. A loop that reads
// `line[0x1F + k]` and two table rows at `row[k]`, as Ultima I's
// sky_wipe does, then indexes all three with one Y.
//
// The pointer `p` is a Phi whose one source other than its steps is a
// `GetAddress`, so that the rebased start `&obj - c` is an immediate.
// The rebase lowers each step's value by c as well, so the Phi is the
// only reader of a step. Every read of `p` is a step or the pointer of
// an access whose index `x` has an `x + c` before it in the access's
// block, and the jumps that guard the access bound `x` so that `x + c`
// doesn't pass 0xFF.
// `(p - c) + (x + c)` is then `p + x` on every pass, since the step
// keeps the difference.
ir::Function share_rebased_indexes(ir::Function fn, const PassContext& ctx) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return fn;
  }
  auto& ins = fn.instructions;
  std::map<std::string, std::size_t, std::less<>> def;
  std::map<std::string, std::vector<std::size_t>, std::less<>> reads;
  std::map<std::string, std::vector<PlusConstant>, std::less<>> plus;
  std::set<std::string, std::less<>> indexes;
  for (std::size_t i = 0; i < ins.size(); ++i) {
    for (const auto d : defs_in(ins[i])) {
      def.emplace(std::string(d), i);
    }
    for (const auto u : uses_in(ins[i])) {
      reads[std::string(u)].push_back(i);
    }
    if (auto p = plus_constant(ins[i], i, ctx.symbols)) {
      plus[p->first].push_back(std::move(p->second));
    }
    if (const auto a = indirect_access(ins[i])) {
      if (const auto* x = std::get_if<ir::Var>(a->second)) {
        indexes.insert(x->name);
      }
    }
  }
  const auto def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    const auto it = def.find(v.name);
    return it == def.end() ? nullptr : &ins[it->second];
  };
  const value_range::Guards guards(
      ins.size(), [&](std::size_t i) { return &ins[i]; }, ctx.symbols, ctx.ssa_dsts);
  // The rebased starts to insert after the instruction at each index.
  std::map<std::size_t, Instrs> after;
  std::map<std::pair<std::string, Int>, std::string> rebased;
  for (std::size_t h = 0; h < ins.size(); ++h) {
    const auto* phi = std::get_if<ir::Phi>(&ins[h]);
    const auto* p = phi != nullptr ? std::get_if<ir::Var>(&phi->dst) : nullptr;
    if (p == nullptr || !ctx.is_ssa(p->name) || !is_pointer_var(*p, ctx.symbols)) {
      continue;
    }
    std::optional<std::size_t> start_arg;
    std::set<std::size_t> steps;
    bool ok = true;
    for (std::size_t a = 0; a < phi->args.size() && ok; ++a) {
      const auto& src = std::get<ir::PhiArg>(phi->args[a]).source;
      const auto* sv = std::get_if<ir::Var>(&src);
      const ir::Type_instruction* d = sv != nullptr ? def_of(*sv) : nullptr;
      const auto* step = d != nullptr ? std::get_if<ir::Binary>(d) : nullptr;
      if (step != nullptr &&
          (std::holds_alternative<ir::Add>(step->op) ||
           std::holds_alternative<ir::Subtract>(step->op)) &&
          is_var(step->src1, *p) && std::holds_alternative<ir::Constant>(step->src2)) {
        const auto& step_reads = reads[sv->name];
        ok = std::all_of(step_reads.begin(), step_reads.end(),
                         [&](std::size_t r) { return r == h; });
        steps.insert(def.at(sv->name));
      } else if (d != nullptr && std::holds_alternative<ir::GetAddress>(*d) && !start_arg) {
        start_arg = a;
      } else {
        ok = false;
      }
    }
    if (!ok || !start_arg || steps.empty()) {
      continue;
    }
    std::optional<Int> c;
    std::vector<std::pair<std::size_t, std::string>> moves;
    for (const std::size_t j : reads[p->name]) {
      if (steps.contains(j)) {
        continue;
      }
      const auto a = indirect_access(ins[j]);
      const auto* x = a ? std::get_if<ir::Var>(a->second) : nullptr;
      if (x == nullptr || !is_var(*a->first, *p) || reads_of(ins[j], p->name) != 1) {
        ok = false;
        break;
      }
      const PlusConstant* found = nullptr;
      for (const PlusConstant& pc : plus[x->name]) {
        if (pc.at < j && guards.block_at(pc.at) == guards.block_at(j) &&
            indexes.contains(pc.dst) && (!c || *c == pc.c)) {
          found = &pc;
          break;
        }
      }
      const value_range::Site site{.guards = &guards, .at = j};
      const auto r =
          found != nullptr
              ? value_range::range(*x, def_of, ctx.symbols, ctx.ssa_dsts, &site)
              : std::nullopt;
      if (!r || r->lo < 0 || r->hi + found->c > 0xFF) {
        ok = false;
        break;
      }
      c = found->c;
      moves.emplace_back(j, found->dst);
    }
    if (!ok || moves.empty()) {
      continue;
    }
    auto& start = std::get<ir::PhiArg>(std::get<ir::Phi>(ins[h]).args[*start_arg]).source;
    const std::string start_name = std::get<ir::Var>(start).name;
    auto [it, fresh] = rebased.try_emplace({start_name, *c}, start_name + ".rb" + asdl::int_to_string(*c));
    if (fresh) {
      narrow_widened_arith::register_temp(ctx, start_name, it->second);
      after[def.at(start_name)].push_back(
          ir::Binary{.op = ir::Subtract{},
                     .src1 = start,
                     .src2 = ir::Constant{.const_ = ir::ConstInt{.value = *c}},
                     .dst = ir::Var{.name = it->second}});
    }
    start = ir::Var{.name = it->second};
    for (const auto& [j, u] : moves) {
      if (auto* l = std::get_if<ir::IndirectIndexedLoad>(&ins[j])) {
        l->index = ir::Var{.name = u};
      } else {
        std::get<ir::IndirectIndexedStore>(ins[j]).index = ir::Var{.name = u};
      }
    }
  }
  if (after.empty()) {
    return fn;
  }
  Instrs out;
  out.reserve(ins.size() + after.size());
  for (std::size_t i = 0; i < ins.size(); ++i) {
    out.push_back(std::move(ins[i]));
    if (const auto it = after.find(i); it != after.end()) {
      for (auto& extra : it->second) {
        out.push_back(std::move(extra));
      }
    }
  }
  ins = std::move(out);
  return fn;
}

}  // namespace

ir::Function recognize_indirect_indexed(ir::Function fn, const PassContext& ctx) {
  const UseCounts uses = count_uses(fn.instructions);
  std::size_t next = 0;
  NameSet bases;
  SharedSums shared;
  ir::Function out = framework::run_def_use(
      std::move(fn), ctx, [&](const ir::Type_instruction& instr, const DefUseEnv& env) {
        Access m;
        m.at = next++;
        if (const auto* load = std::get_if<ir::Load>(&instr)) {
          m.addr = std::get_if<ir::Var>(&load->src_ptr);
          if (m.addr == nullptr || !std::holds_alternative<ir::Var>(load->dst)) {
            return std::optional<DefUseRewrite>();
          }
          m.load = load;
        } else if (const auto* store = std::get_if<ir::Store>(&instr)) {
          m.addr = std::get_if<ir::Var>(&store->dst_ptr);
          if (m.addr == nullptr) {
            return std::optional<DefUseRewrite>();
          }
          m.store = store;
        } else {
          return std::optional<DefUseRewrite>();
        }
        return rewrite_access(m, env, ctx, uses, bases, shared);
      });
  if (!shared.empty()) {
    Instrs with_sums;
    with_sums.reserve(out.instructions.size() + shared.size());
    for (auto& ins : out.instructions) {
      std::vector<std::string> defined;
      for (const auto d : defs_in(ins)) {
        defined.emplace_back(d);
      }
      with_sums.push_back(std::move(ins));
      for (const auto& [name, sum] : shared) {
        if (std::find(defined.begin(), defined.end(), sum.first) != defined.end()) {
          with_sums.push_back(sum.second);
        }
      }
    }
    out.instructions = std::move(with_sums);
  }
  // `offset_from_extend_chain` puts each `<addr>.base = p + k` just
  // before its access, which is often inside a loop that doesn't change
  // `p`. LICM has already run, so the pass moves those adds itself.
  if (!bases.empty()) {
    out = hoist_loop_invariants_of(std::move(out), ctx, bases);
  }
  return share_rebased_indexes(std::move(out), ctx);
}

}  // namespace c6502::passes
