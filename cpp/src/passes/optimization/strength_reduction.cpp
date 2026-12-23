#include "passes/optimization/strength_reduction.h"

#include <string>
#include <utility>
#include <vector>

#include "bit_precise.h"
#include "passes/optimization/value_range.h"
#include "passes/shift_cost.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using framework::PassContext;
using framework::RuleEnv;
using BK = ir::Kind_binary_operator;
using CK = ir::Kind_const;
using TK = c99::Kind_data_type;

const ir::Type_const* int_const(const ir::Type_val& v) {
  const auto* c = std::get_if<ir::Constant>(&v);
  if (c == nullptr) {
    return nullptr;
  }
  switch (ir::kind(c->const_)) {
    case CK::ConstChar:
    case CK::ConstUChar:
    case CK::ConstInt:
    case CK::ConstLong:
    case CK::ConstLongLong:
    case CK::ConstUInt:
    case CK::ConstULong:
    case CK::ConstULongLong:
      return &c->const_;
    default:
      return nullptr;
  }
}

asdl::Int raw(const ir::Type_const& c) { return *bit_precise::raw_value(c); }

int bit_length(asdl::Int v) {
  int n = 0;
  for (; v > 0; v >>= 1) {
    ++n;
  }
  return n;
}

std::optional<std::pair<int, asdl::Int>> power_of_two_const(const ir::Type_val& val) {
  const ir::Type_const* c = int_const(val);
  if (c == nullptr) {
    return std::nullopt;
  }
  const asdl::Int v = raw(*c);
  if (v <= 0 || (v & (v - 1)) != 0) {
    return std::nullopt;
  }
  return std::make_pair(bit_length(v) - 1, v);
}

ir::Type_val shift_count(int k) { return ir::Constant{.const_ = ir::ConstInt{k}}; }

std::string fresh_name(const PassContext& ctx, const std::string& base) {
  int k = 0;
  while (ctx.symbols->contains(base + ".sr" + std::to_string(k))) {
    ++k;
  }
  return base + ".sr" + std::to_string(k);
}

void register_temp(const PassContext& ctx, const std::string& like, const std::string& name) {
  if (!ctx.symbols->contains(name)) {
    ctx.symbols->insert_or_assign(name,
                                  Symbol{.type = ctx.symbols->at(like).type, .attrs = LocalAttr{}});
  }
  if (ctx.ssa_dsts != nullptr) {
    ctx.ssa_dsts->insert(name);
  }
}

ir::Var temp(const PassContext& ctx, const std::string& dst) {
  ir::Var t{.name = fresh_name(ctx, dst)};
  register_temp(ctx, dst, t.name);
  return t;
}

ir::Type_instruction binary(ir::Type_binary_operator op, ir::Type_val a, ir::Type_val b,
                            ir::Type_val dst) {
  return ir::Binary{.op = std::move(op), .src1 = std::move(a), .src2 = std::move(b),
                    .dst = std::move(dst)};
}

ir::Type_binary_operator add_or_subtract(bool subtract) {
  return subtract ? ir::Type_binary_operator{ir::Subtract{}} : ir::Type_binary_operator{ir::Add{}};
}

std::vector<std::pair<int, int>> non_adjacent_form(asdl::Int value) {
  std::vector<std::pair<int, int>> out;
  int k = 0;
  while (value != 0) {
    if ((value & 1) != 0) {
      const int d = 2 - static_cast<int>(value & 3);
      out.emplace_back(k, d);
      value -= d;
    }
    value >>= 1;
    ++k;
  }
  return out;
}

// Returns the set bits of `value` as (position, +1) digits, lowest first.
std::vector<std::pair<int, int>> binary_digits(asdl::Int value) {
  std::vector<std::pair<int, int>> out;
  for (int k = 0; value != 0; ++k, value >>= 1) {
    if ((value & 1) != 0) {
      out.emplace_back(k, 1);
    }
  }
  return out;
}

// Returns the size in bytes of Horner's form over `digits` on a byte in
// A, which is an ASL for each bit of shift and a CLC; ADC or SEC; SBC of
// the byte for each digit below the top one.
int horner_bytes(const std::vector<std::pair<int, int>>& digits) {
  return digits.back().first + 3 * (static_cast<int>(digits.size()) - 1);
}

