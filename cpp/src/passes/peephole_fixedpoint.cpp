// The asm back end's peephole fixed point.
//
// The passes below run in sequence, and the sweep repeats until a full
// sweep produces no further change. Each pass can enable the next.
// `inc_peephole` and `dec_peephole` may shorten chains that
// `direct_index_load` then collapses. `direct_index_load`'s rewrite of
// `LDA M; TAX` to `LDX M` exposes redundant `LDX M` loads downstream,
// and `redundant_load`'s deletions can leave new `LDA; TAX` pairs
// adjacent. `redundant_store` catches redundant memory-to-memory
// transfers (such as repeated DPTR staging in an unrolled body) that
// `redundant_load`'s tracking of A can't see across an intervening
// write of A. So the order inc/dec, direct, redundant_load,
// redundant_store follows the chain in which each enables the next.
// `redundant_load_after_rmw` runs after dec and inc, since the
// read-modify-write form has to exist for it to recognize its pattern.
//
// `zp_slot_symbols` are the compiler's own zero-page slot symbols,
// which several passes treat as scratch that's dead at return.
// `zp_global_symbols` are the user zero-page globals. The passes given
// `zp_addrs` get them merged with the slots, so that
// `memory_value_propagation` can use a zero-page pointer global as an
// `(zp),Y` base. `memory_value_propagation` and `redundant_load` get
// `noreturn` too, the functions that never return, whose calls end
// their call summaries' paths.
//
// The cap
//
// The fixed point stops with an error after 16 sweeps that change the
// program and leave it no shorter, which happens when two passes undo
// each other's rewrites, and never on the corpus. A sweep that shortens
// the program doesn't count, since a dead chain of shifts over the bytes
// of a wide value can lose one instruction a sweep for more than 16
// sweeps (seed 227093 of `fuzz mixed`). The loop still ends, because a
// program can only be shortened as often as it has instructions, and a
// cycle of rewrites has to lengthen it again.
//
// The IR checks
//
// With the request's `check_ir` set (`C6502_CHECK_IR=1`), the fixed
// point checks the program after each sweep (`ir_check::check_asm`,
// src/passes/ir_check.h).
#include "passes/peephole_fixedpoint.h"

#include <cstddef>
#include <memory>
#include <optional>
#include <string>
#include <utility>

#include "errors.h"
#include "pass_order.h"
#include "passes/adc_commute.h"
#include "passes/asm_aliasing.h"
#include "passes/and_sign_bit_branch.h"
#include "passes/asm_dead_store.h"
#include "passes/asm_dump.h"
#include "passes/asm_remat.h"
#include "passes/branch_hoist.h"
#include "passes/branch_invert.h"
#include "passes/branch_thread.h"
#include "passes/branch_through_jump.h"
#include "passes/branch_to_next_drop.h"
#include "passes/branch_value_thread.h"
#include "passes/carry_compare.h"
#include "passes/carry_feed.h"
#include "passes/carry_halve.h"
#include "passes/carry_in_add.h"
#include "passes/carry_inc.h"
#include "passes/carry_recompute.h"
#include "passes/carry_return.h"
#include "passes/cmp_sbc_fusion.h"
#include "passes/cmp_through_tmp_fold.h"
#include "passes/compare_unswap.h"
#include "passes/const_arith_fold.h"
#include "passes/constant_store_order.h"
#include "passes/copy_first.h"
#include "passes/counter_step_sink.h"
#include "passes/cpx_cpy_peephole.h"
#include "passes/copied_y_index.h"
#include "passes/cross_jump.h"
#include "passes/dead_a_arith.h"
#include "passes/dead_label_drop.h"
#include "passes/dead_pha_pla.h"
#include "passes/dec_branch_indirect_y_fold.h"
#include "passes/dec_inc_branch_fold.h"
#include "passes/dec_peephole.h"
#include "passes/dec_register_peephole.h"
#include "passes/direct_index_load.h"
#include "passes/element_in_place.h"
#include "passes/eor_cancel.h"
#include "passes/inc_low_byte_test.h"
#include "passes/inc_peephole.h"
#include "passes/index_inc_cmp_y.h"
#include "passes/index_move_scratch.h"
#include "passes/index_swap.h"
#include "passes/ir_check.h"
#include "passes/join_store.h"
#include "passes/label_offset_fold.h"
#include "passes/loop_constant_a.h"
#include "passes/mem_const_prop.h"
#include "passes/memory_value_propagation.h"
#include "passes/pointer_self_store.h"
#include "passes/redundant_compare.h"
#include "passes/redundant_load.h"
#include "passes/redundant_load_after_rmw.h"
#include "passes/redundant_store.h"
#include "passes/round_trip_load.h"
#include "passes/select_constant.h"
#include "passes/self_store_drop.h"
#include "passes/shift_in_a.h"
#include "passes/split_mem_to_mem.h"
#include "passes/sub1_test_zero_peephole.h"
#include "passes/tail_call.h"
#include "passes/tail_merge.h"
#include "passes/transfer_past_branch.h"
#include "passes/transfer_pm1_store.h"
#include "passes/unchanged_functions.h"
#include "passes/unreachable_drop.h"
#include "passes/via_a_store_fold.h"
#include "passes/volatile_void_read_cmp.h"
#include "passes/test_before_step.h"

