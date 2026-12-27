# cpp/src/passes/CLAUDE.md

This file holds the rules for changing the passes that the code
doesn't show.

## Adding or moving a pass

- A peephole goes in `peephole_sweep` in peephole_fixedpoint.cpp. The
  fixed point compares whole programs, so a pass that finds nothing
  has to return a program equal to its input. One that reports a
  change it didn't make runs the loop into `kPeepholeFixedpointCap`
  and an `InternalError`.

## Order that the code depends on

- `split_mem_to_mem` runs first in each sweep, because
  `memory_value_propagation` can make a new memory-to-memory `Mov`
  in the middle of a sweep.
- `transfer_pm1_store` runs last in each sweep, after
  `round_trip_load_drop` and `asm_dead_store` have reduced the routing
  through temporaries to a plain `STA M`. Run earlier, it rewrites to
  `STX __local; LDA __local; STA M`, which no later pass simplifies.
- `carry_compare` runs after `dead_a_arith` in each sweep. Run before
  it, it turns the subtract that starts a dead multi-byte compare into
  a `CMP`, which `dead_a_arith` keeps, and the chain after it then
  stays too.
- `carry_known` runs after the third peephole fixed point, because
  `transfer_pm1_store` and `cmp_sbc_fusion` match a `SEC` / `CLC` that
  it would drop.
- `slot_coalescing` (and `ret_slot_coalescing` after it) renames a
  function's zero-page locals to the parameter slots or the `F@ret`
  that they copy, which are outside the function's `__local_` prefix.
  A pass after it that finds a function's own slots by that prefix
  takes a renamed byte for another function's, which loses savings
  and changes no value. A pass that counts the writes of a byte by its
  name maps each slot to its address through `zp_slot_symbols`, as
  licm does, since one function can name one byte by two slots, such
  as the parameter slots of two callees that never run at once, or two
  locals that aren't live at once. That goes for the slots above zero
  page too. Those addresses are the unit's own, and the linker places
  the slots again for the whole program, so such a pass also counts a
  write of a slot that `AsmContext::may_share_after_link` pairs with
  the byte.
- `apply_jump_tables` runs after the last `carry_known` and before
  `expand_long_branches`, so that no pass that follows control flow
  meets a `JumpTable`.
- `apply_jump_table_returns` runs after `copy_through_index`, the last
  pass that follows liveness. A case it rewrites goes on at the table's
  `return_to` through an `RTS` or a `JMP f`, which the liveness walks
  take for a return from the function, so a walk after it would find
  the slots that the code after the switch reads dead in the case.
- `late_volatile_fold` folds a volatile load into the `ADC`, `SBC`,
  `AND`, `ORA`, `EOR`, or `CMP` after it (cmp_through_tmp_fold.h),
  which carries no volatile bit, so it runs after the last pass that
  may drop, repeat, or reorder such an instruction. It runs right after
  `register_promises`, since it follows the slots' liveness, which a
  walk after `apply_jump_table_returns` gets wrong. None of the passes
  after it drops, repeats, or reorders one of these instructions that
  reads memory. `apply_tests_after_nz_calls` drops only immediate forms
  (`CMP #0`, `ORA #0`, `AND #$FF`, `EOR #0`), `branch_known_a` only a
  `CMP #k` and code that no run reaches, and `short_jumps` only code
  that no run reaches. `late_select_constant` moves only a constant
  load across a compare. `join_sink`, `shared_tails`, and
  `outline_runs` move code whole, so each run still executes the
  instruction once and in the same order. A pass added after it
  keeps to this, or the fold moves after the new pass. The fold also
  takes the `LDX src; STX tmp` that `copy_through_index` makes of a
  volatile load, and `adc_commute` leaves a volatile load stored to a
  temporary for it (`late_fold_takes`), since its rewrite keeps the
  load and the store that the fold drops. The fold also makes the `CPX`
  or `CPY` of a volatile byte, which `cpx_cpy` leaves as a load, since
  `redundant_compare` in the sweep takes the second of two `CPX v` to
  set the flags the first one set, and drops it with its read of v.