// Returns a byte times a constant whose non-adjacent form has three
// digits below bit 8, the top one positive, in Horner's form. From the
// top digit down, the running value is shifted up to the next digit and
// `x` added or subtracted there, so 11, binary 1011, is
// `(((x << 2) + x) << 1) + x`. Each intermediate value is read only by
// the next step, so every one of them stays in A. A sum of shifted
// copies such as `(x << 4) - (x << 2) - x` keeps `x << 2` in a slot. The
// digits are the non-adjacent form's or the binary ones, whichever is
// shorter by `horner_bytes`, so 11 takes the binary 8 + 2 + 1 (9 bytes)
// over 16 - 4 - 1 (10 bytes).
std::optional<framework::Instrs> three_term_byte_multiply(const ir::Var& x,
                                                          const ir::Type_val& const_side,
                                                          const ir::Type_val& dst,
                                                          const PassContext& ctx) {
  const ir::Type_const* c = int_const(const_side);
  if (c == nullptr) {
    return std::nullopt;
  }
  const auto* dst_var = std::get_if<ir::Var>(&dst);
  if (ctx.symbols == nullptr || dst_var == nullptr) {
    return std::nullopt;
  }
  const Symbol* dst_sym = ctx.symbols->find(dst_var->name);
  if (dst_sym == nullptr || strength_reduction::scalar_int_size(dst_sym->type) != 1) {
    return std::nullopt;
  }
  std::vector<std::pair<int, int>> digits;
  for (const auto& d : non_adjacent_form(raw(*c) & 0xFF)) {
    if (d.first < 8) {
      digits.push_back(d);
    }
  }
  if (digits.size() != 3 || digits.back().second != 1) {
    return std::nullopt;
  }
  const auto bits = binary_digits(raw(*c) & 0xFF);
  if (horner_bytes(bits) < horner_bytes(digits)) {
    digits = bits;
  }
  framework::Instrs out;
  ir::Var r = x;
  for (std::size_t i = digits.size() - 1; i-- > 0;) {
    const ir::Var shifted = temp(ctx, dst_var->name);
    out.push_back(
        binary(ir::LeftShift{}, r, shift_count(digits[i + 1].first - digits[i].first), shifted));
    const bool last = i == 0 && digits[0].first == 0;
    const ir::Var sum = last ? *dst_var : temp(ctx, dst_var->name);
    out.push_back(binary(add_or_subtract(digits[i].second < 0), shifted, x, sum));
    r = sum;
  }
  if (digits[0].first != 0) {
    out.push_back(binary(ir::LeftShift{}, r, shift_count(digits[0].first), dst));
  }
  return out;
}

std::optional<framework::Instrs> two_term_multiply(const ir::Var& x,
                                                   const ir::Type_val& const_side,
                                                   const ir::Type_val& dst,
                                                   const PassContext& ctx) {
  const ir::Type_const* c = int_const(const_side);
  if (c == nullptr || raw(*c) <= 0) {
    return std::nullopt;
  }
  const auto* dst_var = std::get_if<ir::Var>(&dst);
  if (ctx.symbols == nullptr || dst_var == nullptr) {
    return std::nullopt;
  }
  const Symbol* dst_sym = ctx.symbols->find(dst_var->name);
  if (dst_sym == nullptr) {
    return std::nullopt;
  }
  const std::optional<int> size = strength_reduction::scalar_int_size(dst_sym->type);
  if (!size) {
    return std::nullopt;
  }
  const auto terms = strength_reduction::two_power_terms(raw(*c));
  if (!terms) {
    return std::nullopt;
  }
  std::vector<int> shifts;
  if (terms->b == 0) {
    shifts = {terms->a};
  } else {
    shifts = {terms->b, terms->a - terms->b};
  }
  for (const int k : shifts) {
    if (!inline_shift_ok(*size, k)) {
      return std::nullopt;
    }
  }
  framework::Instrs out;
  const ir::Var t = temp(ctx, dst_var->name);
  out.push_back(binary(ir::LeftShift{}, x, shift_count(shifts[0]), t));
  if (terms->b == 0) {
    out.push_back(binary(add_or_subtract(terms->subtract), t, x, dst));
    return out;
  }
  const ir::Var u = temp(ctx, dst_var->name);
  out.push_back(binary(ir::LeftShift{}, t, shift_count(shifts[1]), u));
  out.push_back(binary(add_or_subtract(terms->subtract), u, t, dst));
  return out;
}

