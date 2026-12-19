// Drops each load into A, X, or Y of a value the register already
// holds, by the facts of `KnownStateAnalysis` (known_state.h), and makes
// these rewrites.
//
//   * `LDA M`, with A holding M and a branch reading the flags it sets,
//     becomes `ORA #$00`.
//   * `LDA M` becomes `TXA` / `TYA` when X or Y holds M, and `LDX M` /
//     `LDY M` becomes `TAX` / `TAY` when A holds M.
//   * A store of a register into a byte that already holds its value
//     goes, and `Mov(M, D)` with A holding M becomes the `STA D` alone.
//   * `LDA #k; STA M` with A holding a byte of memory becomes `LDY #k;
//     STY M` (`LDX #k; STX M`) when Y (X) is dead.
//   * `LDA X; STA D1...; LDA M; STA D2...` with A holding M becomes
//     `LDA M; STA D2...; LDA X; STA D1...`, whose `LDA M` then goes.
//   * `LDX M1; LDA M2` (`LDY M1`) with X (Y) holding M2 becomes `TXA;
//     LDX M1` (`TYA; LDY M1`).
//
// The last three reorder code or keep A, which leaves a register holding
// another value at the end of the block than the analysis found. A
// round of them therefore ends with the block it changed, and the next
// round builds the analysis again.
//
// The other rewrites leave the registers and memory as the code they
// replace leaves them, except that a drop of an `LDY #off` setup leaves
// Y where nothing reads it before writing it, and the analysis has no
// fact about Y from such a setup. A drop where nothing reads N and Z
// leaves them different, though, while the analysis still takes them to
// reflect the loaded value. A drop of a later load whose N and Z a
// branch reads, made because N and Z already reflect its value, would
// then leave the branch reading the flags from before both loads. So
// the rewrites run in two walks. The first makes those that leave N and
// Z as they were, by the facts of the analysis. The second makes those
// that need N and Z dead, by the liveness of the first walk's output,
// and dropping a write of N and Z where they're dead leaves them dead
// wherever they were.
#include "passes/redundant_load.h"

#include <algorithm>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_aliasing.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/known_state.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

Cfg build_cfg_tolerant(const ir::Function& fn) {
  std::set<std::string> labels;
  for (const auto& instr : fn.instructions) {
    if (const auto* label = as<ir::Label>(instr)) {
      labels.insert(label->name);
    }
  }
  std::vector<std::string> unresolved;
  std::set<std::string> seen;
  for (const auto& instr : fn.instructions) {
    const std::string* target = nullptr;
    if (const auto* branch = as<ir::Branch>(instr)) {
      target = &branch->target;
    } else if (const auto* jump = as<ir::Jump>(instr)) {
      target = &jump->target;
    }
    if (target != nullptr && labels.count(*target) == 0 &&
        seen.insert(*target).second) {
      unresolved.push_back(*target);
    }
  }
  std::vector<ir::Type_instruction> extra;
  for (const auto& target : unresolved) {
    extra.push_back(ir::Label{.name = target});
    extra.push_back(ir::Return{.save_a = false});
  }
  return build_cfg(fn.instructions, std::move(extra));
}

namespace {

constexpr int kReorderRounds = 64;
constexpr Locs kRegs = kLocA | kLocX | kLocY;

bool is_reg_a(const ir::Type_operand& op) { return loc_of(op) == kLocA; }

bool is_immediate(const ir::Type_operand& op) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op);
}

ir::Type_operand reg_operand(Locs r) {
  if (r == kLocX) {
    return ir::Reg{.reg = ir::X{}};
  }
  if (r == kLocY) {
    return ir::Reg{.reg = ir::Y{}};
  }
  return ir::Reg{.reg = ir::A{}};
}

bool named_object(const ir::Type_operand& op) {
  const auto* d = as<ir::Data>(op);
  return d != nullptr && !d->name.starts_with("__local_") &&
         !d->name.starts_with("__zpabi_") && d->name != "SSP" && d->name != "FP" &&
         d->name != "HARGS" && d->name != "DPTR";
}

