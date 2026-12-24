// The asm back end after prologue synthesis.
//
// Under `-O`, `optimized_region` runs the passes below on the program
// that `synthesize_prologue` returns, from `apply_licm` through
// `apply_fall_through_order`. Without `-O`, `unoptimized_region` runs the
// peephole fixed point, `apply_register_promises`, and the expansion of
// long branches on the program `replace_pseudoregisters` returns.
//
// The stage's driver (src/passes/codegen.cpp) runs the region and
// enters the functions that `apply_shared_tails` and
// `apply_outline_runs` make, and the stubs of `apply_string_stubs`, in
// the symbol table.
#include "passes/optimized_asm.h"

#include <algorithm>
#include <utility>
#include <vector>

#include "pass_order.h"
#include "passes/asm_dump.h"
#include "passes/asm_licm.h"
#include "passes/bcd_in_place.h"
#include "passes/call_writes.h"
#include "passes/branch_known_a.h"
#include "passes/carry_known.h"
#include "passes/cmp_through_tmp_fold.h"
#include "passes/copy_through_index.h"
#include "passes/counter_to_index_reg.h"
#include "passes/dual_index_promotion.h"
#include "passes/eor_cancel.h"
#include "passes/indirect_jump.h"
#include "passes/inline_args.h"
#include "passes/inline_string.h"
#include "passes/ir_check.h"
#include "passes/join_sink.h"
#include "passes/jump_table.h"
#include "passes/long_branches.h"
#include "passes/loop_counter_to_x.h"
#include "passes/loop_invariant_a.h"
#include "passes/nz_return.h"
#include "passes/outline_runs.h"
#include "passes/park_slot.h"
#include "passes/peephole_fixedpoint.h"
#include "passes/promote_loop_carried_to_a.h"
#include "passes/reach_layout.h"
#include "passes/redundant_compare.h"
#include "passes/register_promises.h"
#include "passes/reroll_copies.h"
#include "passes/ret_slot_coalescing.h"
#include "passes/rotate_loop_test.h"
#include "passes/select_constant.h"
#include "passes/short_jumps.h"
#include "passes/store_index_load.h"
#include "passes/string_stubs.h"
#include "passes/tail_call.h"
#include "passes/walking_y.h"
#include "passes/x_save_slot_load.h"

