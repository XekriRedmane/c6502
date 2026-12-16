// The asm-level register allocation.
//
// It works on bytes: every node of the interference graph is one byte
// wide, since asm SSA has already split each value of several bytes
// into independent byte-versioned variables, apart from the blocks of
// several bytes that `build_interference` keeps whole. The coloring runs
// a perfect elimination order and a greedy fit on the asm CFG and the
// asm SSA names.
//
// It reuses `Coloring` and `Pool` of passes/optimization, which don't
// depend on the IR. Only the building of the interference graph and the
// derivation of the order differ.
//
// The pool is chosen this way.
//
//   * `lives_across_call` set: callee-saved first, saved by the
//     function's prologue and epilogue around any call it makes.
//   * `lives_across_call` clear: caller-saved first, with no saving and
//     restoring, since only a call this function doesn't make clobbers
//     it.
//
// A spill goes in `Coloring.spilled`, and replace_pseudoregisters gives
// it a Frame slot.
//
// # Coloring to X and Y
//
// Some nodes may be pinned to the 6502's X or Y index register in place
// of a zero-page byte. `hwreg_eligibility::scan_function` computes the
// eligibility beforehand: every definition and use must be an operation
// of the LDX / LDY / STX / STY / INX / DEX / CPX / CPY kind. The pass
// before the coloring then tries X or Y for the eligible nodes with a
// hint (typically a pseudo that feeds the index setup `Mov(P, A);
// Mov(A, X|Y)` before an `IndexedData` access). Last, it offers X and
// then Y to the eligible Phi destinations that `color_graph` collects in
// `loop_values`.
//
// The hard constraints on a node colored to a register:
//
//   * Width 1 and offset 0, a single-byte SSA name.
//   * No call in the live range writes the register. The helpers
//     clobber A, X, and Y, but a routine declared `preserves_x` /
//     `preserves_y` leaves that one alone.
//   * No interference with another node already pinned to the same
//     register.
//   * The register holds no value still to be read right after any of
//     the node's definitions, such as a call's result in X.
//
// X and Y are independent, so a node in X and one in Y may interfere
// freely, and several nodes that don't interfere may share one
// register.
//
// The colors in registers are in `Coloring.hwreg_assignments`, a map
// from name to "X" or "Y" beside the zero-page `assignments` and
// `spilled`, which are unchanged for the other names.
#include "passes/optimization_asm/regalloc.h"

#include <algorithm>
#include <map>
#include <set>
#include <tuple>
#include <utility>
#include <vector>

#include "errors.h"
#include "passes/asm_liveness.h"
#include "passes/optimization_asm/all_operands.h"
#include "passes/optimization_asm/cfg.h"

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;

