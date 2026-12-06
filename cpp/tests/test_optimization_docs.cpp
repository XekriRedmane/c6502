// Checks that each pass of the optimizer's drivers has a module with a
// source and a document in docs/optimizations/.
//
// The passes come from `pass_order::listing()`
// (src/pass_order.h), which `c6502cpp pass-order` prints. A pass is
// matched to its document through its module in `kModules`, a dotted
// name for the C++ source of the same path under cpp/src that defines
// it (`passes.asm_licm` for cpp/src/passes/asm_licm.cpp). A module's
// last name component is the document's file stem, except for the
// modules in `kStemAliases`.
#include <algorithm>
#include <filesystem>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "pass_order.h"

namespace {

namespace suite = c6502::suite;

using Entry = std::pair<std::string, std::string>;  // (driver, pass)

// Modules whose document has a different stem, because one document
// covers several modules or because two layers have a module of the
// same name.
const std::map<std::string, std::string> kStemAliases = {
    {"passes.abi_selection", "zp_abi"},
    {"passes.zp_slot_allocation", "zp_abi"},
    {"passes.zp_local_allocation", "zp_local_pools"},
    {"passes.function_local_sizing", "zp_local_pools"},
    {"passes.optimization_asm.copy_propagation", "asm_copy_propagation"},
    {"passes.optimization_asm.hwreg_eligibility", "regalloc"},
    {"passes.optimization_asm.apply_coloring", "regalloc"},
};

// The modules of each pass that `pass_order::listing()` names, by the
// name it gives the pass. A rule set of the TAC optimizer
// (`reduce_strength`, `fold_producer_jumps`) has the modules of its
// rules, in their order. `copy_propagate` is one name in two drivers,
// which `kDriverModules` tells apart, so it has no modules here.
const std::map<std::string, std::vector<std::string>> kModules = {
    // The peephole fixed point (cpp/src/passes/peephole_fixedpoint.cpp).
    {"split_mem_to_mem", {"passes.split_mem_to_mem"}},
    {"carry_halve", {"passes.carry_halve"}},
    {"carry_in_add", {"passes.carry_in_add"}},
    {"inc_peephole", {"passes.inc_peephole"}},
    {"inc_low_byte_test", {"passes.inc_low_byte_test"}},
    {"carry_inc", {"passes.carry_inc"}},
    {"dec_peephole", {"passes.dec_peephole"}},
    {"sub1_test_zero", {"passes.sub1_test_zero_peephole"}},
    {"element_in_place", {"passes.element_in_place"}},
    {"direct_index_load", {"passes.direct_index_load"}},
    {"dead_pha_pla", {"passes.dead_pha_pla"}},
    {"cpx_cpy", {"passes.cpx_cpy_peephole"}},
    {"memory_value_propagation", {"passes.memory_value_propagation"}},
    {"shift_in_a", {"passes.shift_in_a"}},
    {"redundant_load_after_rmw", {"passes.redundant_load_after_rmw"}},
    {"redundant_load", {"passes.redundant_load"}},
    {"redundant_store", {"passes.redundant_store"}},
    {"constant_store_order", {"passes.constant_store_order"}},
    {"join_store", {"passes.join_store"}},
    {"remat", {"passes.asm_remat"}},
    {"asm_dead_store", {"passes.asm_dead_store"}},
    {"loop_constant_a", {"passes.loop_constant_a"}},
    {"dead_a_arith", {"passes.dead_a_arith"}},
    {"dead_label_drop", {"passes.dead_label_drop"}},
    {"unreachable_drop", {"passes.unreachable_drop"}},
    {"branch_invert", {"passes.branch_invert"}},
    {"branch_to_next_drop", {"passes.branch_to_next_drop"}},
    {"branch_through_jump", {"passes.branch_through_jump"}},
    {"branch_thread", {"passes.branch_thread"}},
    {"branch_value_thread", {"passes.branch_value_thread"}},
    {"dec_register_peephole", {"passes.dec_register_peephole"}},
    {"transfer_past_branch", {"passes.transfer_past_branch"}},
    {"index_inc_cmp_y", {"passes.index_inc_cmp_y"}},
    {"volatile_void_read_cmp", {"passes.volatile_void_read_cmp"}},
    {"dec_branch_indirect_y_fold", {"passes.dec_branch_indirect_y_fold"}},
    {"mem_const_prop", {"passes.mem_const_prop"}},
    {"const_arith_fold", {"passes.const_arith_fold"}},
    {"label_offset_fold", {"passes.label_offset_fold"}},
    {"carry_recompute_drop", {"passes.carry_recompute"}},
    {"carry_return_tails", {"passes.carry_return"}},
    {"carry_const_fold", {"passes.carry_return"}},
    {"carry_branch_fold", {"passes.carry_return"}},
    {"round_trip_load_drop", {"passes.round_trip_load"}},
    {"and_sign_bit_branch", {"passes.and_sign_bit_branch"}},
    {"self_store_drop", {"passes.self_store_drop"}},
    {"pointer_self_store_drop", {"passes.pointer_self_store"}},
    {"redundant_compare", {"passes.redundant_compare"}},
    {"cmp_through_tmp_fold", {"passes.cmp_through_tmp_fold"}},
    {"adc_commute", {"passes.adc_commute"}},
    {"cmp_sbc_fusion", {"passes.cmp_sbc_fusion"}},
    {"dec_inc_branch_fold", {"passes.dec_inc_branch_fold"}},
    {"tail_call", {"passes.tail_call"}},
    {"tail_merge", {"passes.tail_merge"}},
    {"cross_jump", {"passes.cross_jump"}},
    {"via_a_store_fold", {"passes.via_a_store_fold"}},
    {"transfer_pm1_store", {"passes.transfer_pm1_store"}},
    // The TAC optimizer's driver (cpp/src/passes/optimization/optimizer.cpp).
    {"rotate_signed_countdown_loops", {"passes.optimization.loop_rotate"}},
    {"noreturn_calls", {"passes.optimization.noreturn_call"}},
    {"fold_static_const_reads", {"passes.optimization.static_const_fold"}},
    {"constant_fold", {"passes.optimization.constant_folding"}},
    {"distribute_constant", {"passes.optimization.distribute_constant"}},
    {"fold_into_constant_phi", {"passes.optimization.phi_constant_fold"}},
    {"reduce_strength", {"passes.optimization.strength_reduction"}},
    {"fold_producer_jumps",
     {"passes.optimization.cmp_zero_jump_fold", "passes.optimization.and_zero_jump_fold",
      "passes.optimization.lnot_jump_fold", "passes.optimization.nonnegative_compare"}},
    {"eliminate_dead_loops", {"passes.optimization.dead_loop_elimination"}},
    {"thread_constant_jumps", {"passes.optimization.jump_thread"}},
    {"eliminate_unreachable_code", {"passes.optimization.unreachable_code_elimination"}},
    {"eliminate_common_subexpressions", {"passes.optimization.cse"}},
    {"hoist_loop_invariants", {"passes.optimization.licm"}},
    {"make_page_loops", {"passes.optimization.page_loops"}},
    {"reduce_induction_strength", {"passes.optimization.induction"}},
    {"copy_propagate", {}},
    {"eliminate_dead_stores", {"passes.optimization.dead_store_elimination"}},
    {"read_stored_globals", {"passes.optimization.read_stored_global"}},
    {"fold_copies_in_fixedpoint", {"passes.optimization.copy_folding"}},
    {"reassoc_constants", {"passes.optimization.reassoc_const"}},
    {"reassoc_offset_constant", {"passes.optimization.reassoc_offset"}},
    {"direct_member_access", {"passes.optimization.direct_member_access"}},
    {"recognize_indexed_store", {"passes.optimization.recognize_indexed_store"}},
    {"recognize_indexed_load", {"passes.optimization.recognize_indexed_load"}},
    {"fold_truncate_extend", {"passes.optimization.truncate_extend_fold"}},
    {"fold_extend_extend", {"passes.optimization.truncate_extend_fold"}},
    {"sink_increments", {"passes.optimization.sink_increment"}},
    {"sink_and_past_branch", {"passes.optimization.sink_and_past_branch"}},
    {"narrow_widened_arith", {"passes.optimization.narrow_widened_arith"}},
    {"narrow_byte_range", {"passes.optimization.narrow_byte_range"}},
    {"narrow_byte_bitwise", {"passes.optimization.narrow_byte_bitwise"}},
    {"phi_offset", {"passes.optimization.phi_offset"}},
    {"static_indexed_access", {"passes.optimization.static_indexed_access"}},
    {"recognize_indirect_indexed", {"passes.optimization.recognize_indirect_indexed"}},
    {"hoist_subtract_to_compare", {"passes.optimization.compare_subtract"}},
    {"hoist_divmod_pairs", {"passes.optimization.divmod_hoist"}},
    {"count_loops_down", {"passes.optimization.count_down"}},
    {"fold_copies_post_destruction", {"passes.optimization.copy_folding"}},
    {"move_steps_onto_edges", {"passes.optimization.step_on_edge"}},
    {"split_three_way_compares", {"passes.optimization.three_way_compare"}},
    {"fold_short_circuit_jump", {"passes.optimization.short_circuit_jump_fold"}},
    {"thread_known_compares", {"passes.optimization.known_compare_thread"}},
    // The asm optimizer (cpp/src/passes/optimization_asm/optimizer.cpp).
    {"fold_const_statics", {"passes.optimization_asm.const_static_fold"}},
    {"sub1_test_zero_peephole", {"passes.sub1_test_zero_peephole"}},
    {"explicit_index_tests", {"passes.optimization_asm.optimizer"}},
    {"to_ssa", {"passes.optimization_asm.ssa_construction"}},
    {"backward_copy_propagate", {"passes.optimization_asm.backward_copy_propagation"}},
    {"byte_dce", {"passes.optimization_asm.byte_dce"}},
    {"absorb_zero_load", {"passes.optimization_asm.or_zero_absorb"}},
    {"compute_liveness", {"passes.optimization_asm.liveness"}},
    {"build_interference", {"passes.optimization_asm.interference"}},
    {"coalesce_moves", {"passes.optimization_asm.coalescing"}},
    {"scan_hwreg_eligibility", {"passes.optimization_asm.hwreg_eligibility"}},
    {"color_graph", {"passes.optimization_asm.regalloc"}},
    {"apply_coloring", {"passes.optimization_asm.apply_coloring"}},
    {"from_ssa", {"passes.optimization_asm.ssa_destruction"}},
    {"dead_static_elimination", {"passes.optimization_asm.dead_static"}},
    // `optimized_tac` (cpp/src/passes/translate_for_codegen.cpp).
    {"row_address_tables", {"passes.optimization.row_address_tables"}},
    {"optimize_tac", {"passes.optimization.optimizer"}},
    {"elide_sret_copies", {"passes.optimization.sret_elision"}},
    {"dispatch_const_pointer_arrays", {"passes.optimization.dispatch_pointer_array"}},
    {"split_tables", {"passes.optimization.split_tables"}},
    // `optimized_front` (cpp/src/passes/optimized_front.cpp).
    {"select_abi", {"passes.abi_selection"}},
    {"allocate_function_locals", {"passes.zp_local_allocation"}},
    {"lower_data_load_address", {"passes.lower_data_load_address"}},
    {"synthesize_prologue", {"passes.prologue_synthesis"}},
    // The region of `optimized_asm` (cpp/src/passes/optimized_asm.cpp).
    {"licm", {"passes.asm_licm"}},
    {"promote_loop_carried_to_a", {"passes.promote_loop_carried_to_a"}},
    {"loop_counter_to_x", {"passes.loop_counter_to_x"}},
    {"counter_to_index_reg", {"passes.counter_to_index_reg"}},
    {"x_save_slot_load", {"passes.x_save_slot_load"}},
    {"dual_index_promotion", {"passes.dual_index_promotion"}},
    {"carry_known", {"passes.carry_known"}},
    {"slot_coalescing", {"passes.slot_coalescing"}},
    {"ret_slot_coalescing", {"passes.ret_slot_coalescing"}},
    {"loop_invariant_a", {"passes.loop_invariant_a"}},
    {"rotate_loop_test", {"passes.rotate_loop_test"}},
    {"jump_tables", {"passes.jump_table"}},
    {"copy_through_index", {"passes.via_a_store_fold"}},
    {"nz_returns", {"passes.nz_return"}},
    {"long_branches", {"passes.long_branches"}},
    {"short_jumps", {"passes.short_jumps"}},
    {"shared_tails", {"passes.shared_tails"}},
    {"outline_runs", {"passes.outline_runs"}},
};

// The names that two drivers give passes of different modules, by
// driver.
const std::map<Entry, std::string> kDriverModules = {
    {{"tac", "copy_propagate"}, "passes.optimization.copy_propagation"},
    {{"asm_optimizer.function", "copy_propagate"}, "passes.optimization_asm.copy_propagation"},
};

std::filesystem::path docs_dir() {
  return c6502::compile_command::utf8_path(suite::repo_path("docs/optimizations"));
}

// Returns the stem of the document for the pass defined in `module`,
// or "" when no document covers that module.
std::string doc_stem(const std::string& module) {
  const auto alias = kStemAliases.find(module);
  const std::string stem =
      alias != kStemAliases.end() ? alias->second : module.substr(module.rfind('.') + 1);
  return std::filesystem::exists(docs_dir() / (stem + ".md")) ? stem : "";
}

// Returns the passes of each driver that `listing` gives, in its order.
std::map<std::string, std::vector<Entry>> pass_order() {
  std::map<std::string, std::vector<Entry>> order;
  std::istringstream lines(c6502::pass_order::listing());
  std::string driver, name;
  while (lines >> driver >> name) order[driver].emplace_back(driver, name);
  return order;
}

// Returns the modules of the pass `entry`, and fails the case for a
// pass with no module in `kModules`.
std::vector<std::string> modules_of(const Entry& entry) {
  if (const auto it = kDriverModules.find(entry); it != kDriverModules.end()) {
    return {it->second};
  }
  const auto it = kModules.find(entry.second);
  if (it == kModules.end() || it->second.empty()) {
    FAIL("pass-order names the pass " << entry.second << " of " << entry.first
                                      << ", which has no module in kModules");
  }
  return it->second;
}

// The modules of the passes that have no document of their own: the
// drivers, the SSA round trip's construction, liveness, interference,
// and destruction, and the expansion of long branches, which make the
// optimizations possible without being one.
const std::set<std::string> kNoDocument = {
    "passes.long_branches",
    "passes.optimization.optimizer",
    "passes.optimization_asm.interference",
    "passes.optimization_asm.liveness",
    "passes.optimization_asm.optimizer",
    "passes.optimization_asm.ssa_construction",
    "passes.optimization_asm.ssa_destruction",
};

}  // namespace

TEST_CASE("optimization_docs: every pass has a module with a source") {
  // A pass added to a driver needs its module in `kModules`, and the
  // module names a C++ source.
  for (const auto& [driver, entries] : pass_order()) {
    for (const Entry& entry : entries) {
      for (std::string module : modules_of(entry)) {
        std::replace(module.begin(), module.end(), '.', '/');
        const std::string path = suite::repo_path("cpp/src/" + module + ".cpp");
        INFO(driver << " " << entry.second);
        CHECK_MESSAGE(std::filesystem::exists(c6502::compile_command::utf8_path(path)), path);
      }
    }
  }
}

TEST_CASE("optimization_docs: every pass has a document") {
  for (const auto& [driver, entries] : pass_order()) {
    for (const Entry& entry : entries) {
      for (const std::string& module : modules_of(entry)) {
        if (kNoDocument.count(module) != 0) continue;
        INFO(driver << " " << entry.second);
        CHECK_MESSAGE(!doc_stem(module).empty(), module << " has no document");
      }
    }
  }
}
