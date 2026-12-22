#include "passes/x_save_slot_load.h"

#include <optional>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/known_state.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

struct OpKey {
  bool zp = false;
  std::string name;
  asdl::Int address = 0;
  asdl::Int offset = 0;

  bool operator==(const OpKey&) const = default;
};

std::optional<OpKey> op_key(const ir::Type_operand& op) {
  if (const auto* d = as<ir::Data>(op)) {
    return OpKey{.zp = false, .name = d->name, .offset = d->offset};
  }
  if (const auto* z = as<ir::ZP>(op)) {
    return OpKey{.zp = true, .address = z->address, .offset = z->offset};
  }
  return std::nullopt;
}

bool has_key(const ir::Type_operand& op, const OpKey& key) {
  const auto k = op_key(op);
  return k.has_value() && *k == key;
}

void rewrite_function(ir::Function& fn, const AsmContext& ctx,
                      const SymbolAddrs* zp_slot_symbols) {
  std::vector<OpKey> candidates;
  for (const auto& instr : fn.instructions) {
    if (const auto* mov = as<ir::Mov>(instr); mov != nullptr && is_reg_x(mov->src)) {
      if (auto k = op_key(mov->dst)) {
        bool seen = false;
        for (const auto& c : candidates) {
          seen = seen || c == *k;
        }
        if (!seen) {
          candidates.push_back(std::move(*k));
        }
      }
    }
  }
  if (candidates.size() != 1) {
    return;
  }
  const OpKey key = candidates[0];

  // Each rewrite reads the value the analysis found in M from X, and
  // leaves A, X, and M holding what they held before, so the states of
  // one analysis stay true for the rewrites after it. The `STX D` form
  // changes A and the flags only where the code after it doesn't read
  // them.
  const Instrs view(fn.instructions);
  const NameSet taken = asm_dead_store::collect_address_taken_names(view);
  const std::string prefix = local_slot_prefix(fn.name);
  const KnownStateAnalysis known(
      view, KnownStateOptions{.ctx = &ctx,
                              .alias = MayAliasOptions{.zp_slot_symbols = zp_slot_symbols,
                                                       .local_prefix = prefix,
                                                       .address_taken = &taken}});
  const LabelMap labels(view);
  const ir::Type_operand reg_x = ir::Reg{.reg = ir::X{}};
  std::vector<std::size_t> rewrites;
  for (std::size_t k = 0; k < view.size(); ++k) {
    const auto* mov = as<ir::Mov>(view[k]);
    if (mov == nullptr || mov->is_volatile || !has_key(mov->src, key) ||
        !known.holds(known.before(k), kLocX, mov->src)) {
      continue;
    }
    // A move into memory goes through A, and later code may read the
    // value it left in A or the N and Z that its load set. `STX` changes
    // neither A nor the flags. STX has no indirect-Y or absolute,X form.
    if (is_reg_a(mov->dst) ||
        (isa<ir::Data, ir::ZP>(mov->dst) && a_dead_at(view, labels, k + 1) &&
         flags_dead_at(view, labels, k + 1))) {
      rewrites.push_back(k);
    }
  }
  for (const std::size_t k : rewrites) {
    std::get<ir::Mov>(fn.instructions[k]).src = reg_x;
  }
}

}  // namespace

asm_ast::Program apply_x_save_slot_load(asm_ast::Program prog, const AsmContext& ctx,
                                        const SymbolAddrs* zp_slot_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_function(*fn, ctx, zp_slot_symbols);
    }
  }
  return prog;
}

}  // namespace c6502::passes
