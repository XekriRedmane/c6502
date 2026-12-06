#include "passes/optimization/induction.h"

#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/narrow_widened_arith.h"
#include "passes/optimization/var_visit.h"
#include "passes/type_checker.h"
#include "passes/type_checking_types.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using framework::PassContext;
using narrow_widened_arith::byte_width;
using narrow_widened_arith::is_unsigned;
using tac_cfg::BasicBlock;
using tac_cfg::Cfg;
using BK = ir::Kind_binary_operator;

using Names = std::set<std::string, std::less<>>;

// A basic induction variable: a Phi in the loop's header whose value
// from inside the loop is its own value plus the constant `step`.
struct Induction {
  std::string name;
  ir::Type_val init;
  std::int64_t step = 0;
  int width = 0;
};

// A value of the form `scale * x + constant + sum(coefficient * term)`,
// where `x` is the induction variable `iv` (zero-extended from a byte
// when `extended`) and each term is loop-invariant. Everything is
// modulo 2^16. A term is keyed by `&` and an object's name for that
// object's address, and otherwise by the name of the SSA value.
struct Affine {
  std::string iv;
  bool extended = false;
  std::uint16_t scale = 1;
  std::uint16_t constant = 0;
  std::map<std::string, std::uint16_t, std::less<>> terms;
  // The value of each term that isn't an address.
  std::map<std::string, ir::Type_val, std::less<>> values;

  void times(std::uint16_t k) {
    scale = static_cast<std::uint16_t>(scale * k);
    constant = static_cast<std::uint16_t>(constant * k);
    for (auto& [_, c] : terms) {
      c = static_cast<std::uint16_t>(c * k);
    }
  }
  bool same_value(const Affine& o) const {
    return iv == o.iv && extended == o.extended && scale == o.scale && constant == o.constant &&
           terms == o.terms;
  }
  bool has_var_term() const {
    for (const auto& [_, c] : terms) {
      if (c != 0) {
        return true;
      }
    }
    return false;
  }
};

std::optional<std::int64_t> const_value(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr) {
    return std::nullopt;
  }
  const std::optional<asdl::Int> raw = bit_precise::raw_value(c->const_);
  if (!raw || *raw < INT32_MIN || *raw > INT32_MAX) {
    return std::nullopt;
  }
  return static_cast<std::int64_t>(*raw);
}

std::optional<std::string> label_of(const BasicBlock& b) {
  if (b.instructions.empty()) {
    return std::nullopt;
  }
  if (const auto* l = std::get_if<ir::Label>(&b.instructions.front())) {
    return l->name;
  }
  return std::nullopt;
}

// Returns the comparison that holds when `op(a, b)` is false.
BK negated(BK op) {
  switch (op) {
    case BK::LessThan:
      return BK::GreaterOrEqual;
    case BK::GreaterOrEqual:
      return BK::LessThan;
    case BK::GreaterThan:
      return BK::LessOrEqual;
    case BK::LessOrEqual:
      return BK::GreaterThan;
    case BK::Equal:
      return BK::NotEqual;
    case BK::NotEqual:
      return BK::Equal;
    default:
      return op;
  }
}

// Returns the comparison that `op(b, a)` is, for `op(a, b)`.
BK swapped(BK op) {
  switch (op) {
    case BK::LessThan:
      return BK::GreaterThan;
    case BK::GreaterThan:
      return BK::LessThan;
    case BK::LessOrEqual:
      return BK::GreaterOrEqual;
    case BK::GreaterOrEqual:
      return BK::LessOrEqual;
    default:
      return op;
  }
}

ir::Type_instruction binary(BK op, ir::Type_val a, ir::Type_val b, ir::Type_val dst) {
  ir::Type_binary_operator bop;
  switch (op) {
    case BK::Add:
      bop = ir::Add{};
      break;
    default:
      bop = ir::Subtract{};
      break;
  }
  return ir::Binary{.op = bop, .src1 = std::move(a), .src2 = std::move(b), .dst = std::move(dst)};
}

class Reducer {
 public:
  Reducer(Cfg& cfg, const PassContext& ctx) : cfg_(cfg), ctx_(ctx), symbols_(*ctx.symbols) {
    for (const int bid : cfg_.block_order) {
      const auto& instrs = cfg_.blocks.at(bid).instructions;
      for (std::size_t i = 0; i < instrs.size(); ++i) {
        for (const std::string_view d : defs_in(instrs[i])) {
          def_at_.emplace(std::string(d), std::pair{bid, i});
        }
      }
    }
  }

  // Reduces the values of the loop with `header` and `body`, and
  // returns whether it changed anything.
  bool reduce_loop(int header, const PyIntSet& body);