// Returns whether `val` is 0 or 1 at the instruction `at`, as a compare's
// result or a `bool` is.
bool zero_or_one(const ir::Type_val& val, RuleEnv& env, std::size_t at, const PassContext& ctx) {
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    return env.def_of(ir::Type_val{v});
  };
  const value_range::Site site{.guards = &value_range::guards_of(env, ctx), .at = at};
  const auto r = value_range::range(val, def_of, ctx.symbols, ctx.ssa_dsts, &site);
  return r && r->lo >= 0 && r->hi <= 1;
}

// Returns the byte product of `x`, which is 0 or 1, and a constant `k`
// as `((x - 1) & k) ^ k`. `x - 1` is 0xFF or 0, the AND keeps `k` or nothing, and the
// XOR gives 0 or `k`. On `x` in A that is `SEC; SBC #1; AND #k; EOR #k`,
// 7 bytes, and the shifts and adds of `two_term_multiply` and
// `three_term_byte_multiply` park `x` in a slot and take more. The sums
// and differences of powers of two up to 4, which are 3, 5, and 6, are
// left to `two_term_multiply`, whose one or two `ASL`s cost no more.
std::optional<framework::Instrs> boolean_byte_multiply(const ir::Var& x,
                                                       const ir::Type_val& const_side,
                                                       const ir::Type_val& dst,
                                                       const PassContext& ctx) {
  const ir::Type_const* c = int_const(const_side);
  const auto* dst_var = std::get_if<ir::Var>(&dst);
  if (c == nullptr || ctx.symbols == nullptr || dst_var == nullptr) {
    return std::nullopt;
  }
  const Symbol* dst_sym = ctx.symbols->find(dst_var->name);
  if (dst_sym == nullptr || strength_reduction::scalar_int_size(dst_sym->type) != 1) {
    return std::nullopt;
  }
  const asdl::Int k = raw(*c) & 0xFF;
  if (k == 0) {
    return std::nullopt;
  }
  if (const auto terms = strength_reduction::two_power_terms(k); terms && terms->a <= 2) {
    return std::nullopt;
  }
  const auto constant = [&](asdl::Int v) {
    return ir::Type_val{ir::Constant{.const_ = bit_precise::with_value(*c, v)}};
  };
  framework::Instrs out;
  const ir::Var less = temp(ctx, dst_var->name);
  out.push_back(binary(ir::Subtract{}, x, constant(1), less));
  const ir::Var masked = temp(ctx, dst_var->name);
  out.push_back(binary(ir::BitwiseAnd{}, less, constant(k), masked));
  out.push_back(binary(ir::BitwiseXor{}, masked, constant(k), dst));
  return out;
}

std::optional<framework::Instrs> build_multiply(const ir::Binary& b, RuleEnv& env, std::size_t at,
                                                const PassContext& ctx) {
  if (asdl::isa<ir::Constant>(b.src1) && asdl::isa<ir::Constant>(b.src2)) {
    return std::nullopt;
  }
  const std::pair<const ir::Type_val*, const ir::Type_val*> orders[] = {{&b.src1, &b.src2},
                                                                       {&b.src2, &b.src1}};
  for (const auto& [var_side, const_side] : orders) {
    const auto c = power_of_two_const(*const_side);
    if (!c) {
      continue;
    }
    framework::Instrs out;
    if (c->first == 0) {
      out.push_back(ir::Copy{.src = *var_side, .dst = b.dst});
    } else {
      out.push_back(binary(ir::LeftShift{}, *var_side, shift_count(c->first), b.dst));
    }
    return out;
  }
  for (const auto& [var_side, const_side] : orders) {
    const auto* x = std::get_if<ir::Var>(var_side);
    if (x != nullptr && zero_or_one(*x, env, at, ctx)) {
      if (auto rewrite = boolean_byte_multiply(*x, *const_side, b.dst, ctx)) {
        return rewrite;
      }
    }
  }
  for (const auto& [var_side, const_side] : orders) {
    if (const auto* x = std::get_if<ir::Var>(var_side)) {
      auto rewrite = two_term_multiply(*x, *const_side, b.dst, ctx);
      if (!rewrite) {
        rewrite = three_term_byte_multiply(*x, *const_side, b.dst, ctx);
      }
      if (rewrite) {
        return rewrite;
      }
    }
  }
  return std::nullopt;
}

