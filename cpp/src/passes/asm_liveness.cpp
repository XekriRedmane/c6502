#include "passes/asm_liveness.h"

#include <algorithm>
#include <set>
#include <tuple>
#include <unordered_set>

#include "passes/asm_effects.h"
#include "passes/asm_operands.h"
#include "passes/decimal_arith.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

// The register a walk follows.
enum class R { kA, kX, kY };

bool contains(const std::vector<std::string>& names, std::string_view name) {
  return std::find(names.begin(), names.end(), name) != names.end();
}

std::string_view reg_name(R reg) {
  switch (reg) {
    case R::kA:
      return "A";
    case R::kX:
      return "X";
    case R::kY:
      return "Y";
  }
  return "";
}

Locs loc_of(R reg) {
  switch (reg) {
    case R::kA:
      return kLocA;
    case R::kX:
      return kLocX;
    case R::kY:
      return kLocY;
  }
  return 0;
}

// The effects the walks read: the table's, for code after register
// allocation, or the stage's before it, when `homes` is set.
struct Model {
  const PseudoHomes* homes = nullptr;

  EffectsBeforeAllocation of(const ir::Type_instruction& instr) const {
    if (homes != nullptr) {
      return effects(instr, *homes);
    }
    const Effects e = effects(instr);
    return {.reads = e.reads, .writes = e.writes, .kills = kills(instr, e), .nz = e.nz};
  }
};

// Walks forward from `start` along the straight-line successors.
// Returns false when this path reads `reg` before a kill, and true when
// it ends without one (at a kill, at a `Ret` / `Return` that doesn't
// read the register, or at the end of the instructions). At a branch or
// jump it pushes the successors on `stack` and returns true, and the
// loop in `reg_dead_at` checks each one.
bool path_dead_from(Instrs instrs, std::size_t start, const LabelMap& labels,
                    std::vector<std::size_t>& stack, R reg, const Model& model) {
  std::size_t idx = start;
  while (idx < instrs.size()) {
    const ir::Type_instruction& instr = instrs[idx];
    if (const auto* ret = as<ir::Ret>(instr)) {
      if (reg == R::kA) {
        return !ret->save_a;
      }
      if (reg == R::kX) {
        return !ret->save_x;
      }
      return !ret->save_y;
    }
    if (const auto* ret = as<ir::Return>(instr)) {
      if (reg == R::kA) {
        return !ret->save_a;
      }
      if (reg == R::kX) {
        return !ret->save_x;
      }
      return !ret->save_y;
    }
    if (const auto* jump = as<ir::Jump>(instr)) {
      if (contains(jump->reg_args, reg_name(reg))) {
        return false;
      }
      const long tgt = labels.find(jump->target);
      if (tgt >= 0) {
        stack.push_back(static_cast<std::size_t>(tgt));
      }
      return true;
    }
    if (const auto* branch = as<ir::Branch>(instr)) {
      if (idx + 1 < instrs.size()) {
        stack.push_back(idx + 1);
      }
      const long tgt = labels.find(branch->target);
      if (tgt >= 0) {
        stack.push_back(static_cast<std::size_t>(tgt));
      }
      return true;
    }
    if (const auto* table = as<ir::JumpTable>(instr)) {
      if (reg == R::kA) {
        return false;
      }
      if (table->index == reg_name(reg)) {
        return true;
      }
      for (const auto& t : table_labels(*table)) {
        const long tgt = labels.find(t);
        if (tgt >= 0) {
          stack.push_back(static_cast<std::size_t>(tgt));
        }
      }
      return true;
    }
    if (isa<ir::Label>(instr)) {
      ++idx;
      continue;
    }
    const EffectsBeforeAllocation e = model.of(instr);
    if ((e.reads & loc_of(reg)) != 0) {
      return false;
    }
    if ((e.kills & loc_of(reg)) != 0) {
      return true;
    }
    ++idx;
  }
  return true;
}

bool reg_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx, R reg,
                 const Model& model) {
  std::unordered_set<std::size_t> visited;
  std::vector<std::size_t> stack{idx};
  while (!stack.empty()) {
    const std::size_t j = stack.back();
    stack.pop_back();
    if (!visited.insert(j).second) {
      continue;
    }
    if (!path_dead_from(instrs, j, labels, stack, reg, model)) {
      return false;
    }
  }
  return true;
}

