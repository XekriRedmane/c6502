# cpp/src/passes/CLAUDE.md

[README.md](README.md) describes the passes in this directory, and
[docs/optimizations/](../../../docs/optimizations/README.md) has a
document for each optimization. This file holds the rules for
changing the passes that the code doesn't show.

## Adding or moving a pass

- A new optimization needs a document in docs/optimizations/, an
  entry in both of that README's indexes, and its module in
  `kModules` in cpp/tests/test_optimization_docs.cpp
  ([docs/CLAUDE.md](../../../docs/CLAUDE.md)). The test reads the
  order from `pass_order::listing()`, so it fails when a pass moves
  and the "Pipeline order" list doesn't.
- A peephole goes in `peephole_sweep` in peephole_fixedpoint.cpp, at
  the place the docs list gives it. The fixed point compares whole
  programs, so a pass that finds nothing has to return a program equal
  to its input. One that reports a change it didn't make runs the
  loop into `kPeepholeFixedpointCap` and an `InternalError`.

## Order that the code depends on

- `split_mem_to_mem` runs first in each sweep, because
  `memory_value_propagation` can make a new memory-to-memory `Mov`
  in the middle of a sweep.
- `transfer_pm1_store` runs last in each sweep, after
  `round_trip_load_drop` and `asm_dead_store` have reduced the routing
  through temporaries to a plain `STA M`. Run earlier, it rewrites to
  `STX __local; LDA __local; STA M`, which no later pass simplifies.
- `carry_known` runs after the third peephole fixed point, because
  `transfer_pm1_store` and `cmp_sbc_fusion` match a `SEC` / `CLC` that
  it would drop.
- `slot_coalescing` (and `ret_slot_coalescing` after it) runs after
  every pass that looks for `__local_*` slots, since it renames them.
- `apply_jump_tables` runs after the last `carry_known` and before
  `expand_long_branches`, so that no pass that follows control flow
  meets a `JumpTable`.
- `return_pointers_in_zero_page` runs before `plan_zero_page`, which
  places its `F@ret` objects.

## Invariants that no check enforces

- `apply_dead_a_arith_elimination` has to leave no droppable atom
  behind in one call. A later pass in the same sweep, such as
  `volatile_void_read_cmp`, can extend A's liveness across a rewrite
  and lock a droppable atom in place.
- `branch_to_next_drop` drops an orphaned label in the same sweep as
  its branch, which keeps `flags_dead_at` accurate. `flags_dead_at`
  walks through labels, and the signed-compare lowering depends on
  that, since its `EOR #$80` sits just before `.cmp_novf:` and the
  `BMI` / `BPL` after the label reads it.
- Every pass that enumerates instruction kinds handles
  `DecimalArith` through decimal_arith.h (`reads`, `writes`,
  `operands`, `writes_y`, `map_operands`), or treats it as a barrier
  that clobbers A, Y, the flags, and memory. Nothing may come between
  its `SED` and `CLD`.
- Every pass that walks the call graph takes its edges from
  call_edges.h (`graph_calls`), so a call that abandons its caller is
  left out everywhere alike. README.md lists the callers.
- Every pass that keeps a value in X or Y across a call asks
  `asm_liveness.call_preserves`.
- A pass that follows what Y holds counts an operand lowered with an
  `LDY #off` setup (`Indirect`, `IndirectZp`, `Frame`, `Stack`) as a
  write of Y (`asm_liveness.sets_up_y`). Without it, a `(zp),Y` access
  that loads Y with 0 makes the next `,Y` read the wrong byte.
- A pass that follows what A holds asks `asm_liveness.kills_a`,
  because `asm_emit` writes several atoms through A. They are a
  memory-to-memory `Mov`, a move between X and Y, a move from X or Y
  to the soft stack or through a pointer, `LoadAddress`,
  `FunctionPrologue`, `AllocateStack`, and `DecimalArith`.
- The A-tracking peepholes take a shift of memory to leave A alone,
  which is true only of `ZP` and `Data` operands. The 6502 has no
  `(zp),Y` shift, so `expand_soft_stack_shifts` spells out a shift of
  a `Frame` or `Stack` byte through A before those peepholes run.
- The generated code never reads a flag that an earlier operation set,
  except the carry of `return_bool_in_carry` and, under `-O`, N and Z
  after a call of a function in `AsmContext::nz_returns`
  (nz_return.h). `apply_nz_returns` makes the callee set those at its
  return, and `apply_tests_after_nz_calls` drops the caller's test.
  Both run after the last peephole fixed point and after the passes
  that insert code after a call, so no flag is read across a call or
  a return while those earlier passes run. `inc_peephole`,
  `carry_inc`, and others leave Z, C, and V different from the code
  they replace and depend on this. A lowering that reads a flag across
  operations breaks them. `short_jumps` runs after all of these and
  turns a `JMP` into a branch on a flag that earlier instructions set,
  so no pass after it may change what an instruction does to the
  flags. It takes a call to leave every flag unknown, so it never
  reads the N and Z of a promised call, and it adds and removes no
  instruction that sets a flag. `check_nz_returns` takes a branch to
  fall through too. When the branches that the flags allow make that
  check fail, `short_jumps` makes a branch only where the path into
  the next instruction, which no run takes, leaves the check's states
  as they were. `shared_tails` and `outline_runs` move code whole, and
  `JSR` and `RTS` keep the flags.
- A `(zp),Y` base is never named by another function's slot, since
  the linker may place that slot elsewhere (`Emitter::pick_symbol`
  in cpp/src/asm_emit.cpp). `asm_aliasing.through_slot_pointer` keeps
  `outline_runs` and `shared_tails` from moving such an access into a
  new function.
- The addresses of user zero-page objects stay out of
  `zp_slot_symbols`, because other passes treat a slot symbol in
  `$80`-`$FF` as scratch that's dead at return.
- `prologue_size` / `ret_size` in cpp/src/sim/assembler.cpp mirror
  the expansion of `FunctionPrologue` and `Ret` in asm_to_asm2.cpp,
  and the two change together. `expand_long_branches` measures with
  `sim::instruction_size`, so a mismatch puts a branch out of reach.

## Decisions that look wrong

- A volatile memory-to-memory `Mov` isn't split. Its `is_volatile`
  bit doesn't say which operand is volatile, splitting would mark
  both halves volatile, and `redundant_load` would then keep loads it
  drops today (the `volatile uint8_t y` loop in `sfx_tone`).
- The expansion of the compound asm nodes is naive on purpose. Each
  `Mov` in it is self-contained and carries its own `LDY` setup, and
  `y_peephole` recovers the `INY`s on the emitted text.
- `shared_tails` keeps each function's instruction shapes and each
  segment's normal form and size (`FnInfo`), and indexes the ends by
  length. Without that, the search would take a quarter of guards.c's
  compile.
