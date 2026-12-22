#include "passes/branch_known_a.h"

#include <cstddef>
#include <optional>
#include <utility>
#include <vector>

#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/branch_to_next_drop.h"
#include "passes/known_state.h"
#include "passes/nz_return.h"
#include "passes/redundant_load_after_rmw.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

using Instructions = std::vector<ir::Type_instruction>;

std::optional<int> imm_byte(const ir::Type_operand& op) {
  if (const auto* imm = as<ir::Imm>(op)) {
    return static_cast<int>(asdl::floor_mod(imm->value, 256));
  }
  return std::nullopt;
}

bool is_plain_memory(const ir::Type_operand& op) {
  return isa<ir::Data, ir::ZP>(op);
}

// A symbol's byte is followed only because this pass runs after the last
// peephole sweep, whose passes fold the stores of `#<sym` and `#>sym`
// that they see spelled out.
bool is_known_value(const ir::Type_operand& op) {
  return isa<ir::Imm, ir::ImmLabelLow, ir::ImmLabelHigh>(op);
}

// The instruction a rewrite puts in place of the old one, or none when
// it drops the old one, and the one it puts in place of the next, if it
// changes that too.
struct Rewrite {
  std::optional<ir::Type_instruction> replacement;
  std::optional<ir::Type_instruction> next;
};

