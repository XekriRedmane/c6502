#include "passes/cmp_through_tmp_fold.h"

#include <cstddef>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/decimal_arith.h"
#include "passes/known_state.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_reg_a(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::A>(r->reg);
}

bool is_stable_mem(const ir::Type_operand& op) { return isa<ir::Data, ir::ZP>(op); }

bool operands_equal(const ir::Type_operand& a, const ir::Type_operand& b) {
  return isa<ir::Data, ir::ZP>(a) && a == b;
}

bool src_eligible(const ir::Type_operand& src) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh, ir::Data, ir::ZP, ir::IndexedData,
             ir::IndirectY, ir::IndirectZpY, ir::IndirectZp>(src);
}

// Returns whether `other` can be loaded before `src` is read, in place
// of after `tmp` is written. An element of a named table indexed by a
// register stays inside the table in a valid program, so it can't be
// a differently named `tmp`. The element can't be indexed by Y when
// `src` is read through a pointer, since the pointer's `LDY` would then
// come after the element's read instead of before it.
bool other_alias_safe(const ir::Type_operand& other, const ir::Type_operand& tmp,
                      const ir::Type_operand& src) {
  if (isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(other)) {
    return true;
  }
  if (isa<ir::Data, ir::ZP>(other)) {
    return !operands_equal(other, tmp);
  }
  if (const auto* element = as<ir::IndexedData>(other)) {
    const auto* staged = as<ir::Data>(tmp);
    return !element->name.empty() && staged != nullptr && staged->name != element->name &&
           !(isa<ir::Y>(element->index) &&
             isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY>(src));
  }
  return false;
}

std::vector<ir::Type_operand> read_operands(const ir::Type_instruction& instr) {
  switch (ir::kind(instr)) {
    case ir::Kind_instruction::DecimalArith:
      return decimal_arith::reads(std::get<ir::DecimalArith>(instr));
    case ir::Kind_instruction::Mov:
      return {std::get<ir::Mov>(instr).src};
    case ir::Kind_instruction::Compare: {
      const auto& c = std::get<ir::Compare>(instr);
      return {c.left, c.right};
    }
    case ir::Kind_instruction::Add: {
      const auto& a = std::get<ir::Add>(instr);
      return {a.src, a.dst};
    }
    case ir::Kind_instruction::Sub: {
      const auto& a = std::get<ir::Sub>(instr);
      return {a.src, a.dst};
    }
    case ir::Kind_instruction::And: {
      const auto& a = std::get<ir::And>(instr);
      return {a.src, a.dst};
    }
    case ir::Kind_instruction::Or: {
      const auto& a = std::get<ir::Or>(instr);
      return {a.src, a.dst};
    }
    case ir::Kind_instruction::Xor: {
      const auto& x = std::get<ir::Xor>(instr);
      return {x.src1, x.src2, x.dst};
    }
    case ir::Kind_instruction::Push:
      return {std::get<ir::Push>(instr).src};
    case ir::Kind_instruction::Inc:
      return {std::get<ir::Inc>(instr).dst};
    case ir::Kind_instruction::Dec:
      return {std::get<ir::Dec>(instr).dst};
    case ir::Kind_instruction::ArithmeticShiftLeft:
      return {std::get<ir::ArithmeticShiftLeft>(instr).dst};
    case ir::Kind_instruction::LogicalShiftRight:
      return {std::get<ir::LogicalShiftRight>(instr).dst};
    case ir::Kind_instruction::RotateLeft:
      return {std::get<ir::RotateLeft>(instr).dst};
    case ir::Kind_instruction::RotateRight:
      return {std::get<ir::RotateRight>(instr).dst};
    case ir::Kind_instruction::BitTest:
      return {std::get<ir::BitTest>(instr).src};
    default:
      return {};
  }
}

bool reads_tmp(const ir::Type_instruction& instr, const ir::Type_operand& tmp) {
  for (const auto& op : read_operands(instr)) {
    if (operands_equal(op, tmp)) {
      return true;
    }
  }
  return false;
}

const ir::Type_operand* tmp_read(const ir::Type_instruction& d) {
  if (const auto* c = as<ir::Compare>(d)) {
    return is_reg_a(c->left) ? &c->right : nullptr;
  }
  if (const auto* x = as<ir::Xor>(d)) {
    if (!is_reg_a(x->dst)) {
      return nullptr;
    }
    if (is_reg_a(x->src1)) {
      return &x->src2;
    }
    if (is_reg_a(x->src2)) {
      return &x->src1;
    }
    return nullptr;
  }
  return std::visit(
      [](const auto& i) -> const ir::Type_operand* {
        using T = std::decay_t<decltype(i)>;
        if constexpr (std::is_same_v<T, ir::Add> || std::is_same_v<T, ir::Sub> ||
                      std::is_same_v<T, ir::And> || std::is_same_v<T, ir::Or>) {
          return is_reg_a(i.dst) ? &i.src : nullptr;
        } else {
          return nullptr;
        }
      },
      d);
}

