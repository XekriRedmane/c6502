// Tests of the control-flow and whole-program passes: the branch and
// jump peepholes, tail and run sharing, jump tables, long branches,
// short jumps, slot coalescing, and copies through an index register.
// The passes are checked in full on the corpus by `check-captures`.
#include <string>
#include <vector>

#include "asm_ast.h"
#include "asm_text.h"
#include "doctest.h"
#include "errors.h"
#include "passes/asm_context.h"
#include "passes/branch_hoist.h"
#include "passes/branch_invert.h"
#include "passes/branch_thread.h"
#include "passes/branch_through_jump.h"
#include "passes/branch_to_next_drop.h"
#include "passes/branch_value_thread.h"
#include "passes/copy_through_index.h"
#include "passes/cross_jump.h"
#include "passes/dead_label_drop.h"
#include "passes/join_sink.h"
#include "passes/jump_table.h"
#include "passes/long_branches.h"
#include "passes/nz_return.h"
#include "passes/outline_runs.h"
#include "passes/reach_layout.h"
#include "passes/registry_control_flow.h"
#include "passes/ret_slot_coalescing.h"
#include "passes/shared_tails.h"
#include "passes/short_jumps.h"
#include "passes/slot_coalescing.h"
#include "passes/tail_call.h"
#include "passes/tail_merge.h"
#include "passes/unreachable_drop.h"

namespace ir = c6502::asm_ast;
using namespace c6502::passes;
using c6502::asm_text::dump;
using c6502::asm_text::function;
using c6502::asm_text::top_level;

namespace {

const c6502::passes::AsmContext kCtx;

}  // namespace

TEST_CASE("dead_label_drop keeps only the labels something names") {
  const auto in = function(R"(
    Label(".dead") Branch(EQ ".b") Label(".b") Jump(".j" []) Label(".j")
    Phi(Data("x" 0) [AsmPhiArg(".p" Imm(0))]) Label(".p")
    Return(false false false false))");
  const auto want = function(R"(
    Branch(EQ ".b") Label(".b") Jump(".j" []) Label(".j")
    Phi(Data("x" 0) [AsmPhiArg(".p" Imm(0))]) Label(".p")
    Return(false false false false))");
  CHECK(dump(apply_dead_label_drop(in)) == dump(want));
}

TEST_CASE("unreachable_drop removes the code after a terminator") {
  // Dropping `JMP .b`'s block leaves `.x` with no jump to it, and the
  // pass repeats until the chain is gone.
  const auto in = function(R"(
    Jump(".a" []) Mov(Imm(1) Reg(A) false) Label(".x") Mov(Imm(2) Reg(A) false)
    Label(".a") Return(false false false false) Jump(".b" []) Label(".b")
    Return(false false false false))");
  const auto want = function(R"(
    Jump(".a" []) Label(".a") Return(false false false false))");
  CHECK(dump(apply_unreachable_drop(in)) == dump(want));
}

TEST_CASE("branch_invert inverts a branch around a jump") {
  const char* conds[][2] = {{"EQ", "NE"}, {"NE", "EQ"}, {"CC", "CS"}, {"CS", "CC"},
                            {"MI", "PL"}, {"PL", "MI"}, {"VC", "VS"}, {"VS", "VC"}};
  for (const auto& c : conds) {
    const auto in = function(std::string("Branch(") + c[0] +
                             R"( ".L") Jump(".T" []) Label(".L") Label(".T"))");
    const auto want =
        function(std::string("Branch(") + c[1] + R"( ".T") Label(".L") Label(".T"))");
    CHECK(dump(apply_branch_invert(in)) == dump(want));
  }
  SUBCASE("a tail call stays a jump") {
    const auto in = function(R"(Branch(NE ".L") Jump("other" []) Label(".L"))");
    CHECK(dump(apply_branch_invert(in)) == dump(in));
  }
}

TEST_CASE("branch_to_next_drop drops branches and jumps to the next label") {
  SUBCASE("the label goes with its only branch") {
    const auto in = function(R"(
      Mov(Data("x" 1) Reg(A) false) Branch(PL ".d") Label(".d")
      Return(false false false false))");
    const auto want = function(R"(
      Mov(Data("x" 1) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_branch_to_next_drop(in)) == dump(want));
  }
  SUBCASE("a label something else names stays") {
    const auto in = function(R"(
      Jump(".d" []) Branch(PL ".d") Label(".d") Return(false false false false))");
    const auto want = function(R"(
      Jump(".d" []) Label(".d") Return(false false false false))");
    CHECK(dump(apply_branch_to_next_drop(in)) == dump(want));
  }
  SUBCASE("a second branch on the same condition is never taken") {
    const auto in = function(R"(
      Branch(NE ".a") Branch(NE ".b") Return(false false false false)
      Label(".a") Label(".b") Return(false false false false))");
    const auto want = function(R"(
      Branch(NE ".a") Return(false false false false)
      Label(".a") Label(".b") Return(false false false false))");
    CHECK(dump(apply_branch_to_next_drop(in)) == dump(want));
  }
  SUBCASE("a jump past a run of labels") {
    const auto in = function(R"(
      Jump(".b" []) Label(".a") Label(".b") Return(false false false false))");
    const auto want = function(R"(
      Label(".a") Label(".b") Return(false false false false))");
    CHECK(dump(apply_branch_to_next_drop(in)) == dump(want));
  }
}

TEST_CASE("branch_through_jump retargets through a trampoline") {
  SUBCASE("the trampoline goes when nothing falls into it") {
    const auto in = function(R"(
      Label(".top") Inc(Reg(X)) Branch(NE ".t") Return(false false false false)
      Label(".t") Jump(".top" []))");
    const auto want = function(R"(
      Label(".top") Inc(Reg(X)) Branch(NE ".top") Return(false false false false))");
    CHECK(dump(apply_branch_through_jump(in)) == dump(want));
  }
  SUBCASE("a cycle is left alone") {
    const auto in = function(R"(
      Branch(EQ ".a") Return(false false false false)
      Label(".a") Jump(".b" []) Label(".b") Jump(".a" []))");
    CHECK(dump(apply_branch_through_jump(in)) == dump(in));
  }
}

TEST_CASE("branch_thread follows a branch on the same flag") {
  SUBCASE("the opposite condition goes past, with a new label") {
    const auto in = function(R"(
      Branch(CS ".c") Compare(Reg(X) Imm(1)) Dec(Reg(X)) Label(".c")
      Branch(CC ".out") Inc(Data("iob" 4)) Label(".out") Return(false false false false))");
    const auto want = function(R"(
      Branch(CS ".thread@0") Compare(Reg(X) Imm(1)) Dec(Reg(X)) Label(".c")
      Branch(CC ".out") Label(".thread@0") Inc(Data("iob" 4)) Label(".out")
      Return(false false false false))");
    CHECK(dump(apply_branch_thread(in)) == dump(want));
  }
  SUBCASE("the label number follows the largest in the program") {
    const auto in = function(R"(
      Label(".thread@7") Branch(EQ ".c") Return(false false false false) Label(".c")
      Branch(NE ".x") Return(false false false false) Label(".x") Return(false false false false))");
    const auto out = apply_branch_thread(in);
    CHECK(dump(out).find(".thread@8") != std::string::npos);
  }
}