 private:
  const ir::Type_instruction* def_of(std::string_view name) const {
    const auto it = def_at_.find(name);
    if (it == def_at_.end()) {
      return nullptr;
    }
    return &cfg_.blocks.at(it->second.first).instructions[it->second.second];
  }
  bool defined_in(std::string_view name, const PyIntSet& body) const {
    const auto it = def_at_.find(name);
    return it != def_at_.end() && body.contains(it->second.first);
  }
  std::optional<int> width(const ir::Type_val& v) const {
    const auto* var = std::get_if<ir::Var>(&v);
    return var != nullptr ? byte_width(*var, &symbols_) : std::nullopt;
  }

  std::optional<Induction> induction(const ir::Phi& phi, const std::string& pre_label,
                                     const std::string& latch_label) const;
  bool invariant(const ir::Type_val& v);
  std::optional<Affine> affine(const std::string& name);
  std::optional<Affine> affine_val(const ir::Type_val& v) {
    const auto* var = std::get_if<ir::Var>(&v);
    return var != nullptr ? affine(var->name) : std::nullopt;
  }
  bool stays_in_byte(const Induction& iv, int header, const PyIntSet& body) const;
  bool feeds_split_table(const Affine& a) const;
  std::optional<ir::Type_val> clone(const std::string& name, std::vector<ir::Type_instruction>& out);
  std::optional<ir::Type_val> start_value(const std::string& root, const Affine& a,
                                          std::vector<ir::Type_instruction>& out);
  std::string fresh(const std::string& base, const std::string& like) {
    return fresh_typed(base, symbols_.at(like).type);
  }
  std::string fresh_typed(const std::string& base, const c99::Type_data_type& type);

  Cfg& cfg_;
  const PassContext& ctx_;
  SymbolTable& symbols_;
  std::map<std::string, std::pair<int, std::size_t>, std::less<>> def_at_;

  // The state of the loop being reduced.
  const PyIntSet* body_ = nullptr;
  std::map<std::string, Induction, std::less<>> ivs_;
  std::map<std::string, bool, std::less<>> invariant_;
  std::map<std::string, std::optional<Affine>, std::less<>> affine_;
  std::map<std::string, ir::Type_val, std::less<>> cloned_;
};

std::optional<Induction> Reducer::induction(const ir::Phi& phi, const std::string& pre_label,
                                            const std::string& latch_label) const {
  const auto* dst = std::get_if<ir::Var>(&phi.dst);
  if (dst == nullptr || phi.args.size() != 2 || !ctx_.is_ssa(dst->name)) {
    return std::nullopt;
  }
  const ir::Type_val* init = nullptr;
  const ir::Type_val* next = nullptr;
  for (const auto& a : phi.args) {
    const auto& arg = std::get<ir::PhiArg>(a);
    if (arg.pred_label == pre_label) {
      init = &arg.source;
    } else if (arg.pred_label == latch_label) {
      next = &arg.source;
    }
  }
  if (init == nullptr || next == nullptr) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = nullptr;
  for (const ir::Type_val* v = next;;) {
    const auto* var = std::get_if<ir::Var>(v);
    def = var != nullptr ? def_of(var->name) : nullptr;
    const auto* copy = def != nullptr ? std::get_if<ir::Copy>(def) : nullptr;
    if (copy == nullptr) {
      break;
    }
    v = &copy->src;
  }
  const auto* b = def != nullptr ? std::get_if<ir::Binary>(def) : nullptr;
  if (b == nullptr) {
    return std::nullopt;
  }
  const auto is_phi = [&](const ir::Type_val& v) {
    const auto* var = std::get_if<ir::Var>(&v);
    return var != nullptr && var->name == dst->name;
  };
  std::optional<std::int64_t> step;
  if (ir::kind(b->op) == BK::Add) {
    step = is_phi(b->src1) ? const_value(b->src2) : is_phi(b->src2) ? const_value(b->src1)
                                                                    : std::nullopt;
  } else if (ir::kind(b->op) == BK::Subtract && is_phi(b->src1)) {
    if (const auto c = const_value(b->src2)) {
      step = -*c;
    }
  }
  const std::optional<int> w = byte_width(*dst, &symbols_);
  if (!step || *step == 0 || !w || (*w != 1 && *w != 2)) {
    return std::nullopt;
  }
  return Induction{.name = dst->name, .init = *init, .step = *step, .width = *w};
}

