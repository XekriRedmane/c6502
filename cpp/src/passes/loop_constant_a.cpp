// Loads a loop's one constant in A once, before the loop.
//
// In a loop where every write of A is `LDA #k` of one constant `k`,
// except for `TXA` / `TYA` transfers whose value is read only where it
// equals `k`, A holds `k` wherever the loop reads it once the transfers
// are gone. The pass removes the loads and the transfers and puts one
// `LDA #k` in front of the loop's header.
//
// The transfers are what a test of an index register leaves, as in the
// loop that clears an automatic aggregate's bytes
// (`c99_to_tac._emit_zero_bytes`):
//
//     LDY #n                    LDY #n
//     .clear:                   LDA #0
//     DEY                       .clear:
//     LDA #0          ->        DEY
//     STA v,Y                   STA v,Y
//     TYA                       BNE .clear
//     BNE .clear
//
// `dead_a_arith` drops a `TYA` whose flags `DEY` has already set, but
// here the `LDA #0` sets the flags between them, and the `LDA #0` can't
// leave the loop while the `TYA` writes A. So this pass takes the two
// steps together. The loop is 4 cycles a byte shorter and a byte
// smaller.
//
// What the loop must look like
//
// The loop runs from its header label to a branch or jump back to it,
// which comes later in the code, and nothing outside it branches to the
// header or into it. The instruction before the header doesn't end its
// block, so the code before the loop falls into the new `LDA #k`. Every
// instruction in the loop is one of these.
//
//   * `LDA #k`, all with the same `k`, where N and Z are dead after
//     it, since the load is gone.
//   * `TXA` or `TYA`, where N and Z are dead after it or already set
//     from the register (`dead_a_arith::flags_reflect_src_reg`, asked
//     of the code without the loads), and A is dead after it or holds
//     `k` at every read that its value reaches (known_state.h). The
//     `TYA` of the clearing loop reaches the code after the loop, which
//     can read the 0 that `BNE` falling through leaves in A.
//   * An instruction whose code doesn't write A (asm_effects.h).
//
// A is dead at the header, so nothing in the loop reads the value A held
// before it, and N and Z are dead there, since the new `LDA #k` sets
// them.
//
// Why the values stay the same
//
// After the change A holds `k` from the header on. A read of A in the
// loop or after it got its value from one of the loads, which was `k`,
// or from a transfer at a read where A held `k`, since A is dead at the
// header. The flags are unchanged wherever they're read. A removed
// load's N and Z are dead, a removed transfer's are what the earlier
// instruction set from the same register, and the new load's are dead
// at the header.
#include "passes/loop_constant_a.h"

#include <algorithm>
#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_effects.h"
#include "passes/asm_licm.h"
#include "passes/asm_liveness.h"
#include "passes/dead_a_arith.h"
#include "passes/known_state.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using InstrVec = std::vector<ir::Type_instruction>;

bool is_constant_load(const ir::Type_instruction& ins) {
  const auto* mov = as<ir::Mov>(ins);
  return mov != nullptr && is_reg_a(mov->dst) &&
         isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(mov->src);
}

bool is_xy(const ir::Type_operand& op) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && isa<ir::X, ir::Y>(r->reg);
}

bool is_transfer(const ir::Type_instruction& ins) {
  const auto* mov = as<ir::Mov>(ins);
  return mov != nullptr && is_reg_a(mov->dst) && is_xy(mov->src);
}

// Returns whether A holds `value` at every read of A that the code from
// `instrs[from]` reaches before it writes A, as `known` shows. A
// transfer whose value such reads take leaves A holding `value` for
// them, so the transfer can go.
bool reads_see(const InstrVec& instrs, const LabelMap& labels, const KnownStateAnalysis& known,
               std::size_t from, const ir::Type_operand& value) {
  std::vector<bool> seen(instrs.size(), false);
  std::vector<std::size_t> work{from};
  const auto go = [&](const std::string& target) {
    const long t = labels.find(target);
    if (t < 0) {
      return false;
    }
    work.push_back(static_cast<std::size_t>(t));
    return true;
  };
  while (!work.empty()) {
    const std::size_t k = work.back();
    work.pop_back();
    if (k >= instrs.size()) {
      return false;
    }
    if (seen[k]) {
      continue;
    }
    seen[k] = true;
    const Effects& e = known.effects_of(k);
    if ((e.reads & kLocA) != 0 && !known.holds(known.before(k), kLocA, value)) {
      return false;
    }
    if ((e.writes & kLocA) != 0) {
      continue;
    }
    const auto& ins = instrs[k];
    if (const auto* b = as<ir::Branch>(ins)) {
      if (!go(b->target)) {
        return false;
      }
      work.push_back(k + 1);
    } else if (const auto* j = as<ir::Jump>(ins)) {
      if (!go(j->target)) {
        return false;
      }
    } else if (isa<ir::JumpTable, ir::JumpIndirect>(ins)) {
      return false;
    } else if (!isa<ir::Ret, ir::Return>(ins)) {
      work.push_back(k + 1);
    }
  }
  return true;
}

