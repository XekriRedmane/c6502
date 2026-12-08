#include "passes/index_swap.h"

#include <cstddef>
#include <optional>
#include <string>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/operand_rewrite.h"
#include "passes/redundant_compare.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using R = ir::Kind_reg;

using Instructions = std::vector<ir::Type_instruction>;

std::optional<R> reg_of(const ir::Type_operand& op) {
  if (const auto* r = as<ir::Reg>(op)) {
    return ir::kind(r->reg);
  }
  return std::nullopt;
}

ir::Type_reg other(const ir::Type_reg& reg) {
  if (isa<ir::X>(reg)) {
    return ir::Y{};
  }
  if (isa<ir::Y>(reg)) {
    return ir::X{};
  }
  return reg;
}

void swap_operand(ir::Type_operand& op) {
  if (auto* r = std::get_if<ir::Reg>(&op)) {
    r->reg = other(r->reg);
  } else if (auto* d = std::get_if<ir::IndexedData>(&op)) {
    d->index = other(d->index);
  }
}

bool in_zero_page(const std::string& name, const SymbolAddrs* zp_symbols) {
  return name.starts_with("__local_") || name.starts_with("__zpabi_") ||
         (zp_symbols != nullptr && zp_symbols->contains(name));
}

bool rmw(const ir::Type_instruction& ins) {
  return isa<ir::Inc, ir::Dec, ir::ArithmeticShiftLeft, ir::LogicalShiftRight, ir::RotateLeft,
             ir::RotateRight>(ins);
}

// Returns whether `ins` may sit in the stretch and still has a 6502 form
// with X and Y exchanged.
bool swappable(const ir::Type_instruction& ins, const SymbolAddrs* zp_symbols) {
  if (isa<ir::Label, ir::Branch, ir::ClearCarry, ir::SetCarry>(ins)) {
    return true;
  }
  if (!rmw(ins) && !isa<ir::Mov, ir::Compare, ir::Add, ir::Sub, ir::And, ir::Or, ir::Xor,
                        ir::Push, ir::Pop, ir::BitTest>(ins)) {
    return false;
  }
  bool ok = true;
  for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
    if (isa<ir::Indirect, ir::IndirectY, ir::IndirectZp, ir::IndirectZpY, ir::Frame, ir::Stack,
            ir::Pseudo>(op)) {
      ok = false;
    } else if (const auto* d = as<ir::IndexedData>(op)) {
      // `STX abs,Y`, `BIT abs,Y`, and the read-modify-writes on `abs,Y`
      // don't exist.
      const auto* mov = as<ir::Mov>(ins);
      ok = ok && !in_zero_page(d->name, zp_symbols) && !rmw(ins) && !isa<ir::BitTest>(ins) &&
           !(mov != nullptr && &op == &mov->dst && !is_reg_a(mov->src));
    }
  });
  return ok;
}

bool writes(const ir::Type_instruction& ins, R reg) {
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
  return dst != nullptr && reg_of(*dst) == reg;
}

// Returns whether `ins` loads `reg` without reading X or Y.
bool fresh_load(const ir::Type_instruction& ins, R reg) {
  const auto* mov = as<ir::Mov>(ins);
  if (mov == nullptr || reg_of(mov->dst) != reg) {
    return false;
  }
  const auto src = reg_of(mov->src);
  return src ? *src == R::A : !isa<ir::IndexedData>(mov->src);
}

// Returns whether the code from `a` to `e` is entered only at `a` and
// left only after `e`.
bool closed(const Instructions& instrs, const redundant_compare::LabelRefs& refs,
            const LabelMap& labels, std::size_t a, std::size_t e) {
  for (std::size_t k = a; k <= e; ++k) {
    if (const auto* label = as<ir::Label>(instrs[k])) {
      if (refs.table_targets.contains(label->name)) {
        return false;
      }
      if (const auto* r = refs.get(label->name)) {
        for (const long w : *r) {
          if (w < static_cast<long>(a) || w > static_cast<long>(e)) {
            return false;
          }
        }
      }
    } else if (const auto* branch = as<ir::Branch>(instrs[k])) {
      const long t = labels.find(branch->target);
      if (t <= static_cast<long>(a) || t > static_cast<long>(e)) {
        return false;
      }
    }
  }
  return true;
}

bool dead_at(const Instructions& instrs, const LabelMap& labels, R reg, std::size_t idx) {
  return reg == R::X ? x_dead_at(instrs, labels, idx) : y_dead_at(instrs, labels, idx);
}

bool swap_one(ir::Function& fn, const SymbolAddrs* zp_symbols) {
  Instructions& instrs = fn.instructions;
  const LabelMap labels(instrs);
  const redundant_compare::LabelRefs refs = redundant_compare::refs_with_tables(instrs);
  for (std::size_t e = 1; e + 1 < instrs.size(); ++e) {
    const auto* copy = as<ir::Mov>(instrs[e]);
    if (copy == nullptr) {
      continue;
    }
    // The copy is `Mov(Y, X)`, or `Mov(Y, A); Mov(A, X)` as the sweep
    // leaves it, and the same with X and Y the other way round.
    std::size_t first = e;
    auto from = reg_of(copy->src);
    const auto to = reg_of(copy->dst);
    if (from == R::A) {
      const auto* load = as<ir::Mov>(instrs[e - 1]);
      from = load != nullptr && is_reg_a(load->dst) ? reg_of(load->src) : std::nullopt;
      first = e - 1;
    }
    if (!from || !to || *from == R::A || *to == R::A || *from == *to || first == 0) {
      continue;
    }
    std::optional<std::size_t> start;
    for (std::size_t k = first; k-- > 0;) {
      if (!swappable(instrs[k], zp_symbols)) {
        break;
      }
      if (writes(instrs[k], *to)) {
        if (fresh_load(instrs[k], *to)) {
          start = k;
        }
        break;
      }
    }
    if (!start || !closed(instrs, refs, labels, *start, e) ||
        !dead_at(instrs, labels, *from, *start) || !dead_at(instrs, labels, *from, e + 1)) {
      continue;
    }
    const bool keep_a = !a_dead_at(instrs, labels, e + 1) || !flags_dead_at(instrs, labels, e + 1);
    const ir::Type_operand value = copy->dst;
    for (std::size_t k = *start; k < first; ++k) {
      for_each_operand_mut(instrs[k], swap_operand);
    }
    instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(first),
                 instrs.begin() + static_cast<std::ptrdiff_t>(e + 1));
    if (keep_a) {
      instrs.insert(instrs.begin() + static_cast<std::ptrdiff_t>(first),
                    ir::Mov{.src = value, .dst = ir::Reg{.reg = ir::A{}}});
    }
    return true;
  }
  return false;
}

}  // namespace

asm_ast::Program apply_index_swap(asm_ast::Program prog, const SymbolAddrs* zp_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      while (swap_one(*fn, zp_symbols)) {
      }
    }
  }
  return prog;
}

}  // namespace c6502::passes