bool is_a_load(const ir::Type_instruction& ins) {
  const auto* m = as<ir::Mov>(ins);
  return m != nullptr && !m->is_volatile && is_reg_a(m->dst) && !isa<ir::Reg>(m->src);
}

std::size_t stores_of_a_after(Instrs instrs, std::size_t k) {
  std::size_t n = 0;
  while (k + n < instrs.size()) {
    const auto* m = as<ir::Mov>(instrs[k + n]);
    if (!(m != nullptr && !m->is_volatile && is_reg_a(m->src) && !isa<ir::Reg>(m->dst))) {
      break;
    }
    ++n;
  }
  return n;
}

// Returns whether `instr` ends a block or starts one.
bool at_block_edge(const ir::Type_instruction& instr) {
  return isa<ir::Label, ir::Branch, ir::Jump, ir::Ret, ir::Return, ir::JumpTable,
             ir::JumpIndirect>(instr);
}

// Returns whether N and Z reflect the value `reg` holds in `s`.
bool nz_reflect(const KnownState& s, Locs reg, const KnownStateAnalysis& known) {
  if ((s.nz & reg) != 0) {
    return true;
  }
  const std::optional<int> k = known.constant(s, reg);
  return k && s.n == (*k >> 7) && s.z == (*k == 0 ? 1 : 0);
}

// What the second walk does with an instruction the first walk kept.
enum class Pending {
  kNone,
  // A load into a register that holds its value, whose N and Z may
  // differ from those before it.
  kLoad,
  // A memory-to-memory `Mov` whose source A holds, which becomes the
  // store of A where N and Z are dead.
  kStoreFromA,
};

class Pass {
 public:
  Pass(const AsmContext& ctx, const SymbolAddrs& zp_addrs, const CallWrites& summaries)
      : ctx_(ctx), zp_addrs_(zp_addrs), summaries_(summaries) {}

  // Rewrites `fn`, and returns whether it changed.
  bool rewrite_function(ir::Function& fn);

 private:
  std::optional<std::vector<ir::Type_instruction>> reorder(Instrs instrs,
                                                           const KnownStateAnalysis& known);
  std::optional<std::pair<std::vector<ir::Type_instruction>, std::size_t>> store_const_via_index(
      Instrs instrs, const LabelMap& labels, std::size_t i, const KnownState& s,
      const KnownStateAnalysis& known);
  bool reloads_a(Instrs instrs, std::size_t start, KnownState s, const KnownStateAnalysis& known);
  std::optional<std::pair<std::size_t, std::size_t>> swap_pairs_ok(Instrs instrs,
                                                                   const LabelMap& labels,
                                                                   std::size_t i,
                                                                   const KnownState& s,
                                                                   const KnownStateAnalysis& known);
  bool swap_loads_ok(Instrs instrs, const LabelMap& labels, std::size_t i, const KnownState& s,
                     const KnownStateAnalysis& known);
  bool commute(Instrs a, Instrs b, Instrs window) const;
  bool meets(const MemLoc& p, const MemLoc& q) const;

  std::vector<ir::Type_instruction> rewrite(const ir::Function& fn,
                                            const KnownStateAnalysis& known);
  std::optional<ir::Mov> index_load_to_transfer(const ir::Mov& m, const KnownState& s,
                                                const KnownStateAnalysis& known,
                                                const ir::Type_instruction* prev) const;

  const AsmContext& ctx_;
  const SymbolAddrs& zp_addrs_;
  const CallWrites& summaries_;
  // The alias options of the function being rewritten.
  MayAliasOptions alias_;
};

// Returns whether the registers the `Mov` `m` writes all hold its
// source in `s` already, apart from the Y of an `LDY #off` setup, so
// that the `Mov` changes no register but that Y, and no flag but N and
// Z.
bool leaves_registers(const ir::Mov& m, const Effects& e, const KnownState& s,
                      const KnownStateAnalysis& known) {
  const Locs dst = loc_of(m.dst);
  if (m.is_volatile || dst == 0 || m.src == m.dst || (e.writes & (kLocC | kLocV)) != 0) {
    return false;
  }
  Locs regs = e.writes & kRegs;
  if (dst != kLocY && sets_up_y(m)) {
    regs &= static_cast<Locs>(~kLocY);
  }
  for (const Locs r : {kLocA, kLocX, kLocY}) {
    if ((regs & r) != 0 && !known.holds(s, r, m.src)) {
      return false;
    }
  }
  return true;
}