TEST_CASE("branch_value_thread tests a byte once") {
  const auto in = function(R"(
    Mov(Data("b" 1) Reg(A) false) Branch(NE ".L") Mov(Data("b" 0) Reg(A) false)
    Compare(Reg(A) Imm(2)) Branch(NE ".L") Return(false false false false) Label(".L")
    Mov(Data("b" 1) Reg(A) false) Branch(NE ".M") Mov(Data("b" 0) Reg(A) false)
    Compare(Reg(A) Imm(4)) Branch(NE ".M") Mov(Imm(1) Reg(A) false)
    Return(true false false false) Label(".M") Mov(Imm(0) Reg(A) false)
    Return(true false false false))");
  const auto want = function(R"(
    Mov(Data("b" 1) Reg(A) false) Branch(NE ".M") Mov(Data("b" 0) Reg(A) false)
    Compare(Reg(A) Imm(2)) Branch(NE ".vthread@0") Return(false false false false)
    Label(".L") Mov(Data("b" 1) Reg(A) false) Branch(NE ".M")
    Mov(Data("b" 0) Reg(A) false) Label(".vthread@0") Compare(Reg(A) Imm(4))
    Branch(NE ".M") Mov(Imm(1) Reg(A) false) Return(true false false false) Label(".M")
    Mov(Imm(0) Reg(A) false) Return(true false false false))");
  CHECK(dump(apply_branch_value_thread(in, kCtx)) == dump(want));
  SUBCASE("a store forgets what the branch decided") {
    const auto in2 = function(R"(
      Mov(Data("b" 1) Reg(A) false) Branch(NE ".L") Mov(Reg(X) Data("b" 1) false)
      Jump(".L" []) Label(".L") Mov(Data("b" 1) Reg(A) false) Branch(NE ".M")
      Return(false false false false) Label(".M") Return(false false false false))");
    const auto want2 = function(R"(
      Mov(Data("b" 1) Reg(A) false) Branch(NE ".M") Mov(Reg(X) Data("b" 1) false)
      Jump(".L" []) Label(".L") Mov(Data("b" 1) Reg(A) false) Branch(NE ".M")
      Return(false false false false) Label(".M") Return(false false false false))");
    CHECK(dump(apply_branch_value_thread(in2, kCtx)) == dump(want2));
  }
}

TEST_CASE("branch_value_thread passes the compares that a chain fell through") {
  // The `JMP .chain` comes where b differs from 1 and from 2, so it goes
  // straight to the compare with 3. The `BNE .chain` comes where nothing
  // is known of b.
  const auto in = function(R"(
    Mov(Data("c" 0) Reg(A) false) Branch(NE ".chain")
    Mov(Data("b" 0) Reg(A) false) Compare(Reg(A) Imm(1)) Branch(EQ ".one")
    Compare(Reg(A) Imm(2)) Branch(EQ ".one") Jump(".chain" []) Label(".one")
    Return(false false false false) Label(".chain") Mov(Data("b" 0) Reg(A) false)
    Compare(Reg(A) Imm(1)) Branch(EQ ".x") Compare(Reg(A) Imm(2)) Branch(EQ ".x")
    Compare(Reg(A) Imm(3)) Branch(EQ ".x") Return(false false false false) Label(".x")
    Return(true false false false))");
  const auto want = function(R"(
    Mov(Data("c" 0) Reg(A) false) Branch(NE ".chain")
    Mov(Data("b" 0) Reg(A) false) Compare(Reg(A) Imm(1)) Branch(EQ ".one")
    Compare(Reg(A) Imm(2)) Branch(EQ ".one") Jump(".vthread@0" []) Label(".one")
    Return(false false false false) Label(".chain") Mov(Data("b" 0) Reg(A) false)
    Compare(Reg(A) Imm(1)) Branch(EQ ".x") Compare(Reg(A) Imm(2)) Branch(EQ ".x")
    Label(".vthread@0") Compare(Reg(A) Imm(3)) Branch(EQ ".x") Return(false false false false)
    Label(".x") Return(true false false false))");
  CHECK(dump(apply_branch_value_thread(in, kCtx)) == dump(want));
}

TEST_CASE("branch_value_thread sends a branch that is never taken to the next instruction") {
  const auto in = function(R"(
    Mov(Imm(1) Reg(A) false) Branch(EQ ".x") Return(true false false false) Label(".x")
    Mov(Imm(2) Reg(A) false) Return(true false false false))");
  const auto want = function(R"(
    Mov(Imm(1) Reg(A) false) Branch(EQ ".vthread@0") Label(".vthread@0")
    Return(true false false false) Label(".x") Mov(Imm(2) Reg(A) false)
    Return(true false false false))");
  CHECK(dump(apply_branch_value_thread(in, kCtx)) == dump(want));
}

TEST_CASE("branch_value_thread leaves a way into a keep loop on the loop's label") {
  // A is 1 at the `JMP`, so the `BEQ` is decided, and the `JMP` could go
  // straight to `.x`, which would leave `.top` with nothing that names it.
  const auto with_target = [](const std::string& top) {
    return function(R"(
      Mov(Imm(1) Reg(A) false) Jump(")" + top + R"(" []) Label(")" + top + R"(")
      Compare(Reg(A) Imm(1)) Branch(EQ ".x") Mov(Imm(2) Reg(A) false) Jump(")" + top + R"(" []) Label(".x")
      Return(false false false false))");
  };
  const auto in = with_target(".loop@1_keep2_start");
  CHECK(dump(apply_branch_value_thread(in, kCtx)) == dump(in));
  const std::string threaded = dump(apply_branch_value_thread(with_target(".top"), kCtx));
  CHECK(threaded.find("Jump(\".x\" [])") != std::string::npos);
  SUBCASE("a loop the walk enters by a branch it decided") {
    // The `JMP .a` reaches the loop's label through the `BEQ`, and the
    // walk goes on past the loop's test to the `INC`, which has no label
    // of the loop before it. The `BEQ .x` is never taken, so it goes to
    // the `INC` in both programs.
    const auto entered = [](const std::string& top) {
      return function(R"(
        Mov(Imm(1) Reg(A) false) Jump(".a" []) Label(".a") Compare(Reg(A) Imm(1))
        Branch(EQ ")" + top + R"(") Return(false false false false) Label(")" + top + R"(")
        Compare(Reg(A) Imm(2)) Branch(EQ ".x") Inc(Data("b" 0)) Jump(")" + top + R"(" [])
        Label(".x") Return(false false false false))");
    };
    const std::string kept = dump(apply_branch_value_thread(entered(".loop@1_keep2_start"), kCtx));
    CHECK(kept.find("Jump(\".loop@1_keep2_start\" [])") != std::string::npos);
    CHECK(kept.find("Jump(\".vthread@") == std::string::npos);
    const std::string free = dump(apply_branch_value_thread(entered(".top"), kCtx));
    CHECK(free.find("Jump(\".vthread@0\" [])") != std::string::npos);
  }
}

