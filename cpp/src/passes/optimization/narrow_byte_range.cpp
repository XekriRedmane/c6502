#include "passes/optimization/narrow_byte_range.h"

#include <cstddef>
#include <optional>
#include <set>
#include <string>
#include <utility>

#include "bit_precise.h"
#include "builtin_functions.h"
#include "c99_ast.h"
#include "errors.h"
#include "passes/optimization/cfg.h"
#include "passes/optimization/cmp_zero_jump_fold.h"
#include "passes/optimization/strength_reduction.h"
#include "passes/optimization/value_range.h"
#include "passes/optimization/var_visit.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using framework::DefUseEnv;
using framework::DefUseRewrite;
using framework::Instrs;
using framework::PassContext;
using BK = ir::Kind_binary_operator;

bool is_volatile(const c99::Type_data_type& t) {
  const c99::Type_data_type* p = &t;
  while (const auto* c = std::get_if<c99::Const>(p)) {
    p = &*c->referenced_type;
  }
  return std::holds_alternative<c99::Volatile>(*p);
}

std::optional<asdl::Int> constant_value(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr || !bit_precise::raw_value(c->const_)) {
    return std::nullopt;
  }
  return bit_precise::const_value(c->const_);
}

struct Site {
  const PassContext& ctx;
  const DefUseEnv& env;
  std::ptrdiff_t use_idx;
  // The run's guards, built at the first query.
  std::optional<value_range::Guards>* guards;
};

value_range::Site range_site(const Site& s) {
  if (!*s.guards) {
    const auto& ins = s.env.instructions;
    s.guards->emplace(
        ins.size(), [&](std::size_t i) { return ins[i] ? &*ins[i] : nullptr; }, s.ctx.symbols,
        s.ctx.ssa_dsts);
  }
  return value_range::Site{.guards = &**s.guards, .at = static_cast<std::size_t>(s.use_idx)};
}

bool operand_ok(const ir::Type_val& v, int width, const PassContext& ctx) {
  if (std::holds_alternative<ir::Constant>(v)) {
    return true;
  }
  const auto* var = std::get_if<ir::Var>(&v);
  if (var == nullptr) {
    return false;
  }
  const Symbol* sym = ctx.symbols->find(var->name);
  return sym != nullptr && value_range::int_width(sym->type) == width && !is_volatile(sym->type);
}