namespace c6502::passes {

RegionResult optimized_region(asm_ast::Program prog, const AsmContext& ctx,
                              const RegionArgs& args) {
  SymbolAddrs pointer_symbols = args.slot_symbols;
  for (const auto& [name, addr] : args.zp_addrs) {
    pointer_symbols[name] = addr;
  }
  const std::vector<SweepPass> sweep =
      peephole_sweep(ctx, &args.slot_symbols, &args.zp_addrs, args.noreturn);
  // The call summaries before and after each run of the sweeps, narrowed
  // to what all of them held, against which `check_call_writes` checks
  // the final code.
  CallWrites summaries_read;
  const auto run_sweep = [&](asm_ast::Program p) {
    narrow_promises(summaries_read, call_writes(p, args.noreturn));
    p = run_to_fixed_point(std::move(p), sweep);
    narrow_promises(summaries_read, call_writes(p, args.noreturn));
    return p;
  };
  RegionResult out;
  const pass_order::Run pass_run("optimized_asm");
  asm_dump::section("optimized_region", prog);
  pass_order::ran("licm");
  prog = apply_licm(std::move(prog), ctx, &pointer_symbols, &args.slot_symbols);
  asm_dump::after("licm", prog);
  prog = run_sweep(std::move(prog));
  pass_order::ran("promote_loop_carried_to_a");
  prog = apply_promote_loop_carried_to_a(std::move(prog));
  asm_dump::after("promote_loop_carried_to_a", prog);
  pass_order::ran("loop_counter_to_x");
  prog = apply_loop_counter_to_x(std::move(prog), &pointer_symbols);
  asm_dump::after("loop_counter_to_x", prog);
  pass_order::ran("counter_to_index_reg");
  prog = apply_counter_to_index_reg(std::move(prog), &pointer_symbols);
  asm_dump::after("counter_to_index_reg", prog);
  pass_order::ran("x_save_slot_load");
  prog = apply_x_save_slot_load(std::move(prog), ctx, &args.slot_symbols);
  asm_dump::after("x_save_slot_load", prog);
  prog = run_sweep(std::move(prog));
  pass_order::ran("dual_index_promotion");
  prog = apply_dual_index_promotion(std::move(prog));
  asm_dump::after("dual_index_promotion", prog);
  prog = run_sweep(std::move(prog));
  pass_order::ran("carry_known");
  prog = apply_carry_known(std::move(prog));
  asm_dump::after("carry_known", prog);
  pass_order::ran("slot_coalescing");
  auto [coalesced, written] =
      apply_slot_coalescing(std::move(prog), args.abi, args.shares, args.slot_symbols,
                            &summaries_read, &args.kept_params);
  prog = std::move(coalesced);
  asm_dump::after("slot_coalescing", prog);
  out.coalesced_params = std::move(written);
  pass_order::ran("ret_slot_coalescing");
  prog = apply_ret_slot_coalescing(std::move(prog), args.slot_symbols, args.zp_addrs,
                                   args.ret_eligible);
  asm_dump::after("ret_slot_coalescing", prog);
  pass_order::ran("loop_invariant_a");
  prog = apply_loop_invariant_a(std::move(prog), ctx, &args.slot_symbols);
  asm_dump::after("loop_invariant_a", prog);
  pass_order::ran("rotate_loop_test");
  prog = apply_rotate_loop_test(std::move(prog), ctx);
  asm_dump::after("rotate_loop_test", prog);
  prog = run_sweep(std::move(prog));
  // The sweeps reduce the byte of a 16-bit operation that an operand
  // leaves unchanged, such as the low byte of `p ^ 0x2000`, to a copy,
  // and the rotation takes the loops' tests out of their headers, so
  // licm finds copies here that its first run didn't see.
  pass_order::ran("licm");
  prog = apply_licm(std::move(prog), ctx, &pointer_symbols, &args.slot_symbols);
  asm_dump::after("licm", prog);
  pass_order::ran("counter_to_index_reg");
  prog = apply_counter_to_index_reg(std::move(prog), &pointer_symbols);
  asm_dump::after("counter_to_index_reg", prog);
  // walking_y runs after the passes that give Y to a loop counter, since
  // a counter in Y saves more than a walking pointer does.
  pass_order::ran("walking_y");
  prog = apply_walking_y(std::move(prog), &pointer_symbols);
  asm_dump::after("walking_y", prog);
  prog = run_sweep(std::move(prog));
  pass_order::ran("carry_known");
  prog = apply_carry_known(std::move(prog));
  asm_dump::after("carry_known", prog);
  pass_order::ran("store_index_load");
  prog = apply_store_index_load(std::move(prog));
  asm_dump::after("store_index_load", prog);
  // The rerolling runs after the last sweep, since the sweep's passes
  // track the byte each copy moves, and a loop's indexed accesses don't
  // name the bytes.
  pass_order::ran("reroll_copies");
  prog = apply_reroll_copies(std::move(prog), ctx, &args.slot_symbols);
  asm_dump::after("reroll_copies", prog);
  const NameSet nz = ctx.nz_returns != nullptr ? *ctx.nz_returns : NameSet{};
  NameSet keeps;
  NameSet keeps_x;
  NameSet keeps_y;
  if (ctx.promises != nullptr) {
    for (const auto& [name, regs] : *ctx.promises) {
      keeps.insert(name);
      if (regs.contains("X")) {
        keeps_x.insert(name);
      }
      if (regs.contains("Y")) {
        keeps_y.insert(name);
      }
    }
  }
  pass_order::ran("jump_tables");
  prog = apply_jump_tables(std::move(prog), nz, keeps);
  asm_dump::after("jump_tables", prog);
  pass_order::ran("copy_through_index");
  prog = apply_copy_through_index(std::move(prog), ctx, &args.slot_symbols);
  asm_dump::after("copy_through_index", prog);
  // copy_through_index moves the copies that went through A to X or Y,
  // which can leave nothing that touches A between the `EOR #1` of a
  // borrow and the `EOR #1` of its `!`.
  pass_order::ran("eor_cancel");
  prog = apply_eor_cancel(std::move(prog));
  asm_dump::after("eor_cancel", prog);
  // bcd_in_place puts the first `IndexedData` operands in a
  // `DecimalArith`, so it runs after the passes that rewrite operands,
  // and before jump_table_returns, since it reads the slots' liveness.
  pass_order::ran("bcd_in_place");
  prog = apply_bcd_in_place(std::move(prog), ctx, args.slot_symbols);
  asm_dump::after("bcd_in_place", prog);
  // jump_table_returns runs after the last passes that read liveness,
  // park_slot and register_promises.
  pass_order::ran("park_slot");
  prog = apply_park_slot(std::move(prog), ctx, args.slot_symbols);
  asm_dump::after("park_slot", prog);
  // register_promises also runs before jump_table_returns because a
  // case's `RTS` would look like an exit, and before nz_returns, which
  // sets N and Z after the register comes back.
  pass_order::ran("register_promises");
  NameSet inline_string_fns;
  for (const auto& [name, layout] : args.abi) {
    if (layout && std::any_of(layout->param_registers.begin(), layout->param_registers.end(),
                              [](const auto& r) { return inline_string::is_register(r); })) {
      inline_string_fns.insert(name);
    }
  }
  // The saves go in on these counts of which functions write X and Y,
  // so late_select_constant keeps to them.
  NameSet no_x;
  NameSet no_y;
  {
    const NameSet writes_x = register_writers(prog, ctx, "X", /*optimized=*/true, args.noreturn);
    const NameSet writes_y = register_writers(prog, ctx, "Y", /*optimized=*/true, args.noreturn);
    for (const auto& tl : prog.top_level) {
      if (const auto* fn = std::get_if<asm_ast::Function>(&tl)) {
        if (!writes_x.contains(fn->name)) {
          no_x.insert(fn->name);
        }
        if (!writes_y.contains(fn->name)) {
          no_y.insert(fn->name);
        }
      }
    }
  }
  prog = apply_register_promises(std::move(prog), ctx, /*optimized=*/true, args.noreturn,
                                 inline_string_fns);
  asm_dump::after("register_promises", prog);
  // The fold of volatile loads runs after the last pass that may drop or
  // repeat the instruction it makes, and before jump_table_returns, since
  // it reads the slots' liveness.
  pass_order::ran("late_volatile_fold");
  prog = apply_late_volatile_fold(std::move(prog), ctx, &args.slot_symbols);
  asm_dump::after("late_volatile_fold", prog);
  pass_order::ran("jump_table_returns");
  prog = apply_jump_table_returns(std::move(prog), nz, keeps);
  asm_dump::after("jump_table_returns", prog);
  pass_order::ran("nz_returns");
  prog = apply_nz_returns(std::move(prog), nz, args.noreturn, keeps_x, keeps_y);
  asm_dump::after("nz_returns", prog);
  prog = apply_tests_after_nz_calls(std::move(prog), ctx);
  asm_dump::after("tests_after_nz_calls", prog);
  // The constant value arguments move after the JSR before the stubs
  // are made, so that calls with the same bytes share a stub.
  pass_order::ran("inline_values");
  inline_args::Entries entries;
  prog = inline_args::apply_inline_values(std::move(prog), args.inline_callees, &entries);
  asm_dump::after("inline_values", prog);
  pass_order::ran("string_stubs");
  std::vector<StringStub> stubs;
  prog = apply_string_stubs(std::move(prog), args.sections, args.noreturn, &stubs);
  asm_dump::after("string_stubs", prog);
  // A stub returns what its callee returns, so it promises N and Z when
  // the callee does, and is noreturn when the callee is.
  NameSet promised = nz;
  NameSet noreturn = args.noreturn;
  for (const StringStub& s : stubs) {
    if (nz.contains(s.callee)) {
      promised.insert(s.name);
    }
    if (args.noreturn.contains(s.callee)) {
      noreturn.insert(s.name);
    }
    out.new_functions.push_back(NewFunction{.name = s.name, .owner = s.owner, .merge = true});
  }
  pass_order::ran("join_sink");
  prog = apply_join_sink(std::move(prog));
  asm_dump::after("join_sink", prog);
  // join_sink moves each arm's store to the join, which leaves the arm a
  // constant load and a JMP. branch_known_a can turn such a load into a
  // transfer, and short_jumps turns the JMP into a branch, so the late
  // select_constant runs after join_sink and before those two.
  pass_order::ran("late_select_constant");
  prog = apply_late_select_constant(std::move(prog), promised, no_x, no_y);
  asm_dump::after("late_select_constant", prog);
  pass_order::ran("branch_known_a");
  prog = apply_branch_known_a(std::move(prog), promised, noreturn);
  asm_dump::after("branch_known_a", prog);
  pass_order::ran("reach_layout");
  prog = apply_reach_layout(std::move(prog));
  asm_dump::after("reach_layout", prog);
  pass_order::ran("long_branches");
  prog = expand_long_branches(std::move(prog));
  asm_dump::after("expand_long_branches", prog);
  // Before `short_jumps`, whose branches on a flag that earlier code
  // sets fall through on no run, though the check's walk follows them,
  // and before `shared_tails` and `outline_runs`, which move the store
  // of an argument into a helper. The check takes a call to change the
  // bytes it writes and never to store an argument for the caller.
  if (ir_check::enabled()) {
    check_call_args(prog, ctx, args.slot_symbols, noreturn);
  }
  pass_order::ran("short_jumps");
  prog = apply_short_jumps(std::move(prog), promised, noreturn);
  asm_dump::after("short_jumps", prog);
  SectionInfos sections = args.sections;
  const auto place_new_functions = [&] {
    for (const NewFunction& made : out.new_functions) {
      if (const auto it = sections.find(made.owner);
          it != sections.end() && !sections.contains(made.name)) {
        SectionInfo info = it->second;
        sections[made.name] = std::move(info);
      }
    }
  };
  place_new_functions();
  pass_order::ran("indirect_jumps");
  prog = apply_indirect_jumps(std::move(prog), ctx);
  asm_dump::after("indirect_jumps", prog);
  pass_order::ran("shared_tails");
  prog = apply_shared_tails(std::move(prog), &args.zp_names, args.slot_addrs,
                            &out.new_functions, &sections);
  asm_dump::after("shared_tails", prog);
  place_new_functions();
  pass_order::ran("outline_runs");
  prog = apply_outline_runs(std::move(prog), &args.zp_names, args.slot_addrs,
                            &out.new_functions, &sections);
  asm_dump::after("outline_runs", prog);
  check_nz_returns(prog, promised, noreturn);
  check_register_promises(prog, ctx, noreturn);
  check_call_writes(prog, summaries_read);
  check_inline_string_jumps(prog, args.abi);
  // The entries go in after every pass that moves code, so that the
  // `JSR inline_args` of the helper form stays first in its entry.
  pass_order::ran("inline_entries");
  prog = inline_args::apply_inline_entries(std::move(prog), args.inline_callees, entries,
                                           &out.new_functions);
  asm_dump::after("inline_entries", prog);
  place_new_functions();
  // Last, since `check_nz_returns` checks a promised function's final
  // `JMP` against the callee's promise.
  pass_order::ran("fall_through_order");
  NameSet merged;
  for (const NewFunction& made : out.new_functions) {
    if (made.merge) {
      merged.insert(made.name);
    }
  }
  prog = apply_fall_through_order(std::move(prog), sections, merged, &out.falls);
  asm_dump::after("fall_through_order", prog);
  out.prog = std::move(prog);
  return out;
}

asm_ast::Program unoptimized_region(asm_ast::Program prog, const AsmContext& ctx,
                                    const SymbolAddrs& zp_global_symbols) {
  asm_dump::section("unoptimized_region", prog);
  prog = peephole_fixedpoint(std::move(prog), ctx, nullptr, &zp_global_symbols);
  prog = apply_register_promises(std::move(prog), ctx, /*optimized=*/false);
  asm_dump::after("register_promises", prog);
  prog = expand_long_branches(std::move(prog));
  asm_dump::after("long_branches", prog);
  return prog;
}

}  // namespace c6502::passes