// The bytes and cycles of an unsigned shift of a byte in A by `k`, as
// `inline_left_shift_const` and `inline_right_shift_const` in
// tac_to_asm_arith.cpp lower it. A shift by 6 rotates through C and
// masks, and a shift by 7 is `ASL A; LDA #0; ROL A` or its mirror.
std::pair<int, int> byte_shift_cost(int k) {
  if (k == 6) {
    return {5, 8};
  }
  if (k == 7) {
    return {4, 6};
  }
  return {k, 2 * k};
}

// Returns the one shift and AND that give `(x >> a) << b` or
// `(x << a) >> b` of an unsigned byte, where the inner shift's result
// has no other reader, when they take fewer bytes than the two shifts,
// or as many bytes and fewer cycles. Both shifts keep the bits of `x`
// in one run, which a shift by the difference puts in place and the
// AND cuts to length. `(line >> 6) * 0x28` is `((line >> 6) << 3) +
// ((line >> 6) << 5)` after `two_term_multiply`, and `(line >> 6) << 3`
// is `(line >> 3) & 0x18`, 5 bytes against 8.
std::optional<framework::Instrs> fuse_byte_shifts(const ir::Binary& b, RuleEnv& env,
                                                  std::size_t at, const PassContext& ctx) {
  const auto* dst = std::get_if<ir::Var>(&b.dst);
  const auto* inner_var = std::get_if<ir::Var>(&b.src1);
  const ir::Type_const* outer_k = int_const(b.src2);
  if (dst == nullptr || inner_var == nullptr || outer_k == nullptr || ctx.symbols == nullptr ||
      ctx.ssa_dsts == nullptr || !ctx.ssa_dsts->contains(inner_var->name)) {
    return std::nullopt;
  }
  const auto is_ubyte = [&](const std::string& name) {
    const Symbol* sym = ctx.symbols->find(name);
    return sym != nullptr && strength_reduction::scalar_int_size(sym->type) == 1 &&
           value_range::is_unsigned_type(sym->type);
  };
  if (!is_ubyte(dst->name) || !is_ubyte(inner_var->name)) {
    return std::nullopt;
  }
  const std::size_t* uses = env.use_count.find(inner_var->name);
  if (uses == nullptr || *uses != 1) {
    return std::nullopt;
  }
  const auto* inner = std::get_if<ir::Binary>(env.def_of(b.src1));
  if (inner == nullptr) {
    return std::nullopt;
  }
  const bool outer_left = std::holds_alternative<ir::LeftShift>(b.op);
  const bool inner_left = std::holds_alternative<ir::LeftShift>(inner->op);
  if (outer_left == inner_left || !std::holds_alternative<ir::RightShift>(outer_left ? inner->op : b.op)) {
    return std::nullopt;
  }
  const ir::Type_const* inner_k = int_const(inner->src2);
  const auto* x = std::get_if<ir::Var>(&inner->src1);
  if (inner_k == nullptr || x == nullptr || !ctx.ssa_dsts->contains(x->name) || !is_ubyte(x->name)) {
    return std::nullopt;
  }
  // A Phi's value read past the inner shift may overlap the value that
  // its loop gives it next, which keeps SSA destruction from giving the
  // two one slot, so a Phi is only read where it was.
  const ir::Type_instruction* x_def = env.def_of(inner->src1);
  const auto inner_at = env.def_idx.find(inner_var->name);
  if (x_def != nullptr && std::holds_alternative<ir::Phi>(*x_def) &&
      (inner_at == env.def_idx.end() || inner_at->second + 1 != at)) {
    return std::nullopt;
  }
  const asdl::Int a = raw(*inner_k);
  const asdl::Int c = raw(*outer_k);
  if (a < 1 || a > 7 || c < 1 || c > 7) {
    return std::nullopt;
  }
  const int ka = static_cast<int>(a);
  const int kb = static_cast<int>(c);
  const int mask = inner_left ? ((0xFF << ka) & 0xFF) >> kb : ((0xFF >> ka) << kb) & 0xFF;
  // The new shift's count, positive to the left.
  const int d = inner_left ? ka - kb : kb - ka;
  const int natural = d >= 0 ? (0xFF << d) & 0xFF : 0xFF >> -d;
  const bool needs_and = (natural & ~mask) != 0;
  const auto [shift_bytes, shift_cycles] = byte_shift_cost(d >= 0 ? d : -d);
  const int new_bytes = shift_bytes + (needs_and ? 2 : 0);
  const int new_cycles = shift_cycles + (needs_and ? 2 : 0);
  const int old_bytes = byte_shift_cost(ka).first + byte_shift_cost(kb).first;
  const int old_cycles = byte_shift_cost(ka).second + byte_shift_cost(kb).second;
  if (new_bytes > old_bytes || (new_bytes == old_bytes && new_cycles >= old_cycles)) {
    return std::nullopt;
  }
  framework::Instrs out;
  ir::Type_val shifted = *x;
  if (d != 0) {
    const ir::Type_val into = needs_and ? ir::Type_val{temp(ctx, dst->name)} : b.dst;
    if (d > 0) {
      out.push_back(binary(ir::LeftShift{}, *x, shift_count(d), into));
    } else {
      out.push_back(binary(ir::RightShift{}, *x, shift_count(-d), into));
    }
    shifted = into;
  }
  if (needs_and) {
    out.push_back(binary(ir::BitwiseAnd{}, shifted, ir::Constant{.const_ = ir::ConstUChar{mask}},
                         b.dst));
  }
  return out;
}

