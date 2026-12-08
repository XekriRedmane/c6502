// The memory liveness of asm_dead_store after a `JumpTable`, which
// `copy_through_index` reads after `apply_jump_tables` has run.
#include "asm_text.h"
#include "doctest.h"
#include "passes/asm_context.h"
#include "passes/copy_through_index.h"

using c6502::asm_text::dump;
using c6502::asm_text::function;

namespace {

const c6502::passes::AsmContext kCtx;

}  // namespace

TEST_CASE("copy_through_index keeps the parking store that a table's second case reads") {
  const auto in = function(R"(
    Mov(Reg(A) Data("__local_f__t" 0) false) Mov(Data("m" 0) Reg(A) false)
    Mov(Reg(A) Data("d" 0) false) Mov(Data("__local_f__t" 0) Reg(A) false)
    Compare(Reg(A) Imm(2)) Branch(CS ".def")
    JumpTable(".t" "Y" 0 [".c0" ".c1"] None)
    Label(".c0") Return(false false false false)
    Label(".c1") Mov(Data("__local_f__t" 0) Reg(A) false) Mov(Reg(A) Data("out" 0) false)
    Return(false false false false)
    Label(".def") Return(false false false false))");
  CHECK(dump(c6502::passes::apply_copy_through_index(in, kCtx)) == dump(in));
}

TEST_CASE("copy_through_index keeps the parking store that the code a table returns to reads") {
  const auto in = function(R"(
    Mov(Reg(A) Data("__local_f__t" 0) false) Mov(Data("m" 0) Reg(A) false)
    Mov(Reg(A) Data("d" 0) false) Mov(Data("__local_f__t" 0) Reg(A) false)
    Compare(Reg(A) Imm(2)) Branch(CS ".def")
    JumpTable(".t" "Y" 0 ["f0" "f1"] ".brk")
    Label(".def") Return(false false false false)
    Label(".brk") Mov(Data("__local_f__t" 0) Reg(A) false) Mov(Reg(A) Data("out" 0) false)
    Return(false false false false))");
  CHECK(dump(c6502::passes::apply_copy_through_index(in, kCtx)) == dump(in));
}
