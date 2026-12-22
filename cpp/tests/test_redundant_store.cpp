// Calls of `redundant_store`, each with the program given to the pass,
// the call's arguments, the compile's context, and the program the pass
// returns.
#include "doctest.h"
#include "pass_case.h"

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