bool is_unsigned(const ir::Type_val& val, const SymbolTable* symbols) {
  if (const auto* c = std::get_if<ir::Constant>(&val)) {
    return asdl::isa<ir::ConstUChar, ir::ConstUInt, ir::ConstULong, ir::ConstULongLong>(c->const_);
  }
  if (const auto* v = std::get_if<ir::Var>(&val)) {
    if (symbols == nullptr) {
      return false;
    }
    const Symbol* sym = symbols->find(v->name);
    if (sym == nullptr) {
      return false;
    }
    return asdl::isa<c99::UInt, c99::ULong, c99::ULongLong, c99::Char, c99::UChar, c99::Pointer>(
        sym->type);
  }
  return false;
}

bool nonnegative(const ir::Type_val& val, RuleEnv& env, std::size_t at, const PassContext& ctx) {
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    return env.def_of(ir::Type_val{v});
  };
  const value_range::Site site{.guards = &value_range::guards_of(env, ctx), .at = at};
  return value_range::max_value(val, def_of, ctx.symbols, ctx.ssa_dsts, &site).has_value();
}

std::optional<framework::Instrs> build_divide(const ir::Binary& b, RuleEnv& env, std::size_t at,
                                              const PassContext& ctx) {
  const auto c = power_of_two_const(b.src2);
  if (!c) {
    return std::nullopt;
  }
  framework::Instrs out;
  if (c->first == 0) {
    if (asdl::isa<ir::Constant>(b.src1)) {
      return std::nullopt;
    }
    out.push_back(ir::Copy{.src = b.src1, .dst = b.dst});
    return out;
  }
  if (!is_unsigned(b.src1, ctx.symbols) && !nonnegative(b.src1, env, at, ctx)) {
    return std::nullopt;
  }
  out.push_back(binary(ir::RightShift{}, b.src1, shift_count(c->first), b.dst));
  return out;
}

std::optional<ir::Type_const> zero_const(const ir::Type_val& val, const SymbolTable* symbols) {
  if (const ir::Type_const* c = int_const(val)) {
    return bit_precise::with_value(*c, 0);
  }
  if (asdl::isa<ir::Constant>(val)) {
    return std::nullopt;
  }
  const auto* v = std::get_if<ir::Var>(&val);
  if (v == nullptr || symbols == nullptr) {
    return std::nullopt;
  }
  const Symbol* sym = symbols->find(v->name);
  if (sym == nullptr) {
    return std::nullopt;
  }
  return strength_reduction::zero_for_c99_type(sym->type);
}