TEST_CASE("branch_value_thread sends the way a branch falls through past a test it decides") {
  // Where the `BEQ .t` falls through, A is 0 after the `LDA #0`, so the
  // `BEQ .z` is taken, and the `JMP .z` leaves the `LDA #0` and the
  // `BEQ .z` unreachable.
  const auto in = function(R"(
    Mov(Data("b" 0) Reg(A) false) Compare(Reg(A) Imm(1)) Branch(EQ ".t")
    Mov(Imm(0) Reg(A) false) Branch(EQ ".z") Label(".t") Mov(Imm(5) Reg(A) false)
    Return(true false false false) Label(".z") Return(false false false false))");
  const auto want = function(R"(
    Mov(Data("b" 0) Reg(A) false) Compare(Reg(A) Imm(1)) Branch(EQ ".t") Jump(".z" [])
    Mov(Imm(0) Reg(A) false) Branch(EQ ".z") Label(".t") Mov(Imm(5) Reg(A) false)
    Return(true false false false) Label(".z") Return(false false false false))");
  CHECK(dump(apply_branch_value_thread(in, kCtx)) == dump(want));
  SUBCASE("the code it falls into ends at another label") {
    // `.u` may have other ways in, so a `JMP` would only add bytes.
    const auto other = function(R"(
      Mov(Data("b" 0) Reg(A) false) Compare(Reg(A) Imm(1)) Branch(EQ ".t")
      Mov(Imm(0) Reg(A) false) Branch(EQ ".z") Label(".u") Label(".v") Return(false false false false)
      Label(".t") Mov(Imm(5) Reg(A) false) Return(true false false false) Label(".z")
      Return(false false false false))");
    CHECK(dump(apply_branch_value_thread(other, kCtx)) == dump(other));
  }
}

TEST_CASE("tail_call makes a call and a return a jump") {
  const auto in = function(R"(
    Call("g" ["A"] [] None) Return(true false false false) Jump(".r" []) Label(".r")
    Return(false false false false) Call("h" [] [] None) Ret(0 2 false false [] false false))");
  const auto want = function(R"(
    Jump("g" ["A"]) Return(false false false false) Label(".r")
    Return(false false false false) Call("h" [] [] None) Ret(0 2 false false [] false false))");
  CHECK(dump(apply_tail_call(in)) == dump(want));
}

TEST_CASE("tail_call keeps a call whose callee preserves a register the return hands back") {
  // X, the result's high byte, comes from the `LDX #0` before the call,
  // since h0 leaves X alone. Liveness takes X to be dead at a jump out of
  // the function, so a `JMP h0` would let a later pass drop the load.
  const auto kept = function(R"(
    Mov(Imm(0) Reg(X) false) Call("h0" [] ["X"] None) Return(true true false false))");
  CHECK(dump(apply_tail_call(kept)) == dump(kept));
  // A callee that changes X hands back its own X, so the jump is right.
  const auto in = function(R"(
    Mov(Imm(0) Reg(X) false) Call("h0" [] [] None) Return(true true false false))");
  const auto want = function(R"(
    Mov(Imm(0) Reg(X) false) Jump("h0" []))");
  CHECK(dump(apply_tail_call(in)) == dump(want));
}

TEST_CASE("tail_merge branches to one copy of a return tail") {
  const auto in = function(R"(
    Compare(Reg(A) Imm(1)) Branch(CS ".L") Mov(Imm(0) Reg(X) false)
    Mov(Reg(X) Reg(A) false) Return(true true false false) Label(".L")
    Compare(Reg(A) Imm(2)) Branch(CS ".N") Mov(Imm(1) Reg(A) false)
    Return(true true false false) Label(".N") Mov(Imm(0) Reg(X) false)
    Mov(Reg(X) Reg(A) false) Return(true true false false))");
  const auto want = function(R"(
    Compare(Reg(A) Imm(1)) Branch(CC ".N") Label(".L") Compare(Reg(A) Imm(2))
    Branch(CS ".N") Mov(Imm(1) Reg(A) false) Return(true true false false) Label(".N")
    Mov(Imm(0) Reg(X) false) Mov(Reg(X) Reg(A) false) Return(true true false false))");
  CHECK(dump(apply_tail_merge(in)) == dump(want));
}

TEST_CASE("cross_jump shares the instructions before two jumps") {
  const auto in = function(R"(
    Branch(NE ".x4") ArithmeticShiftLeft(Data("n" 0)) RotateLeft(Data("n" 1))
    Jump(".end" []) Label(".x4") ArithmeticShiftLeft(Data("n" 0))
    RotateLeft(Data("n" 1)) ArithmeticShiftLeft(Data("n" 0)) RotateLeft(Data("n" 1))
    Jump(".end" []) Label(".end") Return(false false false false))");
  // The first copy sits right after the branch over it, so it goes with
  // its jump, and the branch, inverted, goes to the second.
  const auto want = function(R"(
    Branch(EQ ".xjump@0") Label(".x4") ArithmeticShiftLeft(Data("n" 0))
    RotateLeft(Data("n" 1)) Label(".xjump@0") ArithmeticShiftLeft(Data("n" 0))
    RotateLeft(Data("n" 1)) Jump(".end" []) Label(".end") Return(false false false false))");
  CHECK(dump(apply_cross_jump(in)) == dump(want));
}

TEST_CASE("join_sink moves the store each arm of an if chain ends with to the join") {
  const auto in = function(R"(
    Branch(MI ".a") Branch(CS ".b") Label(".a") Mov(Imm(255) Data("s" 0) false)
    Jump(".end2" []) Label(".b") Branch(EQ ".c") Mov(Imm(1) Data("s" 0) false)
    Jump(".end1" []) Label(".c") Mov(Imm(0) Data("s" 0) false) Label(".end1") Label(".end2")
    Call("step" [] [] None) Return(false false false false))");
  const auto want = function(R"(
    Branch(MI ".a") Branch(CS ".b") Label(".a") Mov(Imm(255) Reg(A) false)
    Jump(".end2" []) Label(".b") Branch(EQ ".c") Mov(Imm(1) Reg(A) false)
    Jump(".end1" []) Label(".c") Mov(Imm(0) Reg(A) false) Label(".end1") Label(".end2")
    Mov(Reg(A) Data("s" 0) false) Call("step" [] [] None) Return(false false false false))");
  CHECK(dump(apply_join_sink(in)) == dump(want));
}

TEST_CASE("join_sink sends the ways in without the store past it") {
  const auto in = function(R"(
    Mov(Reg(A) Data("s" 0) false) Branch(EQ ".end") Branch(MI ".x")
    Mov(Reg(A) Data("s" 0) false) Jump(".end" []) Label(".x") Mov(Reg(X) Data("s" 0) false)
    Jump(".end" []) Mov(Reg(A) Data("s" 0) false) Label(".end")
    Return(false false false false))");
  const auto want = function(R"(
    Mov(Reg(A) Data("s" 0) false) Branch(EQ ".sink@0") Branch(MI ".x") Jump(".end" [])
    Label(".x") Mov(Reg(X) Data("s" 0) false) Jump(".sink@0" []) Label(".end")
    Mov(Reg(A) Data("s" 0) false) Label(".sink@0") Return(false false false false))");
  CHECK(dump(apply_join_sink(in)) == dump(want));
}

