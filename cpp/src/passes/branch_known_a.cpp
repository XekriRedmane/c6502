#include "passes/branch_known_a.h"

#include <cstddef>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "passes/asm_liveness.h"
#include "passes/asm_operands.h"
#include "passes/branch_to_next_drop.h"
#include "passes/redundant_load_after_rmw.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

// What is known before an instruction: A's value, as an `Imm` of the
// byte or as the `ImmLabelLow` or `ImmLabelHigh` of a symbol's byte,
// whether N and Z were set from A's value, and the k of a `CMP #k` that
// set Z with A unchanged since.
struct State {
  std::optional<ir::Type_operand> a;
  bool nz_from_a = false;
  std::optional<int> cmp;
  bool operator==(const State&) const = default;
};

// A point that no path reaches has no state.
using Point = std::optional<State>;

Point meet(const Point& p, const Point& q) {
  if (!p) {
    return q;
  }
  if (!q) {
    return p;
  }
  return State{.a = p->a == q->a ? p->a : std::nullopt,
               .nz_from_a = p->nz_from_a && q->nz_from_a,
               .cmp = p->cmp == q->cmp ? p->cmp : std::nullopt};
}

std::optional<int> imm_byte(const ir::Type_operand& op) {
  if (const auto* imm = as<ir::Imm>(op)) {
    return static_cast<int>(asdl::floor_mod(imm->value, 256));
  }
  return std::nullopt;
}

ir::Type_operand imm_of(int k) { return ir::Imm{.value = k}; }

// Returns the value that `op` puts in a register, when it's a constant
// byte or a symbol's byte. A symbol's byte is followed only because this
// pass runs after the last peephole sweep, whose passes fold the stores
// of `#<sym` and `#>sym` that they see spelled out.
std::optional<ir::Type_operand> known_value(const ir::Type_operand& op) {
  if (const std::optional<int> k = imm_byte(op)) {
    return imm_of(*k);
  }
  if (isa<ir::ImmLabelLow, ir::ImmLabelHigh>(op)) {
    return op;
  }
  return std::nullopt;
}

bool is_plain_memory(const ir::Type_operand& op) {
  return isa<ir::Data, ir::ZP>(op);
}

// Returns the state where Z=1 after a branch on Z in the state `s`.
State zero_set(State s) {
  if (s.nz_from_a) {
    s.a = imm_of(0);
  } else if (s.cmp) {
    s.a = imm_of(*s.cmp);
    s.nz_from_a = *s.cmp == 0;
  }
  return s;
}

// Returns the `dst` of `ins` when it is one of `Ts`, or null.
template <typename... Ts>
const ir::Type_operand* dst_of(const ir::Type_instruction& ins) {
  const ir::Type_operand* out = nullptr;
  ((out = out != nullptr ? out : as<Ts>(ins) != nullptr ? &as<Ts>(ins)->dst : nullptr), ...);
  return out;
}

// Returns the state after `ins`, which falls through, given `s` before
// it. Anything this doesn't list loses A's value and the flags.
State transfer(const ir::Type_instruction& ins, const State& s, const NameSet& promised) {
  const State lost{};
  const State a_kept{.a = s.a};
  const bool y_setup = sets_up_y(ins);
  if (const auto* m = as<ir::Mov>(ins)) {
    const std::optional<ir::Type_operand> k = known_value(m->src);
    if (is_reg_a(m->dst)) {
      if (is_reg_a(m->src)) {
        return s;
      }
      // An `LDA`, `TXA`, or `TYA` sets N and Z from A, after any `LDY`
      // of the operand's setup.
      return State{.a = k, .nz_from_a = true};
    }
    if (is_reg_x(m->dst) || is_reg_y(m->dst)) {
      if (is_reg_a(m->src)) {
        return State{.a = s.a, .nz_from_a = true};
      }
      return kills_a(ins) ? lost : a_kept;
    }
    if (y_setup) {
      return kills_a(ins) ? lost : a_kept;
    }
    if (isa<ir::Reg>(m->src)) {
      return kills_a(ins) ? lost : s;
    }
    // A constant or a byte of memory goes into memory through A.
    if (is_plain_memory(m->dst)) {
      return State{.a = k, .nz_from_a = true};
    }
    return lost;
  }
  const ir::Type_operand* computed = dst_of<ir::Add, ir::Sub, ir::And, ir::Or, ir::Xor>(ins);
  if (computed != nullptr) {
    return is_reg_a(*computed) ? State{.nz_from_a = true} : lost;
  }
  const ir::Type_operand* shifted =
      dst_of<ir::ArithmeticShiftLeft, ir::LogicalShiftRight, ir::RotateLeft, ir::RotateRight>(ins);
  if (shifted != nullptr) {
    if (is_reg_a(*shifted)) {
      return State{.nz_from_a = true};
    }
    return is_plain_memory(*shifted) ? a_kept : lost;
  }
  const ir::Type_operand* stepped = dst_of<ir::Inc, ir::Dec>(ins);
  if (stepped != nullptr) {
    return is_reg_x(*stepped) || is_reg_y(*stepped) || is_plain_memory(*stepped) ? a_kept : lost;
  }
  if (const auto* c = as<ir::Compare>(ins)) {
    if (is_reg_a(c->left)) {
      if (const std::optional<int> k = imm_byte(c->right)) {
        return State{.a = s.a, .nz_from_a = *k == 0, .cmp = k};
      }
      return a_kept;
    }
    return isa<ir::Reg>(c->left) && !kills_a(ins) ? a_kept : lost;
  }
  if (const auto* b = as<ir::BitTest>(ins)) {
    return is_plain_memory(b->src) ? a_kept : lost;
  }
  if (isa<ir::Label, ir::ClearCarry, ir::SetCarry, ir::Branch>(ins)) {
    return s;
  }
  if (const auto* p = as<ir::Push>(ins)) {
    return is_reg_a(p->src) ? s : lost;
  }
  if (const auto* p = as<ir::Pop>(ins)) {
    return is_reg_a(p->dst) ? State{.nz_from_a = true} : lost;
  }
  if (const auto* call = as<ir::Call>(ins)) {
    // A promised callee returns one byte in A, with N and Z from it.
    return State{.nz_from_a = promised.contains(call->name)};
  }
  return lost;
}