- A pass before `late_volatile_fold` folds no volatile load into an
  instruction other than a `Mov`, except `volatile_void_read_cmp`,
  which makes a `CMP` of a read through a pointer whose value is
  unused. A pass that drops, repeats, or reorders a compare takes one
  through a pointer to be a volatile read, as `carry_feed` and
  `rotate_loop_test` do.
- `bcd_in_place` runs after `copy_through_index` and before
  `apply_jump_table_returns`. It makes the only `DecimalArith` with an
  `IndexedData` operand, which the passes before it don't expect, and
  it follows the slots' liveness, which a walk after
  `apply_jump_table_returns` gets wrong.
- `return_pointers_in_zero_page` runs before `plan_zero_page`, which
  places its `F@ret` objects.
- `join_sink` runs after the last peephole fixed point. Run in the
  sweep, it moved a loop's `STA i` into the block that tests `i`, so
  `branch_value_thread` no longer sent the loop's entry past the test,
  and every entry ran a `CMP` and a branch (`draw_sprite` in
  examples/lode_runner/sprites.c).
- `branch_known_a` runs after `apply_tests_after_nz_calls`, so that
  the branch after a call of a promised function reads the callee's N
  and Z, and after `join_sink`. Run before `join_sink`, it rewrote a
  load on one way into a join (`TAX` for `LDX #0`), and `join_sink`
  then found the ways' tails different and didn't sink them.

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
  call_edges.h (`graph_call`, `graph_calls`), so a call that abandons
  its caller, and a call of a status builtin, are left out everywhere
  alike.
- A `Call` of a status builtin (`__c6502_sei`, `__c6502_cli`,
  `__c6502_php`, `__c6502_plp`) is one instruction, which `asm_to_asm2`
  writes in its place. A pass that counts the bytes on the hardware
  stack counts `__c6502_php` as a push and `__c6502_plp` as a pull
  (`builtin_functions::status_stack_change`), as `park_slot` and
  `kept_case` in jump_table.cpp do. A pass that turns a call into a
  `JMP` leaves these calls alone, since the instruction has no
  `RTS` to return through.
- Every pass that keeps a value in X or Y across a call asks
  `asm_liveness.call_preserves`.
- A pass that follows what Y holds counts an operand lowered with an
  `LDY #off` setup (`Indirect`, `IndirectZp`, `Frame`, `Stack`) as a
  write of Y (`asm_liveness.sets_up_y`). Without it, a `(zp),Y` access
  that loads Y with 0 makes the next `,Y` read the wrong byte.
- A pass that follows what A, X, Y, N, or Z hold takes an
  instruction's effects from asm_effects.h, or from the
  `asm_liveness` predicates built on it, and keeps no list of its
  own. `asm_emit` writes several atoms through A, such as a
  memory-to-memory `Mov`, a move between X and Y, a move from X or Y
  to the soft stack or through a pointer, `LoadAddress`,
  `FunctionPrologue`, `AllocateStack`, and `DecimalArith`, which are
  easy to leave out of a list kept by hand. The doctests in
  cpp/tests/test_asm_effects.cpp prove the table's writes, reads, and
  N and Z on the emitted code of every form for every starting state,
  and check in the simulator that each write and read it claims
  happens. A pass that runs before register allocation takes them from
  `effects(instr, homes)` and from the asm_liveness walks that take
  `PseudoHomes`, since a pseudo in a frame slot, X, or Y emits
  different code from one at an absolute address. Such a pass gives
  the default `PseudoHomes`, an absolute address or a frame slot for
  every pseudo, and the register allocator checks each pin to X or Y
  against those effects (`changes_live_state` in regalloc.cpp).
- A pass that tests whether an instruction reads or writes a byte of
  memory calls `writes_memory`, `reads_memory`, or `overwrites` in
  asm_aliasing.h, which read `memory_effects`, and keeps no list of
  its own. Several atoms reach bytes they don't name, such as the
  pointer's two bytes for a `(zp),Y` access and the second byte of a
  `LoadAddress`, which are easy to leave out of a list kept by hand.
  The doctests in cpp/tests/test_memory_effects.cpp prove the table's
  reads and writes on the emitted code of every form.
