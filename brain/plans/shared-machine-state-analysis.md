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
the 427 forms the emitter accepts, for every starting state, by
running their code on a symbolic 6502 (cpp/tests/symbolic_6502.h)
that executes `sim::Core`, the semantics `sim::Cpu` executes, on
bytes whose bits are BDDs. No solver is involved, because a BDD is
canonical, so equality and dependence are read off the diagrams.
It also runs each form in `sim::Cpu` from 48 random states, which
shows that every write and read the table claims happens.
The forms include the 64 of `Ret` and `Return`, with each choice of
the result's registers and carry, with no frame and with two frames.
For a `Ret` with a frame, the table gives what its teardown leaves
different for the caller, which is A, X, Y, and the flags, apart from
those that hold the result. The proof takes FP to point into page 5 for these,
since in a state with FP in page 1 the teardown's read of the frame
could take the status it pushed. It refutes seven wrong tables for
the teardown, such as one without the write of X.
register_promises and nz_return take a teardown's writes and its N
and Z from the table.
About 35 asm passes take their register and flag facts from it, and
their private predicates are gone. Moving asm_liveness's register
reads and flag walks onto it dropped 804 `CMP #$00` and 48 `CPX #$00`
from golden/.

`memory_effects` in asm_effects.h gives the memory each form reads
and writes, as `MemLoc`s. A location is an operand's byte, a byte the
code reaches without naming it (FP, SSP, DPTR, a pointer's two bytes,
and the byte at $80), the hardware stack, or the bytes a call may read
or write. cpp/tests/test_memory_effects.cpp proves on the symbolic
6502, for the 427 forms the emitter accepts, that the code writes no
byte outside the listed writes and reads no byte outside the listed
reads, with FP, SSP, DPTR, and the pointer at $80 holding $0100 to
$FEFF. It refutes fifteen tables that each miss a byte, four of them
for a frame teardown. The same file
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
- Passes that keep a rule of their own on purpose: short_jumps and
  `sets_up_y` model code size and setups, counter_to_index_reg treats
  `Ret`, `Return`, and the compound atoms as barriers, and
  dual_index_promotion's `reads_x_value` separates X as an index from
  X as a value.
- The `std::visit` calls with generic lambdas in asm_licm,
  shift_in_a, and a few other passes, which
  passes/CLAUDE.md warns MSVC miscompiled.

`effects(instr, homes)` in asm_effects.h gives the effects of an
instruction before register allocation, while its operands still name
pseudos. `PseudoHomes` gives the homes each pseudo may take, which are
an absolute byte (`ZP` or `Data`), a frame slot, X, and Y. The result
is the union of the table's reads and writes over every coloring in
those homes that the emitter accepts, with the intersection of their
kills and of the registers N and Z reflect. A `Phi` counts as the
union of the moves from its arguments, with no kills. The passes
before allocation (sub1_test_zero_peephole, explicit_index_tests,
backward_copy_propagation, byte_dce, absorb_zero_load, and
apply_coloring) call it with the default homes, a byte of memory for
every pseudo, since the IR is written for that coloring. The asm_liveness
walks (`a_dead_at` and the others) take the homes as well. The
register allocator calls it with the homes it has chosen, the frame
for the names in `frame_names` and an absolute byte for the rest, for
the writes of X and Y in a candidate's live range and for whether X or
Y is live where the candidate is defined. Before it pins a pseudo to X
or Y, it compares the effects of each instruction that names the
pseudo with and without the pin, and refuses the pin when the
register's code reads more, writes X, Y, or V differently, or changes
A, N, Z, or C where one of them is live. For one, `Mov(Reg(X), p)` is
`TXA; TAY` with `p` in Y, which overwrites A.