// The walk of `all_flags_dead_at`.
bool all_flags_dead_walk(Instrs instrs, const LabelMap& labels, std::size_t idx,
                         const Model& model) {
  std::set<std::tuple<std::size_t, bool, bool>> visited;
  std::vector<std::tuple<std::size_t, bool, bool>> stack{{idx, true, true}};
  while (!stack.empty()) {
    auto [i, nz, c] = stack.back();
    stack.pop_back();
    while (i < instrs.size() && (nz || c)) {
      if (!visited.insert({i, nz, c}).second) {
        break;
      }
      const ir::Type_instruction& instr = instrs[i];
      if (isa<ir::Branch>(instr)) {
        return false;
      }
      const EffectsBeforeAllocation e = model.of(instr);
      if (c && (e.reads & kLocC) != 0) {
        return false;
      }
      if (isa<ir::Ret, ir::Return>(instr)) {
        break;
      }
      if (const auto* jump = as<ir::Jump>(instr)) {
        const long tgt = labels.find(jump->target);
        if (tgt >= 0) {
          stack.emplace_back(static_cast<std::size_t>(tgt), nz, c);
        }
        break;
      }
      nz = nz && (e.kills & kLocNZ) != kLocNZ;
      c = c && (e.kills & kLocC) == 0;
      ++i;
    }
  }
  return true;
}

// The walk of `flags_dead_at`.
bool flags_dead_walk(Instrs instrs, const LabelMap& labels, std::size_t idx,
                     const Model& model) {
  std::unordered_set<std::size_t> visited;
  std::vector<std::size_t> stack{idx};
  while (!stack.empty()) {
    std::size_t i = stack.back();
    stack.pop_back();
    while (i < instrs.size()) {
      if (!visited.insert(i).second) {
        break;
      }
      const ir::Type_instruction& instr = instrs[i];
      if (const auto* branch = as<ir::Branch>(instr)) {
        if (!isa<ir::CC, ir::CS, ir::VC, ir::VS>(branch->cond)) {
          return false;
        }
        const long tgt = labels.find(branch->target);
        if (tgt < 0) {
          return false;
        }
        stack.push_back(static_cast<std::size_t>(tgt));
        ++i;
        continue;
      }
      if (isa<ir::Ret, ir::Return>(instr)) {
        break;
      }
      if (const auto* jump = as<ir::Jump>(instr)) {
        const long tgt = labels.find(jump->target);
        if (tgt >= 0) {
          stack.push_back(static_cast<std::size_t>(tgt));
        }
        break;
      }
      if (isa<ir::Label>(instr)) {
        ++i;
        continue;
      }
      if ((model.of(instr).kills & kLocNZ) == kLocNZ) {
        break;
      }
      ++i;
    }
  }
  return true;
}

// Which flag `one_flag_dead` follows.
enum class Flag { kC, kV };

Locs flag_loc(Flag flag) { return flag == Flag::kC ? kLocC : kLocV; }

bool flag_branch(const ir::Type_condition& cond, Flag flag) {
  return flag == Flag::kC ? isa<ir::CC, ir::CS>(cond) : isa<ir::VC, ir::VS>(cond);
}

// Returns whether the flag `flag` is dead at `instrs[idx]`, on every
// path forward until an instruction writes it. A `Return` or `Ret` ends
// a path, and so does a tail call.
bool one_flag_dead(Instrs instrs, const LabelMap& labels, std::size_t idx, Flag flag,
                   const Model& model) {
  std::unordered_set<std::size_t> visited;
  std::vector<std::size_t> stack{idx};
  while (!stack.empty()) {
    std::size_t i = stack.back();
    stack.pop_back();
    while (i < instrs.size() && visited.insert(i).second) {
      const ir::Type_instruction& x = instrs[i];
      const EffectsBeforeAllocation e = model.of(x);
      if ((e.reads & flag_loc(flag)) != 0) {
        return false;
      }
      if (const auto* branch = as<ir::Branch>(x)) {
        if (flag_branch(branch->cond, flag)) {
          return false;
        }
        const long tgt = labels.find(branch->target);
        if (tgt < 0) {
          return false;
        }
        stack.push_back(static_cast<std::size_t>(tgt));
      }
      if (isa<ir::Return, ir::Ret>(x)) {
        break;
      }
      if (const auto* jump = as<ir::Jump>(x)) {
        const long tgt = labels.find(jump->target);
        if (tgt >= 0) {
          stack.push_back(static_cast<std::size_t>(tgt));
        }
        break;
      }
      if ((e.kills & flag_loc(flag)) != 0) {
        break;
      }
      ++i;
    }
  }
  return true;
}

}  // namespace

LabelMap::LabelMap(Instrs instrs) {
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (const auto* label = as<ir::Label>(instrs[i])) {
      index_[label->name] = static_cast<long>(i);
    }
  }
}

long LabelMap::find(const std::string& name) const {
  const auto it = index_.find(name);
  return it == index_.end() ? -1 : it->second;
}

std::vector<std::pair<std::string, long>> LabelMap::entries() const {
  std::vector<std::pair<std::string, long>> out(index_.begin(), index_.end());
  std::sort(out.begin(), out.end());
  return out;
}

LabelMap label_map(Instrs instrs) { return LabelMap(instrs); }

bool is_reg_a(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::A>(r->reg);
}

bool is_reg_x(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::X>(r->reg);
}

bool is_reg_y(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::Y>(r->reg);
}

