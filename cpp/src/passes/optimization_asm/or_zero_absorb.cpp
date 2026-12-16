// Folds `Mov(Imm(0), A); Or(X, A)` into `Mov(X, A)` on the asm SSA form.
//
// The idiom that builds a word from two bytes, `(uint16_t)hi << 8 |
// (uint16_t)lo`, lowers to byte-level `Mov` and `Or` instructions. The
// lowering of `<< 8` writes `Imm(0)` into the low byte of the shifted
// value, and the OR with the low byte's zero extension reads that 0
// back, which gives
//
//     Mov(Imm(0), Reg(A))      # LDA #0
//     Or(X, Reg(A))            # ORA X
//
// which is `Mov(X, Reg(A))` (LDA X), with the same value in A and the
// same effect on N and Z. Folding it before coalescing leaves direct
// chains of copies from the operand bytes to the bytes of the value
// built, so the move coalescing can give them one color.
//
// `apply_const_arith_fold` isn't used for this. It runs in the
// peephole fixed point after the coloring, and it drops `Or(Imm(0), A)`
// after any write of A as an identity that keeps the flags. That is
// sound when control flow at emission is straight within a block, but
// in the asm SSA form the IR still has `Mov(Reg(A), Pseudo)`
// definitions whose A is read by a later `Or(Imm(0), A)` whose effect
// on the flags sets N and Z from A again for a `Branch` past a join of
// two paths (the `!` operator's sequence that makes a boolean and then
// tests it, for one). Dropping that `ORA #0` here would lose the flags
// read after the join. Folding only the load leaves a `Mov(X, A)` with the
// flags the `LDA #0; ORA X` pair set, which is safe whatever the joins.
//
// It also folds the low byte of an add whose operand's low byte is 0,
// which the address of an object at a fixed address such as $2000
// gives (`translate_get_address`):
//
//     Mov(Imm(0), Reg(A))      # LDA #0
//     ClearCarry               # CLC
//     Add(X, Reg(A))           # ADC X
//     Mov(Reg(A), lo)          # STA lo
//     Mov(hi1, Reg(A))         # LDA hi1
//     Add(hi2, Reg(A))         # ADC hi2
//
// The low add leaves A holding X and C clear, so it becomes `Mov(X, A)`
// and the `ClearCarry` moves down to the next `Add`. Only `Mov`s that
// read neither C nor V and keep C may come between, with their pseudos
// at an absolute address or in a frame slot (`effects` before
// allocation with the default `PseudoHomes`), and the next `Add`
// sets N, Z, C, and V as before. `Mov(X, A); ClearCarry;
// Add(Imm(0), A)` folds the same way.
#include "passes/optimization_asm/or_zero_absorb.h"

#include <optional>
#include <vector>

#include "passes/asm_effects.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_reg_a(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::A>(r->reg);
}

// Returns the `Mov(X, A)` that `Mov(Imm(0), A); Or(X, A)` folds into,
// or nothing. The new `Mov` isn't volatile: the first `Mov` wasn't, and
// an `Or` has no volatile flag.
std::optional<ir::Mov> try_absorb(const ir::Type_instruction& a, const ir::Type_instruction& b) {
  const auto* mov = as<ir::Mov>(a);
  if (mov == nullptr || mov->is_volatile || !is_reg_a(mov->dst)) {
    return std::nullopt;
  }
  const auto* imm = as<ir::Imm>(mov->src);
  if (imm == nullptr || imm->value != 0) {
    return std::nullopt;
  }
  const auto* orr = as<ir::Or>(b);
  if (orr == nullptr || !is_reg_a(orr->dst)) {
    return std::nullopt;
  }
  return ir::Mov{.src = orr->src, .dst = mov->dst, .is_volatile = false};
}

bool is_zero(const ir::Type_operand& op) {
  const auto* imm = as<ir::Imm>(op);
  return imm != nullptr && (imm->value & 0xFF) == 0;
}

// Returns the `Mov` into A that an add of 0 with the carry clear at
// `instrs[i]` leaves, when an `Add` into A follows it after nothing but
// `Mov`s, and the index of that `Add`.
std::optional<std::pair<ir::Mov, std::size_t>> try_zero_add(
    const std::vector<ir::Type_instruction>& instrs, std::size_t i) {
  if (i + 3 >= instrs.size() || !isa<ir::ClearCarry>(instrs[i + 1])) {
    return std::nullopt;
  }
  const auto* mov = as<ir::Mov>(instrs[i]);
  const auto* add = as<ir::Add>(instrs[i + 2]);
  if (mov == nullptr || add == nullptr || !is_reg_a(mov->dst) || !is_reg_a(add->dst) ||
      is_reg_a(mov->src) || is_reg_a(add->src)) {
    return std::nullopt;
  }
  std::optional<ir::Mov> load;
  if (!mov->is_volatile && is_zero(mov->src)) {
    load = ir::Mov{.src = add->src, .dst = mov->dst, .is_volatile = false};
  } else if (is_zero(add->src)) {
    load = *mov;
  } else {
    return std::nullopt;
  }
  const auto passes_carry_by = [](const ir::Type_instruction& instr) {
    const EffectsBeforeAllocation e = effects(instr, PseudoHomes{});
    return isa<ir::Mov>(instr) && (e.reads & (kLocC | kLocV)) == 0 && (e.writes & kLocC) == 0;
  };
  std::size_t j = i + 3;
  while (j < instrs.size() && passes_carry_by(instrs[j])) {
    ++j;
  }
  const ir::Add* next = j < instrs.size() ? as<ir::Add>(instrs[j]) : nullptr;
  if (next == nullptr || !is_reg_a(next->dst)) {
    return std::nullopt;
  }
  return std::make_pair(std::move(*load), j);
}

}  // namespace

ir::Function absorb_zero_load(ir::Function fn) {
  auto& instrs = fn.instructions;
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size());
  std::size_t i = 0;
  while (i + 1 < instrs.size()) {
    if (auto zero_add = try_zero_add(instrs, i)) {
      auto& [load, next] = *zero_add;
      out.push_back(std::move(load));
      for (std::size_t k = i + 3; k < next; ++k) {
        out.push_back(std::move(instrs[k]));
      }
      out.push_back(ir::ClearCarry{});
      i = next;
      continue;
    }
    if (auto folded = try_absorb(instrs[i], instrs[i + 1])) {
      out.push_back(std::move(*folded));
      i += 2;
      continue;
    }
    out.push_back(std::move(instrs[i]));
    ++i;
  }
  for (; i < instrs.size(); ++i) {
    out.push_back(std::move(instrs[i]));
  }
  instrs = std::move(out);
  return fn;
}

}  // namespace c6502::passes
