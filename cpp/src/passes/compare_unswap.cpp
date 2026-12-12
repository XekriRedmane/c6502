// The lowering of an unsigned `x < y` (translate_unsigned_ordering)
// subtracts `x` from `y` with the carry clear. When `x` is in a register
// by then, it has to be parked first.
//
//   STA t                  CMP y
//   LDA y           ->     LDA #0
//   CLC                    ROL
//   SBC t                  EOR #1
//   LDA #0
//   ROL
//
// The two leave the same A, C, N, and Z.
//
// Against a constant, the lowering compares `k-1 >= x` in place of `k >
// x`, and `carry_compare` makes its subtract a `CMP` (`STA t; LDA #k-1;
// CMP t`), which is read as `k > x` again here. Where the carry goes on
// to an add rather than to `LDA #0; ROL` or a branch, a byte in A is
// compared the other way round with no slot, since `k-1 >= x` is `~x >=
// ~(k-1)`:
//
//   STA t; LDA #9; CMP t   ->   EOR #$FF; CMP #$F6
//
// which leaves the same C, N, and Z, and `~x` in A. With X or Y for A,
// a `TXA` or `TYA` comes first. Where only a `BEQ` or `BNE` reads the
// flags, `CMP #9` of the byte itself sets the same Z.
#include "passes/compare_unswap.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_dead_store.h"
#include "passes/asm_liveness.h"
#include "passes/long_branches.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using Instructions = std::vector<ir::Type_instruction>;

struct Match {
  std::vector<ir::Type_operand> tmps;
  std::vector<ir::Type_instruction> compare;
  // The code that sets C, N, and Z as the match does, with A dead after
  // it, or empty.
  std::vector<ir::Type_instruction> same_carry;
  // The code that sets Z as the match does, with A dead after it, which
  // `same_carry` has whenever this has.
  std::vector<ir::Type_instruction> same_zero;
  std::size_t start = 0;
  std::size_t end = 0;  // one past the last `SBC` or `CMP`
};

const ir::Mov* plain_mov(const ir::Type_instruction& instr) {
  const auto* m = as<ir::Mov>(instr);
  return m != nullptr && !m->is_volatile ? m : nullptr;
}

const ir::Type_reg* reg_of(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr ? &r->reg : nullptr;
}

bool same_byte(const ir::Type_operand& a, const ir::Type_operand& b) {
  if (a == b) {
    return true;
  }
  const auto* d = as<ir::Data>(b);
  const auto* e = as<ir::IndexedData>(a);
  return d != nullptr && e != nullptr && e->name == d->name;
}

// Returns whether `CMP`, `CPX`, or `CPY` of `reg` (or `SBC` for A) takes
// `other` as its operand, and `other` is none of `tmps`, since the old
// code read `other` after storing to them.
bool takes(const ir::Type_reg& reg, const ir::Type_operand& other,
           const std::vector<ir::Type_operand>& tmps) {
  for (const auto& t : tmps) {
    if (same_byte(other, t)) {
      return false;
    }
  }
  if (isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh, ir::Data, ir::ZP>(other)) {
    return true;
  }
  return isa<ir::A>(reg) && isa<ir::IndexedData>(other);
}

// Returns the constant `k` that `LDA #k; CMP t` loads, as the operand
// `#k+1` of the `y` in `y > x`, or none when k is $FF.
std::optional<ir::Type_operand> one_more(const ir::Mov& load) {
  const auto* k = as<ir::Imm>(load.src);
  if (k == nullptr || k->value < 0 || k->value >= 0xFF) {
    return std::nullopt;
  }
  return ir::Imm{.value = k->value + 1};
}

