#include "passes/optimization/disjoint_add.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "c99_ast.h"
#include "passes/optimization/narrow_widened_arith.h"
#include "passes/optimization/value_range.h"
#include "passes/optimization/var_visit.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using framework::DefUseEnv;
using framework::DefUseRewrite;
using framework::PassContext;

// A sum is taken apart only while its chain has fewer terms and inner
// sums than this.
constexpr int kMaxTerms = 8;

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

bool is_pointer(const c99::Type_data_type& t) {
  return std::holds_alternative<c99::Pointer>(strip(t));
}

// The byte width and signedness of an integer type.
using Class = std::pair<int, bool>;

std::optional<Class> int_class(const c99::Type_data_type& t) {
  const auto w = value_range::int_width(t);
  if (!w) {
    return std::nullopt;
  }
  return Class{*w, !value_range::is_unsigned_type(t)};
}

c99::Type_data_type type_of(const Class& c) {
  switch (c.first) {
    case 1:
      return c.second ? c99::Type_data_type{c99::SChar{}} : c99::Type_data_type{c99::UChar{}};
    case 2:
      return c.second ? c99::Type_data_type{c99::Int{}} : c99::Type_data_type{c99::UInt{}};
    case 4:
      return c.second ? c99::Type_data_type{c99::Long{}} : c99::Type_data_type{c99::ULong{}};
    default:
      return c.second ? c99::Type_data_type{c99::LongLong{}} : c99::Type_data_type{c99::ULongLong{}};
  }
}

// Returns whether `v` is the result of `<`, `<=`, `>`, or `>=`, or a
// zero extend or copy of one.
bool ordering_compare(const ir::Type_val& v, const value_range::DefOf& def_of) {
  const ir::Type_val* at = &v;
  for (int depth = 0; depth < 4; ++depth) {
    const auto* var = std::get_if<ir::Var>(at);
    const ir::Type_instruction* def = var != nullptr ? def_of(*var) : nullptr;
    if (def == nullptr) {
      return false;
    }
    if (const auto* z = std::get_if<ir::ZeroExtend>(def)) {
      at = &z->src;
    } else if (const auto* c = std::get_if<ir::Copy>(def)) {
      at = &c->src;
    } else if (const auto* b = std::get_if<ir::Binary>(def)) {
      return asdl::isa<ir::LessThan, ir::LessOrEqual, ir::GreaterThan, ir::GreaterOrEqual>(b->op);
    } else {
      return false;
    }
  }
  return false;
}

// A chain of adds whose intermediate sums each have one reader, the next
// add of the chain: the operands that aren't such sums (`terms`), the
// names of the sums, and the index of the first add.
struct Chain {
  std::vector<ir::Type_val> terms;
  std::vector<std::string> sums;
  std::size_t first = 0;
};

class Rewriter {
 public:
  Rewriter(const PassContext& ctx, const ir::Function& fn)
      : ctx_(ctx), uses_(count_uses(fn.instructions)) {
    for (const auto& ins : fn.instructions) {
      if (const auto* b = std::get_if<ir::Binary>(&ins); b != nullptr && std::holds_alternative<ir::Add>(b->op)) {
        for (const auto* src : {&b->src1, &b->src2}) {
          if (const auto* v = std::get_if<ir::Var>(src)) {
            add_reads_.insert(v->name);
          }
        }
      }
      if (const auto* b = std::get_if<ir::Binary>(&ins);
          b != nullptr && asdl::isa<ir::AddOverflow, ir::AddCarry>(b->op)) {
        flagged_.emplace_back(b->src1, b->src2);
      }
      if (const auto* phi = std::get_if<ir::Phi>(&ins)) {
        const auto& dst = std::get<ir::Var>(phi->dst).name;
        for (const auto& a : phi->args) {
          if (const auto* v = std::get_if<ir::Var>(&std::get<ir::PhiArg>(a).source)) {
            phi_args_.emplace(dst, v->name);
          }
        }
      }
    }
  }

