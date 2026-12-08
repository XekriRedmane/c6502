#include "passes/bcd_in_place.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/decimal_arith.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

bool is_slot(const ir::Type_operand& op) { return isa<ir::Data, ir::ZP>(op); }

bool foldable(const ir::Type_operand& op) { return isa<ir::Data, ir::ZP, ir::IndexedData>(op); }

std::optional<ir::Kind_reg> index_of(const ir::Type_operand& op) {
  if (const auto* d = as<ir::IndexedData>(op)) {
    return ir::kind(d->index);
  }
  return std::nullopt;
}

bool fits(const ir::Type_operand& op, const ir::DecimalArith& instr) {
  return index_of(op) != ir::Kind_reg::Y || !decimal_arith::writes_y(instr);
}

// A copy between a slot and other memory at `instrs[first..last]`, which
// is one memory-to-memory `Mov`, or a load into A and a store from A.
struct Copy {
  ir::Type_operand mem;
  std::size_t first;
  std::size_t last;
};

// Returns the copy of memory into `slot` that ends at `instrs[at]`.
std::optional<Copy> load_into(const Instructions& instrs, std::size_t at,
                              const ir::Type_operand& slot) {
  const auto* store = as<ir::Mov>(instrs[at]);
  if (store == nullptr || store->is_volatile || store->dst != slot) {
    return std::nullopt;
  }
  if (foldable(store->src) && store->src != slot) {
    return Copy{.mem = store->src, .first = at, .last = at};
  }
  if (!is_reg_a(store->src) || at == 0) {
    return std::nullopt;
  }
  const auto* load = as<ir::Mov>(instrs[at - 1]);
  if (load == nullptr || load->is_volatile || !is_reg_a(load->dst) || !foldable(load->src) ||
      load->src == slot) {
    return std::nullopt;
  }
  return Copy{.mem = load->src, .first = at - 1, .last = at};
}

// Returns the copy of `slot` into memory that starts at `instrs[at]`.
std::optional<Copy> store_from(const Instructions& instrs, std::size_t at,
                               const ir::Type_operand& slot) {
  const auto* load = as<ir::Mov>(instrs[at]);
  if (load == nullptr || load->is_volatile || load->src != slot) {
    return std::nullopt;
  }
  if (foldable(load->dst) && load->dst != slot) {
    return Copy{.mem = load->dst, .first = at, .last = at};
  }
  if (!is_reg_a(load->dst) || at + 1 >= instrs.size()) {
    return std::nullopt;
  }
  const auto* store = as<ir::Mov>(instrs[at + 1]);
  if (store == nullptr || store->is_volatile || !is_reg_a(store->src) || !foldable(store->dst) ||
      store->dst == slot) {
    return std::nullopt;
  }
  return Copy{.mem = store->dst, .first = at, .last = at + 1};
}

// Returns whether a store may move up past `ins`, which it may when
// `ins` is a straight-line instruction that leaves the decimal flag
// alone.
bool passable(const ir::Type_instruction& ins) {
  return isa<ir::Mov, ir::ClearCarry, ir::SetCarry, ir::And, ir::Or, ir::Xor, ir::Add, ir::Sub,
             ir::ArithmeticShiftLeft, ir::LogicalShiftRight, ir::RotateLeft, ir::RotateRight,
             ir::Compare, ir::BitTest, ir::Inc, ir::Dec, ir::Push, ir::Pop>(ins);
}

bool writes_reg(const ir::Type_instruction& ins, ir::Kind_reg reg) {
  const ir::Type_operand* dst = nullptr;
  if (const auto* mov = as<ir::Mov>(ins)) {
    dst = &mov->dst;
  } else if (const auto* inc = as<ir::Inc>(ins)) {
    dst = &inc->dst;
  } else if (const auto* dec = as<ir::Dec>(ins)) {
    dst = &dec->dst;
  } else if (const auto* pop = as<ir::Pop>(ins)) {
    dst = &pop->dst;
  }
  const auto* r = dst != nullptr ? as<ir::Reg>(*dst) : nullptr;
  return (r != nullptr && ir::kind(r->reg) == reg) || (reg == ir::Kind_reg::Y && sets_up_y(ins));
}