// A value is invariant in the loop when it is a constant, an SSA name
// defined outside the loop, or the result of an instruction in the
// loop that `clone` can copy and whose operands are invariant.
bool Reducer::invariant(const ir::Type_val& v) {
  if (std::holds_alternative<ir::Constant>(v)) {
    return true;
  }
  const auto& name = std::get<ir::Var>(v).name;
  if (!ctx_.is_ssa(name)) {
    return false;
  }
  if (!defined_in(name, *body_)) {
    return true;
  }
  if (const auto it = invariant_.find(name); it != invariant_.end()) {
    return it->second;
  }
  invariant_[name] = false;
  const ir::Type_instruction* def = def_of(name);
  bool result = false;
  if (asdl::isa<ir::ZeroExtend, ir::SignExtend, ir::Truncate, ir::Copy, ir::Unary, ir::Binary>(
          *def)) {
    result = true;
    for (const std::string_view u : uses_in(*def)) {
      result = result && invariant(ir::Var{.name = std::string(u)});
    }
  } else if (std::holds_alternative<ir::GetAddress>(*def)) {
    result = true;
  }
  invariant_[name] = result;
  return result;
}

std::optional<Affine> Reducer::affine(const std::string& name) {
  if (const auto it = ivs_.find(name); it != ivs_.end()) {
    return Affine{.iv = name};
  }
  if (const auto it = affine_.find(name); it != affine_.end()) {
    return it->second;
  }
  affine_[name] = std::nullopt;
  if (!ctx_.is_ssa(name) || !defined_in(name, *body_)) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = def_of(name);
  const std::optional<int> w = byte_width(ir::Var{.name = name}, &symbols_);
  std::optional<Affine> result;
  // Adds `sign` times the invariant `term` to `a`.
  const auto add_term = [&](Affine a, const ir::Type_val& term, std::uint16_t sign) {
    if (const std::optional<std::int64_t> k = const_value(term)) {
      a.constant = static_cast<std::uint16_t>(a.constant + sign * *k);
      return a;
    }
    const ir::Type_val* t = &term;
    std::string key = std::get<ir::Var>(*t).name;
    while (const ir::Type_instruction* d = def_of(std::get<ir::Var>(*t).name)) {
      if (const auto* g = std::get_if<ir::GetAddress>(d)) {
        if (const auto* obj = std::get_if<ir::Var>(&g->operand)) {
          key = "&" + obj->name;
        }
        break;
      }
      const auto* c = std::get_if<ir::Copy>(d);
      if (c == nullptr || !std::holds_alternative<ir::Var>(c->src) || width(c->src) != 2) {
        break;
      }
      t = &c->src;
      key = std::get<ir::Var>(*t).name;
    }
    if (key.front() != '&') {
      a.values.insert_or_assign(key, *t);
    }
    a.terms[key] = static_cast<std::uint16_t>(a.terms[key] + sign);
    return a;
  };
  if (const auto* z = std::get_if<ir::ZeroExtend>(def)) {
    const std::optional<Affine> a = affine_val(z->src);
    const auto* src = std::get_if<ir::Var>(&z->src);
    if (a && src != nullptr && src->name == a->iv && ivs_.at(a->iv).width == 1 && w == 2 &&
        is_unsigned(*src, &symbols_) == std::optional(true)) {
      result = Affine{.iv = a->iv, .extended = true};
    }
  } else if (const auto* c = std::get_if<ir::Copy>(def)) {
    if (width(c->src) == w) {
      result = affine_val(c->src);
    }
  } else if (const auto* u = std::get_if<ir::Unary>(def)) {
    if (ir::kind(u->op) == ir::Kind_unary_operator::Negate && w == 2 && width(u->src) == 2) {
      if (std::optional<Affine> a = affine_val(u->src)) {
        a->times(0xFFFF);
        result = a;
      }
    }
  } else if (const auto* b = std::get_if<ir::Binary>(def); b != nullptr && w == 2) {
    const std::optional<Affine> a1 = width(b->src1) == 2 ? affine_val(b->src1) : std::nullopt;
    const std::optional<Affine> a2 = width(b->src2) == 2 ? affine_val(b->src2) : std::nullopt;
    switch (ir::kind(b->op)) {
      case BK::Add:
        if (a1 && !a2 && invariant(b->src2) && width(b->src2) != 1) {
          result = add_term(*a1, b->src2, 1);
        } else if (a2 && !a1 && invariant(b->src1) && width(b->src1) != 1) {
          result = add_term(*a2, b->src1, 1);
        }
        break;
      case BK::Subtract:
        if (a1 && !a2 && invariant(b->src2) && width(b->src2) != 1) {
          result = add_term(*a1, b->src2, 0xFFFF);
        } else if (a2 && !a1 && invariant(b->src1) && width(b->src1) != 1) {
          Affine negated_form = *a2;
          negated_form.times(0xFFFF);
          result = add_term(std::move(negated_form), b->src1, 1);
        }
        break;
      case BK::Multiply: {
        const std::optional<std::int64_t> k1 = const_value(b->src1);
        const std::optional<std::int64_t> k2 = const_value(b->src2);
        if (a1 && k2) {
          result = a1;
          result->times(static_cast<std::uint16_t>(*k2));
        } else if (a2 && k1) {
          result = a2;
          result->times(static_cast<std::uint16_t>(*k1));
        }
        break;
      }
      case BK::LeftShift: {
        const std::optional<std::int64_t> k = const_value(b->src2);
        if (a1 && k && *k >= 0 && *k < 16) {
          result = a1;
          result->times(static_cast<std::uint16_t>(1u << *k));
        }
        break;
      }
      default:
        break;
    }
  }
  affine_[name] = result;
  return result;
}

