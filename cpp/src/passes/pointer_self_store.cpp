// Drops a store through a zero-page pointer of the byte read there.
//
// The pattern
//
// `P->buffer += 0x100` on a pointer member reads both bytes of the
// member through `P`, adds 1 to the high byte, and writes both bytes
// back. The low byte goes back unchanged:
//
//     LDY #8
//     LDA (P),Y        ; the low byte
//     STA t1
//     INY
//     LDA (P),Y        ; the high byte
//     STA t0
//     INC t0
//     LDA t1
//     DEY
//     STA (P),Y        ; the low byte, as it was read
//     LDA t0
//     INY
//     STA (P),Y
//
// `KnownStateAnalysis` (known_state.h) gives what A and each byte hold
// before each instruction, including that A holds the byte at
// `IndirectZp(N, k)`, the byte at `(N),Y` with `Y = k`. A store of A to
// `IndirectZp(N, k)` that isn't volatile, when A holds that byte, writes
// the value the byte already holds, and goes. `asm_dead_store` and
// `dead_a_arith` then remove the copy into `t1` and the read, and
// `shift_in_a` makes the rest `LDY #9; LDA (P),Y; CLC; ADC #1; STA
// (P),Y`.
//
// The store's code is `LDY #k; STA (N),Y`, so the store goes only when
// Y and the flags that the `LDY` sets are dead after it.
//
// The pass also reads a byte through the pointer again in place of a
// copy of it in one of the function's own slots, `LDA t1` above, when
// the copy was stored right after the read through the pointer, A was
// dead after that store, and the slot isn't read again. The store into
// the slot is then dead.
//
// Where it runs
//
// In the peephole fixed point after `memory_value_propagation`, which
// makes the `IndirectZp` operands, and before `asm_dead_store`.
#include "passes/pointer_self_store.h"

#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/known_state.h"
#include "passes/slot_prefix.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

const ir::Type_operand kRegA = ir::Reg{.reg = ir::A{}};

bool drops(const std::vector<ir::Type_instruction>& instrs, const LabelMap& labels, std::size_t i,
           const KnownStateAnalysis& known) {
  const auto* mov = as<ir::Mov>(instrs[i]);
  if (mov == nullptr || mov->is_volatile || !is_reg_a(mov->src) || !isa<ir::IndirectZp>(mov->dst)) {
    return false;
  }
  return known.mem_holds(known.before(i), mov->dst, kRegA) && y_dead_at(instrs, labels, i + 1) &&
         flags_dead_at(instrs, labels, i + 1);
}

// Returns the load through the pointer that takes the place of the load
// of a slot at `instrs[i]`, or none.
std::optional<ir::Mov> reload(const ir::Function& fn, const LabelMap& labels, std::size_t i,
                              const KnownStateAnalysis& known, const AsmContext& ctx,
                              const MayAliasOptions& alias, const SymbolAddrs& zp_addrs) {
  const auto& instrs = fn.instructions;
  const auto* ins = as<ir::Mov>(instrs[i]);
  if (ins == nullptr || !is_reg_a(ins->dst) || ins->is_volatile) {
    return std::nullopt;
  }
  const auto* data = as<ir::Data>(ins->src);
  if (data == nullptr || !data->name.starts_with(local_slot_prefix(fn.name))) {
    return std::nullopt;
  }
  std::optional<ir::Type_operand> through;
  for (ir::Type_operand& op : known.same_bytes(known.before(i), ins->src)) {
    if (isa<ir::IndirectZp>(op)) {
      through = std::move(op);
      break;
    }
  }
  if (!through) {
    return std::nullopt;
  }
  // The store into the slot, which has to follow the read through the
  // pointer, with no read of the slot after it.
  std::size_t s = i;
  while (true) {
    if (s == 0) {
      return std::nullopt;
    }
    --s;
    const ir::Type_instruction& prev = instrs[s];
    if (isa<ir::Label, ir::Jump, ir::Branch, ir::JumpTable>(prev) ||
        reads_memory(prev, ins->src, ctx, alias)) {
      return std::nullopt;
    }
    if (writes_memory(prev, ins->src, ctx, alias)) {
      break;
    }
  }
  const auto* store = as<ir::Mov>(instrs[s]);
  const auto* load = s > 0 ? as<ir::Mov>(instrs[s - 1]) : nullptr;
  if (store == nullptr || !is_reg_a(store->src) || store->dst != ins->src || load == nullptr ||
      load->is_volatile || !is_reg_a(load->dst) || load->src != *through) {
    return std::nullopt;
  }
  if (!(a_dead_at(instrs, labels, s + 1) && y_dead_at(instrs, labels, i + 1) &&
        asm_dead_store::mem_dead_after(instrs, labels, i, ins->src, ctx, fn.name, &zp_addrs))) {
    return std::nullopt;
  }
  return ir::Mov{.src = std::move(*through), .dst = ins->dst};
}

// Returns whether it changed `fn`.
bool rewrite_function(ir::Function& fn, const SymbolAddrs& zp_addrs, const AsmContext& ctx) {
  const auto& instrs = fn.instructions;
  // Both rewrites need a byte read or written through a pointer, and
  // most functions have none, which saves building the analysis.
  bool through_pointer = false;
  for (const auto& instr : instrs) {
    for_each_operand<true>(instr, [&](const ir::Type_operand& op) {
      through_pointer = through_pointer || isa<ir::IndirectZp>(op);
    });
  }
  if (!through_pointer) {
    return false;
  }
  const MayAliasOptions alias{.zp_slot_symbols = &zp_addrs};
  std::vector<ir::Type_instruction> out;
  bool changed = false;
  {
    const KnownStateAnalysis known(instrs, KnownStateOptions{.ctx = &ctx, .alias = alias});
    const LabelMap labels(instrs);
    out.reserve(instrs.size());
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      if (drops(instrs, labels, i, known)) {
        changed = true;
        continue;
      }
      if (auto fresh = reload(fn, labels, i, known, ctx, alias, zp_addrs)) {
        changed = true;
        out.push_back(std::move(*fresh));
        continue;
      }
      out.push_back(instrs[i]);
    }
  }
  if (changed) {
    fn.instructions = std::move(out);
  }
  return changed;
}

}  // namespace

asm_ast::Program apply_pointer_self_store_drop(asm_ast::Program prog,
                                               const AsmContext& ctx,
                                               const SymbolAddrs* zp_symbol_addrs,
                                               UnchangedFunctions* unchanged) {
  SymbolAddrs addrs = runtime_zp_addrs(ctx);
  if (zp_symbol_addrs != nullptr) {
    for (const auto& [name, addr] : *zp_symbol_addrs) {
      addrs[name] = addr;
    }
  }
  return rewrite_functions(std::move(prog), ctx, unchanged,
                           [&](ir::Function& fn, const AsmContext& inner) {
                             return rewrite_function(fn, addrs, inner);
                           });
}

}  // namespace c6502::passes