bool ends_path(const ir::Type_instruction& ins) {
  return isa<ir::Jump, ir::Return, ir::Ret, ir::JumpTable>(ins);
}

// Returns the state before each instruction of `instrs`, with none where
// no path reaches. At a label it is the meet of the ways into it. A
// label that a jump table or an operand names is reached from anywhere.
std::vector<Point> states_of(const Instructions& instrs, const NameSet& promised) {
  std::set<std::string> anywhere;
  for (const auto& ins : instrs) {
    if (const auto* t = as<ir::JumpTable>(ins)) {
      for (auto& name : table_labels(*t)) {
        anywhere.insert(std::move(name));
      }
    }
    for_each_operand<true>(ins, [&](const ir::Type_operand& op) {
      if (const auto* lo = as<ir::ImmLabelLow>(op)) {
        anywhere.insert(lo->name);
      } else if (const auto* hi = as<ir::ImmLabelHigh>(op)) {
        anywhere.insert(hi->name);
      }
    });
  }
  std::map<std::string, Point> at_label;
  std::vector<Point> states(instrs.size());
  for (;;) {
    std::map<std::string, Point> next;
    const auto send = [&](const std::string& label, const Point& p) {
      next[label] = meet(next[label], p);
    };
    Point cur = State{};
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      const auto& ins = instrs[i];
      if (const auto* l = as<ir::Label>(ins)) {
        if (anywhere.contains(l->name)) {
          cur = State{};
        } else if (const auto it = at_label.find(l->name); it != at_label.end()) {
          cur = meet(cur, it->second);
        }
      }
      states[i] = cur;
      if (!cur) {
        continue;
      }
      if (const auto* b = as<ir::Branch>(ins)) {
        const bool eq = isa<ir::EQ>(b->cond);
        const bool ne = isa<ir::NE>(b->cond);
        send(b->target, eq ? zero_set(*cur) : *cur);
        cur = ne ? zero_set(*cur) : *cur;
        continue;
      }
      if (const auto* j = as<ir::Jump>(ins)) {
        send(j->target, cur);
      }
      if (ends_path(ins)) {
        cur = std::nullopt;
        continue;
      }
      cur = transfer(ins, *cur, promised);
    }
    if (next == at_label) {
      return states;
    }
    at_label = std::move(next);
  }
}

// The instruction a rewrite puts in place of the old one, or none when
// it drops the old one, and the one it puts in place of the next, if it
// changes that too.
struct Rewrite {
  std::optional<ir::Type_instruction> replacement;
  std::optional<ir::Type_instruction> next;
};

// Returns `STA m` for `LDX #k; STX m` or `LDY #k; STY m` at `i`, where
// the register is dead after the store, or none.
std::optional<ir::Type_instruction> store_through_a(const Instructions& instrs,
                                                    const LabelMap& labels, std::size_t i) {
  const auto& reg = std::get<ir::Mov>(instrs[i]).dst;
  if (i + 1 >= instrs.size()) {
    return std::nullopt;
  }
  const auto* store = as<ir::Mov>(instrs[i + 1]);
  if (store == nullptr || store->src != reg || !is_plain_memory(store->dst)) {
    return std::nullopt;
  }
  const bool dead = is_reg_x(reg) ? x_dead_at(instrs, labels, i + 2)
                                  : y_dead_at(instrs, labels, i + 2);
  if (!dead) {
    return std::nullopt;
  }
  return ir::Mov{.src = ir::Reg{.reg = ir::A{}}, .dst = store->dst,
                 .is_volatile = store->is_volatile};
}

