#include "passes/optimization/narrow_widened_arith.h"

#include <algorithm>
#include <string>
#include <string_view>
#include <utility>

#include "bit_precise.h"
#include "errors.h"
#include "passes/optimization/var_visit.h"
#include "passes/shift_cost.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using K = ir::Kind_instruction;

bool is_volatile_type(const c99::Type_data_type& t) {
  const c99::Type_data_type* p = &t;
  while (const auto* c = std::get_if<c99::Const>(p)) {
    p = &*c->referenced_type;
  }
  return std::holds_alternative<c99::Volatile>(*p);
}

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

bool ends_block_or_writes_memory(const ir::Type_instruction& instr) {
  switch (ir::kind(instr)) {
    case K::Label:
    case K::Ret:
    case K::Jump:
    case K::JumpIfTrue:
    case K::JumpIfFalse:
    case K::JumpIfCmp:
    case K::JumpIfMasked:
    case K::FunctionCall:
    case K::IndirectCall:
    case K::Store:
    case K::IndexedStore:
    case K::IndexedSymbolStore:
    case K::IndirectIndexedStore:
      return true;
    default:
      return false;
  }
}

}  // namespace

bool var_unchanged(const ir::Var& var, std::size_t start, std::size_t end,
                   const framework::DefUseEnv& env, const framework::PassContext& ctx) {
  if (ctx.ssa_dsts->contains(var.name)) {
    return true;
  }
  const Symbol* sym = ctx.symbols->find(var.name);
  if (sym == nullptr || is_volatile_type(sym->type) || start >= end) {
    return false;
  }
  for (std::size_t k = start + 1; k < end; ++k) {
    const auto& entry = env.instructions[k];
    if (!entry || ends_block_or_writes_memory(*entry)) {
      return false;
    }
    for (const auto name : defs_in(*entry)) {
      if (name == var.name) {
        return false;
      }
    }
  }
  return true;
}

}  // namespace c6502::passes

namespace c6502::passes::narrow_widened_arith {

namespace {
namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
using DK = c99::Kind_data_type;
}  // namespace

void register_temp(const framework::PassContext& ctx, std::string_view like,
                   const std::string& name) {
  if (!ctx.symbols->contains(name)) {
    const Symbol* src = ctx.symbols->find(like);
    if (src == nullptr) {
      throw InternalError("register_temp: no symbol for " + std::string(like));
    }
    c99::Type_data_type type = src->type;
    ctx.symbols->insert_or_assign(name, Symbol{.type = std::move(type), .attrs = LocalAttr{}});
  }
  ctx.ssa_dsts->insert(name);
}

std::optional<ir::Constant> narrow_constant(const ir::Constant& c, int width, bool is_unsigned) {
  const std::optional<asdl::Int> raw = bit_precise::raw_value(c.const_);
  if (!raw) {
    return std::nullopt;
  }
  if (width != 1 && width != 2 && width != 4 && width != 8) {
    return std::nullopt;
  }
  const asdl::Int modulus = asdl::Int(1) << (8 * width);
  const asdl::Int masked = asdl::floor_mod(*raw, modulus);
  const asdl::Int half = modulus >> 1;
  const asdl::Int as_signed = masked < half ? masked : masked - modulus;
  switch (width) {
    case 1:
      if (is_unsigned) {
        return ir::Constant{.const_ = ir::ConstUChar{.value = masked}};
      }
      return ir::Constant{.const_ = ir::ConstChar{.value = as_signed}};
    case 2:
      if (is_unsigned) {
        return ir::Constant{.const_ = ir::ConstUInt{.value = masked}};
      }
      return ir::Constant{.const_ = ir::ConstInt{.value = as_signed}};
    case 4:
      if (is_unsigned) {
        return ir::Constant{.const_ = ir::ConstULong{.value = masked}};
      }
      return ir::Constant{.const_ = ir::ConstLong{.value = as_signed}};
    default:
      if (is_unsigned) {
        return ir::Constant{.const_ = ir::ConstULongLong{.value = masked}};
      }
      return ir::Constant{.const_ = ir::ConstLongLong{.value = as_signed}};
  }
}

std::optional<int> byte_width(const ir::Var& v, const SymbolTable* symbols) {
  if (symbols == nullptr) {
    return std::nullopt;
  }
  const Symbol* sym = symbols->find(v.name);
  if (sym == nullptr) {
    return std::nullopt;
  }
  switch (c99::kind(strip(sym->type))) {
    case DK::Char:
    case DK::SChar:
    case DK::UChar:
      return 1;
    case DK::Int:
    case DK::UInt:
    case DK::Pointer:
      return 2;
    case DK::Long:
    case DK::ULong:
    case DK::Float:
      return 4;
    case DK::LongLong:
    case DK::ULongLong:
    case DK::Double:
      return 8;
    default:
      return std::nullopt;
  }
}

std::optional<bool> is_unsigned(const ir::Var& v, const SymbolTable* symbols) {
  if (symbols == nullptr) {
    return std::nullopt;
  }
  const Symbol* sym = symbols->find(v.name);
  if (sym == nullptr) {
    return std::nullopt;
  }
  switch (c99::kind(strip(sym->type))) {
    case DK::Char:
    case DK::UChar:
    case DK::UInt:
    case DK::Pointer:
    case DK::ULong:
    case DK::ULongLong:
      return true;
    case DK::SChar:
    case DK::Int:
    case DK::Long:
    case DK::LongLong:
      return false;
    default:
      return std::nullopt;
  }
}

}  // namespace c6502::passes::narrow_widened_arith