namespace c6502::passes {

namespace ir = ::c6502::asm_ast;

std::vector<SweepPass> peephole_sweep(const AsmContext& outer,
                                      const SymbolAddrs* zp_slot_symbols,
                                      const SymbolAddrs* zp_global_symbols,
                                      const NameSet& noreturn) {
  AsmContext ctx = outer;
  ctx.proofs = std::make_shared<PointerProofs>();
  auto zp_cells = std::make_shared<SymbolAddrs>();
  if (zp_slot_symbols != nullptr) {
    *zp_cells = *zp_slot_symbols;
  }
  if (zp_global_symbols != nullptr) {
    for (const auto& [name, addr] : *zp_global_symbols) {
      (*zp_cells)[name] = addr;
    }
  }
  const SymbolAddrs* zp_addrs = zp_cells.get();
  const SymbolAddrs* slots = zp_slot_symbols;
  const NameSet* nr = &noreturn;
  using P = ir::Program;
  return {
      {"split_mem_to_mem", [](P p) { return apply_split_mem_to_mem(std::move(p)); }},
      {"carry_halve",
       [ctx, slots](P p) { return apply_carry_halve(std::move(p), ctx, slots); }},
      {"carry_in_add",
       [ctx, slots](P p) { return apply_carry_in_add(std::move(p), ctx, slots); }},
      {"carry_feed",
       [ctx, slots](P p) { return apply_carry_feed(std::move(p), ctx, slots); }},
      {"inc_peephole", [](P p) { return apply_inc_peephole(std::move(p)); }},
      {"inc_low_byte_test", [](P p) { return apply_inc_low_byte_test(std::move(p)); }},
      {"carry_inc", [](P p) { return apply_carry_inc_peephole(std::move(p)); }},
      {"dec_peephole", [](P p) { return apply_dec_peephole(std::move(p)); }},
      {"sub1_test_zero",
       [ctx, slots](P p) { return apply_sub1_test_zero_peephole(std::move(p), ctx, slots); }},
      {"element_in_place",
       [ctx, slots](P p) { return apply_element_in_place(std::move(p), ctx, slots); }},
      {"direct_index_load", [](P p) { return apply_direct_index_load(std::move(p)); }},
      {"dead_pha_pla", [](P p) { return apply_dead_pha_pla(std::move(p)); }},
      {"index_move_scratch",
       [ctx, slots](P p) { return apply_index_move_scratch(std::move(p), ctx, slots); }},
      {"cpx_cpy", [ctx](P p) { return apply_cpx_cpy_peephole(std::move(p), ctx); }},
      {"memory_value_propagation",
       [ctx, zp_cells, zp_addrs, nr, memo = std::make_shared<SummaryMemo>()](P p) {
         return apply_memory_value_propagation(std::move(p), ctx, zp_addrs, *nr, memo.get());
       }},
      {"copied_y_index",
       [zp_cells, zp_addrs](P p) { return apply_copied_y_index(std::move(p), zp_addrs); }},
      {"index_swap",
       [zp_cells, zp_addrs](P p) { return apply_index_swap(std::move(p), zp_addrs); }},
      {"shift_in_a", [](P p) { return apply_shift_in_a(std::move(p)); }},
      {"redundant_load_after_rmw",
       [](P p) { return apply_redundant_load_after_rmw(std::move(p)); }},
      {"redundant_load",
       [ctx, zp_cells, zp_addrs, nr, memo = std::make_shared<SummaryMemo>()](P p) {
         return apply_redundant_load_elimination(std::move(p), ctx, zp_addrs, *nr, memo.get());
       }},
      {"redundant_store",
       [ctx, slots](P p) { return apply_redundant_store_elimination(std::move(p), ctx, slots); }},
      {"constant_store_order", [](P p) { return apply_constant_store_order(std::move(p)); }},
      {"copy_first",
       [ctx, unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_copy_first(std::move(p), ctx, unchanged.get());
       }},
      {"join_store",
       [ctx, slots](P p) { return apply_join_store(std::move(p), ctx, slots); }},
      {"remat",
       [ctx, slots, unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_remat(std::move(p), ctx, slots, unchanged.get());
       }},
      {"asm_dead_store",
       [ctx, slots](P p) { return apply_asm_dead_store(std::move(p), ctx, slots); }},
      {"loop_constant_a",
       [ctx, slots](P p) { return apply_loop_constant_a(std::move(p), ctx, slots); }},
      {"dead_a_arith", [](P p) { return apply_dead_a_arith_elimination(std::move(p)); }},
      {"carry_compare", [](P p) { return apply_carry_compare(std::move(p)); }},
      {"dead_label_drop", [](P p) { return apply_dead_label_drop(std::move(p)); }},
      {"unreachable_drop", [](P p) { return apply_unreachable_drop(std::move(p)); }},
      {"branch_invert", [](P p) { return apply_branch_invert(std::move(p)); }},
      {"branch_to_next_drop", [](P p) { return apply_branch_to_next_drop(std::move(p)); }},
      {"branch_through_jump", [](P p) { return apply_branch_through_jump(std::move(p)); }},
      {"branch_thread", [](P p) { return apply_branch_thread(std::move(p)); }},
      {"branch_value_thread",
       [ctx, slots, unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_branch_value_thread(std::move(p), ctx, slots, unchanged.get());
       }},
      {"dec_register_peephole",
       [](P p) { return apply_dec_register_peephole(std::move(p)); }},
      {"transfer_past_branch", [](P p) { return apply_transfer_past_branch(std::move(p)); }},
      {"index_inc_cmp_y", [ctx](P p) { return apply_index_inc_cmp_y(std::move(p), ctx); }},
      {"volatile_void_read_cmp",
       [](P p) { return apply_volatile_void_read_cmp(std::move(p)); }},
      {"dec_branch_indirect_y_fold",
       [](P p) { return apply_dec_branch_indirect_y_fold(std::move(p)); }},
      {"mem_const_prop",
       [ctx, slots, unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_mem_const_prop(std::move(p), ctx, slots, unchanged.get());
       }},
      {"const_arith_fold", [ctx](P p) { return apply_const_arith_fold(std::move(p), ctx); }},
      {"eor_cancel", [](P p) { return apply_eor_cancel(std::move(p)); }},
      {"label_offset_fold", [](P p) { return apply_label_offset_fold(std::move(p)); }},
      {"carry_recompute_drop",
       [ctx, slots, unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_carry_recompute_drop(std::move(p), ctx, slots, unchanged.get());
       }},
      {"carry_return_tails", [](P p) { return apply_carry_return_tails(std::move(p)); }},
      {"carry_const_fold",
       [unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_carry_const_fold(std::move(p), unchanged.get());
       }},
      {"carry_branch_fold",
       [ctx, slots](P p) { return apply_carry_branch_fold(std::move(p), ctx, slots); }},
      {"compare_unswap",
       [ctx, slots](P p) { return apply_compare_unswap(std::move(p), ctx, slots); }},
      {"round_trip_load_drop", [](P p) { return apply_round_trip_load_drop(std::move(p)); }},
      {"and_sign_bit_branch", [](P p) { return apply_and_sign_bit_branch(std::move(p)); }},
      {"self_store_drop", [](P p) { return apply_self_store_drop(std::move(p)); }},
      {"pointer_self_store_drop",
       [ctx, zp_cells, zp_addrs, unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_pointer_self_store_drop(std::move(p), ctx, zp_addrs, unchanged.get());
       }},
      {"redundant_compare",
       [ctx](P p) { return apply_redundant_compare(std::move(p), ctx); }},
      // A compare that `memory_value_propagation` decides ends as a load
      // and a branch to the next instruction once `branch_value_thread`
      // and `redundant_compare` have run. Dropping both here lets
      // `cmp_through_tmp_fold` reach the next compare of a multi-byte
      // chain in the same sweep, where the earlier runs of the two
      // passes would leave each byte's compare for two more sweeps.
      {"branch_to_next_drop", [](P p) { return apply_branch_to_next_drop(std::move(p)); }},
      {"dead_a_arith", [](P p) { return apply_dead_a_arith_elimination(std::move(p)); }},
      {"cmp_through_tmp_fold",
       [ctx, slots](P p) { return apply_cmp_through_tmp_fold(std::move(p), ctx, slots); }},
      {"adc_commute",
       [ctx, slots](P p) { return apply_adc_commute(std::move(p), ctx, slots); }},
      {"cmp_sbc_fusion", [](P p) { return apply_cmp_sbc_fusion(std::move(p)); }},
      {"dec_inc_branch_fold", [](P p) { return apply_dec_inc_branch_fold(std::move(p)); }},
      {"counter_step_sink",
       [ctx, slots, unchanged = std::make_shared<UnchangedFunctions>()](P p) {
         return apply_counter_step_sink(std::move(p), ctx, slots, unchanged.get());
       }},
      {"branch_hoist", [](P p) { return apply_branch_hoist(std::move(p)); }},
      {"tail_call", [ctx](P p) { return apply_tail_call(std::move(p), ctx); }},
      {"tail_merge", [](P p) { return apply_tail_merge(std::move(p)); }},
      {"cross_jump", [](P p) { return apply_cross_jump(std::move(p)); }},
      {"select_constant", [](P p) { return apply_select_constant(std::move(p)); }},
      {"via_a_store_fold", [](P p) { return apply_via_a_store_fold(std::move(p)); }},
      {"test_before_step",
       [zp_cells, zp_addrs](P p) { return apply_test_before_step(std::move(p), zp_addrs); }},
      {"transfer_pm1_store",
       [ctx](P p) { return apply_transfer_pm1_store(std::move(p), ctx); }},
  };
}

asm_ast::Program run_to_fixed_point(asm_ast::Program prog,
                                    const std::vector<SweepPass>& sweep) {
  const pass_order::Run pass_run("peephole");
  for (const auto& pass : sweep) {
    pass_order::ran(pass.name);
  }
  const auto size = [](const ir::Program& p) {
    std::size_t n = 0;
    for (const auto& tl : p.top_level) {
      if (const auto* fn = std::get_if<ir::Function>(&tl)) {
        n += fn->instructions.size();
      }
    }
    return n;
  };
  std::size_t before = size(prog);
  for (int stalled = 0; stalled < kPeepholeFixedpointCap;) {
    ir::Program new_prog = prog;
    for (const auto& pass : sweep) {
      new_prog = pass.run(std::move(new_prog));
      asm_dump::after(pass.name, new_prog);
    }
    ir_check::check_asm(new_prog, "a peephole sweep");
    if (new_prog == prog) {
      return new_prog;
    }
    const std::size_t after = size(new_prog);
    if (after >= before) {
      ++stalled;
    }
    before = after;
    prog = std::move(new_prog);
  }
  throw InternalError("asm peephole fixed-point loop didn't converge: " +
                      std::to_string(kPeepholeFixedpointCap) +
                      " sweeps changed the program without making it shorter, so a pass "
                      "undoes another's rewrite or reports a change it didn't make.");
}

asm_ast::Program peephole_fixedpoint(asm_ast::Program prog, const AsmContext& ctx,
                                     const SymbolAddrs* zp_slot_symbols,
                                     const SymbolAddrs* zp_global_symbols,
                                     const NameSet& noreturn) {
  return run_to_fixed_point(
      std::move(prog),
      peephole_sweep(ctx, zp_slot_symbols, zp_global_symbols, noreturn));
}

}  // namespace c6502::passes