ir::Type_instruction with_src(const ir::Type_instruction& d, const ir::Type_operand& src) {
  if (const auto* c = as<ir::Compare>(d)) {
    return ir::Compare{.left = c->left, .right = src};
  }
  if (const auto* x = as<ir::Xor>(d)) {
    if (is_reg_a(x->src1)) {
      return ir::Xor{.src1 = x->src1, .src2 = src, .dst = x->dst};
    }
    return ir::Xor{.src1 = src, .src2 = x->src2, .dst = x->dst};
  }
  ir::Type_instruction out = d;
  std::visit(
      [&](auto& i) {
        if constexpr (requires { i.src; i.dst; }) {
          i.src = src;
        }
      },
      out);
  return out;
}

bool alu_src_eligible(const ir::Type_operand& src) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh, ir::Data, ir::ZP, ir::IndexedData,
             ir::IndirectZpY>(src);
}

// Which loads a run folds. The sweep folds the plain loads, and the late
// run folds the volatile ones (`apply_late_volatile_fold`).
enum class Loads { kPlain, kVolatile };

// Which load of `LDA src; STA tmp; LDA other; OP tmp` a fold takes into
// `OP`. `kSrc` gives `LDA other; OP src`. `kOther`, for an `OP` whose
// operands commute, gives `LDA src; OP other`, which reads the two in
// the order the code did.
enum class Fold { kSrc, kOther };

// Returns whether `ins` loads A without reading memory that a volatile
// load could be moved past: a `PLA`, or a `TXA` or `TYA` when the load
// of `src` doesn't set Y up (`sets_up_y`) first.
bool register_load_of_a(const ir::Type_instruction& ins, const ir::Type_instruction& lda) {
  if (const auto* pop = as<ir::Pop>(ins)) {
    return is_reg_a(pop->dst);
  }
  const auto* m = as<ir::Mov>(ins);
  const auto* r = m != nullptr ? as<ir::Reg>(m->src) : nullptr;
  return r != nullptr && is_reg_a(m->dst) &&
         (isa<ir::X>(r->reg) || (isa<ir::Y>(r->reg) && !sets_up_y(lda)));
}

// Returns whether a volatile load of `op` may fold, which a byte the
// compiler owns (`compiler_owned`), such as a volatile local, may not,
// since known_state takes a compare's operand there for the value stored
// last, which makes `x != x` a constant 0.
bool volatile_foldable(const ir::Mov& load) {
  return load.is_volatile && !compiler_owned(load.src);
}

std::optional<Fold> matches_pattern(const ir::Type_instruction& a, const ir::Type_instruction& b,
                                    const ir::Type_instruction& c, const ir::Type_instruction& d,
                                    Loads loads, const AsmContext& ctx) {
  const ir::Type_operand* tmp_cmp = tmp_read(d);
  const auto* lda = as<ir::Mov>(a);
  const auto* sta = as<ir::Mov>(b);
  const auto* ldo = as<ir::Mov>(c);
  // A volatile load stays a `Mov`, the one instruction that carries a
  // volatile bit, until the late run. The folded compare or operation
  // has none, so in the sweep dead_a_arith would drop the read with a
  // result that nothing uses, such as that of `3 ^ v` in
  // `g = v + (3 ^ v); g = 1;`.
  if (!(lda != nullptr && is_reg_a(lda->dst) && sta != nullptr && !sta->is_volatile &&
        is_reg_a(sta->src) && is_stable_mem(sta->dst) && tmp_cmp != nullptr &&
        is_stable_mem(*tmp_cmp) && operands_equal(sta->dst, *tmp_cmp))) {
    return std::nullopt;
  }
  if (loads == Loads::kVolatile && ldo != nullptr && is_reg_a(ldo->dst) &&
      volatile_foldable(*ldo) && isa<ir::Add, ir::And, ir::Or, ir::Xor>(d)) {
    // The store to `tmp` goes, and `other` was read after it.
    if (alu_src_eligible(ldo->src) && !writes_memory(b, ldo->src, ctx) &&
        !moves_address(b, ldo->src, ctx)) {
      return Fold::kOther;
    }
    return std::nullopt;
  }
  const bool wanted =
      loads == Loads::kVolatile ? volatile_foldable(*lda) : !lda->is_volatile;
  const ir::Type_operand& src = lda->src;
  if (!wanted || !src_eligible(src) || (!isa<ir::Compare>(d) && !alu_src_eligible(src))) {
    return std::nullopt;
  }
  if (ldo != nullptr && !ldo->is_volatile && is_reg_a(ldo->dst) &&
      other_alias_safe(ldo->src, sta->dst, src)) {
    return Fold::kSrc;
  }
  if (loads == Loads::kVolatile && register_load_of_a(c, a)) {
    return Fold::kSrc;
  }
  return std::nullopt;
}

