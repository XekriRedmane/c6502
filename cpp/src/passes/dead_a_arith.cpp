#include "passes/dead_a_arith.h"

#include <utility>
#include <vector>

#include "passes/asm_effects.h"

namespace c6502::passes::dead_a_arith {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool flags_reflect_src_reg(Instrs instrs, std::size_t i, const std::vector<bool>* dropped) {
  const auto gone = [&](std::size_t k) { return dropped != nullptr && (*dropped)[k]; };
  const auto* mov = as<ir::Mov>(instrs[i]);
  if (mov == nullptr || !is_reg_a(mov->dst)) {
    return false;
  }
  const auto* src = as<ir::Reg>(mov->src);
  if (src == nullptr || !isa<ir::X, ir::Y>(src->reg)) {
    return false;
  }
  const Locs reg = loc_of(src->reg);
  for (std::size_t j = i; j-- > 0;) {
    if (isa<ir::Label, ir::Jump, ir::Branch, ir::Ret, ir::Return, ir::JumpTable,
            ir::JumpIndirect>(instrs[j])) {
      return false;
    }
    if (gone(j) || (effects(instrs[j]).writes & kLocNZ) == 0) {
      continue;
    }
    bool reflects = nz_from_after(instrs[j], reg, false);
    for (std::size_t k = j + 1; k < i; ++k) {
      if (!gone(k)) {
        reflects = nz_from_after(instrs[k], reg, reflects);
      }
    }
    return reflects;
  }
  return false;
}

}  // namespace c6502::passes::dead_a_arith

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_xy_reg(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::X, ir::Y>(r->reg);
}

bool is_pure_source(const ir::Type_operand& op) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh, ir::Data, ir::ZP,
             ir::IndexedData>(op);
}

bool is_dead_index_load(Instrs instrs, const LabelMap& labels, std::size_t i) {
  const auto* ins = as<ir::Mov>(instrs[i]);
  if (ins == nullptr || ins->is_volatile || !is_xy_reg(ins->dst) ||
      !isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh, ir::Data, ir::ZP>(
          ins->src)) {
    return false;
  }
  const bool dead = isa<ir::X>(std::get<ir::Reg>(ins->dst).reg)
                        ? x_dead_at(instrs, labels, i + 1)
                        : y_dead_at(instrs, labels, i + 1);
  return dead && flags_dead_at(instrs, labels, i + 1);
}

bool is_dead_pointer_load(Instrs instrs, const LabelMap& labels, std::size_t i) {
  const auto* ins = as<ir::Mov>(instrs[i]);
  if (ins == nullptr || ins->is_volatile || !is_reg_a(ins->dst) ||
      !isa<ir::IndirectZp, ir::IndirectZpY>(ins->src)) {
    return false;
  }
  if (!(a_dead_at(instrs, labels, i + 1) && flags_dead_at(instrs, labels, i + 1))) {
    return false;
  }
  return (effects(instrs[i]).writes & kLocY) == 0 || y_dead_at(instrs, labels, i + 1);
}

bool writes_only_a_and_flags(const ir::Type_instruction& instr) {
  if (const auto* m = as<ir::Mov>(instr)) {
    if (m->is_volatile || !is_reg_a(m->dst)) {
      return false;
    }
    return is_pure_source(m->src) || is_xy_reg(m->src);
  }
  if (const auto* a = as<ir::Add>(instr)) {
    return is_reg_a(a->dst) && is_pure_source(a->src);
  }
  if (const auto* s = as<ir::Sub>(instr)) {
    return is_reg_a(s->dst) && is_pure_source(s->src);
  }
  if (const auto* a = as<ir::And>(instr)) {
    return is_reg_a(a->dst) && is_pure_source(a->src);
  }
  if (const auto* o = as<ir::Or>(instr)) {
    return is_reg_a(o->dst) && is_pure_source(o->src);
  }
  if (const auto* x = as<ir::Xor>(instr)) {
    if (!is_reg_a(x->dst)) {
      return false;
    }
    for (const ir::Type_operand* s : {&x->src1, &x->src2}) {
      if (!is_reg_a(*s) && !is_pure_source(*s)) {
        return false;
      }
    }
    return true;
  }
  if (const auto* s = as<ir::ArithmeticShiftLeft>(instr)) {
    return is_reg_a(s->dst);
  }
  if (const auto* s = as<ir::LogicalShiftRight>(instr)) {
    return is_reg_a(s->dst);
  }
  if (const auto* s = as<ir::RotateLeft>(instr)) {
    return is_reg_a(s->dst);
  }
  if (const auto* s = as<ir::RotateRight>(instr)) {
    return is_reg_a(s->dst);
  }
  return false;
}

// `dropped` marks the instructions before `i` that this round already
// drops. Each of the other rules reads only liveness, which a dead
// instruction's removal doesn't change, but the flags rule reads the
// instruction that set N and Z, so it has to see the program without
// them. In `TXA; SEC; TXA; BEQ`, each TXA is otherwise dropped because
// of the other.
bool droppable(Instrs instrs, const LabelMap& labels, std::size_t i, const std::vector<bool>& dropped) {
  if (is_dead_index_load(instrs, labels, i) ||
      is_dead_pointer_load(instrs, labels, i)) {
    return true;
  }
  const ir::Type_instruction& instr = instrs[i];
  if (!writes_only_a_and_flags(instr)) {
    return false;
  }
  const std::size_t after = i + 1;
  if (!a_dead_at(instrs, labels, after)) {
    return false;
  }
  const Effects e = effects(instr);
  if ((e.writes & (kLocC | kLocV)) != 0) {
    return flags_dead_at(instrs, labels, after) &&
           ((e.writes & kLocC) == 0 || c_dead_at(instrs, labels, after)) &&
           ((e.writes & kLocV) == 0 || v_dead_at(instrs, labels, after));
  }
  if (flags_dead_at(instrs, labels, after)) {
    return true;
  }
  return dead_a_arith::flags_reflect_src_reg(instrs, i, &dropped);
}

void rewrite_function(ir::Function& fn) {
  auto& instrs = fn.instructions;
  while (true) {
    const LabelMap labels(instrs);
    std::vector<bool> drop(instrs.size(), false);
    bool any = false;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      if (droppable(instrs, labels, i, drop)) {
        drop[i] = true;
        any = true;
      }
    }
    if (!any) {
      return;
    }
    std::vector<ir::Type_instruction> out;
    out.reserve(instrs.size());
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      if (!drop[i]) {
        out.push_back(std::move(instrs[i]));
      }
    }
    instrs = std::move(out);
  }
}

}  // namespace

asm_ast::Program apply_dead_a_arith_elimination(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn);
    }
  }
  return prog;
}

}  // namespace c6502::passes