  std::optional<DefUseRewrite> rewrite(const ir::Type_instruction& instr, const DefUseEnv& env,
                                       std::size_t at) {
    const auto* binary = std::get_if<ir::Binary>(&instr);
    if (binary == nullptr || !std::holds_alternative<ir::Add>(binary->op) || flagged(*binary)) {
      return std::nullopt;
    }
    const auto* dst = std::get_if<ir::Var>(&binary->dst);
    const Symbol* dst_sym = dst != nullptr ? ctx_.symbols->find(dst->name) : nullptr;
    if (dst_sym == nullptr) {
      return std::nullopt;
    }
    const bool pointer_sum = is_pointer(dst_sym->type);
    const std::optional<Class> dst_class = int_class(dst_sym->type);
    if (!pointer_sum && !dst_class) {
      return std::nullopt;
    }
    const int width = pointer_sum ? 2 : dst_class->first;
    Chain chain{.first = at};
    expand(binary->src1, width, at, env, chain);
    expand(binary->src2, width, at, env, chain);

    // The pointer the sum starts from, and the integer terms.
    std::optional<ir::Type_val> base;
    std::vector<ir::Type_val> terms;
    std::optional<Class> cls;
    for (ir::Type_val t : chain.terms) {
      const auto* v = std::get_if<ir::Var>(&t);
      const Symbol* sym = v != nullptr ? ctx_.symbols->find(v->name) : nullptr;
      if (v != nullptr && sym == nullptr) {
        return std::nullopt;
      }
      if (sym != nullptr && is_pointer(sym->type)) {
        // A pointer that an earlier rewrite made a copy of an OR, as it
        // does for a sum with a fixed address, stands for that OR.
        if (auto i = copied_int(*v, env)) {
          t = *i;
          v = std::get_if<ir::Var>(&t);
          sym = v != nullptr ? ctx_.symbols->find(v->name) : nullptr;
        } else {
          if (base) {
            return std::nullopt;
          }
          base = t;
          continue;
        }
      }
      if (sym != nullptr) {
        const auto c = int_class(sym->type);
        if (!c || (cls && *c != *cls)) {
          return std::nullopt;
        }
        cls = c;
      }
      terms.push_back(t);
    }
    if ((base && !pointer_sum) || terms.empty() ||
        std::ranges::all_of(terms, [](const ir::Type_val& t) { return std::holds_alternative<ir::Constant>(t); })) {
      return std::nullopt;
    }
    // A fixed address plus one term is rewritten only where another add
    // reads the sum. Each OR of the longer sum is then where its add was,
    // and the terms' bytes aren't kept until the last add.
    const std::size_t* reads = uses_.find(dst->name);
    const bool inner = reads != nullptr && *reads == 1 && add_reads_.contains(dst->name);
    const bool single = terms.size() == 1;
    if (single && !(inner && base && fixed_address(*base, env))) {
      return std::nullopt;
    }
    if (!cls) {
      return std::nullopt;
    }
    if (cls->first != width || (!pointer_sum && *cls != *dst_class)) {
      return std::nullopt;
    }
    // Each term is read where the root add is, past the adds that read
    // it before.
    for (const auto& t : terms) {
      if (!readable_at(t, chain.first, at, env)) {
        return std::nullopt;
      }
    }
    if (base && !readable_at(*base, chain.first, at, env)) {
      return std::nullopt;
    }
    if (!guards_) {
      const auto& ins = env.instructions;
      guards_.emplace(
          ins.size(), [&](std::size_t i) { return ins[i] ? &*ins[i] : nullptr; }, ctx_.symbols,
          ctx_.ssa_dsts);
    }
    const value_range::Site site{.guards = &*guards_, .at = at};
    const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
      if (const ir::Type_instruction* d = env.def_of(v)) {
        return d;
      }
      const auto it = made_.find(v.name);
      return it == made_.end() ? nullptr : &it->second;
    };
    std::uint64_t seen = 0;
    for (auto& t : terms) {
      const auto* c = std::get_if<ir::Constant>(&t);
      if (c != nullptr) {
        const auto n = narrow_widened_arith::narrow_constant(*c, cls->first, !cls->second);
        if (!n) {
          return std::nullopt;
        }
        t = *n;
      }
      const auto m = value_range::possible_bits(t, def_of, ctx_.symbols, ctx_.ssa_dsts, &site);
      if (!m || (*m & seen) != 0) {
        return std::nullopt;
      }
      // An add of 1 is an `INX`, `INY`, or `INC`, or a `SEC` before a
      // `ROL` that doubles, and an ordering compare's result is a carry
      // that an `ADC` or `SBC` adds (carry_feed.cpp, carry_in_add.cpp).
      // Both take fewer bytes than an OR.
      if ((c != nullptr && *m == 1) || ordering_compare(t, def_of)) {
        return std::nullopt;
      }
      seen |= *m;
    }
    // A fixed address whose bits are clear in every term is one more
    // term of the OR, which the code generator folds byte by byte, and
    // the pointer is then a copy of the OR.
    if (base) {
      if (const auto a = fixed_address(*base, env); a && (*a & seen) == 0) {
        const auto n = narrow_widened_arith::narrow_constant(
            ir::Constant{.const_ = ir::ConstUInt{.value = *a}}, cls->first, !cls->second);
        if (n) {
          // Second, so that the code generator ORs the address into the
          // first term's high byte while that byte is in A.
          terms.insert(terms.begin() + 1, *n);
          base.reset();
        }
      }
    }
    // A byte added to a fixed address is an index, which an absolute,X
    // or absolute,Y operand reads.
    if (terms.size() < 2 || (single && seen <= 0xFF)) {
      return std::nullopt;
    }
    const bool copy_out = pointer_sum && !base;

