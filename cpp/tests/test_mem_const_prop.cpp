// Calls of `mem_const_prop`, each with the program given to the pass,
// the call's arguments, the compile's context, and the program the pass
// returns.
#include <string>

#include "doctest.h"
#include "pass_case.h"

using c6502::testing::check_pass_case;

TEST_CASE("mem_const_prop: TestMemConstProp.test_byte_copied_through_a_leaves_a_unknown") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Mov(Data(\"other\" 0) Data(\"M\" 0) false)\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 1) Reg(A) false)\n"
      "    Or(Data(\"N\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Mov(Data(\"other\" 0) Data(\"M\" 0) false)\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 1) Reg(A) false)\n"
      "    Or(Data(\"N\" 0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

// `Mov(Frame(1), X)` is `LDY #1; LDA (FP),Y; TAX`, so A no longer holds
// the 5 that M does, and the second store stays.
TEST_CASE("mem_const_prop: a load into X through A leaves A unknown") {
  const std::string program =
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Mov(Frame(1) Reg(X) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "  ])\n"
      "])\n";
  check_pass_case("mem_const_prop", "{\"args\": [], \"kwargs\": {}}",
                  "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
                  program, program);
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_constant_stored_through_a_is_what_a_holds") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Mov(Imm(7) Data(\"M\" 0) false)\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Data(\"N\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Mov(Imm(7) Data(\"M\" 0) false)\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Imm(7) Reg(A))\n"
      "  ])\n"
      "])\n");
}

// Only the way from the store reaches `.reentry`, so M is 0 there.
TEST_CASE("mem_const_prop: a label that only the code before it reaches keeps the known value") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Label(\".reentry\")\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Label(\".reentry\")\n"
      "    Or(Imm(0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

// The branch to `.again` comes from a way that stores 1 in M, so M is
// unknown at the label.
TEST_CASE("mem_const_prop: a label that a branch with another value reaches loses the known value") {
  const std::string program =
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Data(\"M\" 0) false)\n"
      "    Label(\".again\")\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "    Mov(Imm(1) Data(\"M\" 0) false)\n"
      "    Branch(NE \".again\")\n"
      "  ])\n"
      "])\n";
  check_pass_case("mem_const_prop", "{\"args\": [], \"kwargs\": {}}",
                  "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
                  program, program);
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_drops_known_value_after_call") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Call(\"helper\" [] [] None)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Call(\"helper\" [] [] None)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_indexed_write_invalidates_same_name_data") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"M\" 0 X) false)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Mov(Reg(A) IndexedData(\"M\" 0 X) false)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_move_between_index_registers_leaves_a_unknown") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Mov(Reg(X) Reg(Y) false)\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Data(\"N\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Mov(Reg(X) Reg(Y) false)\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Data(\"N\" 0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_overwrite_invalidates_tracked_cell") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Mov(Data(\"X\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Mov(Data(\"X\" 0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_pull_into_a_leaves_a_unknown") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Push(Reg(A))\n"
      "    Mov(Imm(3) Reg(A) false)\n"
      "    Pop(Reg(A))\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Data(\"N\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(5) Reg(A) false)\n"
      "    Push(Reg(A))\n"
      "    Mov(Imm(3) Reg(A) false)\n"
      "    Pop(Reg(A))\n"
      "    Mov(Reg(A) Data(\"N\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Data(\"N\" 0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_substitutes_known_data_value_into_ora_source") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Data(\"M\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Reg(A) Data(\"M\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Or(Imm(0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

TEST_CASE("mem_const_prop: TestMemConstProp.test_substitutes_known_zp_value") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(170) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(144 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    And(ZP(144 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(170) Reg(A) false)\n"
      "    Mov(Reg(A) ZP(144 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    And(Imm(170) Reg(A))\n"
      "  ])\n"
      "])\n");
}

// The known byte is either source of `Xor`, and A is the other.
TEST_CASE("mem_const_prop: a known byte read by an Xor becomes an immediate") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(56) Data(\"x\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Xor(Reg(A) Data(\"x\" 0) Reg(A))\n"
      "    Xor(Data(\"x\" 0) Reg(A) Reg(A))\n"
      "    Xor(Reg(A) Data(\"other\" 0) Reg(A))\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Imm(56) Data(\"x\" 0) false)\n"
      "    Mov(Data(\"other\" 0) Reg(A) false)\n"
      "    Xor(Reg(A) Imm(56) Reg(A))\n"
      "    Xor(Imm(56) Reg(A) Reg(A))\n"
      "    Xor(Reg(A) Data(\"other\" 0) Reg(A))\n"
      "  ])\n"
      "])\n");
}

// The way past `LDA m+1; SBC #0; BCS` has m+1 = 0, so storing 0 there
// keeps only the load. The way past `LDA n; CMP #7; BNE` has n = 7, and
// A holds 7 too, so the `STA n` goes whole.
TEST_CASE("mem_const_prop: a store of the value a branch proved goes") {
  check_pass_case(
      "mem_const_prop",
      "{\"args\": [], \"kwargs\": {}}",
      "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Data(\"m\" 0) Reg(A) false)\n"
      "    Compare(Reg(A) Imm(15))\n"
      "    Mov(Data(\"m\" 1) Reg(A) false)\n"
      "    Sub(Imm(0) Reg(A))\n"
      "    Branch(CS \".big\")\n"
      "    Mov(Imm(15) Data(\"m\" 0) false)\n"
      "    Mov(Imm(0) Data(\"m\" 1) false)\n"
      "    Mov(Data(\"n\" 0) Reg(A) false)\n"
      "    Compare(Reg(A) Imm(7))\n"
      "    Branch(NE \".big\")\n"
      "    Mov(Reg(A) Data(\"n\" 0) false)\n"
      "    Label(\".big\")\n"
      "  ])\n"
      "])\n",
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Data(\"m\" 0) Reg(A) false)\n"
      "    Compare(Reg(A) Imm(15))\n"
      "    Mov(Data(\"m\" 1) Reg(A) false)\n"
      "    Sub(Imm(0) Reg(A))\n"
      "    Branch(CS \".big\")\n"
      "    Mov(Imm(15) Data(\"m\" 0) false)\n"
      "    Mov(Imm(0) Reg(A) false)\n"
      "    Mov(Data(\"n\" 0) Reg(A) false)\n"
      "    Compare(Reg(A) Imm(7))\n"
      "    Branch(NE \".big\")\n"
      "    Label(\".big\")\n"
      "  ])\n"
      "])\n");
}

// The way past a `BEQ` or a `BCC` proves nothing about the byte loaded,
// `SBC #1` leaves it at 0 or 1, and a volatile byte may change between
// reads, so those stores stay. Only the way that falls through reaches
// `.y`, so n is 0 there, and its store keeps only the load.
TEST_CASE("mem_const_prop: a store stays where no branch proved its value") {
  const std::string program =
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Data(\"a\" 0) Reg(A) false)\n"
      "    Branch(EQ \".x\")\n"
      "    Mov(Imm(0) Data(\"a\" 0) false)\n"
      "    Mov(Data(\"b\" 0) Reg(A) false)\n"
      "    Sub(Imm(0) Reg(A))\n"
      "    Branch(CC \".x\")\n"
      "    Mov(Imm(0) Data(\"b\" 0) false)\n"
      "    Mov(Data(\"c\" 0) Reg(A) false)\n"
      "    Sub(Imm(1) Reg(A))\n"
      "    Branch(CS \".x\")\n"
      "    Mov(Imm(0) Data(\"c\" 0) false)\n"
      "    Mov(Data(\"v\" 0) Reg(A) true)\n"
      "    Branch(NE \".x\")\n"
      "    Mov(Imm(0) Data(\"v\" 0) false)\n"
      "    Mov(Data(\"n\" 0) Reg(A) false)\n"
      "    Branch(NE \".x\")\n"
      "    Label(\".y\")\n"
      "    Mov(Imm(0) Data(\"n\" 0) false)\n"
      "    Label(\".x\")\n"
      "  ])\n"
      "])\n";
  std::string expected = program;
  const std::string store_n = "Mov(Imm(0) Data(\"n\" 0) false)";
  expected.replace(expected.find(store_n), store_n.size(), "Mov(Imm(0) Reg(A) false)");
  check_pass_case("mem_const_prop", "{\"args\": [], \"kwargs\": {}}",
                  "{\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}",
                  program, expected);
}
