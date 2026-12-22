// Retargets a branch or `JMP` past the tests at its target that the
// facts on its edge decide, and sends the way a branch falls through
// past the tests that the facts on that way decide. A branch that the
// facts show is always taken becomes a `JMP`. The facts come
// from `KnownStateAnalysis`
// (known_state.h), and the walk from the target follows the code with
// the analysis's transfer function and branch refinement. The walk
// passes over an instruction whose code writes no memory and no
// register or flag other than A, N, Z, and C, such as a load or a
// compare, and over a branch the facts decide. A point it reaches is a
// new target when A, N, Z, and C each hold there what they hold on the
// edge, or are dead there.
//
// The instructions the walk passes over write no memory and none of X,
// Y, and V, so a register or flag holds the same value at both points
// when the two states give it the same constant, or tie it the same way
// to the same byte of memory or to X or Y. That byte is the same at both
// points, since neither its address nor its value changes.
//
// The labels it adds are numbered across the program, since the sim's
// assembler rejects one name in two functions.
#include "passes/branch_value_thread.h"

#include <cstddef>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "errors.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_effects.h"
#include "passes/asm_liveness.h"
#include "passes/keep_loops.h"
#include "passes/known_state.h"
#include "passes/label_numbers.h"
#include "passes/slot_prefix.h"