namespace {

using Position = std::pair<int, std::size_t>;

// Pins candidates to X or Y greedily before the coloring, adding to
// `hwreg_assignments`. Each hinted candidate gets its preferred register
// (X for `hints_x`, Y for `hints_y`), and when an interfering neighbor
// already has that one, the other, before it gives up. Several
// candidates whose live ranges overlap and that share an X hint (typical
// in unrolled loops, where each iteration's index feeds a chain of
// `IndexedData`) can then split between X and Y, saving the setup of
// each.
//
// The order is `hints_x` first, preferring X, then `hints_y`, preferring
// Y, each by priority and then name. A name in both is handled with
// `hints_x`, since X is what tac_to_asm targets.
//
// Each name gets at most one register. Its preference is decided once,
// with one fallback to the other register, and the decision is final:
// nothing is shuffled once assigned, since the assigned name's color
// meets all its constraints by construction.
void try_hwreg_assign(const InterferenceGraph& graph, const HwRegEligibility& eligibility,
                      OrderedMap<std::string, std::string>& hwreg_assignments,
                      const Liveness& liveness,
                      const OrderedMap<std::string, std::string>* rep_map_arg,
                      const NameSet* frame_names, const NameSet& loop_values,
                      bool loop_values_x_only) {
  // The positions of the writes of each register and of the definitions
  // of each pseudo. The interference graph has edges only between
  // pseudos and none with the registers, so a pseudo whose live range
  // crosses an instruction that writes X or Y, with no neighbor in the
  // graph at that position, would otherwise slip through.
  //
  // `rep_map` is the coalescing's result (`CoalesceResult.representative`).
  // The eligibility holds the representatives after coalescing, while
  // the liveness holds the SSA names before it, so each name of a live
  // set is projected through `rep_map` before the comparison.
  //
  // The writes and the reads of X and Y come from asm_effects.h, with
  // each pseudo in the home the IR is written for, a frame slot for a
  // name in `frame_names` and an absolute address for every other name.
  // `changes_live_state` checks how a pin to X or Y changes those
  // effects.
  PseudoHomes homes{.others = kHomeAbsolute};
  if (frame_names != nullptr) {
    for (const std::string& name : *frame_names) {
      homes.named.insert_or_assign(name, kHomeFrame);
    }
  }
  std::map<char, std::vector<Position>> clobber_positions{{'X', {}}, {'Y', {}}};
  // All the positions of each representative's definitions. A
  // representative of a coalesced class may have several (each SSA name
  // had one, and after coalescing they share a name), and each is a
  // legitimate write of the representative into its register after
  // pinning, and no clobber.
  std::map<std::string, std::set<Position>, std::less<>> def_positions_rep;
  static const OrderedMap<std::string, std::string> kNoReps;
  const auto& rep_map = rep_map_arg != nullptr ? *rep_map_arg : kNoReps;

  const auto resolve_rep = [&](const std::string& name) {
    std::string cur = name;
    while (const std::string* next = rep_map.find(cur)) {
      cur = *next;
    }
    return cur;
  };

  for (std::size_t b = 0; b < liveness.cfg.blocks.size(); ++b) {
    const int bid = static_cast<int>(b);
    const auto instrs = liveness.cfg.instructions(bid);
    for (std::size_t idx = 0; idx < instrs.size(); ++idx) {
      const Locs writes = effects(instrs[idx], homes).writes;
      for (const auto [letter, loc] : {std::pair{'X', kLocX}, std::pair{'Y', kLocY}}) {
        if ((writes & loc) != 0) {
          clobber_positions[letter].emplace_back(bid, idx);
        }
      }
      for (const auto* d : liveness::defs_in(instrs[idx])) {
        def_positions_rep[resolve_rep(d->name)].emplace(bid, idx);
      }
    }
  }

  // Returns whether the instruction at (bid, idx) is the second half of
  // the index setup of `name`: a `Mov(Reg(A), Reg(R))` right after a
  // `Mov(Pseudo N, Reg(A))` with rep(N) == name. Once `name` is pinned
  // to R the pair is `Mov(Reg(R), Reg(A)); Mov(Reg(A), Reg(R))`, a
  // transfer of R to itself that `rewrite_redundant_transfers` drops
  // later. So it doesn't clobber R for `name`'s live range, since the
  // value placed in R is `name`'s. Any other `Mov(Reg(A), _)` after the
  // load of `name` writes R some other way, such as the `LDY #0` of a
  // store through a pointer, `Mov(Reg(A), Indirect(0))`.
  const auto is_self_transfer_chain = [&](int bid, std::size_t idx, const std::string& name,
                                          char reg) {
    if (idx == 0) {
      return false;
    }
    const auto instrs = liveness.cfg.instructions(bid);
    const auto* instr = asdl::as<ir::Mov>(instrs[idx]);
    if (instr == nullptr) {
      return false;
    }
    const auto* src = asdl::as<ir::Reg>(instr->src);
    if (src == nullptr || !asdl::isa<ir::A>(src->reg)) {
      return false;
    }
    const auto* to = asdl::as<ir::Reg>(instr->dst);
    if (to == nullptr || !(reg == 'X' ? asdl::isa<ir::X>(to->reg) : asdl::isa<ir::Y>(to->reg))) {
      return false;
    }
    const auto* prev = asdl::as<ir::Mov>(instrs[idx - 1]);
    if (prev == nullptr) {
      return false;
    }
    const auto* p = asdl::as<ir::Pseudo>(prev->src);
    const auto* dst = asdl::as<ir::Reg>(prev->dst);
    if (p == nullptr || dst == nullptr || !asdl::isa<ir::A>(dst->reg) || p->offset != 0) {
      return false;
    }
    return resolve_rep(p->name) == name;
  };

  // `name` is a representative here, since the eligibility is projected.
  // Any of its coalesced definitions is fine, and only an instruction
  // that writes `reg` and isn't one of `name`'s definitions counts as a
  // clobber. The index setup `Mov(Pseudo name, A); Mov(A, Reg(R))`
  // becomes a transfer of R to itself after pinning, so its second `Mov`
  // isn't one either.
  const auto clobbered_in_live_range = [&](const std::string& name, char reg) {
    const auto& positions = clobber_positions[reg];
    if (positions.empty()) {
      return false;
    }
    static const std::set<Position> kNone;
    const auto it = def_positions_rep.find(name);
    const auto& def_pos_set = it == def_positions_rep.end() ? kNone : it->second;
    for (const auto& [bid, idx] : positions) {
      if (def_pos_set.contains(Position{bid, idx})) {
        continue;
      }
      if (is_self_transfer_chain(bid, idx, name, reg)) {
        continue;
      }
      for (const auto& live_name : liveness.live_after(bid, idx)) {
        if (resolve_rep(live_name) == name) {
          return true;
        }
      }
    }
    return false;
  };

  // Returns whether the register `reg` holds a value that is still to be
  // read right after a definition of `name`, which the pinning would
  // overwrite. The liveness of pseudos can't show it, since that value
  // is in the register itself, as a call's 2-byte result is in A and X
  // until `Mov(A, lo); Mov(X, hi)` copies it out. With `lo` in X, the
  // first copy would be `TAX` and the second would read `lo`.
  const Instrs all = liveness.cfg.function_instructions;
  const LabelMap labels(all);
  const auto live_at_def = [&](const std::string& name, char reg) {
    const auto it = def_positions_rep.find(name);
    if (it == def_positions_rep.end()) {
      return false;
    }
    for (const auto& [bid, idx] : it->second) {
      const std::size_t at = liveness.cfg.blocks[static_cast<std::size_t>(bid)].begin + idx;
      // A Phi's copies go at the ends of its predecessors, so for a Phi
      // the register has to be dead from the block's entry, the Phi
      // itself, and not only after it.
      const std::size_t from = asdl::isa<ir::Phi>(all[at]) ? at : at + 1;
      if (from >= all.size()) {
        continue;
      }
      if (!(reg == 'X' ? x_dead_at(all, labels, from, homes) : y_dead_at(all, labels, from, homes))) {
        return true;
      }
    }
    return false;
  };

  // The instructions that name each representative, by index in `all`,
  // and the representative of each name.
  std::map<std::string, std::vector<std::size_t>, std::less<>> naming;
  std::map<std::string, std::string, std::less<>> rep_of;
  for (std::size_t i = 0; i < all.size(); ++i) {
    std::set<std::string, std::less<>> reps;
    for (const auto* op : optimizer::all_operands_in(all[i])) {
      if (const auto* p = asdl::as<ir::Pseudo>(*op)) {
        reps.insert(rep_of.try_emplace(p->name, resolve_rep(p->name)).first->second);
      }
    }
    for (const std::string& rep : reps) {
      naming[rep].push_back(i);
    }
  }

  // Returns whether putting `name` in `reg` makes an instruction that
  // names it read a register or flag other than `reg` that it didn't read
  // before the pin, or changes whether it writes one. A changed write of
  // the other index register or of V always counts, and a changed write
  // of A, N and Z, or C counts only where that location is live after the
  // instruction. The passes before the allocation read the effects of the
  // pseudos in memory, and the code of an instruction with a pseudo in a
  // register can write less, as `LDX #5` doesn't write the A that
  // `LDA #5; STA p` does, or more, as `Mov(Reg(X), p)` with `p` in Y is
  // `TXA; TAY`, which writes the A that `STX p` keeps. The names already
  // pinned keep their registers with and without the pin, and the walks
  // that find what's live read the code with the pin made. An
  // instruction that the emitter takes only with a pseudo in a register
  // is left out, since its effects in memory are taken as everything.
  //
  // N and Z keep the same value with and without the pin where both
  // codes leave them reflecting a register that neither code writes, as
  // they reflect A after the `ADC` of `ADC #0; STA p` and of `ADC #0;
  // TAX`. What they reflect before the instruction is taken from the
  // instruction before it, when every coloring of that one sets them.
  const auto nz_after = [](const EffectsBeforeAllocation& e, Locs before) -> Locs {
    if ((e.kills & kLocNZ) == kLocNZ) {
      return e.nz;
    }
    return (e.writes & kLocNZ) == 0 ? static_cast<Locs>(before & ~e.writes) : Locs{0};
  };
  const auto changes_live_state = [&](const std::string& name, char reg) {
    const auto it = naming.find(name);
    if (it == naming.end()) {
      return false;
    }
    const Locs own = reg == 'X' ? kLocX : kLocY;
    PseudoHomes before = homes;
    PseudoHomes after = homes;
    for (const auto& [n, rep] : rep_of) {
      if (const std::string* letter = hwreg_assignments.find(rep)) {
        const Homes h = *letter == "X" ? kHomeX : kHomeY;
        before.named.insert_or_assign(n, h);
        after.named.insert_or_assign(n, h);
      } else if (rep == name) {
        after.named.insert_or_assign(n, reg == 'X' ? kHomeX : kHomeY);
      }
    }
    for (const std::size_t i : it->second) {
      const EffectsBeforeAllocation was = effects(all[i], before);
      if (was.reads == kLocAll) {
        continue;
      }
      const EffectsBeforeAllocation is = effects(all[i], after);
      const Locs reads = is.reads & ~was.reads & ~own;
      Locs writes = (is.writes ^ was.writes) & ~own;
      if ((writes & kLocNZ) != 0 && i > 0) {
        const EffectsBeforeAllocation prev_was = effects(all[i - 1], before);
        const EffectsBeforeAllocation prev_is = effects(all[i - 1], after);
        const Locs nz = nz_after(prev_was, 0) & nz_after(prev_is, 0);
        if ((nz_after(was, nz) & nz_after(is, nz) & ~(was.writes | is.writes)) != 0) {
          writes &= static_cast<Locs>(~kLocNZ);
        }
      }
      if (reads != 0 || (writes & (kLocX | kLocY | kLocV)) != 0) {
        return true;
      }
      if (((writes & kLocA) != 0 && !a_dead_at(all, labels, i + 1, after)) ||
          ((writes & kLocNZ) != 0 && !flags_dead_at(all, labels, i + 1, after)) ||
          ((writes & kLocC) != 0 && !c_dead_at(all, labels, i + 1, after))) {
        return true;
      }
    }
    return false;
  };

  const auto can_pin = [&](const std::string& name, char reg) {
    // The eligibility is per register: a name may go in X only when
    // it's in `eligible_x`, and in Y only when it's in `eligible_y`.
    // Most names are in both (the symmetric peer shapes), and the
    // asymmetric `IndexedData` peer is why the test is per register.
    if (reg == 'X' && !eligibility.eligible_x.contains(name)) {
      return false;
    }
    if (reg == 'Y' && !eligibility.eligible_y.contains(name)) {
      return false;
    }
    const auto node = graph.nodes.find(name);
    if (node == graph.nodes.end()) {
      return false;
    }
    if (node->second.width != 1) {
      return false;
    }
    if (hwreg_assignments.contains(name)) {
      return false;
    }
    const std::string letter(1, reg);
    for (const auto& nbr : graph.neighbors(name)) {
      const std::string* other = hwreg_assignments.find(nbr);
      if (other != nullptr && *other == letter) {
        return false;
      }
    }
    if (clobbered_in_live_range(name, reg) || live_at_def(name, reg) ||
        changes_live_state(name, reg)) {
      return false;
    }
    return true;
  };

  const auto try_pin_with_fallback = [&](const std::string& name, char preferred) {
    const char other = preferred == 'X' ? 'Y' : 'X';
    if (can_pin(name, preferred)) {
      hwreg_assignments.insert_or_assign(name, std::string(1, preferred));
      return;
    }
    if (can_pin(name, other)) {
      hwreg_assignments.insert_or_assign(name, std::string(1, other));
    }
  };

  // The priority is the use count, highest first, and then the name, for
  // determinism. The name with the most uses gets a register first, since
  // pinning a name used often removes many setup chains, and one used
  // rarely, few. The usual example is a column's induction variable used
  // as the index of a whole run of indexed stores, with many references
  // and much to save when pinned.
  const auto priority = [&](const std::string& name) {
    const asdl::Int* n = eligibility.use_count.find(name);
    return std::make_pair(-(n != nullptr ? *n : asdl::Int(0)), name);
  };
  const auto by_priority = [&](const NameSet& names) {
    std::vector<std::string> out(names.begin(), names.end());
    std::stable_sort(out.begin(), out.end(), [&](const std::string& a, const std::string& b) {
      return priority(a) < priority(b);
    });
    return out;
  };

  // The required pinnings, from a `register` local, which is always Y.
  // They are hard: when the requested register can't be had, the compile
  // fails, since falling back to a zero-page slot would break the user's
  // contract. They are handled before the hints, so they claim their
  // registers before any hinted candidate competes. (A `register`
  // parameter takes the soft path of the hints.)
  //
  // `register_pins`, their source upstream, maps the base names of the
  // c99 IR, and `ssa_base` matches every SSA version of them. Some
  // derived names, notably the spelling of a parameter's arrival that
  // ssa_construction pushes as the initial value of a promoted
  // parameter, never become a byte variable of their own in the graph
  // and only appear as values on the renaming stack. Names absent from
  // the graph are skipped, since there's no node to pin, and the SSA
  // versions of the same base that are pinned, which are what reach the
  // body, still get the register.
  const auto required = [&](const NameSet& names, char reg) {
    for (const auto& name : names) {
      if (hwreg_assignments.contains(name) || !graph.nodes.contains(name)) {
        continue;
      }
      if (!can_pin(name, reg)) {
        const std::string r(1, reg);
        throw CompileError("RegallocError",
                           "can't pin `" + name + "` to " + r +
                               " \xE2\x80\x94 the `register` declaration conflicts with the "
                               "IR's use of " +
                               r +
                               " for this value (operand shape, call-clobber, or "
                               "interference with another required-" +
                               r + " value)");
      }
      hwreg_assignments.insert_or_assign(name, std::string(1, reg));
    }
  };
  required(eligibility.required_x, 'X');
  required(eligibility.required_y, 'Y');

  // `hints_x` prefer X and fall back to Y. The names pinned already are
  // skipped, and `can_pin`'s test per register lets the fallback fire
  // only when the name is eligible for the other register.
  for (const auto& name : by_priority(eligibility.hints_x)) {
    if (hwreg_assignments.contains(name)) {
      continue;
    }
    if (!eligibility.eligible_x.contains(name) && !eligibility.eligible_y.contains(name)) {
      continue;
    }
    try_pin_with_fallback(name, 'X');
  }
  // `hints_y` prefer Y and fall back to X, skipping names assigned
  // already (such as one in both hint sets that got X).
  for (const auto& name : by_priority(eligibility.hints_y)) {
    if (hwreg_assignments.contains(name)) {
      continue;
    }
    if (!eligibility.eligible_x.contains(name) && !eligibility.eligible_y.contains(name)) {
      continue;
    }
    try_pin_with_fallback(name, 'Y');
  }

  // The upper bytes of adds and subtracts of a byte come last, so they
  // only get a register no index wanted (see "Carry hint" in
  // hwreg_eligibility.cpp). The value before the add and the one after
  // share a register or get none: with only one in X, the other would be
  // copied into or out of X and the rewrite would save nothing.
  std::set<std::pair<std::string, std::string>> pair_set;
  for (const auto& pq : eligibility.carry_pairs) {
    if (eligibility.hints_carry.contains(pq.first) && eligibility.hints_carry.contains(pq.second)) {
      pair_set.insert(pq);
    }
  }
  std::vector<std::pair<std::string, std::string>> pairs(pair_set.begin(), pair_set.end());
  std::stable_sort(pairs.begin(), pairs.end(), [&](const auto& a, const auto& b) {
    return std::make_pair(priority(a.first), priority(a.second)) <
           std::make_pair(priority(b.first), priority(b.second));
  });
  for (const auto& [p, q] : pairs) {
    if (hwreg_assignments.contains(p) || hwreg_assignments.contains(q)) {
      continue;
    }
    for (const char reg : {'X', 'Y'}) {
      if (!can_pin(p, reg)) {
        continue;
      }
      hwreg_assignments.insert_or_assign(p, std::string(1, reg));
      if (p == q || can_pin(q, reg)) {
        hwreg_assignments.insert_or_assign(q, std::string(1, reg));
        break;
      }
      hwreg_assignments.erase(p);
    }
  }

  // Last, the Phi destinations that `color_graph` collects in
  // `loop_values` and that no earlier round pinned, such as an outer
  // loop's counter that indexes nothing, go in X or else Y. Each use the
  // eligibility allows is as short or shorter in a register. `LDX #k`
  // replaces `LDA #k; STA M`, `TXA` replaces `LDA M`, `CPX` replaces
  // `LDA M; CMP`, and `INX` replaces `INC M`. A peephole that fused a
  // use with its neighbors no longer applies, though, and `LDA M; LSR;
  // STA M` becomes `TXA; LSR; TAX` in place of `LSR M`.
  //
  // In a function with an address-taken local they go in X only. Such a
  // local takes a frame slot when its pool has no room for it, which
  // isn't known until after the coloring, and each access to the slot
  // loads Y, so `compute_address_taken_assignments` throws on a coloring
  // that keeps a value in Y there (`stmts` seed 94138).
  for (const auto& name : by_priority(loop_values)) {
    if (hwreg_assignments.contains(name)) {
      continue;
    }
    if (loop_values_x_only) {
      if (can_pin(name, 'X')) {
        hwreg_assignments.insert_or_assign(name, "X");
      }
    } else {
      try_pin_with_fallback(name, 'X');
    }
  }
}

// Returns an elimination order of `graph`'s nodes: a preorder walk of
// the dominator tree that lists each definition, reversed.
std::vector<std::string> perfect_elimination_order(const ir::Function& fn,
                                                   const InterferenceGraph& graph) {
  const Cfg cfg = build_cfg(fn);
  const auto children = dominator_tree_children(immediate_dominators(cfg));

  std::vector<std::string> build;
  NameSet seen;
  const auto emit = [&](const std::string& name) {
    if (seen.contains(name) || !graph.nodes.contains(name)) {
      return;
    }
    seen.insert(name);
    build.push_back(name);
  };

  std::vector<int> stack{kEntryId};
  while (!stack.empty()) {
    const int bid = stack.back();
    stack.pop_back();
    const auto instrs = cfg.instructions(bid);
    // The Phi destinations first, since they are defined in parallel at
    // the block's entry.
    for (const auto& instr : instrs) {
      if (const auto* phi = asdl::as<ir::Phi>(instr)) {
        if (const auto* d = asdl::as<ir::Pseudo>(phi->dst)) {
          emit(d->name);
        }
      }
    }
    // Then the other definitions in source order.
    for (const auto& instr : instrs) {
      if (asdl::isa<ir::Phi>(instr)) {
        continue;
      }
      for (const auto* d : liveness::defs_in(instr)) {
        emit(d->name);
      }
    }
    if (static_cast<std::size_t>(bid) < children.size()) {
      const auto& kids = children[static_cast<std::size_t>(bid)];
      for (auto it = kids.rbegin(); it != kids.rend(); ++it) {
        stack.push_back(*it);
      }
    }
  }

  // The nodes without a definition go last, in name order.
  for (const auto& [name, node] : graph.nodes) {
    if (!seen.contains(name)) {
      build.push_back(name);
    }
  }
  std::reverse(build.begin(), build.end());
  return build;
}

// Colors the nodes of `graph` that `out.hwreg_assignments` doesn't hold
// onto zero-page bytes in the order `peo`, adding them to
// `out.assignments`, or to `out.spilled` when none fits.
void color_bytes(const InterferenceGraph& graph, const std::vector<std::string>& peo,
                 const Pool& pool, const std::set<asdl::Int>* blocked_addrs,
                 const std::optional<Range>& allowed_range, Coloring& out) {
  for (const auto& name : peo) {
    if (out.hwreg_assignments.contains(name)) {
      continue;
    }
    const auto& node = graph.nodes.at(name);
    auto blocked = register_allocation::blocked_bytes(name, graph, out.assignments);
    if (blocked_addrs != nullptr) {
      blocked.insert(blocked_addrs->begin(), blocked_addrs->end());
    }
    std::optional<asdl::Int> base;
    if (allowed_range) {
      base = register_allocation::find_fit(*allowed_range, node.width, blocked);
    } else if (node.lives_across_call) {
      base = register_allocation::find_fit(pool.callee_saved(), node.width, blocked);
    } else {
      base = register_allocation::find_fit(pool.caller_saved(), node.width, blocked);
      if (!base) {
        base = register_allocation::find_fit(pool.callee_saved(), node.width, blocked);
      }
    }
    if (!base) {
      out.spilled.insert(name);
    } else {
      out.assignments.insert_or_assign(name, *base);
    }
  }
}

// Returns the names of `fn`'s pseudos that are in `reps` or that
// `rep_map` maps into `reps` through any number of steps.
NameSet names_resolving_to(const ir::Function& fn, const NameSet& reps,
                           const OrderedMap<std::string, std::string>* rep_map) {
  NameSet out;
  for (const auto& instr : fn.instructions) {
    for (const auto* op : optimizer::all_operands_in(instr)) {
      const auto* p = asdl::as<ir::Pseudo>(*op);
      if (p == nullptr) {
        continue;
      }
      std::string cur = p->name;
      while (rep_map != nullptr) {
        const std::string* next = rep_map->find(cur);
        if (next == nullptr) {
          break;
        }
        cur = *next;
      }
      if (reps.contains(cur)) {
        out.insert(p->name);
      }
    }
  }
  return out;
}

}  // namespace