cpp/tests/test_asm_effects.cpp proves the stage on the 335 forms of
`instructions_before_allocation` and `phis` in
cpp/tests/emitted_forms.h, for each of the 15 choices of homes for
each of two pseudos, which makes 11,703 choices in all. It colors each
form in every way the choice permits, with `ZP`, `Data`, and frame
bytes and X and Y, and proves the 403 colored forms the emitter
accepts on the symbolic 6502. For each, it checks that every location
the code changes is among the stage's writes, that every location
those changes and the memory writes depend on is among its reads, that
no kill's starting value is used, and that N and Z reflect each
register the stage names. It also checks that the stage equals its
definition over those colorings, which shows that the table rejects
the same colored forms as the emitter. It refutes eight wrong stages,
such as one that leaves out the Y of a frame slot's `LDY #`, and one
in which a store of a constant to a pseudo kills A, although `LDX #5`
with the pseudo in X leaves A alone. The two cases take 4 seconds. The
proof makes no assumption about memory, as the table's proof of the
same forms makes none.

`y_peephole` and the register allocator's liveness keep their own
analyses, and only their questions about instruction effects go to
the table and the stage.

cpp/src/passes/known_state.h gives `KnownStateAnalysis`, which follows
the constants and symbol bytes in A, X, and Y, which registers are
equal, C, V, N, and Z, which register N and Z reflect, and up to
`kMaxMemFacts` (64) facts about bytes of memory: a byte's value, the
registers and other bytes that hold the same value, and the bit of it
that C holds. A register or a byte whose value isn't known can carry
the constants it differs from, as an `Excluded` set of up to
`kMaxExcluded` (7) of them. A `CMP #k` and a branch on Z add k on the
way where Z is clear, and the analysis adds 0 where N and Z reflect a
value and Z is clear. The constants spread through the registers and
bytes known to be equal, and a join keeps the constants that both ways
exclude, where a way on which the value is the constant c counts as
excluding every constant but c. A state in which a set excludes the
value its register or byte is known to hold is unreachable. The analysis also
knows N after a `CMP #k` of a register whose value is a constant.
cpp/tests/test_known_state.cpp proves its transfer function, memory
facts and exclusions included, on the emitted forms with the symbolic
6502, and its branch refinement and join, and refutes wrong versions
of them, among them versions that keep "m differs from k" across a
store to m, a store through `(zp),Y`, or an `INC m`, and versions that
keep a copy of the element `tab+1,X` across an `INX` or a store
through `(zp),Y` with Y set to 2. The facts include both bytes of
DPTR.
`carry_const_fold`, `branch_known_a`, `carry_known`, `short_jumps`,
`mem_const_prop`, `carry_recompute`, `pointer_self_store`,
`transfer_pm1_store`, `rotate_loop_test`, `branch_value_thread`, and
`memory_value_propagation`, and `redundant_load` take their facts from
it.
`redundant_load` makes its rewrites in two walks. The first makes those
that leave N and Z as the code they replace leaves them, by the
analysis's facts, and the second drops the loads whose N and Z are
dead, by the liveness of the first walk's output. Its rewrites that
reorder code or keep A build the analysis again after each round.
`redundant_load_after_rmw` stays a pass of its own, since it reads only
the instruction after a read-modify-write and needs no facts.
`memory_value_propagation` rewrites a load whose register already
holds the byte as it rewrites any other load. With both passes on one
analysis, a rule that declined those rewrites saved one byte of
golden/ (stmts97, an `ORA` of a slot in place of an absolute byte), so
the rule was dropped.
A volatile `Mov` keeps the facts about an operand that names a byte of
the compiler's own, a pseudo, a frame or soft-stack byte, or a slot,
when a non-volatile access of the function names that byte too, and
forgets the facts about every other byte it may reach, before the move
and after it. The `is_volatile` bit doesn't say which operand is
volatile, and the rule rests on `kNamedPlainIsOrdinary` in
cpp/tests/memory_addresses.h, that such a byte belongs to no volatile
object. cpp/tests/test_known_state.cpp proves the transfer under that
assumption, and refutes a version that keeps the facts about both
operands and one that keeps the source's facts after the move.
`may_alias` takes two zero-page symbols whose addresses it knows to
alias when the addresses are equal. The zero-page plan gives the slots
of two functions that never run at once the same bytes, and
`slot_coalescing` gives a temporary a byte of another slot, so a store
through one name has to forget the facts under the other.
`memory_value_propagation` gathers the facts about a byte by address,
and before this it read a stale fact of `mix`'s argument slot as the
value of a temporary that `slot_coalescing` had put in `f10`'s slot
(stmts seed 20170).
`branch_value_thread` walks from a branch's target with the analysis's
transfer function and refinement, and it takes a target only after it
has decided a branch on the way. `memory_value_propagation` reads the
bytes that hold the same value as a zero-page byte from the analysis's
equality classes, gathered by address, so that `ZP(n)` and a symbol at
n give one byte. A copy of an `abs,X` element needs no fact of its own,
since the analysis forgets a fact about an `IndexedData` byte when its
index register is written. The pass's check that a slot's stores go
with its reads (`allowed_slot_reads`) is a question of cost, so it
stays in the pass, built on `memory_effects`.

