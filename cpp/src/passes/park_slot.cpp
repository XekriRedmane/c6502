// Keeps a byte that a function parks in one of its slots in Y, in X, or
// on the hardware stack.
//
// The register allocator gives a byte that lives across a call, or
// across code that needs A, a slot of the function's pool, so the byte
// goes out with `STA slot` and comes back with `LDA slot`, 4 bytes and 6
// cycles. When A holds the byte at both ends, `TAY` and `TYA` do the
// same in 2 bytes and 4 cycles where nothing between them uses Y, and
// `TAX` and `TXA` where nothing uses X. `TAY` and `TAX` set N and Z,
// which `STA` doesn't, so N and Z have to be dead after the store.
// Otherwise `PHA` and `PLA` take 2 bytes and 7 cycles. Each flag that
// `TYA`, `TXA`, or `PLA` sets is one the `LDA` set, and neither `STA`
// nor `PHA` sets any. Once no instruction names the slot, the linker
// leaves it out of the function's pool, which frees a byte of zero page
// as well.
//
// The pair has to leave the stack as it found it on every path, so the
// pass takes only a pair in straight-line code, with no label, branch,
// jump, or return between the two, and with any `PHA` and `PLA` between
// them in pairs of their own, a `PHP` and `PLP` counting as a `PHA` and
// a `PLA`. A call between them is fine, since the callee
// returns with the stack as its `JSR` left it, apart from the runtime
// helpers that read their caller's return address just above their own
// (`rtlib::reads_return_address`), which a byte pushed since the caller
// was entered would hide.
//
// The slot is one of the function's own (`__local_<fn>__`) whose
// address the function never takes, so no callee and no pointer reaches
// it, nothing between the two reads or writes it, and its value is dead
// after the load.
#include "passes/park_slot.h"

#include <cstddef>
#include <string>
#include <utility>
#include <vector>

#include "builtin_functions.h"
#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_liveness.h"
#include "passes/decimal_arith.h"
#include "passes/slot_prefix.h"
#include "rtlib/helpers.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

// Returns the slot that `ins` stores A into, when it's a plain `STA` of
// a byte of `prefix`'s function.
const ir::Data* stored_slot(const ir::Type_instruction& ins, const std::string& prefix) {
  const auto* mov = as<ir::Mov>(ins);
  if (mov == nullptr || mov->is_volatile || !is_reg_a(mov->src)) {
    return nullptr;
  }
  const auto* d = as<ir::Data>(mov->dst);
  if (d == nullptr || d->offset != 0 || !d->name.starts_with(prefix)) {
    return nullptr;
  }
  return d;
}

bool loads_into_a(const ir::Type_instruction& ins, const ir::Data& slot) {
  const auto* mov = as<ir::Mov>(ins);
  return mov != nullptr && !mov->is_volatile && is_reg_a(mov->dst) &&
         ir::Type_operand(slot) == mov->src;
}

bool may_write(const ir::Type_instruction& ins, const ir::Type_operand& target,
               const AsmContext& ctx, const MayAliasOptions& options) {
  if (const auto* d = as<ir::DecimalArith>(ins)) {
    for (const auto& op : d->dst) {
      if (may_alias(op, target, ctx, options)) {
        return true;
      }
    }
    return false;
  }
  const auto dst = asm_dead_store::write_operand(ins);
  return dst.has_value() && may_alias(*dst, target, ctx, options);
}