std::optional<std::pair<std::vector<ir::Type_instruction>, std::size_t>>
Pass::store_const_via_index(Instrs instrs, const LabelMap& labels, std::size_t i,
                            const KnownState& s, const KnownStateAnalysis& known) {
  const auto* first = as<ir::Mov>(instrs[i]);
  if (first == nullptr || !is_immediate(first->src) || !s.reached) {
    return std::nullopt;
  }
  // A value that A holds as an immediate comes back with an `LDA #`, and
  // `constant_store_order` groups the stores of each constant, which
  // saves more than this rewrite does. In a loop that clears an array,
  // this rewrite left an `LDX #` in the loop for the call after it.
  if (known.value(s, kLocA)) {
    return std::nullopt;
  }
  if (std::none_of(s.mem.begin(), s.mem.end(), [&](const MemFact& f) {
        return (f.regs & kLocA) != 0 && isa<ir::Data, ir::ZP>(known.names().loc(f.loc).op);
      })) {
    return std::nullopt;
  }
  const ir::Type_operand a = ir::Reg{.reg = ir::A{}};
  ir::Mov load;
  ir::Mov store;
  std::size_t after = 0;
  if (isa<ir::Data, ir::ZP>(first->dst)) {
    load = ir::Mov{.src = first->src, .dst = a, .is_volatile = false};
    store = ir::Mov{.src = a, .dst = first->dst, .is_volatile = first->is_volatile};
    after = i + 1;
  } else if (i + 2 <= instrs.size()) {
    const auto* s2 = as<ir::Mov>(instrs[i + 1]);
    if (s2 == nullptr) {
      return std::nullopt;
    }
    load = *first;
    store = *s2;
    after = i + 2;
  } else {
    return std::nullopt;
  }
  if (!(load.dst == a && !load.is_volatile && is_immediate(load.src))) {
    return std::nullopt;
  }
  if (!(store.src == a && isa<ir::Data, ir::ZP>(store.dst))) {
    return std::nullopt;
  }
  if (!a_dead_at(instrs, labels, after)) {
    return std::nullopt;
  }
  for (const Locs r : {kLocY, kLocX}) {
    const bool dead = r == kLocY ? y_dead_at(instrs, labels, i) : x_dead_at(instrs, labels, i);
    if (!dead) {
      continue;
    }
    const ir::Type_operand reg = reg_operand(r);
    std::vector<ir::Type_instruction> out = {
        ir::Mov{.src = load.src, .dst = reg, .is_volatile = false},
        ir::Mov{.src = reg, .dst = store.dst, .is_volatile = store.is_volatile},
    };
    KnownState t = s;
    for (const auto& ins : out) {
      t = known.step(ins, t);
    }
    if (!reloads_a(instrs, after, std::move(t), known)) {
      return std::nullopt;
    }
    return std::make_pair(std::move(out), after - i);
  }
  return std::nullopt;
}

// Returns whether the next load of A from `instrs[start]`, in the state
// `s`, loads a value A holds, past labels, branches, steps of memory, and
// stores of X or Y. The rewrite that asks pays only then.
bool Pass::reloads_a(Instrs instrs, std::size_t start, KnownState s,
                     const KnownStateAnalysis& known) {
  for (std::size_t k = start; k < instrs.size(); ++k) {
    const ir::Type_instruction& ins = instrs[k];
    if (isa<ir::Label>(ins)) {
      continue;
    }
    if (const auto* b = as<ir::Branch>(ins)) {
      s = refine(s, b->cond, false, known.names());
      continue;
    }
    const auto* m = as<ir::Mov>(ins);
    if (m != nullptr && is_reg_a(m->dst)) {
      return !m->is_volatile && known.holds(s, kLocA, m->src);
    }
    const ir::Type_operand* step_dst = nullptr;
    if (const auto* inc = as<ir::Inc>(ins)) {
      step_dst = &inc->dst;
    } else if (const auto* dec = as<ir::Dec>(ins)) {
      step_dst = &dec->dst;
    }
    const bool steps_memory = step_dst != nullptr && !isa<ir::Reg>(*step_dst);
    const bool stores_index = m != nullptr && isa<ir::Reg>(m->src) && !is_reg_a(m->src);
    if (!steps_memory && !stores_index) {
      return false;
    }
    s = known.step(ins, s);
  }
  return false;
}