class Folder {
 public:
  Folder(ir::Function& fn, const AsmContext& ctx, const SymbolAddrs& slot_symbols)
      : fn_(fn), ctx_(ctx), slots_(slot_symbols), alias_{.zp_slot_symbols = &slot_symbols} {}

  bool fold_one() {
    Instructions& instrs = fn_.instructions;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      const auto* d = as<ir::DecimalArith>(instrs[i]);
      if (d == nullptr || d->dst.size() != 1) {
        continue;
      }
      if (fold_left(i, *d) || fold_dst(i, *d)) {
        return true;
      }
    }
    return false;
  }

 private:
  bool touches(const ir::Type_instruction& ins, const ir::Type_operand& mem) const {
    bool found = false;
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      found = found || (!isa<ir::Reg, ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op) &&
                        may_alias(op, mem, ctx_, alias_));
    });
    return found;
  }

  bool dead_after(std::size_t idx, const ir::Type_operand& slot) const {
    return asm_dead_store::mem_dead_after(fn_.instructions, idx, slot, ctx_, fn_.name, &slots_);
  }

  void replace(std::size_t i, ir::DecimalArith d, const Copy& copy) {
    Instructions& instrs = fn_.instructions;
    instrs[i] = std::move(d);
    instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(copy.first),
                 instrs.begin() + static_cast<std::ptrdiff_t>(copy.last + 1));
  }

  // Folds the copy just before the chain into the slot of `left`. The
  // slot has to be dead after the chain unless the chain also writes it.
  bool fold_left(std::size_t i, const ir::DecimalArith& d) {
    const ir::Type_operand& slot = d.left[0];
    if (i == 0 || !is_slot(slot) || d.right[0] == slot) {
      return false;
    }
    const auto copy = load_into(fn_.instructions, i - 1, slot);
    if (!copy || !fits(copy->mem, d) || (d.dst[0] != slot && !dead_after(i, slot))) {
      return false;
    }
    ir::DecimalArith out = d;
    out.left[0] = copy->mem;
    replace(i, std::move(out), *copy);
    return true;
  }

  // Folds the store of the slot in `dst` into the chain, moving it up past
  // the instructions between them. With none between, A holds the sum
  // after either form, and otherwise A has to be dead after the store.
  bool fold_dst(std::size_t i, const ir::DecimalArith& d) {
    const Instructions& instrs = fn_.instructions;
    const ir::Type_operand& slot = d.dst[0];
    if (!is_slot(slot)) {
      return false;
    }
    std::size_t j = i + 1;
    while (j < instrs.size() && passable(instrs[j]) && !touches(instrs[j], slot)) {
      ++j;
    }
    if (j >= instrs.size()) {
      return false;
    }
    const auto copy = store_from(instrs, j, slot);
    if (!copy || !fits(copy->mem, d) || may_alias(copy->mem, slot, ctx_, alias_) ||
        copy->last + 1 >= instrs.size()) {
      return false;
    }
    const auto index = index_of(copy->mem);
    for (std::size_t k = i + 1; k < j; ++k) {
      if (touches(instrs[k], copy->mem) || (index && writes_reg(instrs[k], *index))) {
        return false;
      }
    }
    const std::size_t after = copy->last + 1;
    if (!flags_dead_at(instrs, after) || (j > i + 1 && !a_dead_at(instrs, after)) ||
        !dead_after(copy->last, slot)) {
      return false;
    }
    ir::DecimalArith out = d;
    out.dst[0] = copy->mem;
    replace(i, std::move(out), *copy);
    return true;
  }

  ir::Function& fn_;
  const AsmContext& ctx_;
  const SymbolAddrs& slots_;
  MayAliasOptions alias_;
};

}  // namespace

asm_ast::Program apply_bcd_in_place(asm_ast::Program prog, const AsmContext& ctx,
                                    const SymbolAddrs& slot_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      Folder folder(*fn, ctx, slot_symbols);
      while (folder.fold_one()) {
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