std::set<std::string> own_private_slots(const ir::Function& fn) {
  const std::string prefix = local_slot_prefix(fn.name);
  std::set<std::string> names;
  std::set<std::string> taken;
  for (const auto& ins : fn.instructions) {
    for_each_operand<false>(ins, [&](const ir::Type_operand& op) {
      if (const auto* d = as<ir::Data>(op)) {
        if (d->name.starts_with(prefix)) {
          names.insert(d->name);
        }
      } else if (const auto* lo = as<ir::ImmLabelLow>(op)) {
        taken.insert(lo->name);
      } else if (const auto* hi = as<ir::ImmLabelHigh>(op)) {
        taken.insert(hi->name);
      }
    });
  }
  for (const auto& t : taken) {
    names.erase(t);
  }
  return names;
}

struct Candidate {
  std::size_t start;
  std::size_t op;
  Fold fold;
};

// Returns where `TAX` (`TAY` for `r` Y) stands in `out` when only stores
// of A that don't read `r` follow it, or none. Such a copy and the `TXA`
// after the stores leave A as it was.
std::optional<std::size_t> copy_before_stores(const std::vector<ir::Type_instruction>& out,
                                              const ir::Type_reg& r) {
  const Locs reg = loc_of(r);
  for (std::size_t k = out.size(); k-- > 0;) {
    const auto* m = as<ir::Mov>(out[k]);
    if (m == nullptr || !is_reg_a(m->src)) {
      return std::nullopt;
    }
    if (const auto* dst = as<ir::Reg>(m->dst)) {
      return dst->reg == r ? std::optional<std::size_t>(k) : std::nullopt;
    }
    if ((effects(out[k]).reads & reg) != 0) {
      return std::nullopt;
    }
  }
  return std::nullopt;
}