namespace c6502::passes {

namespace {

namespace ir = ::c6502::tac_ast;
using framework::DefUseEnv;
using framework::DefUseRewrite;
using framework::Instrs;
using framework::PassContext;
using BK = ir::Kind_binary_operator;
using UseCounts = OrderedMap<std::string, std::size_t>;
using narrow_widened_arith::byte_width;
using narrow_widened_arith::is_unsigned;

std::size_t count_of(const UseCounts& counts, std::string_view name) {
  const std::size_t* n = counts.find(name);
  return n == nullptr ? 0 : *n;
}

// Returns `base`, or `base` with a number after it when the symbols hold
// `base` already, since narrow_byte_range names its truncates
// `<name>.lo<k>` too.
std::string fresh_name(const PassContext& ctx, const std::string& base) {
  std::string name = base;
  for (int k = 1; ctx.symbols->contains(name); ++k) {
    name = base + "." + std::to_string(k);
  }
  return name;
}

bool is_safe_op(const ir::Type_binary_operator& op) {
  switch (ir::kind(op)) {
    case BK::Add:
    case BK::Subtract:
    case BK::Multiply:
    case BK::BitwiseAnd:
    case BK::BitwiseOr:
    case BK::BitwiseXor:
      return true;
    default:
      return false;
  }
}

bool is_compare_op(const ir::Type_binary_operator& op) {
  switch (ir::kind(op)) {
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

struct Run {
  const PassContext& ctx;
  UseCounts counts;
  std::size_t at = 0;
  // Whether the function calls itself, so that `select_abi` puts its
  // parameters in a soft-stack frame.
  bool calls_itself = false;
  // The names that a Copy, Truncate, or extend reads.
  NameSet copied;
  // For each name, how many right shifts by a variable count read it.
  UseCounts var_shifts;
  // Whether this is the first run over the function, which rewrites
  // nothing and counts in `indexable` the shifts of each name that the
  // second run may rewrite.
  bool dry = false;
  UseCounts indexable;
};

void count_new_uses(UseCounts& counts, const Instrs& replacement) {
  for (const auto& instr : replacement) {
    for (const auto name : uses_in(instr)) {
      counts[std::string(name)] += 1;
    }
  }
}

const ir::Var* extend_var_source(const ir::Type_instruction* instr) {
  if (instr == nullptr) {
    return nullptr;
  }
  if (const auto* z = std::get_if<ir::ZeroExtend>(instr)) {
    return std::get_if<ir::Var>(&z->src);
  }
  if (const auto* s = std::get_if<ir::SignExtend>(instr)) {
    return std::get_if<ir::Var>(&s->src);
  }
  return nullptr;
}

bool extended_shift_source(const ir::Type_val& src, int width, const DefUseEnv& env,
                           const PassContext& ctx) {
  const auto* v = std::get_if<ir::Var>(&src);
  if (v == nullptr || !ctx.ssa_dsts->contains(v->name)) {
    return false;
  }
  const ir::Type_instruction* cast = env.def_of(*v);
  const ir::Var* var = extend_var_source(cast);
  if (var == nullptr || byte_width(*var, ctx.symbols) != width) {
    return false;
  }
  const std::optional<bool> unsigned_src = is_unsigned(*var, ctx.symbols);
  if (!unsigned_src) {
    return false;
  }
  return *unsigned_src == std::holds_alternative<ir::ZeroExtend>(*cast);
}

std::optional<ir::Type_val> narrow_operand(const ir::Type_val& operand, int width,
                                           bool is_unsigned_dst, const DefUseEnv& env,
                                           std::size_t bin_idx, std::size_t trunc_idx,
                                           const std::string& tmp_name, const PassContext& ctx,
                                           Instrs& pre) {
  if (const auto* c = std::get_if<ir::Constant>(&operand)) {
    if (auto n = narrow_widened_arith::narrow_constant(*c, width, is_unsigned_dst)) {
      return ir::Type_val{std::move(*n)};
    }
    return std::nullopt;
  }
  const auto* v = std::get_if<ir::Var>(&operand);
  if (v == nullptr) {
    return std::nullopt;
  }
  if (ctx.ssa_dsts->contains(v->name)) {
    const auto it = env.def_idx.find(v->name);
    if (it != env.def_idx.end()) {
      const auto& entry = env.instructions[it->second];
      const ir::Var* src = extend_var_source(entry ? &*entry : nullptr);
      if (src != nullptr && byte_width(*src, ctx.symbols) == width) {
        if (!var_unchanged(*src, it->second, trunc_idx, env, ctx)) {
          return std::nullopt;
        }
        return ir::Type_val{*src};
      }
    }
  }
  const std::optional<int> w = byte_width(*v, ctx.symbols);
  if (!w || *w <= width || !is_unsigned(*v, ctx.symbols) ||
      !var_unchanged(*v, bin_idx, trunc_idx, env, ctx)) {
    return std::nullopt;
  }
  const ir::Var tmp{.name = tmp_name};
  pre.push_back(ir::Truncate{.src = operand, .dst = tmp});
  return ir::Type_val{tmp};
}

std::optional<DefUseRewrite> narrow_compare(const ir::Binary& bin, const ir::Var& trunc_src,
                                            const ir::Var& dst, std::size_t trunc_idx,
                                            const DefUseEnv& env, Run& run) {
  const PassContext& ctx = run.ctx;
  const auto* bin_dst = std::get_if<ir::Var>(&bin.dst);
  if (bin_dst == nullptr) {
    return std::nullopt;
  }
  const std::optional<int> dst_width = byte_width(dst, ctx.symbols);
  const std::optional<int> bin_width = byte_width(*bin_dst, ctx.symbols);
  if (!dst_width || !bin_width || *dst_width >= *bin_width) {
    return std::nullopt;
  }
  if (count_of(run.counts, bin_dst->name) != 1) {
    return std::nullopt;
  }
  const auto bin_at = env.def_idx.find(trunc_src.name);
  if (bin_at == env.def_idx.end()) {
    return std::nullopt;
  }
  for (const ir::Type_val* operand : {&bin.src1, &bin.src2}) {
    const auto* v = std::get_if<ir::Var>(operand);
    if (v != nullptr && !var_unchanged(*v, bin_at->second, trunc_idx, env, ctx)) {
      return std::nullopt;
    }
  }
  DefUseRewrite r = DefUseRewrite::dropping(
      ir::Binary{.op = bin.op, .src1 = bin.src1, .src2 = bin.src2, .dst = dst}, {bin_dst->name});
  count_new_uses(run.counts, r.replacement);
  return r;
}

// Returns the unsigned type of `width` bytes.
std::optional<c99::Type_data_type> unsigned_of_width(int width) {
  switch (width) {
    case 1:
      return c99::UChar{};
    case 2:
      return c99::UInt{};
    case 4:
      return c99::ULong{};
    case 8:
      return c99::ULongLong{};
    default:
      return std::nullopt;
  }
}

int bit_length(asdl::Int v) {
  int n = 0;
  while (v > 0) {
    v >>= 1;
    ++n;
  }
  return n;
}

// Rewrites `m = (x >> s) & M`, with a constant `s` and a mask `M` from 1
// to 255, to compute only the bytes of `x` that reach the result, and
// extends the result byte to `m`'s width. With k = s / 8 and r = s % 8,
// the mask keeps bits r to r + bit_length(M) - 1 of byte k of x, and of
// byte k + 1 when those pass bit 7. A shift of x by 8k brings byte k to
// the bottom, so the rewrite reads that one byte, or two bytes shifted
// right by r at 16 bits. Every bit read lies inside x, so an arithmetic
// shift brings none of its sign bits into the result.
//
//   m = (x >> 12) & 0x07, x 4 bytes:
//     m.u = x                     (only for a signed x)
//     m.w = m.u >> 8              (an inline byte move; x >> 8 if unsigned)
//     m.p = Truncate(m.w)         (byte 1 of x)
//     m.s = m.p >> 4
//     m.m = m.s & 0x07            (left out for a mask of 0x0F)
//     m = ZeroExtend(m.m)
std::optional<DefUseRewrite> narrow_masked_shift(const ir::Binary& bin, std::size_t and_idx,
                                                 const DefUseEnv& env, Run& run) {
  const PassContext& ctx = run.ctx;
  if (ir::kind(bin.op) != BK::BitwiseAnd || ctx.ssa_dsts == nullptr || ctx.symbols == nullptr) {
    return std::nullopt;
  }
  const auto* dst = std::get_if<ir::Var>(&bin.dst);
  const auto* mask_c = std::get_if<ir::Constant>(&bin.src2);
  const auto* shifted = std::get_if<ir::Var>(&bin.src1);
  if (dst == nullptr || mask_c == nullptr || shifted == nullptr ||
      !ctx.ssa_dsts->contains(dst->name) || !ctx.ssa_dsts->contains(shifted->name)) {
    return std::nullopt;
  }
  const std::optional<asdl::Int> mask = bit_precise::raw_value(mask_c->const_);
  if (!mask || *mask <= 0 || *mask > 0xFF) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = env.def_of(*shifted);
  const auto* shift = def ? std::get_if<ir::Binary>(def) : nullptr;
  if (shift == nullptr || ir::kind(shift->op) != BK::RightShift) {
    return std::nullopt;
  }
  const auto* x = std::get_if<ir::Var>(&shift->src1);
  const auto* count_c = std::get_if<ir::Constant>(&shift->src2);
  if (x == nullptr || count_c == nullptr) {
    return std::nullopt;
  }
  const std::optional<asdl::Int> count = bit_precise::raw_value(count_c->const_);
  const std::optional<int> width = byte_width(*dst, ctx.symbols);
  const std::optional<bool> x_unsigned = is_unsigned(*x, ctx.symbols);
  if (!count || !width || *width < 2 || byte_width(*x, ctx.symbols) != width ||
      byte_width(*shifted, ctx.symbols) != width || !x_unsigned || *count < 0 ||
      *count >= 8 * *width) {
    return std::nullopt;
  }
  const int k = static_cast<int>(*count / 8);
  const int r = static_cast<int>(*count % 8);
  const bool one_byte = r + bit_length(*mask) <= 8;
  // The two-byte form is used only when x has more than two bytes,
  // since at two bytes it would shift all of x, when byte k + 1 lies
  // inside x, so that no sign bit reaches the result, and when the
  // 16-bit shift by r is inline.
  if (!one_byte && (k + 2 > *width || *width < 4 || !inline_shift_ok(2, r))) {
    return std::nullopt;
  }
  const auto shift_at = env.def_idx.find(shifted->name);
  if (shift_at == env.def_idx.end() || !var_unchanged(*x, shift_at->second, and_idx, env, ctx)) {
    return std::nullopt;
  }
  const c99::Type_data_type wide_t = *unsigned_of_width(*width);
  const c99::Type_data_type part_t = *unsigned_of_width(one_byte ? 1 : 2);
  const auto temp = [&](const std::string& suffix, const c99::Type_data_type& t) {
    ir::Var v{.name = dst->name + suffix};
    ctx.symbols->insert_or_assign(v.name, Symbol{.type = t, .attrs = LocalAttr{}});
    ctx.ssa_dsts->insert(v.name);
    return v;
  };
  Instrs out;
  ir::Type_val src = *x;
  if (!*x_unsigned && k != 0) {
    // A signed byte move would be a call to fill the sign bytes, which
    // the result never reads.
    const ir::Var u = temp(".u", wide_t);
    out.push_back(ir::Copy{.src = src, .dst = u});
    src = u;
  }
  if (k != 0) {
    const ir::Var w = temp(".w", wide_t);
    out.push_back(ir::Binary{.op = ir::RightShift{},
                             .src1 = src,
                             .src2 = ir::Constant{.const_ = ir::ConstInt{.value = 8 * k}},
                             .dst = w});
    src = w;
  }
  const ir::Var part = temp(".p", part_t);
  out.push_back(ir::Truncate{.src = src, .dst = part});
  src = part;
  if (r != 0) {
    const ir::Var s = temp(".s", part_t);
    out.push_back(ir::Binary{
        .op = ir::RightShift{},
        .src1 = src,
        .src2 = ir::Constant{.const_ = one_byte ? ir::Type_const{ir::ConstUChar{.value = r}}
                                                : ir::Type_const{ir::ConstUInt{.value = r}}},
        .dst = s});
    src = s;
  }
  if (!one_byte) {
    const ir::Var b = temp(".b", c99::UChar{});
    out.push_back(ir::Truncate{.src = src, .dst = b});
    src = b;
  }
  // A byte shifted right by r has only its low 8 - r bits left, and a
  // mask that keeps all of them clears nothing.
  const asdl::Int left = one_byte ? asdl::Int(0xFF) >> r : asdl::Int(0xFF);
  if ((left & ~*mask) != 0) {
    const ir::Var masked = temp(".m", c99::UChar{});
    out.push_back(ir::Binary{.op = ir::BitwiseAnd{},
                             .src1 = src,
                             .src2 = ir::Constant{.const_ = ir::ConstUChar{.value = *mask}},
                             .dst = masked});
    src = masked;
  }
  out.push_back(ir::ZeroExtend{.src = src, .dst = *dst});
  DefUseRewrite rw;
  rw.is_rewrite = true;
  rw.is_list = true;
  rw.replacement = std::move(out);
  // A shift with other readers stays for them. When CSE has left two
  // masks reading one shift, each mask is rewritten to read the byte,
  // and a later CSE merges the two reads.
  if (count_of(run.counts, shifted->name) == 1) {
    rw.drop_defs.push_back(shifted->name);
  }
  count_new_uses(run.counts, rw.replacement);
  return rw;
}

// Returns the byte width of the integer object `x`, a bit-precise type's
// storage included, or none for any other type and for a volatile `x`.
std::optional<int> integer_object_width(const ir::Var& x, const PassContext& ctx) {
  const Symbol* sym = ctx.symbols->find(x.name);
  if (sym == nullptr || is_volatile_type(sym->type)) {
    return std::nullopt;
  }
  if (const auto* b = std::get_if<c99::BitInt>(&strip(sym->type))) {
    return static_cast<int>(b->width / 8);
  }
  if (!is_unsigned(x, ctx.symbols)) {
    return std::nullopt;
  }
  return byte_width(x, ctx.symbols);
}

// A shift count `v << c`, with `v` a byte of an unsigned type that the
// count reads at `at`.
struct ScaledByte {
  ir::Var v;
  int c = 0;
  std::size_t at = 0;
};

std::optional<asdl::Int> constant_of(const ir::Type_val& val) {
  const auto* c = std::get_if<ir::Constant>(&val);
  return c != nullptr ? bit_precise::raw_value(c->const_) : std::nullopt;
}

// Returns the byte `v` and the power `c` of a shift count that is
// `ZeroExtend(v)` times 2^c, computed at a width of at least 2 bytes,
// where `255 << c` can't wrap for a `c` up to 7. A count that is itself
// an unsigned byte is its own `v`, with a `c` of 0, since a product
// computed in a byte may have wrapped.
std::optional<ScaledByte> scaled_byte(const ir::Type_val& count, const DefUseEnv& env,
                                      const PassContext& ctx, int depth = 0) {
  const auto* s = std::get_if<ir::Var>(&count);
  if (s == nullptr || depth > 4 || !ctx.ssa_dsts->contains(s->name)) {
    return std::nullopt;
  }
  const auto at = env.def_idx.find(s->name);
  const ir::Type_instruction* def = env.def_of(*s);
  if (def == nullptr || at == env.def_idx.end()) {
    return std::nullopt;
  }
  if (byte_width(*s, ctx.symbols) == 1) {
    if (is_unsigned(*s, ctx.symbols) != true) {
      return std::nullopt;
    }
    return ScaledByte{.v = *s, .c = 0, .at = at->second};
  }
  if (const auto* z = std::get_if<ir::ZeroExtend>(def)) {
    const auto* v = std::get_if<ir::Var>(&z->src);
    if (v == nullptr || byte_width(*v, ctx.symbols) != 1 || is_unsigned(*v, ctx.symbols) != true) {
      return std::nullopt;
    }
    return ScaledByte{.v = *v, .c = 0, .at = at->second};
  }
  if (const auto* cp = std::get_if<ir::Copy>(def)) {
    return scaled_byte(cp->src, env, ctx, depth + 1);
  }
  const auto* bin = std::get_if<ir::Binary>(def);
  if (bin == nullptr || byte_width(*s, ctx.symbols).value_or(1) < 2) {
    return std::nullopt;
  }
  std::optional<asdl::Int> k;
  const ir::Type_val* inner = &bin->src1;
  if (ir::kind(bin->op) == BK::LeftShift) {
    k = constant_of(bin->src2);
  } else if (ir::kind(bin->op) == BK::Multiply) {
    std::optional<asdl::Int> m = constant_of(bin->src2);
    if (!m) {
      m = constant_of(bin->src1);
      inner = &bin->src2;
    }
    if (m && *m > 0 && (*m & (*m - 1)) == 0) {
      k = bit_length(*m) - 1;
    }
  }
  if (!k || *k < 0 || *k > 7) {
    return std::nullopt;
  }
  std::optional<ScaledByte> got = scaled_byte(*inner, env, ctx, depth + 1);
  if (!got || got->c + *k > 7) {
    return std::nullopt;
  }
  got->c += static_cast<int>(*k);
  return got;
}

// Returns whether reading byte s / 8 of x and shifting it by s % 8, for
// a count `s = v << c`, takes fewer bytes than the call of the helper
// that shifts x, by an estimate of the code each one makes for a
// `width`-byte x. The estimate leaves out the mask, which the two
// share.
//
//   the call:  copy x to HARGS, store the count (2 bytes when c = 0,
//              else 4 + c with the ASLs that compute s), JSR (3), and
//              read the result (2)
//   the read:  for c < 3, r = s & 7 and q = s / 8 into X and Y and a
//              byte shift loop (19 bytes), for c = 3, LDY v (2), and
//              for c > 3, LDA v, ASLs, and TAY (c), and then the load
//
// The copy to HARGS is 4 bytes a byte from zero page and 5 from an
// absolute address, which `reroll_copies` makes a 10-byte loop for a
// static. The helpers shift 2, 4, or 8 bytes, so the copy of a 3-byte x
// fills the fourth byte, and the copy of a 5- to 7-byte x the bytes up
// to the eighth, with one `LDA #0` and a 2-byte store to each added
// byte. A signed x takes 5 bytes more for its sign, which the estimate
// leaves out. The load is indexed by Y, so it takes 3 bytes in zero page
// as well as at an absolute address, since `LDA` has no zp,Y form. A
// function that calls itself keeps x in a soft-stack frame when x is a
// parameter or has its address taken. The copy there is 5 bytes a byte
// (`LDA (FP),Y`, `STA`, `INY`), and the load first puts the address of x
// in DPTR (15 bytes in all). The read is also charged 3 bytes a byte
// there, which was determined empirically, on a thousand generated
// programs that shift wide values.
//
// The read needs x in memory, where a parameter's first value, a
// static, and a local that isn't in SSA form already are. An x that an
// instruction computes is left alone. Its home would hold all of x for
// the whole function, out of the zero page that its other values are
// colored into, and the pointers and values that then don't fit grew
// some functions by over 200 bytes. An x that a Phi defines would also
// need copies, since its versions don't share that home. For the same
// reason, a parameter assigned in the function is left alone, since the
// read keeps its later versions (`x.1`, `x.2`, ...) out of its slot. An
// automatic x that is copied, truncated, or extended is charged the copy
// into a home of its own (4 bytes a byte), which can't share the slot
// of x either. When another shift of x by a variable count stays a call,
// the calls share the copy to HARGS and the `JSR` in a run that
// `outline_runs` makes, so the call that the read replaces is counted
// without the copy.
bool index_saves_bytes(const ir::Var& x, int width, int c, const DefUseEnv& env,
                       const Run& run) {
  if (env.def_of(x) != nullptr) {
    return false;
  }
  const std::string prefix = x.name + ".";
  for (auto it = env.def_idx.lower_bound(prefix);
       it != env.def_idx.end() && it->first.starts_with(prefix); ++it) {
    const std::string_view rest = std::string_view(it->first).substr(prefix.size());
    if (!rest.empty() && std::all_of(rest.begin(), rest.end(),
                                     [](char ch) { return ch >= '0' && ch <= '9'; })) {
      return false;
    }
  }
  const Symbol* sym = run.ctx.symbols->find(x.name);
  const auto* st = sym != nullptr ? std::get_if<StaticAttr>(&sym->attrs) : nullptr;
  int load = 3;
  int copy = 4 * width;
  int extra = 0;
  if (st != nullptr) {
    copy = std::min(st->zeropage ? 4 * width : 5 * width, 10);
  } else {
    if (run.calls_itself) {
      load = 15;
      copy = 5 * width;
      extra += 3 * width;
    }
    if (run.copied.contains(x.name)) {
      extra += 4 * width;
    }
  }
  // The first run counts the shifts it could rewrite, as if every
  // shift of x were rewritten.
  const bool shared =
      !run.dry && count_of(run.var_shifts, x.name) > count_of(run.indexable, x.name);
  const int helper_width = width <= 2 ? 2 : width <= 4 ? 4 : 8;
  if (helper_width > width) {
    copy += 2 + 2 * (helper_width - width);
  }
  const int read = (c < 3 ? 19 : c == 3 ? 2 : c) + load + extra;
  const int call = (c == 0 ? 2 : 4 + c) + 5;
  return read < call + (shared ? 0 : copy);
}

// Rewrites a few bits of a wide integer taken at a variable shift, `(x
// >> s) & M` or `(uint8_t)(x >> s)` (M = 0xFF), to read one byte of the
// object x at an index. The shift count is `s = v * 2^c` with `v` a byte,
// so s % 8 is a multiple of 2^min(c, 3) and at most 8 - 2^c for c < 3.
// When that most plus bit_length(M) is at most 8, bits s to
// s + bit_length(M) - 1 lie in byte s / 8 of x whatever v is, and every
// bit lies inside x, so an arithmetic shift brings no sign bit in.
// A count of 32 or more for a 4-byte x is undefined, so the index stays
// inside x.
//
//   d = (x >> 4 * i) & 0x0F, x 4 bytes, v = i, c = 2:
//     d.t = v << 2                 (left out for c = 0 and for c >= 3)
//     d.r = d.t & 7                (left out for c >= 3)
//     d.q = v >> 1                 (v << (c - 3) for c > 3, v for c = 3)
//     d.B = IndexedLoad(x, d.q)
//     d.s = d.B >> d.r             (left out for c >= 3)
//     d.m = d.s & 0x0F             (left out for M = 0xFF)
//     d = ZeroExtend(d.m)          (a Copy when d is a byte)
//
// A 4- or 8-byte shift by a variable count is a call of a helper that
// shifts one bit at a time. A 2-byte one is an inline loop, which the
// byte shift's loop would only shorten, so a 2-byte x is read this way
// only when no bit shift is left (c >= 3). x has to be kept in memory to
// be indexed, which tac_to_asm arranges for an automatic x
// (`translate_indexed_load`).
std::optional<DefUseRewrite> index_shifted_byte(const ir::Var& dst, const ir::Var& shifted,
                                                asdl::Int mask, std::size_t at,
                                                std::vector<std::string> also_drop,
                                                const DefUseEnv& env, Run& run) {
  const PassContext& ctx = run.ctx;
  if (mask <= 0 || mask > 0xFF || !ctx.ssa_dsts->contains(shifted.name)) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = env.def_of(shifted);
  const auto* shift = def ? std::get_if<ir::Binary>(def) : nullptr;
  if (shift == nullptr || ir::kind(shift->op) != BK::RightShift ||
      std::holds_alternative<ir::Constant>(shift->src2)) {
    return std::nullopt;
  }
  const auto* x = std::get_if<ir::Var>(&shift->src1);
  if (x == nullptr) {
    return std::nullopt;
  }
  const std::optional<int> width = integer_object_width(*x, ctx);
  const std::optional<ScaledByte> count = scaled_byte(shift->src2, env, ctx);
  if (!width || *width < 2 || !count) {
    return std::nullopt;
  }
  const int c = count->c;
  const int max_r = c < 3 ? 8 - (1 << c) : 0;
  if (max_r + bit_length(mask) > 8 || (*width == 2 && c < 3)) {
    return std::nullopt;
  }
  // Another reader of the shift keeps the helper's call.
  if (count_of(run.counts, shifted.name) != 1 || !index_saves_bytes(*x, *width, c, env, run)) {
    return std::nullopt;
  }
  const auto shift_at = env.def_idx.find(shifted.name);
  if (shift_at == env.def_idx.end() || !var_unchanged(*x, shift_at->second, at, env, ctx) ||
      !var_unchanged(count->v, count->at, at, env, ctx)) {
    return std::nullopt;
  }
  if (run.dry) {
    run.indexable[x->name] += 1;
    return std::nullopt;
  }
  const auto temp = [&](const std::string& suffix) {
    ir::Var t{.name = fresh_name(ctx, dst.name + suffix)};
    ctx.symbols->insert_or_assign(t.name, Symbol{.type = c99::UChar{}, .attrs = LocalAttr{}});
    ctx.ssa_dsts->insert(t.name);
    return t;
  };
  const auto byte_const = [](int value) {
    return ir::Type_val{ir::Constant{.const_ = ir::ConstUChar{.value = value}}};
  };
  // The bit count comes first, so that the byte is read last and the
  // shift's loop can shift it in A.
  Instrs out;
  std::optional<ir::Var> r;
  if (c < 3) {
    ir::Type_val scaled = count->v;
    if (c != 0) {
      const ir::Var t = temp(".t");
      out.push_back(
          ir::Binary{.op = ir::LeftShift{}, .src1 = count->v, .src2 = byte_const(c), .dst = t});
      scaled = t;
    }
    r = temp(".r");
    out.push_back(
        ir::Binary{.op = ir::BitwiseAnd{}, .src1 = scaled, .src2 = byte_const(7), .dst = *r});
  }
  ir::Type_val index = count->v;
  if (c != 3) {
    const ir::Var q = temp(".q");
    out.push_back(ir::Binary{.op = c < 3 ? ir::Type_binary_operator{ir::RightShift{}}
                                         : ir::Type_binary_operator{ir::LeftShift{}},
                             .src1 = count->v,
                             .src2 = byte_const(c < 3 ? 3 - c : c - 3),
                             .dst = q});
    index = q;
  }
  const ir::Var b = temp(".B");
  out.push_back(ir::IndexedLoad{.name = x->name, .index = index, .dst = b});
  ir::Type_val src = b;
  if (r) {
    const ir::Var s = temp(".s");
    out.push_back(ir::Binary{.op = ir::RightShift{}, .src1 = src, .src2 = *r, .dst = s});
    src = s;
  }
  if (mask != 0xFF) {
    const ir::Var m = temp(".m");
    out.push_back(ir::Binary{.op = ir::BitwiseAnd{},
                             .src1 = src,
                             .src2 = byte_const(static_cast<int>(mask)),
                             .dst = m});
    src = m;
  }
  if (byte_width(dst, ctx.symbols) == 1) {
    out.push_back(ir::Copy{.src = src, .dst = dst});
  } else {
    out.push_back(ir::ZeroExtend{.src = src, .dst = dst});
  }
  DefUseRewrite rw;
  rw.is_rewrite = true;
  rw.is_list = true;
  rw.replacement = std::move(out);
  rw.drop_defs = std::move(also_drop);
  rw.drop_defs.push_back(shifted.name);
  count_new_uses(run.counts, rw.replacement);
  return rw;
}

// Returns what `index_shifted_byte` gives for `d = t & M`, where `t` is
// either the shift itself or a byte truncated from it that nothing else
// reads.
std::optional<DefUseRewrite> index_masked_shift(const ir::Binary& bin, std::size_t at,
                                                const DefUseEnv& env, Run& run) {
  const PassContext& ctx = run.ctx;
  if (ir::kind(bin.op) != BK::BitwiseAnd || ctx.ssa_dsts == nullptr || ctx.symbols == nullptr) {
    return std::nullopt;
  }
  const auto* dst = std::get_if<ir::Var>(&bin.dst);
  const auto* src = std::get_if<ir::Var>(&bin.src1);
  const std::optional<asdl::Int> mask = constant_of(bin.src2);
  if (dst == nullptr || src == nullptr || !mask || !ctx.ssa_dsts->contains(src->name)) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = env.def_of(*src);
  if (const auto* t = def ? std::get_if<ir::Truncate>(def) : nullptr) {
    const auto* wide = std::get_if<ir::Var>(&t->src);
    if (wide == nullptr || byte_width(*src, ctx.symbols) != 1 ||
        count_of(run.counts, src->name) != 1) {
      return std::nullopt;
    }
    return index_shifted_byte(*dst, *wide, *mask, at, {src->name}, env, run);
  }
  return index_shifted_byte(*dst, *src, *mask, at, {}, env, run);
}

std::optional<DefUseRewrite> rewrite(const ir::Type_instruction& instr, const DefUseEnv& env,
                                     Run& run) {
  const std::size_t trunc_idx = run.at++;
  const PassContext& ctx = run.ctx;
  if (const auto* bin = std::get_if<ir::Binary>(&instr)) {
    if (run.dry) {
      return index_masked_shift(*bin, trunc_idx, env, run);
    }
    if (auto r = narrow_masked_shift(*bin, trunc_idx, env, run)) {
      return r;
    }
    return index_masked_shift(*bin, trunc_idx, env, run);
  }
  const auto* trunc = std::get_if<ir::Truncate>(&instr);
  if (trunc == nullptr) {
    return std::nullopt;
  }
  const auto* trunc_src = std::get_if<ir::Var>(&trunc->src);
  const auto* dst = std::get_if<ir::Var>(&trunc->dst);
  if (trunc_src == nullptr || dst == nullptr) {
    return std::nullopt;
  }
  if (ctx.ssa_dsts == nullptr || ctx.symbols == nullptr) {
    return std::nullopt;
  }
  if (!ctx.ssa_dsts->contains(trunc_src->name)) {
    return std::nullopt;
  }
  const ir::Type_instruction* def = env.def_of(*trunc_src);
  const auto* bin = def ? std::get_if<ir::Binary>(def) : nullptr;
  if (bin == nullptr) {
    return std::nullopt;
  }
  if (byte_width(*dst, ctx.symbols) == 1) {
    if (auto r = index_shifted_byte(*dst, *trunc_src, 0xFF, trunc_idx, {}, env, run)) {
      return r;
    }
  }
  if (run.dry) {
    return std::nullopt;
  }
  if (is_compare_op(bin->op)) {
    return narrow_compare(*bin, *trunc_src, *dst, trunc_idx, env, run);
  }
  const BK op = ir::kind(bin->op);
  const bool is_shift = op == BK::LeftShift || op == BK::RightShift;
  if (!is_safe_op(bin->op) && !is_shift) {
    return std::nullopt;
  }
  const auto* bin_dst = std::get_if<ir::Var>(&bin->dst);
  if (bin_dst == nullptr) {
    return std::nullopt;
  }
  const std::optional<int> dst_width = byte_width(*dst, ctx.symbols);
  const std::optional<int> bin_width = byte_width(*bin_dst, ctx.symbols);
  if (!dst_width || !bin_width) {
    return std::nullopt;
  }
  if (*dst_width >= *bin_width) {
    return std::nullopt;
  }
  if (op == BK::RightShift && !extended_shift_source(bin->src1, *dst_width, env, ctx)) {
    return std::nullopt;
  }
  const std::optional<bool> dst_unsigned = is_unsigned(*dst, ctx.symbols);
  if (!dst_unsigned) {
    return std::nullopt;
  }
  if (op == BK::LeftShift && std::holds_alternative<ir::Var>(bin->src2)) {
  } else if (is_shift) {
    const auto* count = std::get_if<ir::Constant>(&bin->src2);
    const std::optional<asdl::Int> value =
        count != nullptr ? bit_precise::raw_value(count->const_) : std::nullopt;
    if (!value || *value < 0 || *value >= 8 * *dst_width) {
      return std::nullopt;
    }
    if (op == BK::RightShift && *value != 0) {
      const ir::Var* shifted = extend_var_source(env.def_of(std::get<ir::Var>(bin->src1)));
      const bool signed_right = is_unsigned(*shifted, ctx.symbols) != std::optional<bool>(true);
      const int n = static_cast<int>(*value);
      if (!inline_shift_ok(*dst_width, n, signed_right) &&
          inline_shift_ok(*bin_width, n, signed_right)) {
        return std::nullopt;
      }
    }
  }
  const auto bin_at = env.def_idx.find(trunc_src->name);
  if (bin_at == env.def_idx.end()) {
    return std::nullopt;
  }
  const std::size_t bin_idx = bin_at->second;
  Instrs pre;
  const std::optional<ir::Type_val> narrow_s1 =
      narrow_operand(bin->src1, *dst_width, *dst_unsigned, env, bin_idx, trunc_idx,
                     fresh_name(ctx, trunc_src->name + ".lo1"), ctx, pre);
  if (!narrow_s1) {
    return std::nullopt;
  }
  const std::optional<ir::Type_val> narrow_s2 =
      narrow_operand(bin->src2, *dst_width, *dst_unsigned, env, bin_idx, trunc_idx,
                     fresh_name(ctx, trunc_src->name + ".lo2"), ctx, pre);
  if (!narrow_s2) {
    return std::nullopt;
  }
  // A wide result that another instruction reads stays, and its low
  // byte is the narrow result already. The narrow Binary would compute
  // that byte a second time.
  if (count_of(run.counts, bin_dst->name) != 1) {
    return std::nullopt;
  }
  for (const auto& t : pre) {
    narrow_widened_arith::register_temp(ctx, dst->name,
                                        std::get<ir::Var>(std::get<ir::Truncate>(t).dst).name);
  }
  DefUseRewrite r;
  r.is_rewrite = true;
  r.is_list = !pre.empty();
  r.replacement = pre;
  r.replacement.push_back(
      ir::Binary{.op = bin->op, .src1 = *narrow_s1, .src2 = *narrow_s2, .dst = *dst});
  r.drop_defs.push_back(bin_dst->name);
  for (const ir::Type_val* operand : {&bin->src1, &bin->src2}) {
    const auto* v = std::get_if<ir::Var>(operand);
    if (v == nullptr || !ctx.ssa_dsts->contains(v->name)) {
      continue;
    }
    const ir::Type_instruction* ext = env.def_of(*v);
    if (ext == nullptr || !(std::holds_alternative<ir::SignExtend>(*ext) ||
                            std::holds_alternative<ir::ZeroExtend>(*ext))) {
      continue;
    }
    bool read_by_pre = false;
    for (const auto& t : pre) {
      if (std::get<ir::Truncate>(t).src == *operand) {
        read_by_pre = true;
      }
    }
    if (read_by_pre) {
      continue;
    }
    if (count_of(run.counts, v->name) == 1) {
      r.drop_defs.push_back(v->name);
    }
  }
  count_new_uses(run.counts, r.replacement);
  return r;
}

}  // namespace

ir::Function apply_narrow_widened_arith(ir::Function fn, const PassContext& ctx) {
  Run run{ctx, count_uses(fn.instructions)};
  for (const auto& instr : fn.instructions) {
    const ir::Type_val* src = nullptr;
    if (const auto* call = std::get_if<ir::FunctionCall>(&instr)) {
      run.calls_itself = run.calls_itself || call->name == fn.name;
    } else if (const auto* copy = std::get_if<ir::Copy>(&instr)) {
      src = &copy->src;
    } else if (const auto* trunc = std::get_if<ir::Truncate>(&instr)) {
      src = &trunc->src;
    } else if (const auto* zext = std::get_if<ir::ZeroExtend>(&instr)) {
      src = &zext->src;
    } else if (const auto* sext = std::get_if<ir::SignExtend>(&instr)) {
      src = &sext->src;
    } else if (const auto* bin = std::get_if<ir::Binary>(&instr);
               bin != nullptr && ir::kind(bin->op) == BK::RightShift &&
               !std::holds_alternative<ir::Constant>(bin->src2)) {
      if (const auto* x = std::get_if<ir::Var>(&bin->src1)) {
        run.var_shifts[x->name] += 1;
      }
    }
    if (const auto* v = src != nullptr ? std::get_if<ir::Var>(src) : nullptr) {
      run.copied.insert(v->name);
    }
  }
  const auto rewrite_one = [&](const ir::Type_instruction& instr, const DefUseEnv& env) {
    return rewrite(instr, env, run);
  };
  if (!run.var_shifts.empty()) {
    run.dry = true;
    framework::run_def_use(fn, ctx, rewrite_one);
    run.dry = false;
    run.at = 0;
  }
  return framework::run_def_use(std::move(fn), ctx, rewrite_one);
}

}  // namespace c6502::passes