The analysis takes what a call writes from the unit's call summaries
(cpp/src/passes/call_writes.h), which `MayAliasOptions::call_writes`
passes to `may_alias`. A summary lists the bytes a function and the
functions it calls write, and the return address the `JSR` pushes. A
function with an indirect call, a call outside the unit, or a write
through a pointer, a frame, or the soft stack has no summary, and a
call of it may write any byte. The summaries rest on conventions that
call_writes.h states, such as that a call comes back through the
callee's return and that no later pass adds a write.
cpp/tests/test_known_state.cpp proves the transfer of a call with a
summary by running each form that writes memory as the callee's body
in place of the `JSR`, with the summary's locations as the writes
that the conventions of the alias query apply to. It proves 64 such
bodies in about 8 seconds. It refutes a summary without one of the
callee's bytes and one made from the caller's own writes alone, and it
checks that the summary is the same when the body is in a function the
caller calls or tail-calls. cpp/tests/test_call_writes.cpp covers the
cases with no summary. Nothing checks the convention that no later
pass adds a write to a callee. A caller rewritten under a summary
keeps the rewrite if a pass after `memory_value_propagation`, in the
same sweep or after the last sweep, gives the callee a write that the
rewrite depends on. A check like `check_nz_returns`, which compares
each callee's final summary with the summary its callers were
rewritten under and throws an `InternalError` when the final one
names more bytes, would turn such a case into an error.
`copy_first` and `asm_remat` take their store checks from
`writes_memory` with the unit's pointer proof.

Still to do in step 4:
- check-golden takes 19% longer than before the memory facts (92 s
  against 77 s, the medians of three runs on 13 Dec 2026), while an -O
  compile of all of Ultima I's units takes 3% more CPU time and
  out_world.c 2% more. The passes of the peephole sweep that build the
  analysis skip the functions they left unchanged on an earlier run
  (`UnchangedFunctions` in cpp/src/passes/unchanged_functions.h), which
  saves most of the work on a large unit. The small programs of golden/
  have few functions, and most of those change in each sweep. Where the
  rest of check-golden's time goes hasn't been measured.
  `branch_value_thread` builds the analysis for each function it
  doesn't skip, which made check-golden take 89 s against 81 s and an
  -O compile of Ultima I take 2% more CPU time on 16 Dec 2026. An
  unoptimized compile of the three games' units took 14% longer, and
  building the analysis was about three quarters of the pass's time.
  `memory_value_propagation` builds it too, again for each round in
  which a rewrite changed what an instruction writes. The analysis
  forgets and settles memory facts faster than it did, which halved
  each analysis pass's time on golden/fuzz/exprs57.c compiled without
  -O. With both changes, check-golden took 88 s against 89 s before,
  the unoptimized golden manifest 18 s against 19 s, and an -O compile
  of Ultima I 3% more CPU time, on 16 Dec 2026. Most of an analysis's
  time on a large function goes to `settle_memory`, which runs twice
  for each instruction, and one run of it doesn't always reach what
  two do.
- A pass that leaves an instruction at an unreached point as it is
  keeps dead code unrewritten in the unoptimized build, which has no
  pass that drops unreachable code. Deciding more branches made
  golden/unopt 3 KB larger that way.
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
