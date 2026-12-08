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
  std::size_t start = 0;
  std::size_t end = 0;  // one past the last `SBC`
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

// `STA t; LDA y; CLC; SBC t`, with X or Y for A in the store.
std::optional<Match> one_byte(const Instructions& instrs, std::size_t i) {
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

// `STA t0; STX t1; LDA y0; CLC; SBC t0; LDA y1; SBC t1`, which becomes
// `CMP y0; TXA; SBC y1`.
std::optional<Match> two_bytes(const Instructions& instrs, std::size_t i) {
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
    } else {
      continue;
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