// Returns the index of the `LDA slot` that the `STA slot` at `s` pairs
// with, or `s` when there is none the pass can take.
std::size_t paired_load(Instrs instrs, std::size_t s, const ir::Data& slot,
                        const AsmContext& ctx, const SymbolAddrs& slot_symbols) {
  const ir::Type_operand target = slot;
  const MayAliasOptions options{.zp_slot_symbols = &slot_symbols};
  int depth = 0;
  for (std::size_t j = s + 1; j < instrs.size(); ++j) {
    const ir::Type_instruction& ins = instrs[j];
    if (isa<ir::Push>(ins)) {
      ++depth;
      continue;
    }
    if (isa<ir::Pop>(ins)) {
      if (--depth < 0) {
        return s;
      }
      continue;
    }
    if (const auto* call = as<ir::Call>(ins)) {
      if (rtlib::reads_return_address(call->name)) {
        return s;
      }
      // `__c6502_php()` and `__c6502_plp()` push and pull a byte as
      // `PHA` and `PLA` do.
      depth += builtin_functions::status_stack_change(call->name);
      if (depth < 0) {
        return s;
      }
      continue;
    }
    if (isa<ir::Label, ir::Branch, ir::Jump, ir::JumpTable, ir::Ret, ir::Return,
            ir::FunctionPrologue, ir::AllocateStack, ir::StackPointerToX, ir::Phi>(ins)) {
      return s;
    }
    if (asm_dead_store::reads(ins, target, ctx, &slot_symbols, true)) {
      return depth == 0 && loads_into_a(ins, slot) ? j : s;
    }
    if (may_write(ins, target, ctx, options)) {
      return s;
    }
  }
  return s;
}

// Returns whether `reg` can hold the byte from the `STA` at `s` to the
// `LDA` at `l`. That takes nothing between them that reads or writes
// `reg`, a dead value in `reg` at `s`, and dead N and Z after the `STA`.
bool register_free(Instrs instrs, const LabelMap& labels, std::size_t s, std::size_t l,
                   ir::Kind_reg reg) {
  const bool y = reg == ir::Kind_reg::Y;
  for (std::size_t j = s + 1; j < l; ++j) {
    const ir::Type_instruction& ins = instrs[j];
    if (isa<ir::DecimalArith, ir::LoadAddress>(ins)) {
      return false;
    }
    if (y ? reads_y(ins) || sets_up_y(ins) : reads_x(ins)) {
      return false;
    }
    if (isa<ir::Call>(ins) ? !call_preserves(ins, y ? "Y" : "X")
                           : (y ? kills_y(ins) : kills_x(ins))) {
      return false;
    }
  }
  return (y ? y_dead_at(instrs, labels, s) : x_dead_at(instrs, labels, s)) &&
         flags_dead_at(instrs, labels, s + 1);
}

void park_in_function(ir::Function& fn, const AsmContext& ctx,
                      const SymbolAddrs& slot_symbols) {
  std::vector<ir::Type_instruction>& instrs = fn.instructions;
  const std::string prefix = local_slot_prefix(fn.name);
  const NameSet taken = asm_dead_store::collect_address_taken_names(instrs);
  const LabelMap labels(instrs);
  for (std::size_t s = 0; s < instrs.size(); ++s) {
    const ir::Data* found = stored_slot(instrs[s], prefix);
    if (found == nullptr || taken.contains(found->name)) {
      continue;
    }
    const ir::Data slot = *found;
    const std::size_t l = paired_load(instrs, s, slot, ctx, slot_symbols);
    if (l == s || !asm_dead_store::is_dead_cfg(instrs, l, labels, ctx, &slot_symbols, prefix,
                                               taken, slot)) {
      continue;
    }
    const ir::Reg a{.reg = ir::A{}};
    if (register_free(instrs, labels, s, l, ir::Kind_reg::Y)) {
      const ir::Reg y{.reg = ir::Y{}};
      instrs[s] = ir::Mov{.src = a, .dst = y, .is_volatile = false};
      instrs[l] = ir::Mov{.src = y, .dst = a, .is_volatile = false};
    } else if (register_free(instrs, labels, s, l, ir::Kind_reg::X)) {
      const ir::Reg x{.reg = ir::X{}};
      instrs[s] = ir::Mov{.src = a, .dst = x, .is_volatile = false};
      instrs[l] = ir::Mov{.src = x, .dst = a, .is_volatile = false};
    } else {
      instrs[s] = ir::Push{.src = a};
      instrs[l] = ir::Pop{.dst = a};
    }
  }
}

}  // namespace

asm_ast::Program apply_park_slot(asm_ast::Program prog, const AsmContext& ctx,
                                 const SymbolAddrs& slot_symbols) {
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      park_in_function(*fn, ctx, slot_symbols);
    }
  }
  return prog;
}

}  // namespace c6502::passes