TEST_CASE("join_sink leaves a join it can't move a copy into") {
  SUBCASE("the fall-through has no copy") {
    const auto in = function(R"(
      Branch(EQ ".x") Mov(Reg(A) Data("s" 0) false) Jump(".end" []) Label(".x")
      Mov(Reg(A) Data("s" 0) false) Jump(".end" []) Call("f" [] [] None) Label(".end")
      Return(false false false false))");
    CHECK(dump(apply_join_sink(in)) == dump(in));
  }
  SUBCASE("the join is the function's start") {
    // Callers enter at `.loop` without the `STA s` that both jumps share.
    const auto in = function(R"(
      Label(".loop") Branch(EQ ".x") Mov(Imm(1) Data("s" 0) false) Jump(".loop" [])
      Label(".x") Mov(Imm(2) Data("s" 0) false) Jump(".loop" []))");
    CHECK(dump(apply_join_sink(in)) == dump(in));
  }
  SUBCASE("a label operand names the join") {
    const auto in = function(R"(
      Mov(ImmLabelLow(".end" 0) Data("p" 0) false) Branch(EQ ".x")
      Mov(Reg(A) Data("s" 0) false) Jump(".end" []) Label(".x")
      Mov(Reg(A) Data("s" 0) false) Label(".end") Return(false false false false))");
    CHECK(dump(apply_join_sink(in)) == dump(in));
  }
}

TEST_CASE("branch_hoist moves the setup both ways start with above the branch") {
  const auto in = function(R"(
    Compare(Reg(A) Imm(3)) Branch(CC ".e") Mov(Reg(A) Reg(X) false) Push(Reg(A))
    Mov(Data("t" 0) Reg(Y) false) Inc(Reg(X)) Pop(Reg(A)) Jump("tick" [])
    Label(".e") Mov(Reg(A) Reg(X) false) Push(Reg(A)) Mov(Data("t" 0) Reg(Y) false)
    Inc(Reg(X)) Pop(Reg(A)) Jump("tick_snd" []))");
  const auto want = function(R"(
    Compare(Reg(A) Imm(3)) Mov(Reg(A) Reg(X) false) Push(Reg(A))
    Mov(Data("t" 0) Reg(Y) false) Inc(Reg(X)) Pop(Reg(A)) Branch(CC ".e")
    Jump("tick" []) Label(".e") Jump("tick_snd" []))");
  CHECK(dump(apply_branch_hoist(in)) == dump(want));
}

TEST_CASE("branch_hoist stops at an instruction that changes the branch's flag") {
  SUBCASE("a CLC before a branch on C") {
    const auto in = function(R"(
      Branch(CS ".e") Mov(Data("a" 0) Reg(A) false) ClearCarry Return(false false false false)
      Label(".e") Mov(Data("a" 0) Reg(A) false) ClearCarry Call("f" [] [] None)
      Return(false false false false))");
    const auto want = function(R"(
      Mov(Data("a" 0) Reg(A) false) Branch(CS ".e") ClearCarry Return(false false false false)
      Label(".e") ClearCarry Call("f" [] [] None) Return(false false false false))");
    CHECK(dump(apply_branch_hoist(in)) == dump(want));
  }
  SUBCASE("an INC of A, which is CLC; ADC #1, before a branch on C") {
    const auto in = function(R"(
      Branch(CC ".e") Inc(Reg(A)) Return(false false false false)
      Label(".e") Inc(Reg(A)) Call("f" [] [] None) Return(false false false false))");
    CHECK(dump(apply_branch_hoist(in)) == dump(in));
  }
  SUBCASE("a load before a branch on Z, after a store") {
    const auto in = function(R"(
      Branch(EQ ".e") Mov(Reg(A) Data("s" 0) false) Mov(Data("t" 0) Reg(A) false)
      Return(false false false false) Label(".e") Mov(Reg(A) Data("s" 0) false)
      Mov(Data("t" 0) Reg(A) false) Call("f" [] [] None) Return(false false false false))");
    const auto want = function(R"(
      Mov(Reg(A) Data("s" 0) false) Branch(EQ ".e") Mov(Data("t" 0) Reg(A) false)
      Return(false false false false) Label(".e") Mov(Data("t" 0) Reg(A) false)
      Call("f" [] [] None) Return(false false false false))");
    CHECK(dump(apply_branch_hoist(in)) == dump(want));
  }
  SUBCASE("a store through a pointer, whose LDY #off sets N and Z") {
    const auto in = function(R"(
      Branch(NE ".e") Mov(Reg(A) Indirect(2) false) Return(false false false false)
      Label(".e") Mov(Reg(A) Indirect(2) false) Call("f" [] [] None)
      Return(false false false false))");
    CHECK(dump(apply_branch_hoist(in)) == dump(in));
  }
}

TEST_CASE("branch_hoist leaves a way that something else enters") {
  SUBCASE("the instruction before the target falls into it") {
    const auto in = function(R"(
      Branch(CC ".e") Mov(Reg(A) Data("s" 0) false) Label(".e")
      Mov(Reg(A) Data("s" 0) false) Return(false false false false))");
    CHECK(dump(apply_branch_hoist(in)) == dump(in));
  }
  SUBCASE("a jump also goes to the target") {
    const auto in = function(R"(
      Branch(CC ".e") Mov(Reg(A) Data("s" 0) false) Return(false false false false)
      Label(".e") Mov(Reg(A) Data("s" 0) false) Jump(".e" []))");
    CHECK(dump(apply_branch_hoist(in)) == dump(in));
  }
  SUBCASE("the fall-through starts with a label") {
    const auto in = function(R"(
      Branch(CC ".e") Label(".f") Mov(Reg(A) Data("s" 0) false) Jump(".f" [])
      Label(".e") Mov(Reg(A) Data("s" 0) false) Return(false false false false))");
    CHECK(dump(apply_branch_hoist(in)) == dump(in));
  }
  SUBCASE("the branch ends a loop's test at its top") {
    // A load between the CPX and the BCS would keep rotate_loop_test
    // from skipping the test on the way into the loop (resurrect in
    // examples/ultima1/out_main.c).
    const auto in = function(R"(
      Mov(Imm(1) Reg(X) false) Label(".top") Compare(Reg(X) Imm(16)) Branch(CS ".out")
      Mov(Imm(0) Reg(A) false) Mov(Reg(A) IndexedData("p" 0 X) false) Inc(Reg(X))
      Jump(".top" []) Label(".out") Mov(Imm(0) Reg(A) false) Mov(Reg(A) Data("s" 0) false)
      Return(false false false false))");
    CHECK(dump(apply_branch_hoist(in)) == dump(in));
  }
}