namespace c6502::passes {

namespace {

namespace ir = ::c6502::asm_ast;
using ::c6502::asdl::as;
using ::c6502::asdl::isa;

constexpr int kSteps = 24;

// Returns whether the walk may pass over `instr`, whose code has the
// effects `e` and `me`.
bool passable(const ir::Type_instruction& instr, const Effects& e, const MemEffects& me) {
  using K = ir::Kind_instruction;
  switch (ir::kind(instr)) {
    case K::Mov:
      // Skipping a volatile read would drop an access the program makes.
      if (std::get<ir::Mov>(instr).is_volatile) {
        return false;
      }
      break;
    case K::Compare:
    case K::Add:
    case K::Sub:
    case K::And:
    case K::Or:
    case K::Xor:
    case K::Inc:
    case K::Dec:
    case K::ArithmeticShiftLeft:
    case K::LogicalShiftRight:
    case K::RotateLeft:
    case K::RotateRight:
    case K::SetCarry:
    case K::ClearCarry:
      break;
    default:
      return false;
  }
  return e.reads != kLocAll && (e.writes & ~(kLocA | kLocNZ | kLocC)) == 0 && me.writes.empty();
}

// Returns whether a byte of memory has a fact that `pred` takes in both
// the state `s` on the edge and the state `w` the walk reached from it.
bool shares_byte(const KnownState& s, const KnownState& w,
                 const std::function<bool(const MemFact&, const MemFact&)>& pred) {
  for (const MemFact& f : s.mem) {
    for (const MemFact& g : w.mem) {
      if (f.loc == g.loc && pred(f, g)) {
        return true;
      }
    }
  }
  return false;
}

// Returns whether A holds the same value in `w` as in `s`.
bool same_a(const KnownState& s, const KnownState& w) {
  if (s.reg[0] != kUnknownByte && s.reg[0] == w.reg[0]) {
    return true;
  }
  for (const std::uint8_t p : {kSameAX, kSameAY}) {
    if ((s.same & p) != 0 && (w.same & p) != 0) {
      return true;
    }
  }
  return shares_byte(s, w, [](const MemFact& f, const MemFact& g) {
    return (f.regs & kLocA) != 0 && (g.regs & kLocA) != 0;
  });
}

// Returns whether N and Z reflect the same value in `w` as in `s`.
bool same_nz_value(const KnownState& s, const KnownState& w) {
  if ((s.nz & w.nz & (kLocX | kLocY)) != 0) {
    return true;
  }
  if ((s.nz & w.nz & kLocA) != 0 && same_a(s, w)) {
    return true;
  }
  return shares_byte(s, w, [](const MemFact& f, const MemFact& g) { return f.nz && g.nz; });
}

// Returns whether Z tests the same register for the same constant in
// `w` as in `s`, where the register holds the same value.
bool same_compare(const KnownState& s, const KnownState& w) {
  if (s.cmp_k != w.cmp_k) {
    return false;
  }
  return (s.cmp & w.cmp & (kLocX | kLocY)) != 0 || ((s.cmp & w.cmp & kLocA) != 0 && same_a(s, w));
}

bool same_flag(std::int8_t s, std::int8_t w) { return s >= 0 && s == w; }

// Returns whether the walk from the state `s` on the edge to the state
// `w` before `instrs[i]`, which wrote the registers and flags `changed`,
// leaves each of them as it was or dead at `i`.
bool equivalent(Instrs instrs, const LabelMap& labels, std::size_t i, const KnownState& s,
                const KnownState& w, Locs changed) {
  if ((changed & kLocA) != 0 && !same_a(s, w) && !a_dead_at(instrs, labels, i)) {
    return false;
  }
  if ((changed & kLocNZ) != 0) {
    const bool nz = same_nz_value(s, w);
    const bool n = (changed & kLocN) == 0 || same_flag(s.n, w.n) || nz;
    const bool z = (changed & kLocZ) == 0 || same_flag(s.z, w.z) || nz || same_compare(s, w);
    if (!(n && z) && !flags_dead_at(instrs, labels, i)) {
      return false;
    }
  }
  if ((changed & kLocC) != 0 && !same_flag(s.c, w.c) &&
      !shares_byte(s, w, [](const MemFact& f, const MemFact& g) { return f.carry != 0 && f.carry == g.carry; }) &&
      !c_dead_at(instrs, labels, i)) {
    return false;
  }
  return true;
}

// Returns the furthest point the walk from `instrs[at]` reaches in the
// state `start` that it may retarget to. The point comes after a branch
// the walk decided. A point before one only skips instructions that
// recompute what the edge already holds, which saves a few cycles and
// changes the shape of the code at the target. In golden/fuzz/stmts92.c,
// skipping a `TXA` at the join of a conditional kept `join_store` from
// merging the stores of its two arms, which cost 46 bytes.
//
// `keep_loops` finds a `keep` loop again from its start and continue
// labels, and `check_anchors` throws when a function loses all of them,
// so a way into the loop that this pass makes goes to one of them. Once
// the walk has passed such a label, it returns only a point just after
// a label of that loop, and once it has passed labels of two loops, it
// returns no point.
//
// When the walk comes back to an instruction it has passed, the code
// from `at` is a loop that the facts never leave, and any point on it
// is as good as another. Each rewrite would send the branch to a point
// that the walk from there would move again, around the loop, so the
// walk returns no point. It goes on past its `kSteps` window, taking no
// new point, so that a longer loop is found too. A branch is then only
// ever sent further along a path the facts decide that ends, which
// leaves fewer of that path's instructions to run after each rewrite.
std::optional<std::size_t> new_target(Instrs instrs, const LabelMap& labels, const KnownStateAnalysis& known,
                                      const KnownState& start, std::size_t at) {
  KnownState state = start;
  Locs changed = 0;
  bool decided = false;
  std::optional<std::string> loop;
  bool two_loops = false;
  std::optional<std::size_t> best;
  std::size_t i = at;
  std::vector<bool> seen(instrs.size(), false);
  for (int step = 0;; ++step) {
    if (i >= instrs.size()) {
      break;
    }
    if (seen[i]) {
      return std::nullopt;
    }
    seen[i] = true;
    const auto& ins = instrs[i];
    if (const auto* label = as<ir::Label>(ins)) {
      if (auto anchor = keep_loops::anchor_loop(label->name)) {
        two_loops |= loop && *loop != *anchor;
        loop = std::move(anchor);
      }
      i += 1;
      continue;
    }
    const auto* before = i > 0 ? as<ir::Label>(instrs[i - 1]) : nullptr;
    const bool anchored =
        !loop || (!two_loops && before != nullptr && keep_loops::anchor_loop(before->name) == loop);
    if (step < kSteps && decided && anchored && equivalent(instrs, labels, i, start, state, changed)) {
      best = i;
    }
    if (const auto* br = as<ir::Branch>(ins)) {
      KnownState taken = refine(state, br->cond, true, known.names());
      KnownState fall = refine(state, br->cond, false, known.names());
      if (taken.reached == fall.reached) {
        break;
      }
      decided = true;
      if (taken.reached) {
        const long j = labels.find(br->target);
        if (j < 0) {
          break;
        }
        state = std::move(taken);
        i = static_cast<std::size_t>(j);
      } else {
        state = std::move(fall);
        i += 1;
      }
      continue;
    }
    const Effects& e = known.effects_of(i);
    if (!passable(ins, e, known.memory_of(i))) {
      break;
    }
    state = known.step_at(i, state);
    if (!state.reached) {
      break;
    }
    changed |= e.writes;
    i += 1;
  }
  return best;
}

// Returns where the branch `instrs[k]` may send the way it falls
// through, when the walk from the instruction after it decides a test,
// and the labels that end the code the branch falls into include the
// branch's target. A `JMP` after the branch then leaves that code
// unreachable, `unreachable_drop` drops it, and `branch_invert` folds
// the branch and the `JMP` into one branch on the opposite condition.
// In golden/fuzz/calls34.c, the way out of a `&&` that stores 1 was
// sent past the test of the 1 first, and the way that stores 0 fell
// through into its test. No other rewrite of this pass reaches a way
// that falls through.
std::optional<std::size_t> fall_target(Instrs instrs, const LabelMap& labels, const KnownStateAnalysis& known,
                                       std::size_t k) {
  const auto* br = as<ir::Branch>(instrs[k]);
  if (br == nullptr) {
    return std::nullopt;
  }
  std::size_t end = k + 1;
  while (end < instrs.size() && !isa<ir::Label>(instrs[end])) {
    end += 1;
  }
  if (end == k + 1) {
    return std::nullopt;
  }
  bool to_target = false;
  for (; end < instrs.size(); ++end) {
    const auto* label = as<ir::Label>(instrs[end]);
    if (label == nullptr) {
      break;
    }
    to_target |= label->name == br->target;
  }
  if (!to_target) {
    return std::nullopt;
  }
  const KnownState fall = known.after(k);
  if (!fall.reached) {
    return std::nullopt;
  }
  const auto dest = new_target(instrs, labels, known, fall, k + 1);
  if (!dest || (*dest > k && *dest < end)) {
    return std::nullopt;
  }
  return dest;
}

// Returns whether the label nearest before `instrs[k]` lies inside a
// `keep` loop.
bool in_keep_loop(Instrs instrs, std::size_t k) {
  for (std::size_t i = k; i > 0; --i) {
    if (const auto* label = as<ir::Label>(instrs[i - 1])) {
      return keep_loops::anchor_loop(label->name).has_value();
    }
  }
  return false;
}

// Returns whether it changed `fn`.
bool rewrite_function(ir::Function& fn, asdl::Int& counter, const AsmContext& ctx,
                      const SymbolAddrs* zp_slot_symbols) {
  std::vector<ir::Type_instruction>& instrs = fn.instructions;
  std::map<std::size_t, std::string> retarget;
  std::map<std::size_t, std::string> jump_after;
  std::map<std::size_t, std::string> added;
  std::set<std::size_t> always;
  {
    const LabelMap labels(instrs);
    // A direct call leaves the function's own slots alone when the
    // function doesn't take their address, so a loop counter's step
    // after such a call can still decide the branch on the counter.
    const NameSet taken = asm_dead_store::collect_address_taken_names(instrs);
    const std::string prefix = local_slot_prefix(fn.name);
    const KnownStateAnalysis known(
        instrs, KnownStateOptions{.ctx = &ctx,
                                  .alias = MayAliasOptions{.zp_slot_symbols = zp_slot_symbols,
                                                           .local_prefix = prefix,
                                                           .address_taken = &taken}});
    // Returns the name of the label just before `instrs[dest]`, which it
    // adds when there's none.
    const auto label_at = [&](std::size_t dest) {
      if (const auto* existing = dest > 0 ? as<ir::Label>(instrs[dest - 1]) : nullptr) {
        return existing->name;
      }
      auto it = added.find(dest);
      if (it == added.end()) {
        it = added.emplace(dest, ".vthread@" + asdl::int_to_string(counter)).first;
        counter += 1;
      }
      return it->second;
    };
    // Each rewrite gives the code at its new target a way in with other
    // values in the registers and flags dead there, and can make a
    // register live at the branch it changes. Either can undo what the
    // analysis gave another rewrite, so the walk ends at the first one,
    // and `apply_branch_value_thread` analyzes the function again.
    for (std::size_t k = 0;
         k < instrs.size() && retarget.empty() && jump_after.empty() && always.empty(); ++k) {
      const auto* branch = as<ir::Branch>(instrs[k]);
      const auto* jump = as<ir::Jump>(instrs[k]);
      if (branch == nullptr && jump == nullptr) {
        continue;
      }
      const std::string& target = branch ? branch->target : jump->target;
      const long at = labels.find(target);
      if (at < 0) {
        continue;
      }
      // A branch to the instruction after it goes there either way, and
      // `branch_to_next_drop` drops it. A branch that is never taken is
      // sent there below, and the analysis can find the edge reachable
      // once it is, so sending it on again would undo that rewrite.
      if (branch != nullptr && static_cast<std::size_t>(at) > k) {
        bool next = true;
        for (std::size_t j = k + 1; j < static_cast<std::size_t>(at) && next; ++j) {
          next = isa<ir::Label>(instrs[j]);
        }
        if (next) {
          continue;
        }
      }
      const KnownState edge = known.taken(k);
      // A branch that is always taken becomes a `JMP`, which leaves the
      // code it fell into for `unreachable_drop`. Where a label follows
      // the branch, nothing becomes unreachable, and the `JMP` would
      // only add a byte. A `keep` loop keeps its branches, so that its
      // code stays the loop that `keep_loops` finds.
      if (branch != nullptr && edge.reached && known.before(k).reached && !known.after(k).reached &&
          k + 1 < instrs.size() && !isa<ir::Label>(instrs[k + 1]) && !in_keep_loop(instrs, k)) {
        always.insert(k);
        continue;
      }
      if (const auto dest = fall_target(instrs, labels, known, k)) {
        jump_after[k] = label_at(*dest);
        continue;
      }
      // A branch that is never taken goes to the instruction after it,
      // where `branch_to_next_drop` drops it, and the code at its target
      // may then be unreachable.
      const bool never_taken = !edge.reached && branch != nullptr && known.before(k).reached;
      if ((!edge.reached && !never_taken) || (never_taken && k + 1 == instrs.size())) {
        continue;
      }
      std::optional<std::size_t> dest;
      if (!never_taken) {
        dest = new_target(instrs, labels, known, edge, static_cast<std::size_t>(at));
      } else {
        dest = isa<ir::Label>(instrs[k + 1]) ? k + 2 : k + 1;
        const auto anchor = keep_loops::anchor_loop(target);
        const auto* existing = as<ir::Label>(instrs[*dest - 1]);
        if (anchor && (existing == nullptr || keep_loops::anchor_loop(existing->name) != anchor)) {
          continue;
        }
      }
      if (!dest) {
        continue;
      }
      const ir::Label* existing = *dest > 0 ? as<ir::Label>(instrs[*dest - 1]) : nullptr;
      if (existing != nullptr && existing->name == target) {
        continue;
      }
      retarget[k] = label_at(*dest);
    }
  }
  if (retarget.empty() && jump_after.empty() && always.empty()) {
    return false;
  }
  std::vector<ir::Type_instruction> out;
  out.reserve(instrs.size() + added.size() + jump_after.size());
  for (std::size_t k = 0; k < instrs.size(); ++k) {
    if (const auto it = added.find(k); it != added.end()) {
      out.push_back(ir::Label{.name = it->second});
    }
    if (const auto it = retarget.find(k); it != retarget.end()) {
      if (auto* br = as<ir::Branch>(instrs[k])) {
        br->target = it->second;
      } else {
        std::get<ir::Jump>(instrs[k]).target = it->second;
      }
    }
    if (always.contains(k)) {
      out.push_back(ir::Jump{.target = std::get<ir::Branch>(instrs[k]).target});
      continue;
    }
    out.push_back(std::move(instrs[k]));
    if (const auto it = jump_after.find(k); it != jump_after.end()) {
      out.push_back(ir::Jump{.target = it->second});
    }
  }
  instrs = std::move(out);
  return true;
}

}  // namespace

asm_ast::Program apply_branch_value_thread(asm_ast::Program prog, const AsmContext& ctx,
                                           const SymbolAddrs* zp_slot_symbols,
                                           UnchangedFunctions* unchanged) {
  asdl::Int counter = next_label_number(prog, {".vthread@"});
  return rewrite_functions(std::move(prog), ctx, unchanged, [&](ir::Function& fn, const AsmContext& inner) {
    // `new_target` sends a branch only along a path that ends, so the
    // rewrites run out. More rounds than four per instruction would mean
    // that some rewrite undoes another, which is an error in this pass.
    const std::size_t limit = 4 * fn.instructions.size() + 4;
    const asdl::Int first = counter;
    std::size_t rounds = 0;
    while (rewrite_function(fn, counter, inner, zp_slot_symbols)) {
      if (++rounds > limit) {
        throw InternalError("branch_value_thread: the rewrites of '" + fn.name + "' don't end");
      }
    }
    // A later round can retarget every branch to a label that an earlier
    // round added, and the unused label then only splits the code.
    std::set<std::string> added;
    for (asdl::Int n = first; n < counter; ++n) {
      added.insert(".vthread@" + asdl::int_to_string(n));
    }
    std::set<std::string> targets;
    for (const auto& ins : fn.instructions) {
      if (const auto* br = as<ir::Branch>(ins)) {
        targets.insert(br->target);
      } else if (const auto* jump = as<ir::Jump>(ins)) {
        targets.insert(jump->target);
      }
    }
    std::erase_if(fn.instructions, [&](const ir::Type_instruction& ins) {
      const auto* label = as<ir::Label>(ins);
      return label != nullptr && added.contains(label->name) && !targets.contains(label->name);
    });
    return rounds > 0;
  });
}

}  // namespace c6502::passes