bool Pass::meets(const MemLoc& p, const MemLoc& q) const {
  if (q.kind == MemLoc::Kind::kOperand) {
    return may_alias(p, q.op, ctx_, alias_);
  }
  if (p.kind == MemLoc::Kind::kOperand) {
    return may_alias(q, p.op, ctx_, alias_);
  }
  return true;
}

// Returns whether the code of the instructions `a` and that of `b` may
// run in either order as far as memory goes: neither writes a byte the
// other reads or writes. Two stores into `name+k1,R` and `name+k2,R`
// that `same_index_apart` puts apart in `window` write different bytes.
bool Pass::commute(Instrs a, Instrs b, Instrs window) const {
  const auto clash = [&](const ir::Type_instruction& x, const ir::Type_instruction& y) {
    const MemEffects mx = memory_effects(x);
    const MemEffects my = memory_effects(y);
    for (const MemLoc& w : mx.writes) {
      for (const MemLoc& r : my.reads) {
        if (meets(w, r)) {
          return true;
        }
      }
      for (const MemLoc& v : my.writes) {
        const bool apart = w.kind == MemLoc::Kind::kOperand && v.kind == MemLoc::Kind::kOperand &&
                           same_index_apart(w.op, v.op, window);
        if (!apart && meets(w, v)) {
          return true;
        }
      }
    }
    return false;
  };
  for (const auto& x : a) {
    for (const auto& y : b) {
      if (clash(x, y) || clash(y, x)) {
        return false;
      }
    }
  }
  return true;
}

std::optional<std::pair<std::size_t, std::size_t>> Pass::swap_pairs_ok(
    Instrs instrs, const LabelMap& labels, std::size_t i, const KnownState& s,
    const KnownStateAnalysis& known) {
  if (i >= instrs.size() || !is_a_load(instrs[i])) {
    return std::nullopt;
  }
  const std::size_t n1 = stores_of_a_after(instrs, i + 1);
  const std::size_t j = i + 1 + n1;
  if (n1 == 0 || j >= instrs.size() || !is_a_load(instrs[j])) {
    return std::nullopt;
  }
  const std::size_t n2 = stores_of_a_after(instrs, j + 1);
  if (n2 == 0) {
    return std::nullopt;
  }
  const auto& load_x = std::get<ir::Mov>(instrs[i]);
  const auto& load_m = std::get<ir::Mov>(instrs[j]);
  if (!known.holds(s, kLocA, load_m.src) || known.holds(s, kLocA, load_x.src)) {
    return std::nullopt;
  }
  const std::size_t end = j + 1 + n2;
  const Instrs window = instrs.subspan(i, end - i);
  if (!commute(instrs.subspan(i, j - i), instrs.subspan(j, end - j), window)) {
    return std::nullopt;
  }
  if (!(a_dead_at(instrs, labels, end) && flags_dead_at(instrs, labels, end))) {
    return std::nullopt;
  }
  // A store through a pointer or into the frame sets Y with an `LDY
  // #off` first. The swap runs the two groups in the other order, so
  // with such a store in the window, a read of Y in it may see another
  // value, and so may the code after it.
  if (std::any_of(window.begin(), window.end(),
                  [](const ir::Type_instruction& ins) { return sets_up_y(ins); }) &&
      (std::any_of(window.begin(), window.end(),
                   [](const ir::Type_instruction& ins) { return reads_y(ins); }) ||
       !y_dead_at(instrs, labels, end))) {
    return std::nullopt;
  }
  return std::make_pair(n1, n2);
}