TEST_CASE("jump_tables dispatches a long compare chain through a table") {
  std::string body = R"(Mov(Data("op" 0) Reg(A) false) )";
  std::string cases;
  for (int k = 1; k <= 10; ++k) {
    const std::string n = std::to_string(k);
    body += "Compare(Reg(A) Imm(" + n + ")) Branch(EQ \".c" + n + "\") ";
    cases += "Label(\".c" + n + "\") Mov(Imm(" + n +
             R"() Reg(A) false) Mov(Reg(A) Data("out" 0) false) Return(false false false false) )";
  }
  body += R"(Jump(".def" []) )" + cases + R"(Label(".def") Return(false false false false))";
  const auto out = apply_jump_tables(function(body));
  const auto& instrs = std::get<ir::Function>(out.top_level[0]).instructions;
  // The bounds check takes the place of the chain, and the table starts
  // at 0, since the smallest constant is 2 or less.
  CHECK(instrs[1] == ir::Type_instruction{ir::Compare{
                         .left = ir::Reg{.reg = ir::A{}}, .right = ir::Imm{.value = 11}}});
  CHECK(instrs[2] == ir::Type_instruction{ir::Branch{.cond = ir::CS{}, .target = ".def"}});
  const auto* table = std::get_if<ir::JumpTable>(&instrs[3]);
  REQUIRE(table != nullptr);
  CHECK(table->table == ".jtab@0");
  CHECK(table->index == "Y");
  CHECK(table->base == 0);
  CHECK(table->targets == std::vector<std::string>{".def", ".c1", ".c2", ".c3",
                                                   ".c4", ".c5", ".c6", ".c7",
                                                   ".c8", ".c9", ".c10"});
  SUBCASE("a chain of six is shorter than its table") {
    std::string short_body = R"(Mov(Data("op" 0) Reg(A) false) )";
    for (int k = 1; k <= 6; ++k) {
      short_body += "Compare(Reg(A) Imm(" + std::to_string(k) + ")) Branch(EQ \".def\") ";
    }
    short_body += R"(Label(".def") Return(false false false false))";
    const auto in = function(short_body);
    CHECK(dump(apply_jump_tables(in)) == dump(in));
  }
}

TEST_CASE("expand_long_branches expands a branch out of reach") {
  std::string body = R"(Branch(EQ ".far") )";
  for (int k = 0; k < 50; ++k) {
    body += R"(Mov(Imm(1) Data("x" 0) false) )";
  }
  body += R"(Label(".far") Return(false false false false))";
  const auto out = expand_long_branches(function(body));
  const auto& instrs = std::get<ir::Function>(out.top_level[0]).instructions;
  CHECK(instrs[0] == ir::Type_instruction{ir::Branch{.cond = ir::NE{}, .target = ".lb_skip@0"}});
  CHECK(instrs[1] == ir::Type_instruction{ir::Jump{.target = ".far"}});
  CHECK(instrs[2] == ir::Type_instruction{ir::Label{.name = ".lb_skip@0"}});
  SUBCASE("a branch out of the function is an internal error") {
    CHECK_THROWS_AS(expand_long_branches(function(R"(Branch(EQ "other"))")),
                    c6502::InternalError);
  }
}

TEST_CASE("expand_long_branches sends a branch out of reach to a JMP to its target in reach") {
  std::string body = R"(Branch(CS ".far") Mov(Imm(1) Data("x" 0) false) Branch(EQ ".far") )";
  for (int k = 0; k < 50; ++k) {
    body += R"(Mov(Imm(1) Data("x" 0) false) )";
  }
  body += R"(Label(".far") Return(false false false false))";
  const auto out = expand_long_branches(function(body));
  const auto& instrs = std::get<ir::Function>(out.top_level[0]).instructions;
  CHECK(instrs[0] == ir::Type_instruction{ir::Branch{.cond = ir::CC{}, .target = ".lb_skip@0"}});
  CHECK(instrs[1] == ir::Type_instruction{ir::Label{.name = ".lb_skip@1"}});
  CHECK(instrs[2] == ir::Type_instruction{ir::Jump{.target = ".far"}});
  CHECK(instrs[3] == ir::Type_instruction{ir::Label{.name = ".lb_skip@0"}});
  CHECK(instrs[5] == ir::Type_instruction{ir::Branch{.cond = ir::EQ{}, .target = ".lb_skip@1"}});
  CHECK(instrs.size() == 4 + 2 + 50 + 2);
}

TEST_CASE("reach_layout moves code that only jumps reach out of a branch's way") {
  // Each store of a constant is `LDA #1; STA x`, 5 bytes.
  const auto stores = [](int n) {
    std::string out;
    for (int k = 0; k < n; ++k) {
      out += R"(Mov(Imm(1) Data("x" 0) false) )";
    }
    return out;
  };
  SUBCASE("a run between a branch and its target goes to the end") {
    // `BEQ .far` has a displacement of 154 with the 151 bytes of `.body`
    // in the way, and 3 without them.
    const auto in = function(R"(Branch(EQ ".far") Branch(NE ".body") Return(false false false false)
      Label(".body") )" + stores(30) + R"(Return(false false false false)
      Label(".far") Mov(Imm(2) Data("x" 0) false) Return(false false false false))");
    const auto want = function(R"(Branch(EQ ".far") Branch(NE ".body") Return(false false false false)
      Label(".far") Mov(Imm(2) Data("x" 0) false) Return(false false false false)
      Label(".body") )" + stores(30) + R"(Return(false false false false))");
    CHECK(dump(apply_reach_layout(in)) == dump(want));
    CHECK(dump(expand_long_branches(want)) == dump(want));
  }
  SUBCASE("the jump to the code after a moved run goes") {
    const auto in = function(R"(Branch(EQ ".far") Branch(NE ".body") Jump(".next" [])
      Label(".body") )" + stores(30) + R"(Return(false false false false)
      Label(".next") Mov(Imm(2) Data("x" 0) false) Label(".far") Return(false false false false))");
    const auto want = function(R"(Branch(EQ ".far") Branch(NE ".body")
      Label(".next") Mov(Imm(2) Data("x" 0) false) Label(".far") Return(false false false false)
      Label(".body") )" + stores(30) + R"(Return(false false false false))");
    CHECK(dump(apply_reach_layout(in)) == dump(want));
  }
  SUBCASE("the run at a branch's target comes in after the branch") {
    // The 151 bytes that `BNE` skips can't move, since the branch falls
    // into them, so `.far` comes in after the branch, which becomes a
    // `BEQ` to the code it fell into.
    const auto in = function(R"(Branch(NE ".far") )" + stores(30) + R"(Return(false false false false)
      Label(".far") Mov(Imm(2) Data("x" 0) false) Return(false false false false))");
    const auto want = function(R"(Branch(EQ ".f@reach@0")
      Label(".far") Mov(Imm(2) Data("x" 0) false) Return(false false false false)
      Label(".f@reach@0") )" + stores(30) + R"(Return(false false false false))");
    CHECK(dump(apply_reach_layout(in)) == dump(want));
  }
  SUBCASE("a tail-call stub at the target stays") {
    // `apply_short_jumps` sends the expanded branch's `JMP` to
    // `internal_error` and drops the stub, so leaving the stub in place
    // costs as much as pulling it in.
    const auto in = function(R"(Branch(CS ".default") )" + stores(30) + R"(Return(false false false false)
      Label(".default") Jump("internal_error" []))");
    CHECK(dump(apply_reach_layout(in)) == dump(in));
  }
  SUBCASE("code that falls into the target stays") {
    const auto in = function(R"(Branch(EQ ".far") Branch(NE ".body") Return(false false false false)
      Label(".body") )" + stores(30) + R"(Label(".far") Return(false false false false))");
    CHECK(dump(apply_reach_layout(in)) == dump(in));
  }
  SUBCASE("a run whose own branch the move puts out of reach stays") {
    // Moved to the end, `.body` would bring `BEQ .far` within reach and
    // put its `BNE .top` out of reach.
    const auto in = function(R"(Label(".top") Branch(EQ ".far") Return(false false false false)
      Label(".body") )" + stores(24) + R"(Branch(NE ".top") Return(false false false false)
      Label(".mid") )" + stores(2) + R"(Label(".far") Return(false false false false))");
    CHECK(dump(apply_reach_layout(in)) == dump(in));
  }
}