// Returns whether the byte induction variable `iv` can't wrap around
// from one pass to the next while the loop runs. The loop's header has
// to end in the test that leaves the loop, so that every pass that
// steps `iv` has passed it, and that test has to bound `iv` away from
// the end of the byte range that a step would cross.
bool Reducer::stays_in_byte(const Induction& iv, int header, const PyIntSet& body) const {
  const BasicBlock& h = cfg_.blocks.at(header);
  int in_loop = -1;
  int succ_count = 0;
  for (const int s : h.successors) {
    ++succ_count;
    if (body.contains(s)) {
      if (in_loop != -1) {
        return false;
      }
      in_loop = s;
    }
  }
  if (in_loop == -1 || succ_count != 2 || h.instructions.empty()) {
    return false;
  }
  const std::optional<std::string> stay_label = label_of(cfg_.blocks.at(in_loop));
  const ir::Type_instruction& term = h.instructions.back();
  BK op{};
  const ir::Type_val* a = nullptr;
  ir::Type_val zero = ir::Constant{.const_ = ir::ConstInt{0}};
  const ir::Type_val* b = &zero;
  const auto stays_if = [&](const std::string& target, BK when_taken) {
    return stay_label && target == *stay_label ? when_taken : negated(when_taken);
  };
  if (const auto* j = std::get_if<ir::JumpIfCmp>(&term)) {
    op = stays_if(j->target, ir::kind(j->op));
    a = &j->src1;
    b = &j->src2;
  } else if (const auto* t = std::get_if<ir::JumpIfTrue>(&term)) {
    op = stays_if(t->target, BK::NotEqual);
    a = &t->condition;
  } else if (const auto* f = std::get_if<ir::JumpIfFalse>(&term)) {
    op = stays_if(f->target, BK::Equal);
    a = &f->condition;
  } else {
    return false;
  }
  // Returns whether `v` holds the induction variable's value, through
  // copies and zero extends.
  const auto is_iv = [&](const ir::Type_val& v) {
    for (const ir::Type_val* cur = &v;;) {
      const auto* var = std::get_if<ir::Var>(cur);
      if (var == nullptr) {
        return false;
      }
      if (var->name == iv.name) {
        return true;
      }
      const ir::Type_instruction* d = def_of(var->name);
      if (const auto* c = d != nullptr ? std::get_if<ir::Copy>(d) : nullptr) {
        cur = &c->src;
      } else if (const auto* z = d != nullptr ? std::get_if<ir::ZeroExtend>(d) : nullptr) {
        cur = &z->src;
      } else {
        return false;
      }
    }
  };
  if (!is_iv(*a)) {
    std::swap(a, b);
    op = swapped(op);
    if (!is_iv(*a)) {
      return false;
    }
  }
  std::optional<std::int64_t> n = const_value(*b);
  const std::optional<int> cw = width(*a);
  // A signed byte compare reads the counter's values from 128 up as
  // negative, so it bounds none of them from above.
  if (!n || !cw || (*cw == 1 && is_unsigned(std::get<ir::Var>(*a), &symbols_) != std::optional(true))) {
    return false;
  }
  // The comparison reads the value at its operand's width, as unsigned
  // or signed. The induction variable's value is 0 to 255 at any
  // width, since it is an unsigned byte zero-extended.
  const std::int64_t modulus = std::int64_t{1} << (8 * *cw);
  *n = ((*n % modulus) + modulus) % modulus;
  if (is_unsigned(std::get<ir::Var>(*a), &symbols_) != std::optional(true) && *n >= modulus / 2) {
    *n -= modulus;
  }
  std::int64_t lo = 0;
  std::int64_t hi = 255;
  switch (op) {
    case BK::LessThan:
      hi = std::min(hi, *n - 1);
      break;
    case BK::LessOrEqual:
      hi = std::min(hi, *n);
      break;
    case BK::GreaterThan:
      lo = std::max(lo, *n + 1);
      break;
    case BK::GreaterOrEqual:
      lo = std::max(lo, *n);
      break;
    case BK::Equal:
      lo = std::max(lo, *n);
      hi = std::min(hi, *n);
      break;
    case BK::NotEqual:
      if (*n == 0) {
        lo = 1;
      } else if (*n == 255) {
        hi = 254;
      }
      break;
    default:
      return false;
  }
  return lo + iv.step >= 0 && hi + iv.step <= 255;
}