// Returns the rewrite of `instrs[i]` in the state `s`, or none. With
// `flags_may_change`, it may also be a drop or a store that leaves N and
// Z different, where they are dead.
std::optional<Rewrite> rewrite_at(const Instructions& instrs, const LabelMap& labels,
                                  std::size_t i, const State& s, bool flags_may_change) {
  if (const auto* c = as<ir::Compare>(instrs[i]);
      c != nullptr && s.a && is_reg_a(c->left)) {
    // With N and Z dead, `CMP #k` only sets C to A >= k.
    const std::optional<int> k = imm_byte(c->right);
    const std::optional<int> a = imm_byte(*s.a);
    if (k && a && flags_may_change && flags_dead_at(instrs, labels, i + 1)) {
      if (*a >= *k) {
        return Rewrite{.replacement = ir::SetCarry{}};
      }
      return Rewrite{.replacement = ir::ClearCarry{}};
    }
    return std::nullopt;
  }
  const auto* m = as<ir::Mov>(instrs[i]);
  if (m == nullptr || !s.a) {
    return std::nullopt;
  }
  const std::optional<ir::Type_operand> k = known_value(m->src);
  if (!k || *k != *s.a) {
    return std::nullopt;
  }
  if (is_reg_x(m->dst) || is_reg_y(m->dst)) {
    // The pair sets N and Z from k, and `STA m` sets neither, so the
    // flags must already hold k's or be dead.
    if (auto store = store_through_a(instrs, labels, i);
        store && (s.nz_from_a || (flags_may_change && flags_dead_at(instrs, labels, i + 1)))) {
      return Rewrite{.next = std::move(store)};
    }
  }
  if (is_reg_x(m->dst)) {
    // `TAX` sets N and Z from k, as `LDX #k` does.
    return Rewrite{
        .replacement = ir::Mov{.src = ir::Reg{.reg = ir::A{}}, .dst = m->dst, .is_volatile = false}};
  }
  const bool memory = is_plain_memory(m->dst);
  if (!is_reg_a(m->dst) && !memory) {
    return std::nullopt;
  }
  std::optional<ir::Type_instruction> replacement;
  if (memory) {
    replacement =
        ir::Mov{.src = ir::Reg{.reg = ir::A{}}, .dst = m->dst, .is_volatile = m->is_volatile};
  }
  if (s.nz_from_a) {
    return Rewrite{.replacement = std::move(replacement)};
  }
  if (flags_may_change && flags_dead_at(instrs, labels, i + 1)) {
    return Rewrite{.replacement = std::move(replacement)};
  }
  return std::nullopt;
}

// Applies the rewrites that keep N and Z everywhere in one walk, or the
// first rewrite that needs them dead when there is none, since the
// states after that one no longer hold. Returns whether it changed
// anything.
bool rewrite_once(Instructions& instrs, const NameSet& promised, bool flags_may_change) {
  const std::vector<Point> states = states_of(instrs, promised);
  const LabelMap labels(instrs);
  Instructions out;
  out.reserve(instrs.size());
  bool changed = false;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    std::optional<Rewrite> r;
    if (states[i]) {
      r = rewrite_at(instrs, labels, i, *states[i], false);
    }
    if (r) {
      changed = true;
      if (r->replacement) {
        out.push_back(std::move(*r->replacement));
      }
      if (r->next) {
        out.push_back(std::move(*r->next));
        ++i;
      }
      continue;
    }
    out.push_back(instrs[i]);
  }
  if (changed) {
    instrs = std::move(out);
    return true;
  }
  if (!flags_may_change) {
    return false;
  }
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (!states[i]) {
      continue;
    }
    if (std::optional<Rewrite> r = rewrite_at(instrs, labels, i, *states[i], true)) {
      if (r->next) {
        instrs[i + 1] = std::move(*r->next);
      }
      if (r->replacement) {
        instrs[i] = std::move(*r->replacement);
      } else {
        instrs.erase(instrs.begin() + static_cast<std::ptrdiff_t>(i));
      }
      return true;
    }
  }
  return false;
}

}  // namespace

asm_ast::Program apply_branch_known_a(asm_ast::Program prog, const NameSet& promised) {
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    // A promised function's N and Z are live at its returns, which
    // `flags_dead_at` takes to read no flag.
    const bool flags_may_change = !promised.contains(fn->name);
    bool changed = false;
    while (rewrite_once(fn->instructions, promised, flags_may_change)) {
      changed = true;
    }
    if (changed) {
      // A dropped `LDA #k` can leave a `JMP` to the label after it, and
      // a `CMP #k` made a `CLC` or `SEC` can leave A dead after the `LDA
      // m` of `DEC m; LDA m; BEQ`.
      ir::Program one;
      one.top_level.emplace_back(std::move(*fn));
      one = apply_branch_to_next_drop(std::move(one));
      one = apply_redundant_load_after_rmw(std::move(one));
      *fn = std::move(std::get<ir::Function>(one.top_level[0]));
    }
  }
  return prog;
}

}  // namespace c6502::passes