Coloring color_graph(const ir::Function& fn, const InterferenceGraph& graph,
                     const std::optional<Pool>& pool_arg, const std::set<asdl::Int>* blocked_addrs,
                     const HwRegPinning* pinning, const std::optional<Range>& allowed_range,
                     const OrderedMap<std::string, std::string>* rep_map,
                     const NameSet* frame_names) {
  const Pool pool = pool_arg.value_or(Pool{});
  const auto peo = perfect_elimination_order(fn, graph);
  // A spilled node gets a frame slot too, which isn't known until the
  // bytes are colored, after the pinning. When a coloring spills while it
  // keeps a value in Y, the pinning and the coloring run again with the
  // names of the spilled nodes, and of every name coalesced into one,
  // added to the frame names, until a run spills nothing new.
  NameSet in_frame;
  if (frame_names != nullptr) {
    in_frame = *frame_names;
  }
  // The nodes of the Phis' destinations that `try_hwreg_assign` offers X
  // and Y last. A Phi at a loop header (a block with a predecessor it
  // dominates) holds a value the loop carries round, and any other Phi
  // joins values after a branch. Some are left out because they do
  // better in A. Away from a loop header, a join of constants is a bool
  // made from a compare, and in a register it keeps the jump threading
  // after the coloring from branching on the compare itself. The values
  // only loaded into A and stored from A are left out away from a loop
  // header (`stays_in_a`), and at one when A carries them into arithmetic
  // (`stays_in_loop_a`). The value a switch dispatches on (`dispatched`)
  // is left out everywhere.
  const auto resolve = [&](const std::string& name) {
    std::string cur = name;
    while (rep_map != nullptr) {
      const std::string* next = rep_map->find(cur);
      if (next == nullptr) {
        break;
      }
      cur = *next;
    }
    return cur;
  };
  const auto all_imm_args = [](const ir::Phi& phi) {
    for (const auto& a : phi.args) {
      if (!asdl::isa<ir::Imm>(std::get<ir::AsmPhiArg>(a).source)) {
        return false;
      }
    }
    return true;
  };
  // The nodes that are only loaded into A and stored from A. Joined after
  // an `if`, such a value is computed in A on each arm and used in A after
  // the join, where the peepholes keep it in A and drop its byte, and in
  // X or Y each arm would end in `TAX` and the join start with `TXA`. A
  // loop's value of that kind is left out when A carries it into
  // arithmetic with a memory operand (`stays_in_loop_a`), as the low byte
  // of `s` in `while (s >= k) s -= k;` is `SBC k` alone, and kept
  // otherwise, since a counter's `+ 1` and its compare with a constant
  // are `INX` and `CPX #n` in X.
  NameSet stays_in_loop_a;
  NameSet stays_in_a;
  {
    NameSet other;
    NameSet into_alu;
    const auto& instrs = fn.instructions;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      const auto& instr = instrs[i];
      const auto* mov = asdl::as<ir::Mov>(instr);
      for (const auto* op : optimizer::all_operands_in(instr)) {
        const auto* p = asdl::as<ir::Pseudo>(*op);
        if (p == nullptr) {
          continue;
        }
        const ir::Type_operand* peer =
            mov == nullptr ? nullptr : (op == &mov->src ? &mov->dst : &mov->src);
        const auto* r = peer != nullptr ? asdl::as<ir::Reg>(*peer) : nullptr;
        if (r == nullptr || !asdl::isa<ir::A>(r->reg)) {
          if (!asdl::isa<ir::Phi>(instr)) {
            other.insert(resolve(p->name));
          }
          continue;
        }
        stays_in_a.insert(resolve(p->name));
        if (op != &mov->src) {
          continue;
        }
        std::size_t k = i + 1;
        while (k < instrs.size() && asdl::isa<ir::SetCarry, ir::ClearCarry>(instrs[k])) {
          ++k;
        }
        if (k < instrs.size()) {
          const ir::Type_operand* alu_src = nullptr;
          if (const auto* a = asdl::as<ir::Add>(instrs[k])) {
            alu_src = &a->src;
          } else if (const auto* s = asdl::as<ir::Sub>(instrs[k])) {
            alu_src = &s->src;
          } else if (const auto* a = asdl::as<ir::And>(instrs[k])) {
            alu_src = &a->src;
          } else if (const auto* o = asdl::as<ir::Or>(instrs[k])) {
            alu_src = &o->src;
          }
          if (alu_src != nullptr && !asdl::isa<ir::Imm>(*alu_src)) {
            into_alu.insert(resolve(p->name));
          }
        }
      }
    }
    std::erase_if(stays_in_a, [&](const std::string& n) { return other.contains(n); });
    stays_in_loop_a = stays_in_a;
    std::erase_if(stays_in_loop_a, [&](const std::string& n) { return !into_alu.contains(n); });
  }
  // The nodes compared with three or more constants, the value a switch
  // dispatches on. In X its compares are `CPX`, and `apply_jump_tables`
  // matches only compares of A, so a switch that would have had a table
  // keeps its chain of compares. With the switch of `run_chain` in X,
  // examples/ali_baba/turn.c grew by 362 bytes.
  NameSet dispatched;
  {
    std::map<std::string, int, std::less<>> compares;
    const auto& instrs = fn.instructions;
    for (std::size_t i = 0; i < instrs.size(); ++i) {
      const auto* cmp = asdl::as<ir::Compare>(instrs[i]);
      if (cmp == nullptr || !asdl::isa<ir::Imm>(cmp->right)) {
        continue;
      }
      // `Compare(P, #k)`, or `Mov(P, A); Compare(A, #k)`.
      const auto* p = asdl::as<ir::Pseudo>(cmp->left);
      const auto* r = asdl::as<ir::Reg>(cmp->left);
      if (r != nullptr && asdl::isa<ir::A>(r->reg) && i > 0) {
        if (const auto* mov = asdl::as<ir::Mov>(instrs[i - 1])) {
          const auto* d = asdl::as<ir::Reg>(mov->dst);
          if (d != nullptr && asdl::isa<ir::A>(d->reg)) {
            p = asdl::as<ir::Pseudo>(mov->src);
          }
        }
      }
      if (p != nullptr && ++compares[resolve(p->name)] == 3) {
        dispatched.insert(resolve(p->name));
      }
    }
  }
  NameSet loop_values;
  const Cfg cfg = build_cfg(fn);
  const Dominators doms = immediate_dominators(cfg);
  const auto dominates = [&](int h, int b) {
    while (b >= 0) {
      if (b == h) {
        return true;
      }
      const int up = doms.idom[static_cast<std::size_t>(b)];
      if (up == b) {
        return false;
      }
      b = up;
    }
    return false;
  };
  for (const auto& block : cfg.blocks) {
    bool header = false;
    for (const int p : block.predecessors) {
      header = header || dominates(block.id, p);
    }
    for (const auto& instr : cfg.instructions(block.id)) {
      const auto* phi = asdl::as<ir::Phi>(instr);
      const auto* dst = phi != nullptr ? asdl::as<ir::Pseudo>(phi->dst) : nullptr;
      if (dst == nullptr) {
        continue;
      }
      const std::string rep = resolve(dst->name);
      if (dispatched.contains(rep) || (header && stays_in_loop_a.contains(rep)) ||
          (!header && (stays_in_a.contains(rep) || all_imm_args(*phi)))) {
        continue;
      }
      loop_values.insert(rep);
    }
  }
  bool address_taken = false;
  for (const auto& instr : fn.instructions) {
    const auto* la = asdl::as<ir::LoadAddress>(instr);
    address_taken = address_taken || (la != nullptr && asdl::isa<ir::Pseudo>(la->src));
  }
  while (true) {
    Coloring out{.pool = pool};
    if (pinning != nullptr) {
      try_hwreg_assign(graph, pinning->eligibility, out.hwreg_assignments, pinning->liveness,
                       rep_map, &in_frame, loop_values, address_taken);
    }
    color_bytes(graph, peo, pool, blocked_addrs, allowed_range, out);
    bool y_used = false;
    for (const auto& [name, letter] : out.hwreg_assignments) {
      y_used = y_used || letter == "Y";
    }
    if (out.spilled.empty() || !y_used) {
      return out;
    }
    bool grew = false;
    for (const auto& name : names_resolving_to(fn, out.spilled, rep_map)) {
      grew = in_frame.insert(name).second || grew;
    }
    if (!grew) {
      return out;
    }
  }
}

}  // namespace c6502::passes