    framework::Instrs out;
    ir::Type_val acc = terms[0];
    for (std::size_t k = 1; k < terms.size(); ++k) {
      const bool last = k + 1 == terms.size();
      const ir::Type_val into = last && !base && !copy_out ? ir::Type_val{*dst}
                                                           : ir::Type_val{temp(dst->name, *cls)};
      out.push_back(ir::Binary{.op = ir::BitwiseOr{}, .src1 = acc, .src2 = terms[k], .dst = into});
      if (const auto* t = std::get_if<ir::Var>(&into); t != nullptr && t->name != dst->name) {
        made_.emplace(t->name, out.back());
      }
      acc = into;
    }
    if (base) {
      out.push_back(ir::Binary{.op = ir::Add{}, .src1 = *base, .src2 = acc, .dst = *dst});
    } else if (copy_out) {
      out.push_back(ir::Copy{.src = acc, .dst = *dst});
    }
    DefUseRewrite r;
    r.is_rewrite = true;
    r.is_list = true;
    r.replacement = std::move(out);
    r.drop_defs = std::move(chain.sums);
    return r;
  }

 private:
  // Adds `v` to the chain's terms, or, when it is a sum that only the
  // chain reads, its operands.
  void expand(const ir::Type_val& v, int width, std::size_t root, const DefUseEnv& env,
              Chain& chain) {
    const auto* var = std::get_if<ir::Var>(&v);
    if (var != nullptr && chain.terms.size() + chain.sums.size() < kMaxTerms &&
        ctx_.ssa_dsts->contains(var->name) && uses_.find(var->name) != nullptr &&
        *uses_.find(var->name) == 1) {
      const auto it = env.def_idx.find(var->name);
      const ir::Type_instruction* def = env.def_of(*var);
      const auto* add = def != nullptr ? std::get_if<ir::Binary>(def) : nullptr;
      const Symbol* sym = ctx_.symbols->find(var->name);
      if (add != nullptr && std::holds_alternative<ir::Add>(add->op) && !flagged(*add) && it->second < root &&
          sym != nullptr && !address_offset(*add, env) &&
          (is_pointer(sym->type) ? width == 2 : value_range::int_width(sym->type) == width)) {
        chain.sums.push_back(var->name);
        chain.first = std::min(chain.first, it->second);
        expand(add->src1, width, root, env, chain);
        expand(add->src2, width, root, env, chain);
        return;
      }
    }
    chain.terms.push_back(v);
  }

  // Returns the fixed address of the object `v` names, if it has one.
  std::optional<std::uint64_t> object_address(const ir::Type_val& v) const {
    const auto* var = std::get_if<ir::Var>(&v);
    const Symbol* sym = var != nullptr ? ctx_.symbols->find(var->name) : nullptr;
    const auto* attr = sym != nullptr ? std::get_if<StaticAttr>(&sym->attrs) : nullptr;
    if (attr == nullptr || !attr->address) {
      return std::nullopt;
    }
    return static_cast<std::uint64_t>(*attr->address) & 0xFFFF;
  }

  // Returns the fixed address that the pointer `p` holds, when `p` is
  // the address of an object at a fixed address.
  std::optional<std::uint64_t> fixed_address(const ir::Type_val& p, const DefUseEnv& env) const {
    const auto* var = std::get_if<ir::Var>(&p);
    const ir::Type_instruction* def = var != nullptr ? env.def_of(*var) : nullptr;
    const auto* get = def != nullptr ? std::get_if<ir::GetAddress>(def) : nullptr;
    return get != nullptr ? object_address(get->operand) : std::nullopt;
  }

  // Returns whether `add` has the operands of an `AddOverflow` or an
  // `AddCarry`, which the code generator takes from the flags of the
  // add's own ADC chain (`ckd_add`), so that an OR would leave them a
  // chain of their own.
  bool flagged(const ir::Binary& add) const {
    return std::ranges::any_of(flagged_, [&](const auto& p) {
      return (p.first == add.src1 && p.second == add.src2) ||
             (p.first == add.src2 && p.second == add.src1);
    });
  }

  // Returns the OR that the pointer `p` copies, when an earlier rewrite
  // of this sweep made `p` a copy of one.
  std::optional<ir::Type_val> copied_int(const ir::Var& p, const DefUseEnv& env) const {
    const ir::Type_instruction* def = env.def_of(p);
    const auto* copy = def != nullptr ? std::get_if<ir::Copy>(def) : nullptr;
    const auto* src = copy != nullptr ? std::get_if<ir::Var>(&copy->src) : nullptr;
    if (src == nullptr || !made_.contains(src->name)) {
      return std::nullopt;
    }
    return copy->src;
  }

  // Returns whether the object `v` names has a fixed address whose low
  // byte is 0. The code generator adds nothing into the low byte of
  // such an address, so a constant added to it costs nothing as a term
  // of the OR (`HI_SCORES` in examples/lode_runner).
  bool page_aligned(const ir::Type_val& v) const {
    const auto a = object_address(v);
    return a && (*a & 0xFF) == 0;
  }

  // Returns whether `add` adds a constant to the address of an object,
  // which the code generator folds into one address (`LDA #<(table+15)`),
  // so that the sum is kept whole as the chain's pointer. A constant
  // added to any other pointer, or to a page-aligned fixed address, is
  // a term like the rest.
  bool address_offset(const ir::Binary& add, const DefUseEnv& env) const {
    const auto pointer_var = [&](const ir::Type_val& v) {
      const auto* var = std::get_if<ir::Var>(&v);
      const Symbol* sym = var != nullptr ? ctx_.symbols->find(var->name) : nullptr;
      if (sym == nullptr || !is_pointer(sym->type)) {
        return false;
      }
      const ir::Type_instruction* def = env.def_of(*var);
      const auto* get = def != nullptr ? std::get_if<ir::GetAddress>(def) : nullptr;
      return get != nullptr && !page_aligned(get->operand);
    };
    return (pointer_var(add.src1) && std::holds_alternative<ir::Constant>(add.src2)) ||
           (pointer_var(add.src2) && std::holds_alternative<ir::Constant>(add.src1));
  }

  // Returns whether the term `t`, read by an add of the chain from
  // `first` on, holds the same value at `root`. A constant does, and so
  // does an SSA name, which keeps its one value. But a Phi's value read
  // past the definition of one of its arguments overlaps that argument,
  // so that SSA destruction can no longer give the two one slot, and
  // such a read is refused.
  bool readable_at(const ir::Type_val& t, std::size_t first, std::size_t root,
                   const DefUseEnv& env) const {
    const auto* v = std::get_if<ir::Var>(&t);
    if (v == nullptr) {
      return true;
    }
    if (!ctx_.ssa_dsts->contains(v->name)) {
      return false;
    }
    const ir::Type_instruction* def = env.def_of(*v);
    if (def == nullptr || !std::holds_alternative<ir::Phi>(*def)) {
      return true;
    }
    const auto [lo, hi] = phi_args_.equal_range(v->name);
    for (auto it = lo; it != hi; ++it) {
      const auto d = env.def_idx.find(it->second);
      if (d != env.def_idx.end() && d->second > first && d->second < root) {
        return false;
      }
    }
    return true;
  }

  ir::Var temp(const std::string& base, const Class& cls) {
    int k = 0;
    while (ctx_.symbols->contains(base + ".or" + std::to_string(k))) {
      ++k;
    }
    const std::string name = base + ".or" + std::to_string(k);
    ctx_.symbols->insert_or_assign(name, Symbol{.type = type_of(cls), .attrs = LocalAttr{}});
    ctx_.ssa_dsts->insert(name);
    return ir::Var{.name = name};
  }

  const PassContext& ctx_;
  OrderedMap<std::string, std::size_t> uses_;
  std::multimap<std::string, std::string> phi_args_;
  // The names that an add reads.
  std::set<std::string> add_reads_;
  // The operands of each `AddOverflow` and `AddCarry`.
  std::vector<std::pair<ir::Type_val, ir::Type_val>> flagged_;
  // The definitions of the temporaries that this sweep's rewrites made,
  // which `env` doesn't hold, so that a later chain with one of their
  // results as a term reads their bits.
  std::map<std::string, ir::Type_instruction> made_;
  // The guards are built from the instructions as the sweep's first
  // query finds them. A rewrite changes no value that a name held and no
  // jump.
  std::optional<value_range::Guards> guards_;
};

}  // namespace

ir::Function or_disjoint_adds(ir::Function fn, const PassContext& ctx) {
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return fn;
  }
  Rewriter rw(ctx, fn);
  std::size_t next = 0;
  return framework::run_def_use(std::move(fn), ctx,
                                [&](const ir::Type_instruction& instr, const DefUseEnv& env) {
                                  return rw.rewrite(instr, env, next++);
                                });
}

}  // namespace c6502::passes