bool a_dead_at(Instrs instrs, std::size_t idx) {
  return a_dead_at(instrs, LabelMap(instrs), idx);
}
bool a_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx) {
  return reg_dead_at(instrs, labels, idx, R::kA, Model{});
}
bool a_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx,
               const PseudoHomes& homes) {
  return reg_dead_at(instrs, labels, idx, R::kA, Model{.homes = &homes});
}
bool x_dead_at(Instrs instrs, std::size_t idx) {
  return x_dead_at(instrs, LabelMap(instrs), idx);
}
bool x_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx) {
  return reg_dead_at(instrs, labels, idx, R::kX, Model{});
}
bool x_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx,
               const PseudoHomes& homes) {
  return reg_dead_at(instrs, labels, idx, R::kX, Model{.homes = &homes});
}
bool y_dead_at(Instrs instrs, std::size_t idx) {
  return y_dead_at(instrs, LabelMap(instrs), idx);
}
bool y_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx) {
  return reg_dead_at(instrs, labels, idx, R::kY, Model{});
}
bool y_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx,
               const PseudoHomes& homes) {
  return reg_dead_at(instrs, labels, idx, R::kY, Model{.homes = &homes});
}

bool reads_a(const ir::Type_instruction& instr) {
  return (effects(instr).reads & kLocA) != 0;
}

// Returns whether `instr` writes `loc` without reading it first. A call
// counts even when it passes an argument in the register, since the
// walks test whether an instruction reads a register before they test
// whether it kills it.
bool kills(const ir::Type_instruction& instr, Locs loc) {
  return (kills(instr, effects(instr)) & loc) != 0;
}

bool kills_a(const ir::Type_instruction& instr) { return kills(instr, kLocA); }

bool reads_x(const ir::Type_instruction& instr) {
  return (effects(instr).reads & kLocX) != 0;
}

bool reads_y(const ir::Type_instruction& instr) {
  return (effects(instr).reads & kLocY) != 0;
}

bool call_preserves(const ir::Type_instruction& instr, std::string_view reg) {
  const auto* call = as<ir::Call>(instr);
  return call != nullptr && contains(call->preserves, reg);
}

bool kills_x(const ir::Type_instruction& instr) { return kills(instr, kLocX); }

bool kills_y(const ir::Type_instruction& instr) { return kills(instr, kLocY); }

bool sets_up_y(const ir::Type_instruction& instr) {
  if (const auto* d = as<ir::DecimalArith>(instr)) {
    return decimal_arith::writes_y(*d);
  }
  bool found = false;
  for_each_operand<false>(instr, [&](const ir::Type_operand& op) {
    found = found || isa<ir::Indirect, ir::IndirectZp, ir::Frame, ir::Stack>(op);
  });
  return found;
}

bool returns_carry(const ir::Type_instruction& instr) {
  if (const auto* ret = as<ir::Ret>(instr)) {
    return ret->save_c;
  }
  if (const auto* ret = as<ir::Return>(instr)) {
    return ret->save_c;
  }
  return false;
}

bool passes_carry(const ir::Type_instruction& instr) {
  if (const auto* call = as<ir::Call>(instr)) {
    return contains(call->reg_args, "C");
  }
  if (const auto* jump = as<ir::Jump>(instr)) {
    return contains(jump->reg_args, "C");
  }
  return false;
}

bool flags_dead_at(Instrs instrs, std::size_t idx) {
  return flags_dead_at(instrs, LabelMap(instrs), idx);
}
bool flags_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx) {
  return flags_dead_walk(instrs, labels, idx, Model{});
}
bool flags_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx,
                   const PseudoHomes& homes) {
  return flags_dead_walk(instrs, labels, idx, Model{.homes = &homes});
}
bool all_flags_dead_at(Instrs instrs, std::size_t idx) {
  return all_flags_dead_at(instrs, LabelMap(instrs), idx);
}
bool all_flags_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx) {
  return all_flags_dead_walk(instrs, labels, idx, Model{});
}
bool c_dead_at(Instrs instrs, std::size_t idx) {
  return c_dead_at(instrs, LabelMap(instrs), idx);
}
bool c_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx) {
  return one_flag_dead(instrs, labels, idx, Flag::kC, Model{});
}
bool c_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx,
               const PseudoHomes& homes) {
  return one_flag_dead(instrs, labels, idx, Flag::kC, Model{.homes = &homes});
}
bool v_dead_at(Instrs instrs, std::size_t idx) {
  return v_dead_at(instrs, LabelMap(instrs), idx);
}
bool v_dead_at(Instrs instrs, const LabelMap& labels, std::size_t idx) {
  return one_flag_dead(instrs, labels, idx, Flag::kV, Model{});
}

bool sets_flags(const ir::Type_instruction& instr) {
  return (effects(instr).writes & kLocNZ) == kLocNZ;
}

}  // namespace c6502::passes