// The `.end` of each short_jumps case loads A before its return, since a
// `JMP` to a lone `RTS` becomes the `RTS` itself.
TEST_CASE("short_jumps goes straight to a tail call and shortens jumps") {
  const auto in = function(R"(
    Compare(Reg(A) Imm(16)) Branch(CC ".s") Jump(".default" []) Label(".s")
    JumpTable(".jtab@0" "Y" 0 [".a" ".default"] None) Label(".a") Mov(Imm(0) Reg(A) false)
    Jump(".end" []) Mov(Imm(1) Reg(A) false) Label(".end")
    Mov(Data("w" 0) Reg(A) false) Return(false false false false)
    Label(".default") Jump("internal_error" []))");
  const auto want = function(R"(
    Compare(Reg(A) Imm(16)) Branch(CC ".s") Jump("internal_error" []) Label(".s")
    JumpTable(".jtab@0" "Y" 0 [".a" "internal_error"] None) Label(".a")
    Mov(Imm(0) Reg(A) false) Branch(EQ ".end") Mov(Imm(1) Reg(A) false) Label(".end")
    Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
  CHECK(dump(apply_short_jumps(in)) == dump(want));
}

TEST_CASE("short_jumps branches on the Z of an LDY #k that Y already holds") {
  // `apply_y_peephole` keeps the second `LDY #$00`, though Y holds 0
  // already, since the `BEQ` reads its Z (test_y_peephole.cpp).
  const std::string head = R"(
    Branch(EQ ".t")
    Mov(Imm(0) Reg(Y) false) Mov(Data("x" 0) Reg(A) false) Mov(Imm(0) Reg(Y) false))";
  const std::string tail = R"(Label(".t") Mov(Imm(1) Reg(A) false) Label(".end")
    Mov(Data("w" 0) Reg(A) false) Return(false false false false))";
  CHECK(dump(apply_short_jumps(function(head + R"( Jump(".end" []) )" + tail))) ==
        dump(function(head + R"( Branch(EQ ".end") )" + tail)));
}

TEST_CASE("short_jumps branches on the flags of an LDY #k after a label") {
  // Both ways into `.m` carry Y = $81, and `apply_y_peephole` keeps the
  // `LDY #$81` after it anyway, since the `BNE` reads its Z.
  const std::string head = R"(
    Mov(Imm(129) Reg(Y) false) Mov(Imm(0) Reg(A) false) Branch(CS ".m")
    Mov(Reg(A) Data("x" 0) false) Label(".m") Mov(Imm(129) Reg(Y) false))";
  const std::string tail = R"(Mov(Imm(2) Reg(A) false) Label(".end")
    Mov(Data("w" 0) Reg(A) false) Return(false false false false))";
  CHECK(dump(apply_short_jumps(function(head + R"( Jump(".end" []) )" + tail))) ==
        dump(function(head + R"( Branch(NE ".end") )" + tail)));
  SUBCASE("ways with different values of Y leave the LDY in place") {
    // One way carries Y = 1 and the other Y = 2, so the `LDY #$01` stays
    // and sets Z to 0, and the `JMP` becomes a `BNE`.
    const auto differ = function(R"(
      Mov(Imm(1) Reg(Y) false) Branch(CS ".m") Mov(Imm(2) Reg(Y) false) Label(".m")
      Mov(Imm(1) Reg(Y) false) Jump(".end" []) Mov(Imm(2) Reg(A) false) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    const auto want = function(R"(
      Mov(Imm(1) Reg(Y) false) Branch(CS ".m") Mov(Imm(2) Reg(Y) false) Label(".m")
      Mov(Imm(1) Reg(Y) false) Branch(NE ".end") Mov(Imm(2) Reg(A) false) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(differ)) == dump(want));
  }
  SUBCASE("flags that already hold what the LDY would set") {
    // `LDX #$00` sets Z, and so would the `LDY #$00`, so Z is 1 at the
    // `JMP` whether the text keeps the `LDY` or not.
    const auto agree = function(R"(
      Mov(Imm(0) Reg(Y) false) Branch(CS ".m") Mov(Imm(1) Reg(A) false) Label(".m")
      Mov(Imm(0) Reg(X) false) Mov(Imm(0) Reg(Y) false) Jump(".end" [])
      Mov(Imm(2) Reg(A) false) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    const auto want = function(R"(
      Mov(Imm(0) Reg(Y) false) Branch(CS ".m") Mov(Imm(1) Reg(A) false) Label(".m")
      Mov(Imm(0) Reg(X) false) Mov(Imm(0) Reg(Y) false) Branch(EQ ".end")
      Mov(Imm(2) Reg(A) false) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(agree)) == dump(want));
  }
}

TEST_CASE("short_jumps branches on a flag that every path to the JMP knows") {
  SUBCASE("a store keeps the Z of the constant loaded before it") {
    const auto in = function(R"(
      Branch(EQ ".t") Mov(Imm(1) Reg(A) false) Mov(Reg(A) Data("x" 0) false)
      Jump(".end" []) Label(".t") Mov(Imm(0) Data("x" 0) false) Jump(".end" [])
      Label(".end") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    const auto want = function(R"(
      Branch(EQ ".t") Mov(Imm(1) Reg(A) false) Mov(Reg(A) Data("x" 0) false)
      Branch(NE ".end") Label(".t") Mov(Imm(0) Data("x" 0) false) Branch(EQ ".end")
      Label(".end") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(in)) == dump(want));
  }
  SUBCASE("C from a CLC reaches the JMP past loads and a label only it falls into") {
    const auto in = function(R"(
      Branch(EQ ".t") ClearCarry Label(".m") Mov(Data("x" 0) Reg(A) false)
      Jump(".end" []) Label(".t") Mov(Imm(1) Reg(A) false) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    const auto want = function(R"(
      Branch(EQ ".t") ClearCarry Label(".m") Mov(Data("x" 0) Reg(A) false)
      Branch(CC ".end") Label(".t") Mov(Imm(1) Reg(A) false) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(in)) == dump(want));
  }
  SUBCASE("the paths into a label meet, and a call forgets the flags") {
    const auto meet = function(R"(
      Branch(EQ ".m") Mov(Imm(1) Reg(A) false) Label(".m") Jump(".end" [])
      Label(".end") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(meet)) == dump(meet));
    const auto call = function(R"(
      Mov(Imm(1) Reg(A) false) Call("g" [] [] None) Jump(".end" [])
      Label(".end") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(call)) == dump(call));
  }
  SUBCASE("an LDY #k counts when Y is known to hold another value") {
    const auto in = function(R"(
      Branch(EQ ".t") Mov(Imm(0) Reg(Y) false) Mov(Data("x" 0) Reg(A) false)
      Mov(Imm(1) Reg(Y) false) Jump(".end" []) Label(".t") Mov(Imm(1) Reg(A) false)
      Label(".end") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    const auto want = function(R"(
      Branch(EQ ".t") Mov(Imm(0) Reg(Y) false) Mov(Data("x" 0) Reg(A) false)
      Mov(Imm(1) Reg(Y) false) Branch(NE ".end") Label(".t") Mov(Imm(1) Reg(A) false)
      Label(".end") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(in)) == dump(want));
  }
}