std::optional<asdl::Int> bound(const ir::Type_val& v, const Site& s) {
  const value_range::DefOf def_of = [&](const ir::Var& var) { return s.env.def_of(var); };
  const value_range::Site site = range_site(s);
  return value_range::max_value(v, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
}

std::optional<ir::Var> extend_source(const ir::Type_val& v, const Site& s) {
  const auto* var = std::get_if<ir::Var>(&v);
  if (var == nullptr || !s.ctx.ssa_dsts->contains(var->name)) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = s.env.def_of(*var);
  const auto* ext = def != nullptr ? std::get_if<ir::ZeroExtend>(def) : nullptr;
  if (ext == nullptr) {
    return std::nullopt;
  }
  const auto* src = std::get_if<ir::Var>(&ext->src);
  if (src == nullptr) {
    return std::nullopt;
  }
  const Symbol* src_sym = s.ctx.symbols->find(src->name);
  if (src_sym == nullptr || value_range::int_width(src_sym->type) != 1 ||
      !value_range::is_unsigned_type(src_sym->type) || is_volatile(src_sym->type)) {
    return std::nullopt;
  }
  const std::size_t def_idx = s.env.def_idx.find(var->name)->second;
  if (!extend_source_unchanged(ext->src, ext->dst, static_cast<std::ptrdiff_t>(def_idx),
                               s.use_idx, s.env.instructions, s.ctx.ssa_dsts)) {
    return std::nullopt;
  }
  return *src;
}

bool byte_form(const ir::Type_val& v, const Site& s) {
  if (const auto* c = std::get_if<ir::Constant>(&v)) {
    const asdl::Int value = bit_precise::raw_value(c->const_).value_or(-1);
    return value >= 0 && value <= 0xFF;
  }
  return extend_source(v, s).has_value();
}

ir::Var temp(const PassContext& ctx, const std::string& base, const std::string& tag,
             const std::string* like = nullptr) {
  int k = 0;
  while (ctx.symbols->contains(base + "." + tag + std::to_string(k))) {
    ++k;
  }
  const std::string name = base + "." + tag + std::to_string(k);
  c99::Type_data_type t = c99::UChar{};
  if (like != nullptr) {
    const Symbol* sym = ctx.symbols->find(*like);
    if (sym == nullptr) {
      throw InternalError("narrow_byte_range: no symbol for " + *like);
    }
    t = sym->type;
  }
  ctx.symbols->insert_or_assign(name, Symbol{.type = std::move(t), .attrs = LocalAttr{}});
  ctx.ssa_dsts->insert(name);
  return ir::Var{.name = name};
}

ir::Type_val byte_of(const ir::Type_val& v, const Site& s, const std::string& base, Instrs& pre) {
  if (const auto* c = std::get_if<ir::Constant>(&v)) {
    const std::optional<asdl::Int> value = bit_precise::raw_value(c->const_);
    if (!value) {
      throw InternalError("narrow_byte_range: a floating constant as a byte");
    }
    return ir::Constant{.const_ = ir::ConstUChar{.value = *value}};
  }
  if (std::optional<ir::Var> src = extend_source(v, s)) {
    return *src;
  }
  ir::Var t = temp(s.ctx, base, "lo");
  pre.push_back(ir::Truncate{.src = v, .dst = t});
  return t;
}

DefUseRewrite narrowed(const ir::Type_binary_operator& op, ir::Type_val a, ir::Type_val b,
                       const ir::Var& dst, Instrs pre, const PassContext& ctx) {
  const ir::Var n = temp(ctx, dst.name, "nb");
  DefUseRewrite r;
  r.is_rewrite = true;
  r.is_list = true;
  r.replacement = std::move(pre);
  r.replacement.push_back(ir::Binary{.op = op, .src1 = std::move(a), .src2 = std::move(b), .dst = n});
  r.replacement.push_back(ir::ZeroExtend{.src = n, .dst = dst});
  return r;
}

std::optional<DefUseRewrite> multiply(const ir::Binary& binary, const ir::Var& dst, int width,
                                      const Site& s) {
  if (width != 2) {
    return std::nullopt;
  }
  if (!operand_ok(binary.src2, width, s.ctx)) {
    return std::nullopt;
  }
  const std::optional<asdl::Int> mb = bound(binary.src2, s);
  if (!mb || *mb > 0xFF) {
    return std::nullopt;
  }
  // An extend of a constant counts as a byte. Constant folding turns it
  // into a 2-byte constant, so rewriting the multiply around a new
  // extend would repeat on every round of the fixed point.
  const auto byte_or_extended_constant = [&](const ir::Type_val& v) {
    const auto* var = std::get_if<ir::Var>(&v);
    const ir::Type_instruction* def =
        var != nullptr && s.ctx.ssa_dsts->contains(var->name) ? s.env.def_of(*var) : nullptr;
    const auto* ext = def != nullptr ? std::get_if<ir::ZeroExtend>(def) : nullptr;
    return byte_form(v, s) ||
           (ext != nullptr && std::holds_alternative<ir::Constant>(ext->src) && byte_form(ext->src, s));
  };
  const bool forms[] = {byte_or_extended_constant(binary.src1), byte_or_extended_constant(binary.src2)};
  if (forms[0] && forms[1]) {
    return std::nullopt;
  }
  Instrs pre;
  std::vector<ir::Type_val> operands;
  const ir::Type_val* vals[] = {&binary.src1, &binary.src2};
  for (int k = 0; k < 2; ++k) {
    const ir::Type_val& v = *vals[k];
    if (forms[k]) {
      operands.push_back(v);
      continue;
    }
    ir::Type_val low = byte_of(v, s, dst.name, pre);
    const auto* var = std::get_if<ir::Var>(&v);
    if (var == nullptr) {
      throw InternalError("narrow_byte_range: a constant operand of a multiply as a Var");
    }
    const ir::Var wide = temp(s.ctx, dst.name, "nw", &var->name);
    pre.push_back(ir::ZeroExtend{.src = std::move(low), .dst = wide});
    operands.push_back(wide);
  }
  DefUseRewrite r;
  r.is_rewrite = true;
  r.is_list = true;
  r.replacement = std::move(pre);
  r.replacement.push_back(ir::Binary{
      .op = binary.op, .src1 = std::move(operands[0]), .src2 = std::move(operands[1]), .dst = dst});
  return r;
}

// A wide `+` or `-` whose result lies from 0 to 255 is the zero extend
// of the sum or difference of the operands' low bytes, since the low
// byte of a sum or a difference depends on the low bytes alone.
std::optional<DefUseRewrite> byte_sum(const ir::Binary& binary, const ir::Var& dst,
                                      const c99::Type_data_type& dst_type, int width,
                                      const Site& s) {
  if (std::holds_alternative<ir::Constant>(binary.src1) &&
      std::holds_alternative<ir::Constant>(binary.src2)) {
    return std::nullopt;
  }
  if (!operand_ok(binary.src1, width, s.ctx) || !operand_ok(binary.src2, width, s.ctx)) {
    return std::nullopt;
  }
  const value_range::DefOf def_of = [&](const ir::Var& var) { return s.env.def_of(var); };
  const value_range::Site site = range_site(s);
  const auto r =
      value_range::def_range(binary, dst_type, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
  if (!r || r->lo < 0 || r->hi > 0xFF) {
    return std::nullopt;
  }
  Instrs pre;
  const auto low = [&](const ir::Type_val& v) -> ir::Type_val {
    if (const auto* c = std::get_if<ir::Constant>(&v)) {
      const std::optional<asdl::Int> value = bit_precise::raw_value(c->const_);
      if (!value) {
        throw InternalError("narrow_byte_range: a floating constant in a sum");
      }
      return ir::Constant{.const_ = ir::ConstUChar{.value = *value & 0xFF}};
    }
    return byte_of(v, s, dst.name, pre);
  };
  ir::Type_val a = low(binary.src1);
  ir::Type_val b = low(binary.src2);
  return narrowed(binary.op, std::move(a), std::move(b), dst, std::move(pre), s.ctx);
}

// A sign extend of a value that is never negative is its zero extend,
// which the indexed forms take as an index.
std::optional<DefUseRewrite> unsigned_extend(const ir::SignExtend& ext, const Site& s) {
  const auto* src = std::get_if<ir::Var>(&ext.src);
  if (src == nullptr || s.ctx.symbols == nullptr || s.ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const value_range::DefOf def_of = [&](const ir::Var& var) { return s.env.def_of(var); };
  const value_range::Site site = range_site(s);
  const auto r = value_range::range(ext.src, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
  if (!r || r->lo < 0) {
    return std::nullopt;
  }
  return DefUseRewrite::one(ir::ZeroExtend{.src = ext.src, .dst = ext.dst});
}

// A pointer plus the sign extend of a value that is never negative at
// the add reads a new zero extend of the value, made just before the
// add. The extend itself stays, since the value may be negative where
// the extend is, as when the extend also feeds the test `i < 0` that
// guards the add.
std::optional<DefUseRewrite> unsigned_index(const ir::Binary& binary, const Site& s) {
  const Symbol* dst_sym = nullptr;
  if (const auto* dst = std::get_if<ir::Var>(&binary.dst)) {
    dst_sym = s.ctx.symbols->find(dst->name);
  }
  if (dst_sym == nullptr || !std::holds_alternative<c99::Pointer>(dst_sym->type)) {
    return std::nullopt;
  }
  const value_range::DefOf def_of = [&](const ir::Var& var) { return s.env.def_of(var); };
  ir::Type_val operands[] = {binary.src1, binary.src2};
  Instrs pre;
  for (ir::Type_val& v : operands) {
    const auto* var = std::get_if<ir::Var>(&v);
    if (var == nullptr || !s.ctx.ssa_dsts->contains(var->name)) {
      continue;
    }
    const ir::Type_instruction* def = s.env.def_of(*var);
    const auto* ext = def != nullptr ? std::get_if<ir::SignExtend>(def) : nullptr;
    const auto* src = ext != nullptr ? std::get_if<ir::Var>(&ext->src) : nullptr;
    if (src == nullptr || !s.ctx.ssa_dsts->contains(src->name)) {
      continue;
    }
    const value_range::Site site = range_site(s);
    const auto r = value_range::range(*src, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
    if (!r || r->lo < 0) {
      continue;
    }
    const ir::Var z = temp(s.ctx, var->name, "ze", &var->name);
    pre.push_back(ir::ZeroExtend{.src = *src, .dst = z});
    v = z;
  }
  if (pre.empty()) {
    return std::nullopt;
  }
  DefUseRewrite r;
  r.is_rewrite = true;
  r.is_list = true;
  r.replacement = std::move(pre);
  r.replacement.push_back(ir::Binary{.op = binary.op,
                                     .src1 = std::move(operands[0]),
                                     .src2 = std::move(operands[1]),
                                     .dst = binary.dst});
  return r;
}

bool is_compare(BK op) {
  switch (op) {
    case BK::Equal:
    case BK::NotEqual:
    case BK::LessThan:
    case BK::LessOrEqual:
    case BK::GreaterThan:
    case BK::GreaterOrEqual:
      return true;
    default:
      return false;
  }
}

// Returns the result of `a op b` when the operands' ranges decide it,
// or none. The test is signed only when both operands are, and an
// unsigned test is decided only on nonnegative ranges, where the two
// readings of the bits agree.
std::optional<bool> decided_compare(BK op, const ir::Type_val& a, const ir::Type_val& b,
                                    const Site& s) {
  if (s.ctx.symbols == nullptr || s.ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const auto is_signed = [&](const ir::Type_val& v) -> std::optional<bool> {
    if (const auto* c = std::get_if<ir::Constant>(&v)) {
      if (!bit_precise::raw_value(c->const_)) {
        return std::nullopt;
      }
      return !asdl::isa<ir::ConstUChar, ir::ConstUInt, ir::ConstULong, ir::ConstULongLong>(
          c->const_);
    }
    const Symbol* sym = s.ctx.symbols->find(std::get<ir::Var>(v).name);
    if (sym == nullptr || !value_range::int_width(sym->type)) {
      return std::nullopt;
    }
    return !value_range::is_unsigned_type(sym->type);
  };
  const auto sa = is_signed(a);
  const auto sb = is_signed(b);
  if (!sa || !sb) {
    return std::nullopt;
  }
  const value_range::DefOf def_of = [&](const ir::Var& var) { return s.env.def_of(var); };
  const value_range::Site site = range_site(s);
  const auto ra = value_range::range(a, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
  const auto rb = value_range::range(b, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
  if (!ra || !rb || (!(*sa && *sb) && (ra->lo < 0 || rb->lo < 0))) {
    return std::nullopt;
  }
  switch (op) {
    case BK::LessThan:
      return ra->hi < rb->lo    ? std::optional(true)
             : ra->lo >= rb->hi ? std::optional(false)
                                : std::nullopt;
    case BK::LessOrEqual:
      return ra->hi <= rb->lo  ? std::optional(true)
             : ra->lo > rb->hi ? std::optional(false)
                               : std::nullopt;
    case BK::GreaterThan:
      return ra->lo > rb->hi    ? std::optional(true)
             : ra->hi <= rb->lo ? std::optional(false)
                                : std::nullopt;
    case BK::GreaterOrEqual:
      return ra->lo >= rb->hi  ? std::optional(true)
             : ra->hi < rb->lo ? std::optional(false)
                               : std::nullopt;
    case BK::Equal:
    case BK::NotEqual: {
      std::optional<bool> equal;
      if (ra->lo == ra->hi && rb->lo == rb->hi && ra->lo == rb->lo) {
        equal = true;
      } else if (ra->hi < rb->lo || rb->hi < ra->lo) {
        equal = false;
      }
      if (!equal) {
        return std::nullopt;
      }
      return op == BK::Equal ? *equal : !*equal;
    }
    default:
      return std::nullopt;
  }
}

// The low bytes of the operands of a wide compare whose operands both
// lie from 0 to 255, which compare unsigned the way the wide values do
// whatever their signedness, with the truncates they need in `pre`.
struct ByteOperands {
  Instrs pre;
  ir::Type_val a;
  ir::Type_val b;
};

std::optional<ByteOperands> byte_compare(const ir::Type_val& a, const ir::Type_val& b,
                                         const Site& s) {
  const ir::Var* var = std::get_if<ir::Var>(&a);
  if (var == nullptr) {
    var = std::get_if<ir::Var>(&b);
  }
  if (var == nullptr || s.ctx.symbols == nullptr || s.ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const Symbol* sym = s.ctx.symbols->find(var->name);
  const std::optional<int> width =
      sym != nullptr ? value_range::int_width(sym->type) : std::nullopt;
  if (!width || *width == 1) {
    return std::nullopt;
  }
  const value_range::DefOf def_of = [&](const ir::Var& v) { return s.env.def_of(v); };
  const value_range::Site site = range_site(s);
  ByteOperands out;
  ir::Type_val* slots[] = {&out.a, &out.b};
  const ir::Type_val* vals[] = {&a, &b};
  for (int k = 0; k < 2; ++k) {
    const ir::Type_val& v = *vals[k];
    if (const auto* c = std::get_if<ir::Constant>(&v)) {
      const auto value = bit_precise::raw_value(c->const_);
      const auto r = value_range::range(v, def_of, s.ctx.symbols, s.ctx.ssa_dsts);
      if (!value || !r || r->lo < 0 || r->hi > 0xFF) {
        return std::nullopt;
      }
      *slots[k] = ir::Constant{.const_ = ir::ConstUChar{.value = *value}};
      continue;
    }
    if (!operand_ok(v, *width, s.ctx)) {
      return std::nullopt;
    }
    const auto r = value_range::range(v, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
    if (!r || r->lo < 0 || r->hi > 0xFF) {
      return std::nullopt;
    }
  }
  for (int k = 0; k < 2; ++k) {
    if (std::holds_alternative<ir::Var>(*vals[k])) {
      *slots[k] = byte_of(*vals[k], s, var->name, out.pre);
    }
  }
  return out;
}

// Returns whether no path from the instruction at `from` to the one at
// `to` writes memory or the variable `name`: every instruction between
// them only computes, reads, jumps, or returns, none of them writes
// `name`, and each label between them is reached only from
// instructions between them, so that every path from `from` to `to`
// stays among them.
bool no_write_between(const DefUseEnv& env, std::string_view name, std::size_t from,
                      std::size_t to) {
  std::set<std::string, std::less<>> inside;
  for (std::size_t i = from + 1; i < to; ++i) {
    const auto& ins = env.instructions[i];
    if (!ins) {
      return false;
    }
    for (const std::string_view def : defs_in(*ins)) {
      if (def == name) {
        return false;
      }
    }
    switch (ir::kind(*ins)) {
      case ir::Kind_instruction::Label:
        inside.insert(std::get<ir::Label>(*ins).name);
        break;
      case ir::Kind_instruction::FunctionCall:
        if (std::get<ir::FunctionCall>(*ins).name != builtin_functions::kUnreachable) {
          return false;
        }
        break;
      case ir::Kind_instruction::Binary:
      case ir::Kind_instruction::Unary:
      case ir::Kind_instruction::Copy:
      case ir::Kind_instruction::Truncate:
      case ir::Kind_instruction::ZeroExtend:
      case ir::Kind_instruction::SignExtend:
      case ir::Kind_instruction::IndexedLoad:
      case ir::Kind_instruction::Phi:
      case ir::Kind_instruction::Jump:
      case ir::Kind_instruction::JumpIfTrue:
      case ir::Kind_instruction::JumpIfFalse:
      case ir::Kind_instruction::JumpIfCmp:
      case ir::Kind_instruction::JumpIfMasked:
      case ir::Kind_instruction::Ret:
        break;
      default:
        return false;
    }
  }
  for (std::size_t i = 0; i < env.instructions.size(); ++i) {
    if (from < i && i < to) {
      continue;
    }
    const auto& ins = env.instructions[i];
    const std::string* target = ins ? tac_cfg::jump_target(*ins) : nullptr;
    if (target != nullptr && inside.contains(*target)) {
      return false;
    }
  }
  return true;
}

// A store of a constant from 0 to 255, or of the zero extend of a byte,
// to an element whose bytes above the first already hold zero writes
// only the low byte. That is so when an
// earlier load of the same element gave a value from 0 to 255, as a
// test that `unreachable()` guards can prove, and no path from the load
// to the store writes memory or the variable the store names. A scalar
// static read through a pointer is such a variable, and a `Copy` writes
// it.
std::optional<DefUseRewrite> kept_high_store(const ir::IndexedSymbolStore& store, const Site& s) {
  if (store.is_volatile || s.ctx.symbols == nullptr || s.ctx.ssa_dsts == nullptr ||
      !std::holds_alternative<ir::Constant>(store.index)) {
    return std::nullopt;
  }
  ir::Type_val low;
  int width = 0;
  if (const auto* c = std::get_if<ir::Constant>(&store.src)) {
    const std::optional<asdl::Int> value = bit_precise::raw_value(c->const_);
    const auto layout = bit_precise::integer_const_layout(c->const_);
    width = layout ? layout->bytes : 0;
    if (!value || *value < 0 || *value > 0xFF) {
      return std::nullopt;
    }
    low = ir::Constant{.const_ = ir::ConstUChar{.value = *value}};
  } else {
    const auto* w = std::get_if<ir::Var>(&store.src);
    const ir::Type_instruction* def =
        w != nullptr && s.ctx.ssa_dsts->contains(w->name) ? s.env.def_of(*w) : nullptr;
    const auto* ext = def != nullptr ? std::get_if<ir::ZeroExtend>(def) : nullptr;
    const Symbol* sym = w != nullptr ? s.ctx.symbols->find(w->name) : nullptr;
    if (ext == nullptr || sym == nullptr || is_volatile(sym->type)) {
      return std::nullopt;
    }
    width = value_range::int_width(sym->type).value_or(0);
    const auto* src = std::get_if<ir::Var>(&ext->src);
    const Symbol* src_sym = src != nullptr ? s.ctx.symbols->find(src->name) : nullptr;
    if (src_sym == nullptr || value_range::int_width(src_sym->type) != 1 ||
        !s.ctx.ssa_dsts->contains(src->name)) {
      return std::nullopt;
    }
    low = *src;
  }
  if (width < 2) {
    return std::nullopt;
  }
  const auto at = static_cast<std::size_t>(s.use_idx);
  for (std::size_t i = at; i-- > 0;) {
    const auto& ins = s.env.instructions[i];
    const auto* load = ins ? std::get_if<ir::IndexedLoad>(&*ins) : nullptr;
    if (load == nullptr || load->name != store.name || !(load->index == store.index) ||
        load->offset != store.offset || load->plane != 0 || load->is_volatile) {
      continue;
    }
    const auto* v = std::get_if<ir::Var>(&load->dst);
    const Symbol* v_sym = v != nullptr ? s.ctx.symbols->find(v->name) : nullptr;
    if (v_sym == nullptr || value_range::int_width(v_sym->type) != width ||
        !s.ctx.ssa_dsts->contains(v->name) || !no_write_between(s.env, store.name, i, at)) {
      return std::nullopt;
    }
    const value_range::DefOf def_of = [&](const ir::Var& var) { return s.env.def_of(var); };
    const value_range::Site site = range_site(s);
    const auto r = value_range::range(*v, def_of, s.ctx.symbols, s.ctx.ssa_dsts, &site);
    if (!r || r->lo < 0 || r->hi > 0xFF) {
      return std::nullopt;
    }
    return DefUseRewrite::one(ir::IndexedSymbolStore{.name = store.name,
                                                     .index = store.index,
                                                     .src = std::move(low),
                                                     .is_volatile = false,
                                                     .offset = store.offset});
  }
  return std::nullopt;
}

std::optional<DefUseRewrite> rewrite(const ir::Type_instruction& instr, const DefUseEnv& env,
                                     const PassContext& ctx, std::size_t at,
                                     std::optional<value_range::Guards>& guards) {
  const Site s{ctx, env, static_cast<std::ptrdiff_t>(at), &guards};
  if (const auto* ext = std::get_if<ir::SignExtend>(&instr)) {
    return unsigned_extend(*ext, s);
  }
  if (const auto* store = std::get_if<ir::IndexedSymbolStore>(&instr)) {
    return kept_high_store(*store, s);
  }
  if (const auto* jump = std::get_if<ir::JumpIfCmp>(&instr)) {
    if (!is_compare(ir::kind(jump->op))) {
      return std::nullopt;
    }
    if (const auto taken = decided_compare(ir::kind(jump->op), jump->src1, jump->src2, s)) {
      if (*taken) {
        return DefUseRewrite::one(ir::Jump{.target = jump->target});
      }
      DefUseRewrite dropped;
      dropped.is_list = true;
      return dropped;
    }
    std::optional<ByteOperands> ops = byte_compare(jump->src1, jump->src2, s);
    if (!ops) {
      return std::nullopt;
    }
    DefUseRewrite r;
    r.is_rewrite = true;
    r.is_list = true;
    r.replacement = std::move(ops->pre);
    r.replacement.push_back(ir::JumpIfCmp{.op = jump->op,
                                          .src1 = std::move(ops->a),
                                          .src2 = std::move(ops->b),
                                          .target = jump->target});
    return r;
  }
  const auto* binary = std::get_if<ir::Binary>(&instr);
  if (binary == nullptr) {
    return std::nullopt;
  }
  const BK op = ir::kind(binary->op);
  if (op == BK::Add && ctx.symbols != nullptr && ctx.ssa_dsts != nullptr) {
    if (auto r = unsigned_index(*binary, s)) {
      return r;
    }
  }
  if (is_compare(op)) {
    if (const auto result = decided_compare(op, binary->src1, binary->src2, s)) {
      const auto* dst = std::get_if<ir::Var>(&binary->dst);
      const Symbol* sym = dst != nullptr ? ctx.symbols->find(dst->name) : nullptr;
      const auto width = sym != nullptr ? value_range::int_width(sym->type) : std::nullopt;
      if (width) {
        const ir::Type_const value = bit_precise::make_const(
            *width, !value_range::is_unsigned_type(sym->type), *result ? 1 : 0);
        return DefUseRewrite::one(
            ir::Copy{.src = ir::Constant{.const_ = value}, .dst = binary->dst});
      }
    }
    std::optional<ByteOperands> ops = byte_compare(binary->src1, binary->src2, s);
    if (!ops) {
      return std::nullopt;
    }
    DefUseRewrite r;
    r.is_rewrite = true;
    r.is_list = true;
    r.replacement = std::move(ops->pre);
    r.replacement.push_back(ir::Binary{.op = binary->op,
                                       .src1 = std::move(ops->a),
                                       .src2 = std::move(ops->b),
                                       .dst = binary->dst});
    return r;
  }
  if (op != BK::Divide && op != BK::Modulo && op != BK::RightShift && op != BK::Multiply &&
      op != BK::LeftShift && op != BK::Add && op != BK::Subtract) {
    return std::nullopt;
  }
  const auto* dst = std::get_if<ir::Var>(&binary->dst);
  if (dst == nullptr) {
    return std::nullopt;
  }
  if (ctx.symbols == nullptr || ctx.ssa_dsts == nullptr) {
    return std::nullopt;
  }
  const Symbol* dst_sym = ctx.symbols->find(dst->name);
  if (dst_sym == nullptr) {
    return std::nullopt;
  }
  const c99::Type_data_type dst_type = dst_sym->type;
  const std::optional<int> width = value_range::int_width(dst_type);
  if (!width || *width == 1) {
    return std::nullopt;
  }
  if (op == BK::Add || op == BK::Subtract) {
    return byte_sum(*binary, *dst, dst_type, *width, s);
  }
  const ir::Type_val& a = binary->src1;
  const ir::Type_val& b = binary->src2;
  if (!operand_ok(a, *width, ctx)) {
    return std::nullopt;
  }
  const std::optional<asdl::Int> ma = bound(a, s);
  if (!ma || *ma > 0xFF) {
    return std::nullopt;
  }
  if (op == BK::Multiply) {
    return multiply(*binary, *dst, *width, s);
  }
  if (op == BK::LeftShift) {
    const std::optional<asdl::Int> count = constant_value(b);
    if (!count || *count < 0 || *count > 7 || (*ma << static_cast<int>(*count)) > 0xFF) {
      return std::nullopt;
    }
    Instrs pre;
    ir::Type_val low = byte_of(a, s, dst->name, pre);
    return narrowed(binary->op, std::move(low), ir::Constant{.const_ = ir::ConstUChar{.value = *count}},
                    *dst, std::move(pre), ctx);
  }
  if (op == BK::RightShift) {
    const std::optional<asdl::Int> count = constant_value(b);
    if (count && *count >= 8) {
      const std::optional<ir::Type_const> zero = strength_reduction::zero_for_c99_type(dst_type);
      if (!zero) {
        throw InternalError("narrow_byte_range: no zero constant for the shift's type");
      }
      return DefUseRewrite::one(ir::Copy{.src = ir::Constant{.const_ = *zero}, .dst = *dst});
    }
    if (count && *count < 0) {
      return std::nullopt;
    }
    Instrs pre;
    ir::Type_val low = byte_of(a, s, dst->name, pre);
    ir::Type_val count_val = b;
    if (std::optional<ir::Var> src = extend_source(b, s)) {
      count_val = *src;
    }
    return narrowed(binary->op, std::move(low), std::move(count_val), *dst, std::move(pre), ctx);
  }
  if (std::holds_alternative<ir::Constant>(b)) {
    const std::optional<asdl::Int> c = constant_value(b);
    if (!c || *c < 1 || *c > 0xFF) {
      return std::nullopt;
    }
  } else {
    if (!operand_ok(b, *width, ctx)) {
      return std::nullopt;
    }
    const std::optional<asdl::Int> mb = bound(b, s);
    if (!mb || *mb > 0xFF) {
      return std::nullopt;
    }
  }
  Instrs pre;
  ir::Type_val low_a = byte_of(a, s, dst->name, pre);
  ir::Type_val low_b = byte_of(b, s, dst->name, pre);
  return narrowed(binary->op, std::move(low_a), std::move(low_b), *dst, std::move(pre), ctx);
}

}  // namespace

ir::Function narrow_byte_range(ir::Function fn, const PassContext& ctx) {
  std::size_t next = 0;
  std::optional<value_range::Guards> guards;
  return framework::run_def_use(std::move(fn), ctx,
                                [&](const ir::Type_instruction& instr, const DefUseEnv& env) {
                                  return rewrite(instr, env, ctx, next++, guards);
                                });
}

}  // namespace c6502::passes
