#include "passes/transfer_pm1_store.h"

#include <cstddef>
#include <iterator>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_liveness.h"
#include "passes/known_state.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;
using Instructions = std::vector<ir::Type_instruction>;

bool is_reg(const ir::Type_operand& op, bool (*test)(const ir::Type_reg&)) {
  const auto* r = as<ir::Reg>(op);
  return r != nullptr && test(r->reg);
}
bool reg_is_a(const ir::Type_reg& r) { return isa<ir::A>(r); }
bool reg_is_index(const ir::Type_reg& r) { return isa<ir::X, ir::Y>(r); }

// INX, DEX, INY, and DEY set N and Z from the result and leave C and V
// alone, so the rewrites check C and V for liveness and not N and Z.
ir::Type_instruction step_of(bool increment, const ir::Type_operand& reg) {
  if (increment) {
    return ir::Inc{.dst = reg};
  }
  return ir::Dec{.dst = reg};
}

struct Step {
  bool increment = false;
  int k = 0;
};

std::optional<Step> small_step(const ir::Type_instruction& carry,
                               const ir::Type_instruction& arith) {
  const ir::Type_operand* src = nullptr;
  const ir::Type_operand* dst = nullptr;
  bool increment = false;
  if (const auto* add = as<ir::Add>(arith); add && isa<ir::ClearCarry>(carry)) {
    src = &add->src;
    dst = &add->dst;
    increment = true;
  } else if (const auto* sub = as<ir::Sub>(arith); sub && isa<ir::SetCarry>(carry)) {
    src = &sub->src;
    dst = &sub->dst;
  } else {
    return std::nullopt;
  }
  const auto* imm = as<ir::Imm>(*src);
  if (imm == nullptr || !(imm->value == 1 || imm->value == 2) ||
      !is_reg(*dst, reg_is_a)) {
    return std::nullopt;
  }
  return Step{increment, static_cast<int>(imm->value)};
}

bool is_transfer(const ir::Type_instruction* ins, bool (*src_test)(const ir::Type_reg&),
                 bool (*dst_test)(const ir::Type_reg&)) {
  const auto* m = ins != nullptr ? as<ir::Mov>(*ins) : nullptr;
  return m != nullptr && !m->is_volatile && is_reg(m->src, src_test) &&
         is_reg(m->dst, dst_test);
}

void splice(Instructions& instrs, std::size_t begin, std::size_t end,
            Instructions replacement) {
  instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(begin),
               instrs.begin() + static_cast<std::ptrdiff_t>(end));
  instrs.insert(instrs.begin() + static_cast<std::ptrdiff_t>(begin),
                std::make_move_iterator(replacement.begin()),
                std::make_move_iterator(replacement.end()));
}

// Rewrites `LDA M; CLC; ADC #k; TAX` (or `SEC; SBC #k`, or `TAY`) as k
// `INX` (`DEX`, `INY`, `DEY`) when X already holds M, which
// `KnownStateAnalysis` gives, and A, C, and V are dead after it.
bool rewrite_index_steps(Instructions& instrs, const AsmContext& ctx) {
  std::vector<std::pair<std::size_t, Instructions>> edits;
  {
    // Built at the first match, since most functions have none.
    std::optional<KnownStateAnalysis> known;
    std::size_t i = 0;
    while (i + 3 < instrs.size()) {
      const auto* load = as<ir::Mov>(instrs[i]);
      const auto* move = as<ir::Mov>(instrs[i + 3]);
      const auto step = small_step(instrs[i + 1], instrs[i + 2]);
      if (!(load != nullptr && !load->is_volatile && is_reg(load->dst, reg_is_a) &&
            isa<ir::Data, ir::ZP>(load->src) && move != nullptr &&
            is_reg(move->src, reg_is_a) && is_reg(move->dst, reg_is_index) && step)) {
        ++i;
        continue;
      }
      const ir::Type_operand reg = move->dst;
      const Locs held = isa<ir::X>(std::get<ir::Reg>(reg).reg) ? kLocX : kLocY;
      const std::size_t after = i + 4;
      if (!known) {
        known.emplace(instrs, KnownStateOptions{.ctx = &ctx});
      }
      if (!(known->holds(known->before(i), held, load->src) && a_dead_at(instrs, after) &&
            c_dead_at(instrs, after) && v_dead_at(instrs, after))) {
        ++i;
        continue;
      }
      edits.emplace_back(i, Instructions(static_cast<std::size_t>(step->k),
                                         step_of(step->increment, reg)));
      i = after;
    }
  }
  for (auto it = edits.rbegin(); it != edits.rend(); ++it) {
    splice(instrs, it->first, it->first + 4, std::move(it->second));
  }
  return !edits.empty();
}