// `STA t; LDA #k; CMP t`, with X or Y for A in the store. Stores of
// other registers to other slots may come between the store and the
// load, as where a function parks its arguments, and they go before the
// new compare.
std::optional<Match> one_byte_constant(const Instructions& instrs, std::size_t i) {
  const ir::Mov* store = plain_mov(instrs[i]);
  if (store == nullptr || !isa<ir::Data, ir::ZP>(store->dst) || reg_of(store->src) == nullptr) {
    return std::nullopt;
  }
  Instructions kept;
  std::size_t j = i + 1;
  for (; j < instrs.size(); ++j) {
    const ir::Mov* other = plain_mov(instrs[j]);
    if (other == nullptr || reg_of(other->src) == nullptr || other->src == store->src ||
        !isa<ir::Data, ir::ZP>(other->dst) || other->dst == store->dst) {
      break;
    }
    kept.push_back(instrs[j]);
  }
  if (j + 2 > instrs.size()) {
    return std::nullopt;
  }
  const ir::Mov* load = plain_mov(instrs[j]);
  const auto* cmp = as<ir::Compare>(instrs[j + 1]);
  if (load == nullptr || cmp == nullptr || !is_reg_a(load->dst) || !is_reg_a(cmp->left) ||
      cmp->right != store->dst) {
    return std::nullopt;
  }
  const auto k = one_more(*load);
  if (!k) {
    return std::nullopt;
  }
  // A register loaded just before the store is compared in memory once
  // the later passes drop the slot (`LDA m; STA t; LDA #k; CMP t` is
  // `LDA #k; CMP m`), which neither form here is shorter than.
  const ir::Mov* loaded = i > 0 ? plain_mov(instrs[i - 1]) : nullptr;
  if (loaded != nullptr && loaded->dst == store->src && reg_of(loaded->src) == nullptr) {
    return std::nullopt;
  }
  Instructions compare = kept;
  compare.push_back(ir::Compare{.left = store->src, .right = *k});
  const ir::Type_operand a = ir::Reg{.reg = ir::A{}};
  Instructions same_zero = kept;
  same_zero.push_back(ir::Compare{.left = store->src, .right = load->src});
  Instructions same_carry = std::move(kept);
  if (!is_reg_a(store->src)) {
    same_carry.push_back(ir::Mov{.src = store->src, .dst = a, .is_volatile = false});
  }
  same_carry.push_back(ir::Xor{.src1 = a, .src2 = ir::Imm{.value = 0xFF}, .dst = a});
  same_carry.push_back(
      ir::Compare{.left = a, .right = ir::Imm{.value = 0xFF ^ std::get<ir::Imm>(load->src).value}});
  return Match{.tmps = {store->dst},
               .compare = std::move(compare),
               .same_carry = std::move(same_carry),
               .same_zero = std::move(same_zero),
               .start = i,
               .end = j + 2};
}

// `STA t; LDA y; CLC; SBC t`, with X or Y for A in the store.
std::optional<Match> one_byte(const Instructions& instrs, std::size_t i) {
  if (auto m = one_byte_constant(instrs, i)) {
    return m;
  }
  if (i + 4 > instrs.size()) {
    return std::nullopt;
  }
  const ir::Mov* store = plain_mov(instrs[i]);
  const ir::Mov* load = plain_mov(instrs[i + 1]);
  const auto* sub = as<ir::Sub>(instrs[i + 3]);
  if (store == nullptr || load == nullptr || sub == nullptr ||
      !isa<ir::ClearCarry>(instrs[i + 2]) || !isa<ir::Data, ir::ZP>(store->dst) ||
      !is_reg_a(load->dst) || !is_reg_a(sub->dst) || sub->src != store->dst) {
    return std::nullopt;
  }
  const ir::Type_reg* reg = reg_of(store->src);
  if (reg == nullptr || !takes(*reg, load->src, {store->dst})) {
    return std::nullopt;
  }
  return Match{.tmps = {store->dst},
               .compare = {ir::Compare{.left = store->src, .right = load->src}},
               .start = i,
               .end = i + 4};
}