TEST_CASE("short_jumps turns a JMP into a test that is a lone branch into the inverted branch") {
  // counter_step_sink drops the load of a test whose flags the counter's
  // step and the loop's entry both set, which leaves the branch alone.
  SUBCASE("on N and Z") {
    const auto in = function(R"(
      Mov(Data("cnt" 0) Reg(A) false) Mov(Reg(A) Data("i" 0) false) Jump(".test" [])
      Label(".body") Inc(Data("p" 0)) Dec(Data("i" 0)) Label(".test") Branch(NE ".body")
      Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    const auto want = function(R"(
      Mov(Data("cnt" 0) Reg(A) false) Mov(Reg(A) Data("i" 0) false) Branch(EQ ".f@test@0")
      Label(".body") Inc(Data("p" 0)) Dec(Data("i" 0)) Label(".test") Branch(NE ".body")
      Label(".f@test@0") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(in)) == dump(want));
  }
  SUBCASE("on C, which the JMP leaves as the code before it set it") {
    const auto in = function(R"(
      Compare(Reg(A) Imm(9)) Jump(".test" []) Label(".body") Inc(Data("p" 0))
      Compare(Reg(A) Data("q" 0)) Label(".test") Branch(CC ".body")
      Label(".out") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    const auto want = function(R"(
      Compare(Reg(A) Imm(9)) Branch(CS ".out") Label(".body") Inc(Data("p" 0))
      Compare(Reg(A) Data("q" 0)) Label(".test") Branch(CC ".body")
      Label(".out") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(in)) == dump(want));
  }
  SUBCASE("not when the branch goes elsewhere than right after the JMP") {
    const auto in = function(R"(
      Mov(Data("cnt" 0) Reg(A) false) Jump(".test" []) Label(".body")
      Inc(Data("p" 0)) Label(".top") Inc(Data("q" 0)) Label(".test") Branch(NE ".top")
      Branch(VS ".body") Mov(Data("w" 0) Reg(A) false) Return(false false false false))");
    CHECK(dump(apply_short_jumps(in)) == dump(in));
  }
}

TEST_CASE("short_jumps leaves the N/Z return promise checking as it did") {
  // `f` promises to return its byte with N and Z set from it. The walk
  // of `check_nz_returns` takes a `BNE` in place of the `JMP` after
  // `LDX #1` to fall through into `.a` with N and Z from X, and the
  // `RTS` there would then fail the check.
  const NameSet promised = {"f"};
  const auto in = function(R"(
    Mov(Data("x" 0) Reg(A) false) Branch(EQ ".a") Mov(Imm(1) Reg(X) false)
    Mov(Reg(X) Data("y" 0) false) Jump(".end" []) Label(".a") Return(true false false false)
    Label(".end") Mov(Data("w" 0) Reg(A) false) Return(true false false false))");
  const auto out = apply_short_jumps(in, promised);
  CHECK(dump(out) == dump(in));
  CHECK_NOTHROW(check_nz_returns(out, promised));
  CHECK_THROWS_AS(check_nz_returns(apply_short_jumps(in), promised), c6502::InternalError);
  SUBCASE("a JMP with N and Z from A still becomes a branch") {
    const auto from_a = function(R"(
      Mov(Data("x" 0) Reg(A) false) Branch(EQ ".a") Mov(Imm(1) Reg(A) false)
      Mov(Reg(A) Data("y" 0) false) Jump(".end" []) Label(".a") Return(true false false false)
      Label(".end") Mov(Data("w" 0) Reg(A) false) Return(true false false false))");
    const auto branched = apply_short_jumps(from_a, promised);
    CHECK(dump(branched) != dump(from_a));
    CHECK_NOTHROW(check_nz_returns(branched, promised));
  }
  SUBCASE("the N and Z a promised callee leaves aren't taken as known") {
    const auto call = function(R"(
      Mov(Imm(1) Reg(A) false) Call("g" [] [] None) Jump(".end" []) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(true false false false))");
    CHECK(dump(apply_short_jumps(call, NameSet{"f", "g"})) == dump(call));
  }
  SUBCASE("code that the check doesn't reach stays unreached") {
    // Only the dead loop's own branch names `.dead`, so the check never
    // walks it. A `BNE` in place of the `JMP` would fall into it with N
    // and Z from A, and its tail call of `g`, which makes no promise,
    // would fail the check.
    const auto dead = function(R"(
      Mov(Imm(1) Reg(A) false) Mov(Reg(A) Data("y" 0) false) Jump(".end" [])
      Label(".dead") Branch(NE ".dead") Jump("g" []) Label(".end")
      Mov(Data("w" 0) Reg(A) false) Return(true false false false))");
    const auto kept = apply_short_jumps(dead, promised);
    CHECK(dump(kept) == dump(dead));
    CHECK_NOTHROW(check_nz_returns(kept, promised));
  }
}

TEST_CASE("shared_tails moves a common tail into a function of its own") {
  const std::string tail = R"(
    Mov(Reg(A) Data("__zpabi_store__v_0" 0) false) Mov(Imm(0) Reg(A) false)
    Mov(Reg(A) Data("__zpabi_store__v_1" 0) false) Jump("store" []))";
  const auto in = top_level(R"(Function("g" true [] [Mov(Data("x" 0) Reg(A) false) )" +
                          tail + R"(]) Function("h" true [] [Mov(Data("y" 0) Reg(A) false) )" +
                          tail + "])");
  const auto want = top_level(R"(
    Function("g" true [] [Mov(Data("x" 0) Reg(A) false) Jump("g@tail0" ["A" "X" "Y"])])
    Function("g@tail0" false [] [)" + tail + R"(])
    Function("h" true [] [Mov(Data("y" 0) Reg(A) false) Jump("g@tail0" ["A" "X" "Y"])]))");
  std::vector<NewFunction> made;
  CHECK(dump(apply_shared_tails(in, nullptr, {}, &made)) == dump(want));
  CHECK(made == std::vector<NewFunction>{{"g@tail0", "g"}});
}