void rewrite_function(ir::Function& fn, const AsmContext& ctx,
                      const SymbolAddrs* zp_slot_symbols, Loads loads) {
  const Instrs instrs = fn.instructions;
  const std::size_t n = instrs.size();
  auto src_of = [&](const Candidate& c) -> const ir::Type_operand& {
    return std::get<ir::Mov>(instrs[c.fold == Fold::kSrc ? c.start : c.start + 2]).src;
  };
  auto tmp_of = [&](const Candidate& c) -> const ir::Type_operand& {
    return std::get<ir::Mov>(instrs[c.start + 1]).dst;
  };

  std::vector<Candidate> candidates;
  for (std::size_t i = 0; i + 3 < n; ++i) {
    std::size_t j = i + 3;
    if (isa<ir::SetCarry, ir::ClearCarry>(instrs[j]) && j + 1 < n &&
        !isa<ir::Compare>(instrs[j + 1])) {
      ++j;
    }
    if (const std::optional<Fold> fold =
            matches_pattern(instrs[i], instrs[i + 1], instrs[i + 2], instrs[j], loads, ctx)) {
      candidates.push_back({i, j, *fold});
    }
  }
  if (candidates.empty()) {
    return;
  }

  std::vector<std::pair<ir::Type_operand, std::set<std::size_t>>> groups;
  for (const auto& c : candidates) {
    const ir::Type_operand& tmp = tmp_of(c);
    auto it = groups.begin();
    while (it != groups.end() && it->first != tmp) {
      ++it;
    }
    if (it == groups.end()) {
      groups.emplace_back(tmp, std::set<std::size_t>{});
      it = groups.end() - 1;
    }
    it->second.insert(c.op);
  }
  const std::set<std::string> own = own_private_slots(fn);
  std::vector<ir::Type_operand> foldable;
  for (const auto& [tmp, owned] : groups) {
    const auto* d = as<ir::Data>(tmp);
    if (d == nullptr || own.count(d->name) == 0) {
      continue;
    }
    bool all_owned = true;
    for (std::size_t k = 0; k < n && all_owned; ++k) {
      all_owned = owned.count(k) > 0 || !reads_tmp(instrs[k], tmp);
    }
    if (all_owned) {
      foldable.push_back(tmp);
    }
  }
  auto is_foldable = [&](const ir::Type_operand& tmp) {
    for (const auto& f : foldable) {
      if (f == tmp) {
        return true;
      }
    }
    return false;
  };
  const LabelMap labels(instrs);
  std::vector<const Candidate*> by_start(n, nullptr);
  bool any = false;
  for (const auto& c : candidates) {
    if (is_foldable(tmp_of(c)) ||
        asm_dead_store::mem_dead_after(instrs, labels, c.op, tmp_of(c), ctx, fn.name,
                                       zp_slot_symbols)) {
      by_start[c.start] = &c;
      any = true;
    }
  }
  if (!any) {
    return;
  }

  std::vector<ir::Type_instruction> out;
  out.reserve(n);
  std::size_t i = 0;
  while (i < n) {
    if (const Candidate* c = by_start[i]) {
      const ir::Type_instruction& load = instrs[c->fold == Fold::kSrc ? i + 2 : i];
      // `TAX; STA m...; LDA src; STA tmp; TXA; OP tmp` keeps A from the
      // copy, so with X dead after `OP` the copy and the `TXA` go too.
      const auto* back = as<ir::Mov>(load);
      const auto* r = back != nullptr ? as<ir::Reg>(back->src) : nullptr;
      std::optional<std::size_t> copy;
      if (r != nullptr && !is_reg_a(back->src) &&
          (isa<ir::X>(r->reg) ? x_dead_at(instrs, labels, c->op + 1)
                              : y_dead_at(instrs, labels, c->op + 1))) {
        copy = copy_before_stores(out, r->reg);
      }
      if (copy) {
        out.erase(out.begin() + static_cast<std::ptrdiff_t>(*copy));
      } else {
        out.push_back(load);
      }
      for (std::size_t k = i + 3; k < c->op; ++k) {
        out.push_back(instrs[k]);
      }
      out.push_back(with_src(instrs[c->op], src_of(*c)));
      i = c->op + 1;
      continue;
    }
    out.push_back(instrs[i]);
    ++i;
  }
  fn.instructions = std::move(out);
}

// Folds each `LDX src; STX tmp; [CLC|SEC]; OP tmp` with a volatile load
// of `src`, or the same with Y, into `[CLC|SEC]; OP src`, where X (or
// Y) and `tmp` are dead after `OP`. `OP` reads `src` where `STX tmp`
// stood, and that store reaches no byte of `src` and doesn't change
// which byte `src` names.
void fold_index_copies(ir::Function& fn, const AsmContext& ctx,
                       const SymbolAddrs* zp_slot_symbols) {
  const Instrs instrs = fn.instructions;
  const std::size_t n = instrs.size();
  const LabelMap labels(instrs);
  std::vector<ir::Type_instruction> out;
  out.reserve(n);
  bool changed = false;
  std::size_t i = 0;
  while (i < n) {
    const auto* load = as<ir::Mov>(instrs[i]);
    const auto* reg = load != nullptr ? as<ir::Reg>(load->dst) : nullptr;
    const auto* store = i + 2 < n ? as<ir::Mov>(instrs[i + 1]) : nullptr;
    std::size_t op = i + 2;
    if (op < n && isa<ir::SetCarry, ir::ClearCarry>(instrs[op]) && op + 1 < n &&
        isa<ir::Add, ir::Sub>(instrs[op + 1])) {
      ++op;
    }
    const ir::Type_operand* read = op < n ? tmp_read(instrs[op]) : nullptr;
    const bool fold =
        reg != nullptr && store != nullptr && read != nullptr && isa<ir::X, ir::Y>(reg->reg) &&
        volatile_foldable(*load) &&
        (isa<ir::Compare>(instrs[op]) ? src_eligible(load->src) : alu_src_eligible(load->src)) &&
        !store->is_volatile && store->src == load->dst && is_stable_mem(store->dst) &&
        operands_equal(*read, store->dst) &&
        !writes_memory(instrs[i + 1], load->src, ctx) &&
        !moves_address(instrs[i + 1], load->src, ctx) &&
        (isa<ir::X>(reg->reg) ? x_dead_at(instrs, labels, op + 1)
                              : y_dead_at(instrs, labels, op + 1)) &&
        asm_dead_store::mem_dead_after(instrs, labels, op, store->dst, ctx, fn.name,
                                       zp_slot_symbols);
    if (!fold) {
      out.push_back(instrs[i]);
      ++i;
      continue;
    }
    for (std::size_t k = i + 2; k < op; ++k) {
      out.push_back(instrs[k]);
    }
    out.push_back(with_src(instrs[op], load->src));
    changed = true;
    i = op + 1;
  }
  if (changed) {
    fn.instructions = std::move(out);
  }
}