// The functions of the program that a call may enter: those it defines,
// whose returns may give back the N and Z they were entered with, and
// those of `noreturn`, which give nothing back.
struct Callees {
  const NameSet& defined;
  const NameSet& noreturn;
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
//
// `promise` holds the `NzStates` of a function whose N and Z at a return
// `check_nz_returns` reads (`nz_returns_read`), and is null in any other
// function. The check takes such a function's return to need N and Z
// set from A by the last instruction that set them, and
// `KnownStateAnalysis` also counts N and Z set from another register
// that holds A's value. So where the N and Z that a rewrite leaves reach
// a return, the rewrite is made only where the check's walk finds them
// set from A before `instrs[i]`.
std::optional<Rewrite> rewrite_at(const Instructions& instrs, const LabelMap& labels,
                                  std::size_t i, const KnownStateAnalysis& known,
                                  bool flags_may_change, const NzStates* promise,
                                  const Callees& callees) {
  const KnownState& s = known.before(i);
  const auto nz_kept = [&](Locs reg) {
    return (s.nz & reg) != 0 &&
           (promise == nullptr || (*promise)[i][0].value_or(true) ||
            !nz_reach_return(instrs, labels, i + 1, callees.defined, callees.noreturn));
  };
  if (const auto* c = as<ir::Compare>(instrs[i]);
      c != nullptr && known.value(s, kLocA) && is_reg_a(c->left)) {
    // With N and Z dead, `CMP #k` only sets C to A >= k.
    const std::optional<int> k = imm_byte(c->right);
    const std::optional<int> a = known.constant(s, kLocA);
    if (k && a && flags_may_change && flags_dead_at(instrs, labels, i + 1)) {
      if (*a >= *k) {
        return Rewrite{.replacement = ir::SetCarry{}};
      }
      return Rewrite{.replacement = ir::ClearCarry{}};
    }
    return std::nullopt;
  }
  const auto* m = as<ir::Mov>(instrs[i]);
  if (m != nullptr && isa<ir::Reg>(m->src) && isa<ir::Reg>(m->dst) && m->src != m->dst &&
      (is_reg_a(m->src) || is_reg_a(m->dst)) && known.holds(s, loc_of(m->dst), m->src)) {
    // A transfer between two registers that already hold the same value
    // changes only N and Z, which it sets from that value.
    if (nz_kept(loc_of(m->dst)) ||
        (flags_may_change && flags_dead_at(instrs, labels, i + 1))) {
      return Rewrite{};
    }
    return std::nullopt;
  }
  if (m == nullptr || !is_known_value(m->src) || !known.holds(s, kLocA, m->src)) {
    return std::nullopt;
  }
  const bool nz_from_a = nz_kept(kLocA);
  if (is_reg_x(m->dst) || is_reg_y(m->dst)) {
    // The pair sets N and Z from k, and `STA m` sets neither, so the
    // flags must already hold k's or be dead.
    if (auto store = store_through_a(instrs, labels, i);
        store && (nz_from_a || (flags_may_change && flags_dead_at(instrs, labels, i + 1)))) {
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
  if (nz_from_a) {
    return Rewrite{.replacement = std::move(replacement)};
  }
  if (flags_may_change && flags_dead_at(instrs, labels, i + 1)) {
    return Rewrite{.replacement = std::move(replacement)};
  }
  return std::nullopt;
}

// Drops each instruction that no path reaches, drops each branch that
// is never taken, and makes each branch that is always taken a `Jump`.
// The analysis reaches every label that a jump table or an operand
// names, so a label it doesn't reach is named only by code that goes
// too. Returns whether it changed anything.
bool settle_branches(Instructions& instrs, const KnownStateAnalysis& known) {
  Instructions out;
  out.reserve(instrs.size());
  bool changed = false;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    if (!known.before(i).reached) {
      changed = true;
      continue;
    }
    if (const auto* b = as<ir::Branch>(instrs[i])) {
      if (!known.taken(i).reached) {
        changed = true;
        continue;
      }
      if (!known.after(i).reached) {
        out.push_back(ir::Jump{.target = b->target});
        changed = true;
        continue;
      }
    }
    out.push_back(instrs[i]);
  }
  if (changed) {
    instrs = std::move(out);
  }
  return changed;
}

// Settles the branches or, when none changes, makes the rewrites that
// keep N and Z. A function of `read`, whose N and Z at a return the
// promise reads (`nz_returns_read`), gets only the first of them, and
// any other function gets them in one walk up to the first that drops a
// load of X or Y. When there is none, a function outside `read` gets
// the first rewrite that needs N and Z dead. In each case the states
// computed before the rewrite don't describe the code after it. Returns
// whether it changed anything.
bool rewrite_once(Instructions& instrs, const std::string& name, const NameSet& promised,
                  const NameSet& read, const Callees& callees) {
  const bool flags_may_change = !read.contains(name);
  const KnownStateAnalysis known(instrs, KnownStateOptions{.nz_returns = &promised});
  if (settle_branches(instrs, known)) {
    return true;
  }
  // The other functions are left out, and a call of one counts as
  // keeping the promise when it's promised. Its own check covers it.
  std::optional<NzStates> promise;
  if (!flags_may_change) {
    const ir::Program one{.top_level = {ir::Function{
                              .name = name, .is_global = false, .instructions = instrs}}};
    promise = nz_states(one, promised, callees.noreturn).at(name);
  }
  const NzStates* states = promise ? &*promise : nullptr;
  const LabelMap labels(instrs);
  Instructions out;
  out.reserve(instrs.size());
  bool changed = false;
  // `states` describes the code before this walk, and a rewrite can
  // change which instruction last set N and Z, so a function of `read`
  // gets one rewrite per walk. A rewrite that drops the load of
  // `LDX #k; STX m` or `LDY #k; STY m` leaves the register with another
  // value than `known` gives it after the store, so it ends the walk too.
  bool stale = false;
  for (std::size_t i = 0; i < instrs.size(); ++i) {
    std::optional<Rewrite> r;
    if (!stale) {
      r = rewrite_at(instrs, labels, i, known, false, states, callees);
    }
    if (r) {
      changed = true;
      stale = states != nullptr || r->next.has_value();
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
    if (std::optional<Rewrite> r = rewrite_at(instrs, labels, i, known, true, states, callees)) {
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

asm_ast::Program apply_branch_known_a(asm_ast::Program prog, const NameSet& promised,
                                      const NameSet& noreturn) {
  // A promised function's N and Z are live at its returns, and so are
  // those of each function it returns through by a call or a tail call,
  // which `flags_dead_at` takes to read no flag. So `rewrite_once`
  // changes them nowhere in such a function.
  const NameSet read = nz_returns_read(prog, promised, noreturn);
  NameSet defined;
  for (const auto& tl : prog.top_level) {
    if (const auto* fn = as<ir::Function>(tl)) {
      defined.insert(fn->name);
    }
  }
  const Callees callees{.defined = defined, .noreturn = noreturn};
  for (auto& tl : prog.top_level) {
    auto* fn = as<ir::Function>(tl);
    if (fn == nullptr) {
      continue;
    }
    bool changed = false;
    while (rewrite_once(fn->instructions, fn->name, promised, read, callees)) {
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