// `STA t0; STX t1; LDA #k0; CMP t0; LDA #k1; SBC t1`, which compares
// with k+1 as `two_bytes` does with y.
std::optional<Match> two_bytes_constant(const Instructions& instrs, std::size_t i) {
  if (i + 6 > instrs.size()) {
    return std::nullopt;
  }
  const ir::Mov* lo = plain_mov(instrs[i]);
  const ir::Mov* hi = plain_mov(instrs[i + 1]);
  const ir::Mov* load_lo = plain_mov(instrs[i + 2]);
  const auto* cmp = as<ir::Compare>(instrs[i + 3]);
  const ir::Mov* load_hi = plain_mov(instrs[i + 4]);
  const auto* sub_hi = as<ir::Sub>(instrs[i + 5]);
  if (lo == nullptr || hi == nullptr || load_lo == nullptr || cmp == nullptr ||
      load_hi == nullptr || sub_hi == nullptr || !is_reg_a(lo->src) || !is_reg_x(hi->src) ||
      !isa<ir::Data, ir::ZP>(lo->dst) || !isa<ir::Data, ir::ZP>(hi->dst) || lo->dst == hi->dst ||
      !is_reg_a(load_lo->dst) || !is_reg_a(cmp->left) || cmp->right != lo->dst ||
      !is_reg_a(load_hi->dst) || !is_reg_a(sub_hi->dst) || sub_hi->src != hi->dst) {
    return std::nullopt;
  }
  const auto* k0 = as<ir::Imm>(load_lo->src);
  const auto* k1 = as<ir::Imm>(load_hi->src);
  if (k0 == nullptr || k1 == nullptr || k0->value < 0 || k0->value > 0xFF || k1->value < 0 ||
      k1->value > 0xFF) {
    return std::nullopt;
  }
  const asdl::Int k = (k1->value << 8 | k0->value) + 1;
  if (k > 0xFFFF) {
    return std::nullopt;
  }
  return Match{.tmps = {lo->dst, hi->dst},
               .compare = {ir::Compare{.left = lo->src, .right = ir::Imm{.value = k & 0xFF}},
                           ir::Mov{.src = hi->src, .dst = lo->src, .is_volatile = false},
                           ir::Sub{.src = ir::Imm{.value = k >> 8}, .dst = sub_hi->dst}},
               .start = i,
               .end = i + 6};
}

// `STA t0; STX t1; LDA y0; CLC; SBC t0; LDA y1; SBC t1`, which becomes
// `CMP y0; TXA; SBC y1`.
std::optional<Match> two_bytes(const Instructions& instrs, std::size_t i) {
  if (auto m = two_bytes_constant(instrs, i)) {
    return m;
  }
  if (i + 7 > instrs.size()) {
    return std::nullopt;
  }
  const ir::Mov* lo = plain_mov(instrs[i]);
  const ir::Mov* hi = plain_mov(instrs[i + 1]);
  const ir::Mov* load_lo = plain_mov(instrs[i + 2]);
  const auto* sub_lo = as<ir::Sub>(instrs[i + 4]);
  const ir::Mov* load_hi = plain_mov(instrs[i + 5]);
  const auto* sub_hi = as<ir::Sub>(instrs[i + 6]);
  if (lo == nullptr || hi == nullptr || load_lo == nullptr || sub_lo == nullptr ||
      load_hi == nullptr || sub_hi == nullptr || !isa<ir::ClearCarry>(instrs[i + 3]) ||
      !is_reg_a(lo->src) || !is_reg_x(hi->src) || !isa<ir::Data, ir::ZP>(lo->dst) ||
      !isa<ir::Data, ir::ZP>(hi->dst) || lo->dst == hi->dst || !is_reg_a(load_lo->dst) ||
      !is_reg_a(sub_lo->dst) || sub_lo->src != lo->dst || !is_reg_a(load_hi->dst) ||
      !is_reg_a(sub_hi->dst) || sub_hi->src != hi->dst) {
    return std::nullopt;
  }
  const std::vector<ir::Type_operand> tmps{lo->dst, hi->dst};
  const ir::Type_reg a = ir::A{};
  if (!takes(a, load_lo->src, tmps) || !takes(a, load_hi->src, tmps)) {
    return std::nullopt;
  }
  return Match{.tmps = tmps,
               .compare = {ir::Compare{.left = lo->src, .right = load_lo->src},
                           ir::Mov{.src = hi->src, .dst = lo->src, .is_volatile = false},
                           ir::Sub{.src = load_hi->src, .dst = sub_hi->dst}},
               .start = i,
               .end = i + 7};
}