bool Pass::swap_loads_ok(Instrs instrs, const LabelMap& labels, std::size_t i,
                         const KnownState& s, const KnownStateAnalysis& known) {
  if (i + 2 > instrs.size()) {
    return false;
  }
  const auto* first = as<ir::Mov>(instrs[i]);
  const auto* second = as<ir::Mov>(instrs[i + 1]);
  if (first == nullptr || second == nullptr) {
    return false;
  }
  const Locs fr = loc_of(first->dst);
  if (!is_reg_a(second->dst) || (fr != kLocX && fr != kLocY)) {
    return false;
  }
  for (const auto* ins : {first, second}) {
    if (ins->is_volatile || isa<ir::Reg>(ins->src) || sets_up_y(ir::Type_instruction{*ins})) {
      return false;
    }
  }
  if (const auto* idx = as<ir::IndexedData>(second->src); idx != nullptr && loc_of(idx->index) == fr) {
    return false;
  }
  if (!known.holds(s, fr, second->src) || known.holds(s, kLocA, second->src)) {
    return false;
  }
  if (i > 0) {
    // `STA M1; LDX M1` becomes `TAX` by another rewrite.
    if (const auto* prev = as<ir::Mov>(instrs[i - 1]);
        prev != nullptr && is_reg_a(prev->src) && prev->dst == first->src) {
      return false;
    }
  }
  return flags_dead_at(instrs, labels, i + 2);
}

std::optional<std::vector<ir::Type_instruction>> Pass::reorder(Instrs instrs,
                                                               const KnownStateAnalysis& known) {
  const LabelMap labels(instrs);
  std::vector<ir::Type_instruction> out;
  KnownState s;
  bool changed = false;
  std::size_t i = 0;
  const auto emit = [&](const ir::Type_instruction& ins) {
    out.push_back(ins);
    s = known.step(ins, s);
  };
  while (i < instrs.size()) {
    const ir::Type_instruction& instr = instrs[i];
    if (changed && at_block_edge(instr)) {
      out.insert(out.end(), instrs.begin() + static_cast<long>(i), instrs.end());
      break;
    }
    if (!changed) {
      s = known.before(i);
    }
    if (!isa<ir::Mov>(instr)) {
      out.push_back(instr);
      if (changed) {
        s = known.step(instr, s);
      }
      ++i;
      continue;
    }
    if (auto via = store_const_via_index(instrs, labels, i, s, known)) {
      for (const auto& ins : via->first) {
        emit(ins);
      }
      changed = true;
      i += via->second;
      continue;
    }
    if (const auto swap = swap_pairs_ok(instrs, labels, i, s, known)) {
      const auto [n1, n2] = *swap;
      for (std::size_t k = i + 1 + n1; k < i + 2 + n1 + n2; ++k) {
        emit(instrs[k]);
      }
      for (std::size_t k = i; k < i + 1 + n1; ++k) {
        emit(instrs[k]);
      }
      changed = true;
      i += 2 + n1 + n2;
      continue;
    }
    if (swap_loads_ok(instrs, labels, i, s, known)) {
      emit(instrs[i + 1]);
      emit(instrs[i]);
      changed = true;
      i += 2;
      continue;
    }
    out.push_back(instr);
    if (changed) {
      s = known.step(instr, s);
    }
    ++i;
  }
  if (!changed) {
    return std::nullopt;
  }
  return out;
}

// Returns `LDX M` / `LDY M` as `TAX` / `TAY` when A holds M in `s` and
// the load needs no `LDY` setup. `prev` is the instruction before it in
// the output.
std::optional<ir::Mov> Pass::index_load_to_transfer(const ir::Mov& m, const KnownState& s,
                                                    const KnownStateAnalysis& known,
                                                    const ir::Type_instruction* prev) const {
  const Locs r = loc_of(m.dst);
  if ((r != kLocX && r != kLocY) || isa<ir::Reg>(m.src) || sets_up_y(m)) {
    return std::nullopt;
  }
  const auto* pm = prev != nullptr ? as<ir::Mov>(*prev) : nullptr;
  // A volatile load right after the store of A into its byte reads what
  // the store wrote.
  if (m.is_volatile &&
      !(pm != nullptr && !pm->is_volatile && is_reg_a(pm->src) && pm->dst == m.src)) {
    return std::nullopt;
  }
  if (!known.holds(s, kLocA, m.src)) {
    return std::nullopt;
  }
  if (pm != nullptr && is_reg_a(pm->dst) && pm->src == m.src) {
    return std::nullopt;
  }
  return ir::Mov{.src = ir::Reg{.reg = ir::A{}}, .dst = m.dst, .is_volatile = m.is_volatile};
}

