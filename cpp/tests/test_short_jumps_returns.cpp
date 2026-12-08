// Calls of `short_jumps` on the jumps and branches that go to or around
// an `RTS`.
#include "doctest.h"
#include "record_case.h"

// `BEQ .a; RTS; .a:` becomes `BNE` to the other `RTS`, which gets a
// label of its own, so the function is 1 byte shorter.
TEST_CASE("short_jumps: a branch around a return goes to another return") {
  c6502::testing::check_record(
      "c6502-capture 2\n"
      "pass short_jumps\n"
      "source a branch around a return goes to another return\n"
      "args {\"args\": [], \"kwargs\": {}}\n"
      "context {\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}\n"
      "input\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Branch(EQ \".a\")\n"
      "    Return(false false false false)\n"
      "    Label(\".a\")\n"
      "    Inc(Reg(Y))\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n"
      "output\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Branch(NE \".f@rts@0\")\n"
      "    Label(\".a\")\n"
      "    Inc(Reg(Y))\n"
      "    Label(\".f@rts@0\")\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

// The `JMP .end` becomes the `RTS` at `.end`, and the branch around that
// copy then goes to `.end` itself.
TEST_CASE("short_jumps: a jump to a return becomes the return") {
  c6502::testing::check_record(
      "c6502-capture 2\n"
      "pass short_jumps\n"
      "source a jump to a return becomes the return\n"
      "args {\"args\": [], \"kwargs\": {}}\n"
      "context {\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}\n"
      "input\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Branch(EQ \".a\")\n"
      "    Jump(\".end\" [])\n"
      "    Label(\".a\")\n"
      "    Inc(Reg(Y))\n"
      "    Label(\".end\")\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n"
      "output\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Branch(NE \".end\")\n"
      "    Label(\".a\")\n"
      "    Inc(Reg(Y))\n"
      "    Label(\".end\")\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

// Both ways from `BEQ .a; RTS; .a: RTS` return, so the branch and the
// first `RTS` go.
TEST_CASE("short_jumps: a branch to a return around the same return goes") {
  c6502::testing::check_record(
      "c6502-capture 2\n"
      "pass short_jumps\n"
      "source a branch to a return around the same return goes\n"
      "args {\"args\": [], \"kwargs\": {}}\n"
      "context {\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}\n"
      "input\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Branch(EQ \".a\")\n"
      "    Return(false false false false)\n"
      "    Label(\".a\")\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n"
      "output\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Label(\".a\")\n"
      "    Return(false false false false)\n"
      "  ])\n"
      "])\n");
}

// A return with a frame teardown does more than a bare `RTS`, so the
// branch around the `RTS` stays.
TEST_CASE("short_jumps: a branch around a return stays when the other return differs") {
  c6502::testing::check_record(
      "c6502-capture 2\n"
      "pass short_jumps\n"
      "source a branch around a return stays when the other return differs\n"
      "args {\"args\": [], \"kwargs\": {}}\n"
      "context {\"layout\":[0,2,4,32,36],\"user_zp_globals\":[],\"user_zp_bytes\":[]}\n"
      "input\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Branch(EQ \".a\")\n"
      "    Return(false false false false)\n"
      "    Label(\".a\")\n"
      "    Inc(Reg(Y))\n"
      "    Ret(2 0 false false [] false false)\n"
      "  ])\n"
      "])\n"
      "output\n"
      "Program([\n"
      "  Function(\"f\" false [] [\n"
      "    Mov(Reg(X) Reg(A) false)\n"
      "    Branch(EQ \".a\")\n"
      "    Return(false false false false)\n"
      "    Label(\".a\")\n"
      "    Inc(Reg(Y))\n"
      "    Ret(2 0 false false [] false false)\n"
      "  ])\n"
      "])\n");
}
