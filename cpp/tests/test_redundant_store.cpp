// Calls of `redundant_store`, each with the program given to the pass,
// the call's arguments, the compile's context, and the program the pass
// returns.
#include <memory>
#include <utility>
#include <vector>

#include "asm_ast.h"
#include "doctest.h"
#include "pass_case.h"
#include "passes/asm_context.h"
#include "passes/redundant_store.h"

using c6502::testing::check_pass_case;

TEST_CASE("redundant_store: TestDptrStagePattern.test_dptr_double_stage_collapses") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(129 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 1) false)\n"
      "    Mov(IndirectY Reg(A) false)\n"
      "    Mov(Reg(A) ZP(132 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"\" 8192 X) false)\n"
      "    Inc(Reg(Y))\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(129 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 1) false)\n"
      "    Mov(IndirectY Reg(A) false)\n"
      "    Mov(Reg(A) ZP(132 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(129 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 1) false)\n"
      "    Mov(IndirectY Reg(A) false)\n"
      "    Mov(Reg(A) ZP(132 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"\" 8192 X) false)\n"
      "    Inc(Reg(Y))\n"
      "    Mov(IndirectY Reg(A) false)\n"
      "    Mov(Reg(A) ZP(132 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreBasic.test_different_dst_keeps_both") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 1) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 1) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreBasic.test_different_src_keeps_both") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(129 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(129 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreBasic.test_immediate_repeat_pair_dropped") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreBoundaries.test_branch_in_middle_resets_state") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Branch(NE \".somewhere\")\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Branch(NE \".somewhere\")\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreBoundaries.test_call_resets_state") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Call(\"foo\" [] [] None)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Call(\"foo\" [] [] None)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreBoundaries.test_label_resets_state") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Label(\".mid\")\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Label(\".mid\")\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreFlagLiveness.test_arithmetic_resets_flags_so_store_drops") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    ClearCarry\n"
      "    Add(Imm(1) Reg(A))\n"
      "    Branch(NE \".x\")\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    ClearCarry\n"
      "    Add(Imm(1) Reg(A))\n"
      "    Branch(NE \".x\")\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreFlagLiveness.test_branch_immediately_after_keeps_pair") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Branch(NE \".x\")\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Branch(NE \".x\")\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreHardwareStack.test_push_pop_does_not_invalidate") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Push(Reg(A))\n"
      "    Pop(Reg(A))\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Push(Reg(A))\n"
      "    Pop(Reg(A))\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreInvalidation.test_disjoint_zp_store_preserves_tracking") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Reg(A) ZP(132 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Reg(A) ZP(132 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreInvalidation.test_indexed_data_disjoint_preserves") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"\" 8360 X) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"\" 8360 X) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreInvalidation.test_indexed_data_overlap_invalidates") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"\" 32 X) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"\" 32 X) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreInvalidation.test_write_to_dst_invalidates") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Imm(187) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Imm(187) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreInvalidation.test_write_to_src_invalidates") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Imm(170) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(128 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Mov(Imm(170) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(128 0) false)\n"
      "    Mov(ZP(128 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"DPTR\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("redundant_store: TestRedundantStoreKeepsLiveLoad.test_load_kept_when_a_is_read_after_the_pair") {
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(Data(\"v3\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(128 0) false)\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Data(\"v3\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(128 0) false)\n"
      "    SetCarry\n"
      "    Sub(ZP(130 0) Reg(A))\n"
      "    Return(true false false false)\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(Data(\"v3\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(128 0) false)\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Data(\"v3\" 0) Reg(A) false)\n"
      "    SetCarry\n"
      "    Sub(ZP(130 0) Reg(A))\n"
      "    Return(true false false false)\n"
      "  ])\n"
      "])\n");
}

// The parameter slots of two callees that never run at once may share a
// byte, so a store to one of them writes the other.
TEST_CASE("redundant_store: a store to another slot at the same address invalidates the copy") {
  const char* program =
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(Data(\"s\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"__zpabi_g__a\" 0) false)\n"
      "    Mov(Data(\"t\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"__zpabi_h__b\" 0) false)\n"
      "    Mov(Data(\"s\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"__zpabi_g__a\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n";
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {\"zp_slot_symbols\": {\"dict\": [[\"__zpabi_g__a\", 144], "
      "[\"__zpabi_h__b\", 144]]}}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}", program, program);
}

TEST_CASE("redundant_store: a store to a zero-page byte at a slot's address invalidates the copy") {
  const char* program =
      "Program([\n"
      "  Function(\"f\" true [] [\n"
      "    Mov(Data(\"s\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"__local_f__x\" 0) false)\n"
      "    Mov(Data(\"t\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(144 0) false)\n"
      "    Mov(Data(\"s\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"__local_f__x\" 0) false)\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n";
  check_pass_case(
      "redundant_store",
      "{\"args\": [], \"kwargs\": {\"zp_slot_symbols\": {\"dict\": [[\"__local_f__x\", 144]]}}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}", program, program);
}

namespace slot_case {

namespace ir = c6502::asm_ast;
using c6502::passes::AsmContext;
using c6502::passes::Reaches;
using c6502::passes::SymbolAddrs;

ir::Type_operand a() { return ir::Reg{.reg = ir::A{}}; }

ir::Type_operand byte(const char* name) { return ir::Data{.name = name, .offset = 0}; }

ir::Type_instruction load(ir::Type_operand src) { return ir::Mov{.src = std::move(src), .dst = a()}; }

ir::Type_instruction store(ir::Type_operand dst) { return ir::Mov{.src = a(), .dst = std::move(dst)}; }

ir::Type_instruction call(const char* name) {
  ir::Call c;
  c.name = name;
  return c;
}

ir::Program program_of(std::vector<ir::Type_instruction> body) {
  ir::Function f;
  f.name = "f";
  f.is_global = true;
  f.instructions = std::move(body);
  ir::Program p;
  p.top_level.push_back(std::move(f));
  return p;
}

// Returns whether the pass leaves `in` as it is.
bool kept(const ir::Program& in, const SymbolAddrs& slots, const AsmContext& ctx) {
  return c6502::passes::apply_redundant_store_elimination(in, ctx, &slots) == in;
}

}  // namespace slot_case

TEST_CASE("redundant_store: a store into one callee's slot is no store into another's") {
  using namespace slot_case;
  const ir::Type_operand m = byte("m");
  const ir::Type_operand q = byte("__zpabi_g__q");
  const ir::Type_operand r = byte("__zpabi_h__r");
  // f copies m into q, stores 5 into r, copies m into q again, and calls
  // g and h, which never run at once.
  const ir::Program twice = program_of({load(m), store(q), load(ir::Imm{.value = 5}), store(r),
                                        load(m), store(q), call("g"), call("h"), ir::Return{}});
  AsmContext ctx;
  ctx.reaches = std::make_shared<const Reaches>(Reaches{{"f", {"g", "h"}}, {"g", {}}, {"h", {}}});
  // The unit puts q and r at different bytes, and the linker may put them
  // in one, so the store into r may change q.
  const SymbolAddrs apart{{"__zpabi_g__q", 0x90}, {"__zpabi_h__r", 0x91}};
  CHECK(kept(twice, apart, ctx));
  // When g calls h, the linker keeps q and r apart too, and the second
  // copy into q goes.
  AsmContext calls = ctx;
  calls.reaches =
      std::make_shared<const Reaches>(Reaches{{"f", {"g", "h"}}, {"g", {"h"}}, {"h", {}}});
  CHECK_FALSE(kept(twice, apart, calls));
  // The unit puts q and r in one byte, and the linker may put them in
  // two, so a copy of m into q isn't a copy into r.
  const SymbolAddrs together{{"__zpabi_g__q", 0x90}, {"__zpabi_h__r", 0x90}};
  const ir::Program into_both = program_of(
      {load(m), store(q), load(m), store(r), store(byte("s")), call("h"), ir::Return{}});
  CHECK(kept(into_both, together, ctx));
}
