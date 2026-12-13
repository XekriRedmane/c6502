# Plan: one shared analysis of machine state for the asm passes

On 12 Dec 2026 Robert approved moving c6502's asm passes off their
private analyses of machine state and onto shared code that a test can
check against the 6502. He wants this because a pass that writes its
own analysis can forget a case, as `known_constant` did when it read
`Mov(Imm(0), Data(i))` as a plain store although the emitter writes it
as `LDA #0; STA i`. The long-term aim is formally verifiable
optimizations, with each transfer function checked by Z3.

The survey behind this plan is C:/w/u1loop/analysis/shared_analysis_survey.md,
and the research on formal verification, with a Python/Z3 prototype
of the 6502 in C:/w/u1loop/fv/, is C:/w/u1loop/analysis/formal_verification.md.
The survey found 42 passes deriving facts with about 60 private
predicates, and about 30 past miscompile fixes that were a private
analysis missing a case.

## Steps

1. Fix the five bugs the survey confirmed, each by moving the pass
   onto the shared predicates in asm_liveness, with a doctest that
   checks those predicates against the emitter in `sim::Cpu`.
2. Build the effects table, `effects(instr, stage)`, which gives the
   registers, flags, and memory each IR instruction reads and writes
   as the emitter writes it. Rebuild `kills_a`, `sets_flags`, and the
   other shared predicates on it. A ctest runs every instruction kind
   and operand form in `sim::Cpu` against the table, Z3 proves the
   claims where it's linked, and the table is written as JSON for the
   Python prototype to check on its own.
3. Move `loop_invariant_a`, `promote_loop_carried_to_a`,
   `redundant_load`, `redundant_compare`, then `carry_recompute`, then
   the rest of the N/Z group and the X/Y group, onto the table.
4. Build `KnownStateAnalysis`, a forward analysis of the constants,
   addresses, and memory copies held in A, X, Y, and memory, and of C,
   V, and the source of N and Z. Its transfer function forgets
   everything the table says an instruction may write before adding
   what it knows. Move `mem_const_prop`, `memory_value_propagation`,
   `carry_return`, `branch_known_a`, `carry_known`, and `short_jumps`
   onto it, one commit each.

## Progress

Steps 1 and part of 2 and 3 are in main (7b622d2d).
cpp/src/passes/asm_effects.h gives the registers and flags an IR
instruction's emitted code reads and writes, and which register N and
Z reflect. `kills_*`, `sets_flags`, `writes_*`, and `nz_from_after`
are built on it. cpp/tests/test_asm_effects.cpp proves the table on
the 371 forms the emitter accepts, for every starting state, by
running their code on a symbolic 6502 (cpp/tests/symbolic_6502.h)
that executes `sim::Core`, the semantics `sim::Cpu` executes, on
bytes whose bits are BDDs. No solver is involved, because a BDD is
canonical, so equality and dependence are read off the diagrams.
It also runs each form in `sim::Cpu` from 48 random states, which
shows that every write and read the table claims happens.
About 35 asm passes take their register and flag facts from it, and
their private predicates are gone. Moving asm_liveness's register
reads and flag walks onto it dropped 804 `CMP #$00` and 48 `CPX #$00`
from golden/.

`memory_effects` in asm_effects.h gives the memory each form reads
and writes, as `MemLoc`s. A location is an operand's byte, a byte the
code reaches without naming it (FP, SSP, DPTR, a pointer's two bytes,
and the byte at $80), the hardware stack, or the bytes a call may read
or write. cpp/tests/test_memory_effects.cpp proves on the symbolic
6502, for the 366 forms the emitter accepts, that the code writes no
byte outside the listed writes and reads no byte outside the listed
reads, with FP, SSP, DPTR, and the pointer at $80 holding $0100 to
$FEFF. It refutes eleven tables that each miss a byte. The same file
proves each answer of `may_alias` that two bytes are apart, or names
the assumption behind it. The assumptions are that FP and SSP point at
$0800 or above, that a frame and the bytes passed on the soft stack
are apart, and that no pointer points into page 1, the register pool,
or the runtime's bytes. `writes_memory`, `reads_memory`, and
`overwrites` in asm_aliasing.h answer from the table. asm_licm,
asm_dead_store, index_inc_cmp_y, element_in_place, park_slot,
adc_commute, redundant_compare, loop_invariant_a, join_store,
carry_branch_fold, and bcd_in_place take the memory an instruction
reads or writes from them.

Still to do in steps 2 and 3:
- The passes that still compare operands with `may_alias` themselves.
  copy_first, asm_remat, and transfer_pm1_store compare two stores'
  destinations, or a store's destination behind a list of the kinds
  they allow. branch_value_thread, carry_recompute, rotate_loop_test,
  redundant_load, and pointer_self_store follow values in memory, and
  belong with step 4's memory facts.
- A stage for forms before register allocation, such as
  `Compare(Pseudo, Pseudo)`, which the emitter rejects. Until then the
  register allocator and `apply_coloring` read registers with
  `operands_read_index_reg` and `index_reg_dead_before_allocation`.
- `Ret`'s teardown, which overwrites X and Y and which the table and
  its proof leave out, so register_promises counts it itself.
- Passes that keep a rule of their own on purpose: short_jumps and
  `sets_up_y` model code size and setups, counter_to_index_reg treats
  `Ret`, `Return`, and the compound atoms as barriers, and
  dual_index_promotion's `reads_x_value` separates X as an index from
  X as a value.
- The `std::visit` calls with generic lambdas in asm_licm,
  branch_value_thread, shift_in_a, and a few other passes, which
  passes/CLAUDE.md warns MSVC miscompiled.

`y_peephole` and the register allocator's liveness keep their own
analyses, and only their questions about instruction effects go to
the table.

Step 4 is in part done, for registers and flags only.
cpp/src/passes/known_state.h gives `KnownStateAnalysis`, which follows
the constants and symbol bytes in A, X, and Y, which registers are
equal, C, V, N, and Z, and which register N and Z reflect, with no
memory facts. cpp/tests/test_known_state.cpp proves its transfer
function on the 371 emitted forms with the symbolic 6502, and its
branch refinement and join, and refutes ten wrong versions of them.
`carry_const_fold`, `branch_known_a`, `carry_known`, and `short_jumps`
take their facts from it. `branch_known_a` also settles the branches
whose flags it knows and drops the code that no run reaches, and
drops a transfer between registers that already hold the same value.

Still to do in step 4:
- Memory facts. `mem_const_prop` and `memory_value_propagation` stay
  as they are until the analysis has them. `mem_const_prop`'s value of
  A comes from its memory facts, since a store records A's value for
  the byte and a substitution turns `LDA m` into `LDA #k` partway
  through a block, so a move of A alone would lose facts.
- `short_jumps` turns a `JMP` after an `LDY #k` that Y already holds
  into a branch, and `y_peephole` then keeps the `LDY` for the branch,
  a byte more than the `JMP` with the `LDY` dropped (calls48, stmts59,
  and stmts85 in golden/O/fuzz).
- `y_peephole` keeps an `LDY #k` before every `RTS`, because the text
  doesn't show which functions promise N and Z. That keeps 2 bytes in
  `roam_to` in examples/ultima1/out_world.c and 8 bytes in golden/.
  Passing the promised functions to the emitter would let it drop
  these. Such a list would also have to cover the tails that
  shared_tails makes and the functions that fall_through_order makes
  fall into the next one, since the `RTS` there returns for a promised
  function.