std::vector<ir::Type_instruction> Pass::rewrite(const ir::Function& fn,
                                                const KnownStateAnalysis& known) {
  const Instrs instrs = fn.instructions;
  const LabelMap labels(instrs);
  // The first walk. `from` gives the index in `instrs` of each output
  // instruction the analysis's state before it is that of.
  std::vector<ir::Type_instruction> first;
  std::vector<std::size_t> from;
  std::vector<Pending> pending;
  first.reserve(instrs.size());
  const auto keep = [&](const ir::Type_instruction& ins, std::size_t i, Pending p) {
    first.push_back(ins);
    from.push_back(i);
    pending.push_back(p);
  };
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    const ir::Type_instruction& instr = instrs[i];
    const auto* m = as<ir::Mov>(instr);
    const KnownState& s = known.before(i);
    if (m == nullptr || !s.reached) {
      keep(instr, i, Pending::kNone);
      continue;
    }
    const Effects& e = known.effects_of(i);
    // A rewrite that drops an `LDY #off` setup leaves Y as it was.
    const auto y_free = [&] { return !sets_up_y(instr) || y_dead_at(instrs, labels, i + 1); };
    if (leaves_registers(*m, e, s, known)) {
      if (!y_free()) {
        keep(instr, i, Pending::kNone);
      } else if (nz_reflect(s, loc_of(m->dst), known)) {
        continue;
      } else {
        keep(instr, i, Pending::kLoad);
      }
      continue;
    }
    if (!m->is_volatile && isa<ir::Reg>(m->src) && isa<ir::Data, ir::ZP>(m->dst) &&
        known.mem_holds(s, m->dst, m->src)) {
      continue;
    }
    if (!isa<ir::Reg>(m->src) && !isa<ir::Reg>(m->dst) && !(m->src == m->dst) &&
        (!m->is_volatile || is_immediate(m->src)) && known.holds(s, kLocA, m->src)) {
      const ir::Mov stored{.src = ir::Reg{.reg = ir::A{}}, .dst = m->dst, .is_volatile = m->is_volatile};
      const bool y_kept = !sets_up_y(instr) || sets_up_y(stored) || y_free();
      if (!y_kept) {
        keep(instr, i, Pending::kNone);
      } else if (nz_reflect(s, kLocA, known)) {
        keep(stored, i, Pending::kNone);
      } else {
        keep(instr, i, Pending::kStoreFromA);
      }
      continue;
    }
    if (!m->is_volatile && is_reg_a(m->dst) && !isa<ir::Reg>(m->src) &&
        !known.holds(s, kLocA, m->src) && y_free()) {
      std::optional<Locs> held;
      if (known.holds(s, kLocX, m->src)) {
        held = kLocX;
      } else if (known.holds(s, kLocY, m->src)) {
        held = kLocY;
      }
      if (held) {
        keep(ir::Mov{.src = reg_operand(*held), .dst = m->dst, .is_volatile = false}, i,
             Pending::kNone);
        continue;
      }
    }
    if (auto moved = index_load_to_transfer(*m, s, known, first.empty() ? nullptr : &first.back());
        moved && (named_object(m->src) ||
                  asm_dead_store::mem_dead_after(instrs, labels, i, m->src, ctx_, fn.name,
                                                 &zp_addrs_))) {
      keep(*moved, i, Pending::kNone);
      continue;
    }
    keep(instr, i, Pending::kNone);
  }
  // The second walk.
  const Instrs mid = first;
  const LabelMap mid_labels(mid);
  std::vector<ir::Type_instruction> out;
  out.reserve(mid.size());
  for (std::size_t k = 0; k < mid.size(); ++k) {
    const ir::Type_instruction& instr = mid[k];
    if (pending[k] == Pending::kNone) {
      out.push_back(instr);
      continue;
    }
    const auto& m = std::get<ir::Mov>(instr);
    const bool flags_dead = flags_dead_at(mid, mid_labels, k + 1);
    if (pending[k] == Pending::kStoreFromA) {
      if (flags_dead) {
        out.push_back(ir::Mov{.src = ir::Reg{.reg = ir::A{}}, .dst = m.dst, .is_volatile = m.is_volatile});
      } else {
        out.push_back(instr);
      }
      continue;
    }
    if (flags_dead) {
      continue;
    }
    if (is_reg_a(m.dst) && !isa<ir::Reg>(m.src)) {
      out.push_back(ir::Or{.src = ir::Imm{.value = 0}, .dst = m.dst});
      continue;
    }
    const KnownState& s = known.before(from[k]);
    if (auto moved = index_load_to_transfer(m, s, known, out.empty() ? nullptr : &out.back());
        moved && (named_object(m.src) ||
                  asm_dead_store::mem_dead_after(mid, mid_labels, k, m.src, ctx_, fn.name,
                                                 &zp_addrs_))) {
      out.push_back(*moved);
      continue;
    }
    out.push_back(instr);
  }
  return out;
}