std::optional<InstrVec> rewrite_loop(const InstrVec& instrs, const LabelMap& labels,
                                     std::size_t h, std::size_t b) {
  const std::string& header = std::get<ir::Label>(instrs[h]).name;
  if (!asm_licm::is_single_entry(instrs, h, b, header)) {
    return std::nullopt;
  }
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (k >= h && k <= b) {
      continue;
    }
    const auto target = asm_licm::branch_or_jump_target(instrs[k]);
    if (target && *target == header) {
      return std::nullopt;
    }
  }
  if (h > 0 && isa<ir::Jump, ir::Ret, ir::Return, ir::JumpTable>(instrs[h - 1])) {
    return std::nullopt;
  }
  std::vector<std::size_t> loads;
  std::vector<std::size_t> transfers;
  std::optional<ir::Type_operand> value;
  for (std::size_t k = h; k <= b; ++k) {
    const auto& ins = instrs[k];
    if (is_constant_load(ins)) {
      const auto& src = std::get<ir::Mov>(ins).src;
      if (value && src != *value) {
        return std::nullopt;
      }
      value = src;
      loads.push_back(k);
    } else if (is_transfer(ins)) {
      transfers.push_back(k);
    } else if (writes_a(ins)) {
      return std::nullopt;
    }
  }
  if (loads.empty()) {
    return std::nullopt;
  }
  if (!(a_dead_at(instrs, labels, h) && flags_dead_at(instrs, labels, h))) {
    return std::nullopt;
  }
  for (std::size_t k : loads) {
    if (!flags_dead_at(instrs, labels, k + 1)) {
      return std::nullopt;
    }
  }
  const auto is_load = [&](std::size_t k) {
    return std::binary_search(loads.begin(), loads.end(), k);
  };
  InstrVec without_loads;
  without_loads.reserve(instrs.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (!is_load(k)) {
      without_loads.push_back(instrs[k]);
    }
  }
  std::optional<KnownStateAnalysis> known;
  for (std::size_t k : transfers) {
    if (!a_dead_at(instrs, labels, k + 1)) {
      if (!known) {
        known.emplace(instrs);
      }
      if (!reads_see(instrs, labels, *known, k + 1, *value)) {
        return std::nullopt;
      }
    }
    if (flags_dead_at(instrs, labels, k + 1)) {
      continue;
    }
    const std::size_t shift = static_cast<std::size_t>(
        std::count_if(loads.begin(), loads.end(), [&](std::size_t j) { return j < k; }));
    if (!dead_a_arith::flags_reflect_src_reg(without_loads, k - shift)) {
      return std::nullopt;
    }
  }
  InstrVec out;
  out.reserve(instrs.size() + 1);
  out.insert(out.end(), instrs.begin(),
             instrs.begin() + static_cast<std::ptrdiff_t>(h));
  out.push_back(ir::Mov{.src = *value, .dst = ir::Reg{.reg = ir::A{}}});
  for (std::size_t k = h; k < instrs.size(); ++k) {
    if (is_load(k) ||
        std::find(transfers.begin(), transfers.end(), k) != transfers.end()) {
      continue;
    }
    out.push_back(instrs[k]);
  }
  return out;
}

std::optional<InstrVec> one_loop(const InstrVec& instrs) {
  const LabelMap labels(instrs);
  std::vector<std::pair<std::size_t, std::size_t>> loops;
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    const auto target = asm_licm::branch_or_jump_target(instrs[k]);
    if (!target) {
      continue;
    }
    const long h = labels.find(*target);
    if (h >= 0 && static_cast<std::size_t>(h) < k) {
      loops.emplace_back(static_cast<std::size_t>(h), k);
    }
  }
  std::stable_sort(loops.begin(), loops.end(), [](const auto& x, const auto& y) {
    return x.second - x.first < y.second - y.first;
  });
  for (const auto& [h, b] : loops) {
    if (auto out = rewrite_loop(instrs, labels, h, b)) {
      return out;
    }
  }
  return std::nullopt;
}

}  // namespace

asm_ast::Program apply_loop_constant_a(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    while (auto changed = one_loop(fn->instructions)) {
      fn->instructions = std::move(*changed);
    }
  }
  return prog;
}

}  // namespace c6502::passes