// Folds each `LDA src; STA tmp; CPX tmp` with a volatile load of `src`
// into `CPX src`, as cpx_cpy does for a load that isn't volatile, and the
// same with the load and the store through X or Y and with CPY. The
// register loaded differs from the one compared, it and `tmp` are dead
// after the compare, and the store reaches no byte of `src` and doesn't
// change which byte `src` names. CPX and CPY address only zero page and
// absolute bytes.
void fold_index_compares(ir::Function& fn, const AsmContext& ctx,
                         const SymbolAddrs* zp_slot_symbols) {
  const Instrs instrs = fn.instructions;
  const std::size_t n = instrs.size();
  const LabelMap labels(instrs);
  std::vector<ir::Type_instruction> out;
  out.reserve(n);
  bool changed = false;
  std::size_t i = 0;
  while (i < n) {
    const auto* load = as<ir::Mov>(instrs[i]);
    const auto* reg = load != nullptr ? as<ir::Reg>(load->dst) : nullptr;
    const auto* store = i + 2 < n ? as<ir::Mov>(instrs[i + 1]) : nullptr;
    const auto* cmp = i + 2 < n ? as<ir::Compare>(instrs[i + 2]) : nullptr;
    const auto* left = cmp != nullptr ? as<ir::Reg>(cmp->left) : nullptr;
    const auto dead_after = [&](const ir::Reg& r) {
      if (isa<ir::A>(r.reg)) {
        return a_dead_at(instrs, labels, i + 3);
      }
      return isa<ir::X>(r.reg) ? x_dead_at(instrs, labels, i + 3)
                               : y_dead_at(instrs, labels, i + 3);
    };
    const bool fold =
        reg != nullptr && store != nullptr && left != nullptr && isa<ir::X, ir::Y>(left->reg) &&
        reg->reg.index() != left->reg.index() && volatile_foldable(*load) &&
        isa<ir::Data, ir::ZP>(load->src) && !store->is_volatile && store->src == load->dst &&
        is_stable_mem(store->dst) && operands_equal(cmp->right, store->dst) &&
        !writes_memory(instrs[i + 1], load->src, ctx) &&
        !moves_address(instrs[i + 1], load->src, ctx) && dead_after(*reg) &&
        asm_dead_store::mem_dead_after(instrs, labels, i + 2, store->dst, ctx, fn.name,
                                       zp_slot_symbols);
    if (!fold) {
      out.push_back(instrs[i]);
      ++i;
      continue;
    }
    out.push_back(ir::Compare{.left = cmp->left, .right = load->src});
    changed = true;
    i += 3;
  }
  if (changed) {
    fn.instructions = std::move(out);
  }
}

}  // namespace

bool late_fold_takes(const std::vector<asm_ast::Type_instruction>& instrs, std::size_t at,
                     const AsmContext& ctx) {
  if (at + 3 >= instrs.size()) {
    return false;
  }
  std::size_t op = at + 3;
  if (isa<ir::SetCarry, ir::ClearCarry>(instrs[op]) && op + 1 < instrs.size() &&
      !isa<ir::Compare>(instrs[op + 1])) {
    ++op;
  }
  return matches_pattern(instrs[at], instrs[at + 1], instrs[at + 2], instrs[op], Loads::kVolatile,
                         ctx)
      .has_value();
}

asm_ast::Program apply_cmp_through_tmp_fold(asm_ast::Program prog, const AsmContext& ctx,
                                            const SymbolAddrs* zp_slot_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, ctx, zp_slot_symbols, Loads::kPlain);
    }
  }
  return prog;
}

asm_ast::Program apply_late_volatile_fold(asm_ast::Program prog, const AsmContext& ctx,
                                          const SymbolAddrs* zp_slot_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, ctx, zp_slot_symbols, Loads::kVolatile);
      fold_index_copies(*fn, ctx, zp_slot_symbols);
      fold_index_compares(*fn, ctx, zp_slot_symbols);
    }
  }
  return prog;
}

}  // namespace c6502::passes