// Returns whether the `BEQ` or `BNE` at `e` is the only reader of the
// flags at `e`, so that of C, N, and Z only its Z is read.
bool only_zero_read(const Instructions& instrs, const LabelMap& labels, std::size_t e) {
  const auto* br = as<ir::Branch>(instrs[e]);
  if (br == nullptr || !isa<ir::EQ, ir::NE>(br->cond) || e + 1 >= instrs.size()) {
    return false;
  }
  const long target = labels.find(br->target);
  return target >= 0 && c_dead_at(instrs, labels, e) && flags_dead_at(instrs, labels, e + 1) &&
         flags_dead_at(instrs, labels, static_cast<std::size_t>(target));
}

bool rewrite_one(ir::Function& fn, const AsmContext& ctx, const SymbolAddrs* slots) {
  Instructions& instrs = fn.instructions;
  const LabelMap labels(instrs);
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    std::optional<Match> m = two_bytes(instrs, i);
    if (!m) {
      m = one_byte(instrs, i);
    }
    if (!m) {
      continue;
    }
    const std::size_t e = m->end;
    if (e >= instrs.size()) {
      continue;
    }
    bool dead = true;
    for (const auto& t : m->tmps) {
      dead = dead && asm_dead_store::mem_dead_after(instrs, labels, e - 1, t, ctx, fn.name, slots);
    }
    // `CMP` leaves V as it was, and the 16-bit form's `SBC` subtracts
    // the other way round, so the V the original `SBC` set must be
    // dead.
    if (!dead || !v_dead_at(instrs, labels, e)) {
      continue;
    }
    Instructions after;
    std::size_t resume = e;
    const auto* zero = plain_mov(instrs[e]);
    const auto* zero_imm = zero != nullptr ? as<ir::Imm>(zero->src) : nullptr;
    if (zero_imm != nullptr && zero_imm->value == 0 && is_reg_a(zero->dst) &&
        e + 1 < instrs.size() && isa<ir::RotateLeft>(instrs[e + 1]) &&
        is_reg_a(std::get<ir::RotateLeft>(instrs[e + 1]).dst)) {
      after = {instrs[e], instrs[e + 1],
               ir::Xor{.src1 = ir::Reg{.reg = ir::A{}}, .src2 = ir::Imm{.value = 1},
                       .dst = ir::Reg{.reg = ir::A{}}}};
      resume = e + 2;
    } else if (const auto* br = as<ir::Branch>(instrs[e]);
               br != nullptr && isa<ir::CC, ir::CS>(br->cond)) {
      // The new code leaves a different value in A, and C is inverted on
      // both paths out of the branch, so A, N, Z, and C have to be dead
      // past it.
      const long target = labels.find(br->target);
      if (target < 0 || e + 1 >= instrs.size() || !a_dead_at(instrs, labels, e) ||
          !flags_dead_at(instrs, labels, e) ||
          !c_dead_at(instrs, labels, e + 1) ||
          !c_dead_at(instrs, labels, static_cast<std::size_t>(target))) {
        continue;
      }
      after = {ir::Branch{.cond = long_branches::invert(br->cond), .target = br->target}};
      resume = e + 1;
    } else if (m->same_carry.empty() || !a_dead_at(instrs, labels, e)) {
      continue;
    } else if (only_zero_read(instrs, labels, e)) {
      m->compare = std::move(m->same_zero);
    } else {
      m->compare = std::move(m->same_carry);
    }
    Instructions out(instrs.begin(), instrs.begin() + static_cast<long>(m->start));
    out.insert(out.end(), m->compare.begin(), m->compare.end());
    out.insert(out.end(), after.begin(), after.end());
    out.insert(out.end(), instrs.begin() + static_cast<long>(resume), instrs.end());
    instrs = std::move(out);
    return true;
  }
  return false;
}

}  // namespace

asm_ast::Program apply_compare_unswap(asm_ast::Program prog, const AsmContext& ctx,
                                      const SymbolAddrs* zp_slot_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      while (rewrite_one(*fn, ctx, zp_slot_symbols)) {
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