- The A-tracking peepholes take a shift of memory to leave A alone,
  which is true only of `ZP` and `Data` operands. The 6502 has no
  `(zp),Y` shift, so `expand_soft_stack_shifts` spells out a shift of
  a `Frame` or `Stack` byte through A before those peepholes run.
- The generated code never reads a flag that an earlier operation set,
  except the carry of `return_bool_in_carry`, the carry of an
  `in_carry` argument, the carry out of a checked BCD chain, the
  carry or overflow that the `LDA #0; ROL A` or `BVC` after the ADC
  or SBC chain of a `ckd_add` or `ckd_sub` reads, and,
  under `-O`, N and Z after a call of a function in
  `AsmContext::nz_returns` (nz_return.h). `apply_nz_returns` makes the
  callee set N and Z at its return, and `apply_tests_after_nz_calls`
  drops the caller's test.
  Both run after the last peephole fixed point and after the passes
  that insert code after a call, so no flag is read across a call or
  a return while those earlier passes run. `inc_peephole`,
  `carry_inc`, and others leave Z, C, and V different from the code
  they replace and depend on this. A lowering that reads a flag across
  operations breaks them. `short_jumps` runs after all of these and
  turns a `JMP` into a branch on a flag that earlier instructions set,
  so no pass after it may change what an instruction does to the
  flags. It takes a call to leave every flag unknown, so a branch it
  makes from a known flag never reads the N and Z of a promised call.
  A `JMP` into a lone `Bxx` becomes a branch on the flag that the
  `Bxx` already read on that way, which may be a promised call's. The
  pass adds and removes no instruction that sets a flag.
  `check_nz_returns` takes a branch to
  fall through too. When the branches that the flags allow make that
  check fail, `short_jumps` makes a branch only where the path into
  the next instruction, which no run takes, leaves the check's states
  as they were. `shared_tails` and `outline_runs` move code whole, and
  `JSR` and `RTS` keep the flags.
- The caller sets an `in_carry` argument's carry before the `Call` or
  tail `Jump`, which reads it (`asm_liveness.passes_carry`), and the
  callee reads the carry as its body starts. Such a function always
  has zp_abi, so `prologue_synthesis` never puts a `FunctionPrologue`,
  whose arithmetic would change the carry, before that read. The
  `DecimalArith` of a `__c6502_bcd_ckd_add` or `__c6502_bcd_ckd_sub`
  leaves the carry for the `LDA #0; ROL A` after it, so a pass that
  drops or shortens a `DecimalArith` first asks `c_dead_at` after it,
  as `byte_dce` does.
- A `(zp),Y` base is never named by another function's slot, since
  the linker may place that slot elsewhere (`Emitter::pick_symbol`
  in cpp/src/asm_emit.cpp). `asm_aliasing.through_slot_pointer` keeps
  `outline_runs` and `shared_tails` from moving such an access into a
  new function. The operand keeps only the unit's address, so
  `memory_value_propagation` reads through a copy of DPTR only where
  the emitter writes the name of the slot that holds the copy
  (`names_base`). A callee's parameter slot that still holds the
  pointer can share its address with another callee's slot, and the
  emitter may write that other slot's name.
- The addresses of user zero-page objects stay out of
  `zp_slot_symbols`, because other passes treat a slot symbol in
  `$80`-`$FF` as scratch that's dead at return.
- `prologue_size` / `ret_size` in cpp/src/sim/assembler.cpp mirror
  the expansion of `FunctionPrologue` and `Ret` in asm_to_asm2.cpp,
  and the two change together. `expand_long_branches` measures with
  `sim::instruction_size`, so a mismatch puts a branch out of reach.

## Pitfalls of C++

- A dispatch on several constructors is a `switch (ir::kind(x))` with
  a `std::get` in each case. A helper of `asm_remat` written as
  `std::visit` with a generic lambda was miscompiled by the Release
  build of MSVC 19.36, which ran it as if the lambda returned false
  for a `Sub` into A. GCC 12.2, MSVC's Debug build, and Clang with
  `-fsanitize=address,undefined` ran the same source correctly.
- A map that a pass iterates is a vector of pairs or an `OrderedMap`.
  `std::unordered_map` iterates in an order that differs between
  standard libraries, and the order of a pass's work shows in its
  output.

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