bool rewrite_steps_across_transfer(Instructions& instrs) {
  bool changed = false;
  std::size_t i = 0;
  while (i + 2 < instrs.size()) {
    const ir::Type_instruction& first = instrs[i];
    const ir::Type_instruction& second = instrs[i + 1];
    const ir::Type_instruction& third = instrs[i + 2];
    std::size_t after = i + 3;
    std::optional<Instructions> rewritten;
    if (const auto found = small_step(first, second);
        found && is_transfer(&third, reg_is_a, reg_is_index) &&
        a_dead_at(instrs, after) && c_dead_at(instrs, after) &&
        v_dead_at(instrs, after)) {
      const ir::Type_operand& reg = std::get<ir::Mov>(third).dst;
      Instructions out{third};
      for (int k = 0; k < found->k; ++k) {
        out.push_back(step_of(found->increment, reg));
      }
      rewritten = std::move(out);
    }
    if (const auto found = small_step(second, third);
        !rewritten && found && is_transfer(&first, reg_is_index, reg_is_a)) {
      const ir::Type_operand reg = std::get<ir::Mov>(first).src;
      const bool is_x = isa<ir::X>(std::get<ir::Reg>(reg).reg);
      const ir::Type_instruction* back = after < instrs.size() ? &instrs[after] : nullptr;
      auto same_reg = is_x ? +[](const ir::Type_reg& r) { return isa<ir::X>(r); }
                           : +[](const ir::Type_reg& r) { return isa<ir::Y>(r); };
      Instructions steps;
      for (int k = 0; k < found->k; ++k) {
        steps.push_back(step_of(found->increment, reg));
      }
      if (is_transfer(back, reg_is_a, same_reg) && a_dead_at(instrs, after + 1) &&
          c_dead_at(instrs, after + 1) && v_dead_at(instrs, after + 1)) {
        rewritten = std::move(steps);
        after += 1;
      } else if ((is_x ? x_dead_at(instrs, after) : y_dead_at(instrs, after)) &&
                 c_dead_at(instrs, after) && v_dead_at(instrs, after)) {
        steps.push_back(first);
        rewritten = std::move(steps);
      }
    }
    if (!rewritten) {
      ++i;
      continue;
    }
    const std::size_t length = rewritten->size();
    splice(instrs, i, after, std::move(*rewritten));
    changed = true;
    i += length;
  }
  return changed;
}

bool rewrite_step_then_reload(Instructions& instrs) {
  bool changed = false;
  std::size_t i = 0;
  while (i + 4 < instrs.size()) {
    const auto found = small_step(instrs[i + 1], instrs[i + 2]);
    const auto* load = as<ir::Mov>(instrs[i]);
    const auto* reload = as<ir::Mov>(instrs[i + 4]);
    if (!(found && load != nullptr && !load->is_volatile &&
          isa<ir::Data, ir::ZP>(load->src) && is_reg(load->dst, reg_is_a) &&
          instrs[i + 3] == ir::Type_instruction{ir::Mov{.src = load->dst,
                                                        .dst = load->src}} &&
          reload != nullptr && !reload->is_volatile && reload->src == load->src &&
          is_reg(reload->dst, reg_is_index))) {
      ++i;
      continue;
    }
    const std::size_t after = i + 5;
    if (!(a_dead_at(instrs, after) && c_dead_at(instrs, after) &&
          v_dead_at(instrs, after))) {
      ++i;
      continue;
    }
    const ir::Type_operand reg = reload->dst;
    const ir::Type_operand mem = load->src;
    Instructions out{instrs[i + 4]};
    for (int k = 0; k < found->k; ++k) {
      out.push_back(step_of(found->increment, reg));
    }
    out.push_back(ir::Mov{.src = reg, .dst = mem});
    splice(instrs, i, after, std::move(out));
    changed = true;
    i += static_cast<std::size_t>(found->k) + 2;
  }
  return changed;
}

struct Match {
  ir::Type_operand reg;
  bool increment = false;
  ir::Type_operand dst;
};

std::optional<Match> match_pattern(const Instructions& instrs, std::size_t i) {
  if (i + 3 >= instrs.size()) {
    return std::nullopt;
  }
  const auto* a = as<ir::Mov>(instrs[i]);
  if (a == nullptr || a->is_volatile || !is_reg(a->src, reg_is_index) ||
      !is_reg(a->dst, reg_is_a)) {
    return std::nullopt;
  }
  const auto step = small_step(instrs[i + 1], instrs[i + 2]);
  if (!step || step->k != 1) {
    return std::nullopt;
  }
  // STX and STY have no indirect or absolute indexed form.
  const auto* d = as<ir::Mov>(instrs[i + 3]);
  if (d == nullptr || d->is_volatile || !is_reg(d->src, reg_is_a) ||
      !isa<ir::Data, ir::ZP>(d->dst)) {
    return std::nullopt;
  }
  const std::size_t after = i + 4;
  if (!a_dead_at(instrs, after)) {
    return std::nullopt;
  }
  const bool is_x = isa<ir::X>(std::get<ir::Reg>(a->src).reg);
  if (!(is_x ? x_dead_at(instrs, after) : y_dead_at(instrs, after))) {
    return std::nullopt;
  }
  if (!(c_dead_at(instrs, after) && v_dead_at(instrs, after))) {
    return std::nullopt;
  }
  return Match{a->src, step->increment, d->dst};
}

bool rewrite_pm1_stores(Instructions& instrs) {
  Instructions out;
  bool changed = false;
  std::size_t i = 0;
  while (i < instrs.size()) {
    if (const auto match = match_pattern(instrs, i)) {
      const ir::Type_operand reg =
          ir::Reg{.reg = std::get<ir::Reg>(match->reg).reg};
      out.push_back(step_of(match->increment, reg));
      out.push_back(ir::Mov{.src = reg, .dst = match->dst, .is_volatile = false});
      i += 4;
      changed = true;
      continue;
    }
    out.push_back(instrs[i]);
    ++i;
  }
  if (changed) {
    instrs = std::move(out);
  }
  return changed;
}

}  // namespace

asm_ast::Program apply_transfer_pm1_store(asm_ast::Program prog,
                                          const AsmContext& ctx) {
  const AsmContext inner = ctx.with_pointer_proof(unreachable_by_pointer(prog));
  for (auto& tl : prog.top_level) {
    if (auto* fn = as<ir::Function>(tl)) {
      rewrite_pm1_stores(fn->instructions);
      rewrite_index_steps(fn->instructions, inner);
      rewrite_steps_across_transfer(fn->instructions);
      rewrite_step_then_reload(fn->instructions);
    }
  }
  return prog;
}

}  // namespace c6502::passes
