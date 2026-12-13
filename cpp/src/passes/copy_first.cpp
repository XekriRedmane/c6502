#include "passes/copy_first.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_liveness.h"
#include "passes/unchanged_functions.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

bool is_memory(const ir::Type_operand& op) { return isa<ir::Data, ir::ZP, ir::IndexedData>(op); }

const ir::Type_operand* load_of(const ir::Type_instruction& instr) {
  const auto* m = as<ir::Mov>(instr);
  if (m == nullptr || m->is_volatile || !is_reg_a(m->dst) || !is_memory(m->src)) {
    return nullptr;
  }
  return &m->src;
}

const ir::Type_operand* store_of(const ir::Type_instruction& instr) {
  const auto* m = as<ir::Mov>(instr);
  if (m == nullptr || m->is_volatile || !is_reg_a(m->src) || !is_memory(m->dst)) {
    return nullptr;
  }
  return &m->dst;
}

bool is_imm_operand(const ir::Type_operand& op) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op);
}

// Returns whether `instr` reads and writes nothing but A and the flags.
// The carry an op reads is the same in both orders, since neither a
// load nor a store changes it.
bool is_a_op(const ir::Type_instruction& instr) {
  if (isa<ir::ClearCarry, ir::SetCarry>(instr)) {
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
  if (const auto* o = as<ir::And>(instr)) {
    return is_reg_a(o->dst) && is_imm_operand(o->src);
  }
  if (const auto* o = as<ir::Or>(instr)) {
    return is_reg_a(o->dst) && is_imm_operand(o->src);
  }
  if (const auto* o = as<ir::Add>(instr)) {
    return is_reg_a(o->dst) && is_imm_operand(o->src);
  }
  if (const auto* o = as<ir::Sub>(instr)) {
    return is_reg_a(o->dst) && is_imm_operand(o->src);
  }
  if (const auto* o = as<ir::Xor>(instr)) {
    return is_reg_a(o->dst) && is_reg_a(o->src1) && is_imm_operand(o->src2);
  }
  return false;
}

// Returns the end of the run of stores of A from `i`.
std::size_t stores_end(Instrs instrs, std::size_t i) {
  while (i < instrs.size() && store_of(instrs[i]) != nullptr) {
    ++i;
  }
  return i;
}

// Returns the rewrite of the window starting at `i`, and its end.
std::optional<std::pair<std::vector<ir::Type_instruction>, std::size_t>> rewrite_at(
    Instrs instrs, const LabelMap& labels, std::size_t i, const AsmContext& ctx) {
  const ir::Type_operand* m = load_of(instrs[i]);
  if (m == nullptr) {
    return std::nullopt;
  }
  std::size_t j = i + 1;
  while (j < instrs.size() && is_a_op(instrs[j])) {
    ++j;
  }
  const std::size_t k = stores_end(instrs, j);
  if (j == i + 1 || k == j || k >= instrs.size()) {
    return std::nullopt;
  }
  const ir::Type_operand* again = load_of(instrs[k]);
  if (again == nullptr || !(*again == *m)) {
    return std::nullopt;
  }
  const std::size_t end = stores_end(instrs, k + 1);
  if (end == k + 1) {
    return std::nullopt;
  }
  // The first stores mustn't change M, which the second load reads, and
  // the second stores, which move ahead of the first, mustn't write M or
  // a byte the first stores write.
  for (std::size_t s = j; s < k; ++s) {
    if (writes_memory(instrs[s], *m, ctx)) {
      return std::nullopt;
    }
  }
  for (std::size_t s = k + 1; s < end; ++s) {
    if (writes_memory(instrs[s], *m, ctx)) {
      return std::nullopt;
    }
    for (std::size_t t = j; t < k; ++t) {
      if (writes_memory(instrs[s], *store_of(instrs[t]), ctx)) {
        return std::nullopt;
      }
    }
  }
  // A ends with the ops' result in place of M, and N and Z with the
  // last op's flags in place of the load's.
  if (!a_dead_at(instrs, labels, end) || !flags_dead_at(instrs, labels, end)) {
    return std::nullopt;
  }
  std::vector<ir::Type_instruction> out;
  out.push_back(instrs[i]);
  out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(k + 1),
             instrs.begin() + static_cast<std::ptrdiff_t>(end));
  out.insert(out.end(), instrs.begin() + static_cast<std::ptrdiff_t>(i + 1),
             instrs.begin() + static_cast<std::ptrdiff_t>(k));
  return std::make_pair(std::move(out), end);
}

// Returns whether it changed `fn`.
bool rewrite_function(ir::Function& fn, const AsmContext& ctx) {
  const Instrs instrs = fn.instructions;
  const LabelMap labels(instrs);
  std::vector<ir::Type_instruction> out;
  bool changed = false;
  std::size_t i = 0;
  while (i < instrs.size()) {
    if (auto r = rewrite_at(instrs, labels, i, ctx)) {
      for (auto& instr : r->first) {
        out.push_back(std::move(instr));
      }
      i = r->second;
      changed = true;
      continue;
    }
    out.push_back(instrs[i]);
    ++i;
  }
  if (changed) {
    fn.instructions = std::move(out);
  }
  return changed;
}

}  // namespace

asm_ast::Program apply_copy_first(asm_ast::Program prog, const AsmContext& ctx,
                                  UnchangedFunctions* unchanged) {
  return rewrite_functions(std::move(prog), ctx, unchanged,
                           [](ir::Function& fn, const AsmContext& inner) {
                             return rewrite_function(fn, inner);
                           });
}

}  // namespace c6502::passes