bool Pass::rewrite_function(ir::Function& fn) {
  if (fn.instructions.empty()) {
    return false;
  }
  const NameSet taken = asm_dead_store::collect_address_taken_names(fn.instructions);
  const std::string prefix = local_slot_prefix(fn.name);
  alias_ = MayAliasOptions{.zp_slot_symbols = &zp_addrs_,
                           .local_prefix = prefix,
                           .address_taken = &taken,
                           .call_writes = &summaries_};
  const KnownStateOptions options{.ctx = &ctx_, .alias = alias_};
  bool changed = false;
  for (int round = 0;; ++round) {
    std::vector<ir::Type_instruction> next;
    bool last = false;
    {
      const KnownStateAnalysis known(fn.instructions, options);
      std::optional<std::vector<ir::Type_instruction>> reordered;
      if (round < kReorderRounds) {
        reordered = reorder(fn.instructions, known);
      }
      if (reordered) {
        next = std::move(*reordered);
      } else {
        next = rewrite(fn, known);
        last = true;
      }
    }
    if (next != fn.instructions) {
      fn.instructions = std::move(next);
      changed = true;
    }
    if (last) {
      return changed;
    }
  }
}

}  // namespace

bool same_index_apart(const ir::Type_operand& a, const ir::Type_operand& b, Instrs window) {
  const auto* x = as<ir::IndexedData>(a);
  const auto* y = as<ir::IndexedData>(b);
  if (x == nullptr || y == nullptr || x->name != y->name || !(x->index == y->index) ||
      x->offset == y->offset) {
    return false;
  }
  asdl::Int diff = x->offset - y->offset;
  if (diff < 0) {
    diff = -diff;
  }
  if (!(diff < 256)) {
    return false;
  }
  if (isa<ir::Y>(x->index)) {
    return std::none_of(window.begin(), window.end(),
                        [](const ir::Type_instruction& ins) { return sets_up_y(ins); });
  }
  return isa<ir::X>(x->index);
}

asm_ast::Program apply_redundant_load_elimination(asm_ast::Program prog, const AsmContext& ctx,
                                                  const SymbolAddrs* zp_symbol_addrs,
                                                  const NameSet& noreturn, SummaryMemo* memo) {
  if (memo != nullptr && memo->unchanged.unchanged(prog)) {
    return prog;
  }
  SymbolAddrs addrs = runtime_zp_addrs(ctx);
  if (zp_symbol_addrs != nullptr) {
    for (const auto& [name, addr] : *zp_symbol_addrs) {
      addrs[name] = addr;
    }
  }
  const CallWrites summaries =
      memo != nullptr ? call_writes(prog, noreturn, *memo) : call_writes(prog, noreturn);
  return rewrite_functions(std::move(prog), ctx, memo != nullptr ? &memo->unchanged : nullptr,
                           [&](ir::Function& fn, const AsmContext& inner) {
                             return Pass(inner, addrs, summaries).rewrite_function(fn);
                           });
}

}  // namespace c6502::passes
