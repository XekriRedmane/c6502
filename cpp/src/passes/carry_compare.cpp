// Turns an add or subtract that's kept only for its carry into a `CMP`.
//
// `CMP m` sets the carry, N, and Z as `SEC; SBC m` does, and leaves A
// and the overflow alone, so where the subtract's result in A and its
// overflow are dead, the compare is a byte shorter and two cycles
// faster. `CLC; ADC #k` is `CMP #256-k`, because A + k and
// A - (256 - k) are the same byte and each carries exactly when
// A >= 256 - k. The compare of a byte against a constant (`a >= k`) and
// the low byte of a multi-byte compare both lower to such a subtract.
#include "passes/carry_compare.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

const ir::Type_operand kA = ir::Reg{.reg = ir::A{}};

// Returns the operand of the `CMP` that the `SEC; SBC` or `CLC; ADC #k`
// at `i` and `i + 1` becomes, or none.
std::optional<ir::Type_operand> compare_operand(const std::vector<ir::Type_instruction>& v,
                                                std::size_t i) {
  if (isa<ir::SetCarry>(v[i])) {
    const auto* s = as<ir::Sub>(v[i + 1]);
    if (s == nullptr || s->dst != kA) return std::nullopt;
    // After `SEC`, `SBC #0` leaves A unchanged and the carry set, and
    // `carry_known` drops it. The rest are the operands `asm_emit` writes
    // a `CMP` of.
    if (const auto* k = as<ir::Imm>(s->src); k != nullptr && k->value == 0) {
      return std::nullopt;
    }
    if (isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh, ir::Data, ir::ZP, ir::IndexedData,
            ir::Stack, ir::Frame>(s->src)) {
      return s->src;
    }
    return std::nullopt;
  }
  if (isa<ir::ClearCarry>(v[i])) {
    const auto* a = as<ir::Add>(v[i + 1]);
    const auto* k = a != nullptr && a->dst == kA ? as<ir::Imm>(a->src) : nullptr;
    if (k != nullptr && k->value > 0 && k->value < 256) {
      return ir::Imm{256 - k->value};
    }
  }
  return std::nullopt;
}

void rewrite_function(std::vector<ir::Type_instruction>& v) {
  for (std::size_t i = 0; i + 1 < v.size(); ++i) {
    const auto right = compare_operand(v, i);
    // With the carry dead too, `dead_a_arith` drops the whole add or
    // subtract.
    if (!right || !a_dead_at(v, i + 2) || !v_dead_at(v, i + 2) || c_dead_at(v, i + 2)) {
      continue;
    }
    v[i] = ir::Compare{.left = kA, .right = *right};
    v.erase(v.begin() + static_cast<std::ptrdiff_t>(i) + 1);
  }
}

}  // namespace

asm_ast::Program apply_carry_compare(asm_ast::Program prog) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(fn->instructions);
    }
  }
  return prog;
}

}  // namespace c6502::passes