TEST_CASE("outline_runs calls a run that two functions repeat") {
  const std::string setup = R"(
    Mov(Data("ops" 2) Reg(A) false) Mov(Reg(A) Data("__zpabi_cs__b_0" 0) false)
    Mov(Data("ops" 3) Reg(A) false) Mov(Reg(A) Data("__zpabi_cs__b_1" 0) false)
    Call("cs" [] [] None))";
  const auto in = top_level(R"(Function("g" true [] [)" + setup +
                          R"( Mov(Reg(A) Data("r" 0) false) Return(false false false false)])
    Function("h" true [] [)" + setup +
                          R"( Mov(Reg(A) Data("s" 0) false) Return(false false false false)]))");
  const auto want = top_level(R"(
    Function("g" true [] [Call("g@run0" [] [] None) Mov(Reg(A) Data("r" 0) false)
      Return(false false false false)])
    Function("g@run0" false [] [
      Mov(Data("ops" 2) Reg(A) false) Mov(Reg(A) Data("__zpabi_cs__b_0" 0) false)
      Mov(Data("ops" 3) Reg(A) false) Mov(Reg(A) Data("__zpabi_cs__b_1" 0) false)
      Jump("cs" [])])
    Function("h" true [] [Call("g@run0" [] [] None) Mov(Reg(A) Data("s" 0) false)
      Return(false false false false)]))");
  std::vector<NewFunction> made;
  CHECK(dump(apply_outline_runs(in, nullptr, {}, &made)) == dump(want));
  CHECK(made == std::vector<NewFunction>{{"g@run0", "g"}});
}

TEST_CASE("slot_coalescing gives a copy of a parameter the parameter's slot") {
  const auto in = function(R"(
    Mov(Data("__zpabi_m__a_0" 0) Reg(A) false) Mov(Reg(A) Data("__local_m__a_0" 0) false)
    ArithmeticShiftLeft(Data("__local_m__a_0" 0)) Mov(Data("__local_m__a_0" 0) Reg(A) false)
    Return(true false false false))", "m");
  const auto want = function(R"(
    Mov(Data("__zpabi_m__a_0" 0) Reg(A) false) ArithmeticShiftLeft(Data("__zpabi_m__a_0" 0))
    Mov(Data("__zpabi_m__a_0" 0) Reg(A) false) Return(true false false false))", "m");
  const AbiLayouts abi = {{"m", ZpLayout{.slot_symbols = {"__zpabi_m__a_0"}}}};
  const SymbolAddrs slots = {{"__zpabi_m__a_0", 0x80}, {"__local_m__a_0", 0x81}};
  auto [out, written] = apply_slot_coalescing(in, abi, {}, slots);
  CHECK(dump(out) == dump(want));
  CHECK(written == WrittenSlots{{"m", {"__zpabi_m__a_0"}}});
  SUBCASE("a slot in a share is left alone") {
    const std::vector<SlotShare> shares = {
        SlotShare{.members = {{"m", {"__zpabi_m__a_0"}}}}};
    auto [same, none] = apply_slot_coalescing(in, abi, shares, slots);
    CHECK(dump(same) == dump(in));
    CHECK(none.empty());
  }
  // A sweep can make the copy after callers of m were rewritten on the
  // strength of m's summary, which then left the slot alone.
  SUBCASE("a slot that m's callers were promised it leaves alone") {
    const CallWrites promised = {{"m", {MemLoc{.kind = MemLoc::Kind::kHardwareStack}}}};
    auto [same, none] = apply_slot_coalescing(in, abi, {}, slots, &promised);
    CHECK(dump(same) == dump(in));
    CHECK(none.empty());
  }
  SUBCASE("a slot that m's summary already counts as written") {
    const CallWrites promised = {
        {"m", {MemLoc{.kind = MemLoc::Kind::kOperand,
                      .op = ir::Data{.name = "__zpabi_m__a_0", .offset = 0}}}}};
    auto [merged, slots_written] = apply_slot_coalescing(in, abi, {}, slots, &promised);
    CHECK(dump(merged) == dump(want));
  }
}

TEST_CASE("ret_slot_coalescing keeps a copy of F@ret in F@ret") {
  const auto in = top_level(R"(
    StaticVariable("g@ret" false [ZeroInit(2)])
    Function("g" true [] [Mov(Imm(1) Reg(A) false) Mov(Reg(A) Data("g@ret" 0) false)
      Mov(Reg(A) Data("g@ret" 1) false) Return(false false false false)])
    Function("f" true [] [Call("g" [] [] None) Mov(Data("g@ret" 0) Reg(A) false)
      Mov(Reg(A) Data("__local_f__p_0" 0) false) Mov(Data("g@ret" 1) Reg(A) false)
      Mov(Reg(A) Data("__local_f__p_1" 0) false) Inc(Data("__local_f__p_0" 0))
      Mov(Data("__local_f__p_0" 0) Reg(A) false) Mov(Data("__local_f__p_1" 0) Reg(X) false)
      Return(true true false false)]))");
  const auto want = top_level(R"(
    StaticVariable("g@ret" false [ZeroInit(2)])
    Function("g" true [] [Mov(Imm(1) Reg(A) false) Mov(Reg(A) Data("g@ret" 0) false)
      Mov(Reg(A) Data("g@ret" 1) false) Return(false false false false)])
    Function("f" true [] [Call("g" [] [] None) Mov(Data("g@ret" 0) Reg(A) false)
      Mov(Reg(A) Data("g@ret" 0) false) Mov(Data("g@ret" 1) Reg(A) false)
      Mov(Reg(A) Data("g@ret" 1) false) Inc(Data("g@ret" 0))
      Mov(Data("g@ret" 0) Reg(A) false) Mov(Data("g@ret" 1) Reg(X) false)
      Return(true true false false)]))");
  const SymbolAddrs slots = {{"__local_f__p_0", 0x90}, {"__local_f__p_1", 0x91}};
  const SymbolAddrs zp = {{"g@ret", 0x40}};
  CHECK(dump(apply_ret_slot_coalescing(in, slots, zp, NameSet{"f"})) == dump(want));
  CHECK(dump(apply_ret_slot_coalescing(in, slots, zp, NameSet{})) == dump(in));
}

TEST_CASE("copy_through_index copies a byte through X while A is parked") {
  const auto in = function(R"(
    Mov(Reg(A) Data("__local_f__t" 0) false) Mov(Data("m" 0) Reg(A) false)
    Mov(Reg(A) Data("d" 0) false) Mov(Data("__local_f__t" 0) Reg(A) false)
    Compare(Reg(A) Imm(3)) Branch(EQ ".x") Return(false false false false) Label(".x")
    Return(false false false false))");
  const auto want = function(R"(
    Mov(Data("m" 0) Reg(X) false) Mov(Reg(X) Data("d" 0) false)
    Compare(Reg(A) Imm(3)) Branch(EQ ".x") Return(false false false false) Label(".x")
    Return(false false false false))");
  CHECK(dump(apply_copy_through_index(in, kCtx)) == dump(want));
}

TEST_CASE("json_quote writes a string as Python's json.dumps does") {
  using c6502::passes::registry::json_quote;
  // A backslash, built apart so that no escape below reads as one.
  const std::string bs(1, '\\');
  const std::string q(1, '"');
  const std::string quoted = json_quote("a\"b\\c\n");
  CHECK(quoted == q + "a" + bs + q + "b" + bs + bs + "c" + bs + "n" + q);
  const std::string controls = json_quote("\x01\x7f");
  CHECK(controls == q + bs + "u0001" + bs + "u007f" + q);
  const std::string accent = json_quote("\xc3\xa9");
  CHECK(accent == q + bs + "u00e9" + q);
  const std::string astral = json_quote("\xf0\x9f\x98\x80");
  CHECK(astral == q + bs + "ud83d" + bs + "ude00" + q);
}