// Returns whether `a` is the address of an element of a table that
// `apply_split_tables` may split into byte planes once the loop
// indexes it by a byte: an array of at most 256 `const` integers or
// pointers of the size `a` scales the byte by, outside zero page and at
// no fixed address. Stepping a pointer through it would keep the table whole,
// and a read of a split table takes `LDA lo,X` and `LDA hi,X`.
bool Reducer::feeds_split_table(const Affine& a) const {
  if (!a.extended) {
    return false;
  }
  for (const auto& [key, coefficient] : a.terms) {
    if (key.front() != '&' || coefficient != 1) {
      continue;
    }
    const Symbol* sym = symbols_.find(std::string_view(key).substr(1));
    const auto* attr = sym != nullptr ? std::get_if<StaticAttr>(&sym->attrs) : nullptr;
    if (attr == nullptr || attr->zeropage || attr->address) {
      continue;
    }
    const auto* arr = std::get_if<c99::Array>(&type_checking::strip_quals(sym->type));
    if (arr == nullptr || arr->size > 256) {
      continue;
    }
    const c99::Type_data_type* raw = &*arr->element_type;
    while (const auto* v = std::get_if<c99::Volatile>(raw)) {
      raw = &*v->referenced_type;
    }
    if (!std::holds_alternative<c99::Const>(*raw)) {
      continue;
    }
    const c99::Type_data_type& elem = type_checking::strip_quals(*arr->element_type);
    if (!type_checking::is_integer_type(elem) && !type_checking::is_pointer_type(elem)) {
      continue;
    }
    if (type_checking::sizeof_type(elem) == a.scale) {
      return true;
    }
  }
  return false;
}

std::string Reducer::fresh_typed(const std::string& base, const c99::Type_data_type& type) {
  int k = 0;
  while (symbols_.contains(base + std::to_string(k))) {
    ++k;
  }
  std::string name = base + std::to_string(k);
  symbols_.insert_or_assign(name, Symbol{.type = type, .attrs = LocalAttr{}});
  ctx_.ssa_dsts->insert(name);
  return name;
}

