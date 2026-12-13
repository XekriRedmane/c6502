// Drops an `LDA M; ASL A` (or `ROL A`, `LSR A`, `ROR A`) that sets C to
// the bit of M that C already holds, when A, N, and Z are dead after it.
// `KnownStateAnalysis` (known_state.h) gives the bit of M that C holds,
// which an earlier shift of A holding M's value leaves there.
#include "passes/carry_recompute.h"

#include <cstddef>
#include <cstdint>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/known_state.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;

// Returns the bit that a shift or rotate of A puts in C, or 0 for any
// other instruction.
std::uint8_t shift_bit(const ir::Type_instruction& ins) {
  if (const auto* s = as<ir::ArithmeticShiftLeft>(ins); s && is_reg_a(s->dst)) {
    return kCarryBit7;
  }
  if (const auto* s = as<ir::RotateLeft>(ins); s && is_reg_a(s->dst)) {
    return kCarryBit7;
  }
  if (const auto* s = as<ir::LogicalShiftRight>(ins); s && is_reg_a(s->dst)) {
    return kCarryBit0;
  }
  if (const auto* s = as<ir::RotateRight>(ins); s && is_reg_a(s->dst)) {
    return kCarryBit0;
  }
  return 0;
}

// Returns whether it changed `fn`.
bool rewrite_function(ir::Function& fn, const AsmContext& ctx, const SymbolAddrs* slots) {
  const auto& instrs = fn.instructions;
  std::vector<bool> drop(instrs.size(), false);
  bool any = false;
  {
    // Built at the first load before a shift, since most functions have
    // none.
    std::optional<KnownStateAnalysis> known;
    const LabelMap labels(instrs);
    for (std::size_t i = 0; i + 1 < instrs.size(); ++i) {
      const auto* m = as<ir::Mov>(instrs[i]);
      if (m == nullptr || m->is_volatile || !is_reg_a(m->dst)) {
        continue;
      }
      const std::uint8_t bit = shift_bit(instrs[i + 1]);
      if (bit == 0) {
        continue;
      }
      if (!known) {
        known.emplace(instrs, KnownStateOptions{.ctx = &ctx, .alias = MayAliasOptions{.zp_slot_symbols = slots}});
      }
      // The load may write only A, N, and Z, which are dead after the
      // shift, so that dropping it changes nothing else.
      if ((known->effects_of(i).writes & ~(kLocA | kLocNZ)) == 0 &&
          known->carry_bit(known->before(i), m->src) == bit && a_dead_at(instrs, labels, i + 2) &&
          flags_dead_at(instrs, labels, i + 2)) {
        drop[i] = drop[i + 1] = true;
        any = true;
        ++i;
      }
    }
  }
  if (!any) {
    return false;
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (!drop[k]) {
      out.push_back(std::move(fn.instructions[k]));
    }
  }
  fn.instructions = std::move(out);
  return true;
}

}  // namespace

asm_ast::Program apply_carry_recompute_drop(asm_ast::Program prog, const AsmContext& ctx,
                                            const SymbolAddrs* zp_slot_symbols,
                                            UnchangedFunctions* unchanged) {
  return rewrite_functions(std::move(prog), ctx, unchanged,
                           [&](ir::Function& fn, const AsmContext& inner) {
                             return rewrite_function(fn, inner, zp_slot_symbols);
                           });
}

}  // namespace c6502::passes