std::optional<framework::Instrs> build_modulo(const ir::Binary& b, RuleEnv& env, std::size_t at,
                                              const PassContext& ctx) {
  const auto c = power_of_two_const(b.src2);
  if (!c) {
    return std::nullopt;
  }
  framework::Instrs out;
  if (c->first == 0) {
    auto zero = zero_const(b.src1, ctx.symbols);
    if (!zero) {
      return std::nullopt;
    }
    out.push_back(ir::Copy{.src = ir::Constant{.const_ = std::move(*zero)}, .dst = b.dst});
    return out;
  }
  if (!is_unsigned(b.src1, ctx.symbols) && !nonnegative(b.src1, env, at, ctx)) {
    return std::nullopt;
  }
  const ir::Type_const& divisor = std::get<ir::Constant>(b.src2).const_;
  out.push_back(binary(ir::BitwiseAnd{}, b.src1,
                       ir::Constant{.const_ = bit_precise::with_value(divisor, c->second - 1)},
                       b.dst));
  return out;
}

}  // namespace

namespace strength_reduction {

std::optional<int> scalar_int_size(const c99::Type_data_type& t) {
  switch (c99::kind(t)) {
    case TK::Char:
    case TK::SChar:
    case TK::UChar:
      return 1;
    case TK::Int:
    case TK::UInt:
      return 2;
    case TK::Long:
    case TK::ULong:
      return 4;
    case TK::LongLong:
    case TK::ULongLong:
      return 8;
    default:
      return std::nullopt;
  }
}

std::optional<ir::Type_const> zero_for_c99_type(const c99::Type_data_type& t) {
  switch (c99::kind(t)) {
    case TK::Int:
      return ir::ConstInt{0};
    case TK::Long:
      return ir::ConstLong{0};
    case TK::LongLong:
      return ir::ConstLongLong{0};
    case TK::UInt:
      return ir::ConstUInt{0};
    case TK::ULong:
      return ir::ConstULong{0};
    case TK::ULongLong:
      return ir::ConstULongLong{0};
    case TK::Char:
    case TK::UChar:
      return ir::ConstUChar{0};
    case TK::SChar:
      return ir::ConstChar{0};
    default:
      return std::nullopt;
  }
}

std::optional<TwoPowerTerms> two_power_terms(asdl::Int value) {
  const asdl::Int low = value & -value;
  const asdl::Int rest = value - low;
  if (rest != 0 && (rest & (rest - 1)) == 0) {
    return TwoPowerTerms{bit_length(rest) - 1, bit_length(low) - 1, false};
  }
  const asdl::Int top = value + low;
  if ((top & (top - 1)) == 0) {
    return TwoPowerTerms{bit_length(top) - 1, bit_length(low) - 1, true};
  }
  return std::nullopt;
}

}  // namespace strength_reduction

tac_ast::Function reduce_strength(tac_ast::Function fn, const PassContext& ctx) {
  return framework::run_rules(
      std::move(fn),
      [&](const framework::Instrs& instrs, std::size_t i,
          RuleEnv& env) -> std::optional<std::pair<framework::Instrs, std::size_t>> {
        const auto* b = std::get_if<ir::Binary>(&instrs[i]);
        if (b == nullptr) {
          return std::nullopt;
        }
        std::optional<framework::Instrs> rep;
        switch (ir::kind(b->op)) {
          case BK::Multiply:
            rep = build_multiply(*b, env, i, ctx);
            break;
          case BK::Divide:
            rep = build_divide(*b, env, i, ctx);
            break;
          case BK::Modulo:
            rep = build_modulo(*b, env, i, ctx);
            break;
          case BK::LeftShift:
          case BK::RightShift:
            rep = fuse_byte_shifts(*b, env, i, ctx);
            break;
          default:
            break;
        }
        if (!rep) {
          return std::nullopt;
        }
        return std::make_pair(std::move(*rep), std::size_t{1});
      });
}

}  // namespace c6502::passes