// Appends to `out` the instructions, for the loop's preheader, that
// compute `a` with the induction variable at its value on entry, and
// returns the result, or none when a term can't be computed there. The
// sums take `root`'s type, and the products, the negation, and the
// zero extend take `unsigned int`.
std::optional<ir::Type_val> Reducer::start_value(const std::string& root, const Affine& a,
                                                 std::vector<ir::Type_instruction>& out) {
  const c99::Type_data_type uint_type = c99::UInt{};
  const bool root_unsigned = is_unsigned(ir::Var{.name = root}, &symbols_).value_or(true);
  const auto constant = [&](std::uint16_t k) {
    return ir::Type_val{*narrow_widened_arith::narrow_constant(
        ir::Constant{.const_ = ir::ConstInt{k}}, 2, root_unsigned)};
  };
  std::optional<ir::Type_val> acc;
  const auto add = [&](ir::Type_val v, bool subtract) {
    if (!acc && subtract) {
      const ir::Var neg{.name = fresh_typed(root + ".pre", uint_type)};
      out.push_back(ir::Unary{.op = ir::Negate{}, .src = std::move(v), .dst = neg});
      acc = neg;
    } else if (!acc) {
      acc = std::move(v);
    } else {
      const ir::Var dst{.name = fresh(root + ".pre", root)};
      out.push_back(binary(subtract ? BK::Subtract : BK::Add, *acc, std::move(v), dst));
      acc = dst;
    }
  };
  const auto add_times = [&](ir::Type_val v, std::uint16_t k) {
    if (k == 1 || k == 0xFFFF) {
      add(std::move(v), k == 0xFFFF);
      return;
    }
    const ir::Var product{.name = fresh_typed(root + ".pre", uint_type)};
    out.push_back(ir::Binary{.op = ir::Multiply{},
                             .src1 = std::move(v),
                             .src2 = ir::Constant{.const_ = ir::ConstUInt{k}},
                             .dst = product});
    add(product, false);
  };
  // The addresses go first, so that a sum starts from a pointer.
  for (const bool addresses : {true, false}) {
    for (const auto& [key, k] : a.terms) {
      if (k == 0 || (key.front() == '&') != addresses) {
        continue;
      }
      if (addresses) {
        const ir::Var dst{.name = fresh(root + ".pre", root)};
        out.push_back(ir::GetAddress{.operand = ir::Var{.name = key.substr(1)}, .dst = dst});
        add_times(dst, k);
        continue;
      }
      std::optional<ir::Type_val> v = clone(std::get<ir::Var>(a.values.at(key)).name, out);
      if (!v) {
        return std::nullopt;
      }
      add_times(*v, k);
    }
  }
  const Induction& iv = ivs_.at(a.iv);
  std::uint16_t sum = a.constant;
  const ir::Type_val* init = &iv.init;
  while (const auto* var = std::get_if<ir::Var>(init)) {
    const ir::Type_instruction* d = def_of(var->name);
    const auto* c = d != nullptr ? std::get_if<ir::Copy>(d) : nullptr;
    if (c == nullptr || (std::holds_alternative<ir::Var>(c->src) && width(c->src) != width(c->dst))) {
      break;
    }
    init = &c->src;
  }
  if (const std::optional<std::int64_t> k = const_value(*init)) {
    const std::int64_t x = a.extended || iv.width == 1 ? (*k & 0xFF) : *k;
    sum = static_cast<std::uint16_t>(sum + a.scale * x);
  } else {
    ir::Type_val x = iv.init;
    if (a.extended) {
      const ir::Var wide{.name = fresh_typed(root + ".pre", uint_type)};
      out.push_back(ir::ZeroExtend{.src = std::move(x), .dst = wide});
      x = wide;
    }
    add_times(std::move(x), a.scale);
  }
  if (!acc) {
    const ir::Var dst{.name = fresh(root + ".pre", root)};
    out.push_back(ir::Copy{.src = constant(sum), .dst = dst});
    acc = dst;
  } else if (sum != 0) {
    add(constant(sum), false);
  }
  return acc;
}

// Appends to `out` a copy, for the loop's preheader, of the
// instructions in the loop that compute `name`, with each induction
// variable replaced by its value on entry, and returns the copy's
// value, or none when an instruction can't be copied.
std::optional<ir::Type_val> Reducer::clone(const std::string& name,
                                           std::vector<ir::Type_instruction>& out) {
  if (const auto it = ivs_.find(name); it != ivs_.end()) {
    return it->second.init;
  }
  if (!defined_in(name, *body_)) {
    return ir::Var{.name = name};
  }
  if (const auto it = cloned_.find(name); it != cloned_.end()) {
    return it->second;
  }
  const ir::Type_instruction* def = def_of(name);
  if (!asdl::isa<ir::ZeroExtend, ir::SignExtend, ir::Truncate, ir::Copy, ir::Unary, ir::Binary,
                 ir::GetAddress>(*def)) {
    return std::nullopt;
  }
  std::map<std::string, ir::Type_val, std::less<>> operands;
  for (const std::string_view u : uses_in(*def)) {
    std::optional<ir::Type_val> v = clone(std::string(u), out);
    if (!v) {
      return std::nullopt;
    }
    operands.insert_or_assign(std::string(u), *v);
  }
  ir::Type_instruction copy =
      rewrite_uses_in(*def, [&](const ir::Type_val& v) -> std::optional<ir::Type_val> {
        const auto* var = std::get_if<ir::Var>(&v);
        if (var == nullptr) {
          return std::nullopt;
        }
        return operands.at(var->name);
      }).value_or(*def);
  const ir::Var dst{.name = fresh(name + ".pre", name)};
  std::visit(
      [&](auto& i) {
        if constexpr (requires { i.dst; }) {
          i.dst = dst;
        }
      },
      copy);
  out.push_back(std::move(copy));
  cloned_.insert_or_assign(name, dst);
  return dst;
}

bool Reducer::reduce_loop(int header, const PyIntSet& body) {
  body_ = &body;
  ivs_.clear();
  invariant_.clear();
  affine_.clear();
  cloned_.clear();

  int pre_id = -1;
  int latch_id = -1;
  for (const int p : cfg_.blocks.at(header).predecessors) {
    int& slot = body.contains(p) ? latch_id : pre_id;
    if (slot != -1) {
      return false;
    }
    slot = p;
  }
  if (pre_id == -1 || latch_id == -1 || latch_id == header) {
    return false;
  }
  BasicBlock& pre = *cfg_.blocks.find(pre_id);
  BasicBlock& latch = *cfg_.blocks.find(latch_id);
  BasicBlock& head = *cfg_.blocks.find(header);
  const std::optional<std::string> pre_label = label_of(pre);
  const std::optional<std::string> latch_label = label_of(latch);
  if (pre.successors != std::vector<int>{header} || !pre_label || !latch_label) {
    return false;
  }
  std::size_t phis_end = 1;
  for (; phis_end < head.instructions.size(); ++phis_end) {
    const auto* phi = std::get_if<ir::Phi>(&head.instructions[phis_end]);
    if (phi == nullptr) {
      break;
    }
    if (std::optional<Induction> iv = induction(*phi, *pre_label, *latch_label)) {
      ivs_.emplace(iv->name, std::move(*iv));
    }
  }
  if (ivs_.empty()) {
    return false;
  }

  // A value that the loop computes in affine form is reduced only when
  // an instruction reads it that is neither a `Truncate` nor the
  // computation of another affine value in the loop. A value read only
  // as its low byte costs less computed in one byte than stepped in two.
  // The values are taken in the order of the blocks and of the
  // instructions in them.
  std::map<std::string, std::size_t, std::less<>> plain_uses;
  for (const int bid : cfg_.block_order) {
    for (const auto& instr : cfg_.blocks.at(bid).instructions) {
      const std::optional<std::string_view> d = framework::dst_name(instr);
      const bool affine_reader = body.contains(bid) && d && !std::holds_alternative<ir::Phi>(instr) &&
                                 affine(std::string(*d)).has_value();
      if (!affine_reader && !std::holds_alternative<ir::Truncate>(instr)) {
        for (const std::string_view u : uses_in(instr)) {
          ++plain_uses[std::string(u)];
        }
      }
    }
  }
  struct Root {
    std::string name;
    Affine form;
  };
  bool calls = false;
  for (const auto bid : body.items()) {
    for (const auto& instr : cfg_.blocks.at(static_cast<int>(bid)).instructions) {
      calls = calls || asdl::isa<ir::FunctionCall, ir::IndirectCall>(instr);
    }
  }
  std::vector<Root> roots;
  for (const int bid : cfg_.block_order) {
    if (!body.contains(bid)) {
      continue;
    }
    for (const auto& instr : cfg_.blocks.at(bid).instructions) {
      const std::optional<std::string_view> d = framework::dst_name(instr);
      if (!d || std::holds_alternative<ir::Phi>(instr) || ivs_.contains(*d) ||
          !plain_uses.contains(*d)) {
        continue;
      }
      const std::optional<Affine> a = affine(std::string(*d));
      if (!a || a->scale == 0 || byte_width(ir::Var{.name = std::string(*d)}, &symbols_) != 2) {
        continue;
      }
      // An integer such as `i * 4 + j` is often an index that the
      // narrowing passes compute in a byte, and a multiply by a power of
      // two is a few shifts, so only a pointer, or an integer with a
      // multiply that takes a helper or several shifts and adds, gains
      // from a variable of its own.
      const Symbol* sym = symbols_.find(*d);
      const bool pointer = sym != nullptr && type_checking::is_pointer_type(sym->type);
      if (!pointer && (a->scale & (a->scale - 1)) == 0) {
        continue;
      }
      const Induction& iv = ivs_.at(a->iv);
      const auto stride = static_cast<std::uint16_t>(a->scale * iv.step);
      const bool unit = a->scale == 1 || a->scale == 0xFFFF;
      // A byte index with no scale reads through `(zp),Y` or `abs,X`
      // as it is. A wide index with no scale gains only when it adds a
      // base other than a constant and the step is an increment or a
      // decrement, which replaces the add of the base with `INC` or
      // `DEC`. Across a call the new variable has to sit in bytes that
      // the callee leaves alone, or be saved and restored, which costs
      // more than the increment saves.
      if (unit && (a->extended || !a->has_var_term() || (stride != 1 && stride != 0xFFFF) || calls)) {
        continue;
      }
      // A byte times a multiple of 256 is the byte moved into the high
      // byte, which costs less than stepping both bytes.
      if (a->extended && (a->scale & 0xFF) == 0) {
        continue;
      }
      if (feeds_split_table(*a) || (a->extended && !stays_in_byte(iv, header, body))) {
        continue;
      }
      roots.push_back({std::string(*d), *a});
    }
  }
  if (roots.empty()) {
    return false;
  }

  std::vector<ir::Type_instruction> init_code;
  std::vector<ir::Type_instruction> phis;
  std::vector<ir::Type_instruction> steps;
  // Each value reduced, with its new variable and the constant added to
  // that variable.
  std::map<std::string, std::pair<std::string, std::uint16_t>, std::less<>> replace;
  std::vector<std::pair<Affine, std::string>> made;
  for (const Root& root : roots) {
    // A constant from 0 to 255 stays out of the new variable and is
    // added back where the value was computed, so that values at
    // different offsets from one address share a variable and read it
    // through `(zp),Y`.
    Root r = root;
    std::uint16_t offset = 0;
    if (r.form.constant <= 0xFF) {
      offset = r.form.constant;
      r.form.constant = 0;
    }
    bool shared = false;
    for (const auto& [form, p] : made) {
      if (form.same_value(r.form)) {
        replace.insert_or_assign(r.name, std::pair{p, offset});
        shared = true;
        break;
      }
    }
    if (shared) {
      continue;
    }
    std::vector<ir::Type_instruction> code;
    const std::map<std::string, ir::Type_val, std::less<>> saved = cloned_;
    std::optional<ir::Type_val> start = start_value(r.name, r.form, code);
    if (!start) {
      cloned_ = saved;
      continue;
    }
    init_code.insert(init_code.end(), code.begin(), code.end());
    const Induction& iv = ivs_.at(r.form.iv);
    const std::string p = fresh(r.name + ".iv", r.name);
    const std::string next = fresh(r.name + ".ivn", r.name);
    const auto stride = static_cast<std::uint16_t>(r.form.scale * iv.step);
    const bool is_uns = is_unsigned(ir::Var{.name = r.name}, &symbols_).value_or(true);
    const std::optional<ir::Constant> c =
        narrow_widened_arith::narrow_constant(ir::Constant{.const_ = ir::ConstInt{stride}}, 2, is_uns);
    phis.push_back(ir::Phi{.dst = ir::Var{.name = p},
                           .args = {ir::PhiArg{.pred_label = *pre_label, .source = *start},
                                    ir::PhiArg{.pred_label = *latch_label, .source = ir::Var{.name = next}}}});
    steps.push_back(binary(BK::Add, ir::Var{.name = p}, *c, ir::Var{.name = next}));
    replace.insert_or_assign(r.name, std::pair{p, offset});
    made.emplace_back(r.form, p);
  }
  if (replace.empty()) {
    return false;
  }
  for (const auto& [name, at] : replace) {
    const auto& [p, offset] = at;
    const auto [bid, idx] = def_at_.at(name);
    ir::Type_instruction& def = cfg_.blocks.find(bid)->instructions[idx];
    if (offset == 0) {
      def = ir::Copy{.src = ir::Var{.name = p}, .dst = ir::Var{.name = name}};
    } else {
      const bool is_uns = is_unsigned(ir::Var{.name = name}, &symbols_).value_or(true);
      def = binary(BK::Add, ir::Var{.name = p},
                   *narrow_widened_arith::narrow_constant(ir::Constant{.const_ = ir::ConstInt{offset}}, 2,
                                                         is_uns),
                   ir::Var{.name = name});
    }
  }
  auto pre_at = pre.instructions.end();
  if (tac_cfg::is_terminator(pre.instructions.back())) {
    --pre_at;
  }
  pre.instructions.insert(pre_at, init_code.begin(), init_code.end());
  auto latch_at = latch.instructions.end();
  if (tac_cfg::is_terminator(latch.instructions.back())) {
    --latch_at;
  }
  latch.instructions.insert(latch_at, steps.begin(), steps.end());
  head.instructions.insert(head.instructions.begin() + static_cast<std::ptrdiff_t>(phis_end),
                           phis.begin(), phis.end());
  return true;
}

}  // namespace

tac_ast::Function reduce_induction_strength(tac_ast::Function fn, const PassContext& ctx) {
  if (ctx.ssa_dsts == nullptr || ctx.ssa_dsts->empty() || ctx.symbols == nullptr) {
    return fn;
  }
  Cfg cfg = tac_cfg::build_cfg(fn);
  bool changed = false;
  for (const auto& [header, body] : tac_cfg::natural_loops(cfg)) {
    // A change inserts instructions into the preheader, the header, and
    // the latch, which shifts the positions that `Reducer` records for
    // the definitions, so the pass stops at the first change. The next
    // round of the fixed point takes the other loops.
    Reducer reducer(cfg, ctx);
    if (reducer.reduce_loop(header, body)) {
      changed = true;
      break;
    }
  }
  if (!changed) {
    return fn;
  }
  return tac_cfg::cfg_to_function(fn, cfg);
}

}  // namespace c6502::passes
