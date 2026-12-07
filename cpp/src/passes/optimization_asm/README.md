# The asm optimizer

This directory holds the asm-level SSA round trip with its
byte-granular register allocation, which runs under `-O`. It sits
between `tac_to_asm`, which produces `asm_ast` with `Pseudo` operands,
and `replace_program_bare_exit`, which resolves the `Pseudo`s left to
concrete operands. By then `tac_to_asm` has split every value into
bytes, so the two bytes of an `int` can end up in different places, or
one of them can be dropped. The TAC-level optimizer that runs earlier
is described in [../optimization/README.md](../optimization/README.md).

[docs/optimizations/README.md](../../../../docs/optimizations/README.md)
describes how `-O` is organized, including why the asm optimizer runs
twice per compile, once to measure each function's local bytes and
once with the private pools sized from that. Most passes here have a
document there under the header's name, such as
[docs/optimizations/coalescing.md](../../../../docs/optimizations/coalescing.md)
for `coalescing.h`, and
[docs/optimizations/asm_copy_propagation.md](../../../../docs/optimizations/asm_copy_propagation.md)
covers `copy_propagation.h`.

## Module roster

- `optimizer.h` — the driver (`optimize_program`, `optimize_function`).
  It orchestrates the program-level passes, then per function the SSA
  construction, the fixed point of copy propagation and DCE, the
  interference graph, coalescing, regalloc, and SSA destruction.
  `entry_register_limits` keeps each byte of a register parameter's
  local (`<param>.reg.b<k>`, looked up by `entry_limit`) out of X and Y
  when another byte arrives there, so a byte may stay in the register
  it arrives in, as an `unsigned int`'s high byte in X does. Before SSA
  construction, `explicit_index_tests` puts a `CPX #0` (`CPY #0`)
  before each branch on N or Z that reads the flags of a move into X
  (Y) right before it, since the passes below treat a move as a copy
  that sets no flags, and coloring can make it a move of X to itself,
  which emits nothing. `redundant_compare` drops the compare where the
  load stays. `check_nothing_live_across` raises if a colorable name is
  live across a call marked `[[c6502::save_hardware_stack]]`.
- `const_static_fold.h` — `fold_const_statics`. A program-level pass
  that runs first in each call of `optimize_program`. It replaces each
  read of a byte of a `static` const scalar with an immediate and drops
  the static's storage.
- `dead_static.h` — `apply_dead_static_elimination`, which runs last
  in `optimize_program` and drops any internal-linkage
  `StaticVariable` that nothing references any more.
- `ssa_construction.h` — `to_ssa`. It byte-versions every promotable
  `(name, offset)` pair.
- `ssa_destruction.h` — `from_ssa`. It emits the Movs of each edge,
  ordered as a parallel copy.
- `parallel_copies.h` — `order_parallel_copies`, the ordering of a
  parallel copy so that no move's destination is read by a later move,
  which SSA destruction uses for the moves on an edge and `tac_to_asm`
  for the arguments of a call that go in the callee's slots. A cycle is
  broken with a new `Pseudo`, `.<fn_name>@asm_cycle_tmp@<N>`. Operands
  are compared by the storage they name, so two names that the
  coloring put at one byte count as one.
- `hwreg_eligibility.h` — `scan_function`, which marks the Pseudos
  that can live in X or Y across their live range in one block. That
  saves the `LDX` / `LDY` setup for absolute,X and (zp),Y accesses
  whose index is the pinned Pseudo. Eligibility is per register
  (separate `eligible_x` and `eligible_y` sets).
  `Mov(IndexedData(...,X), P)` makes P eligible for Y only (through
  `LDY abs,X`, since `LDX abs,X` doesn't exist), and the reverse holds
  for `IndexedData(...,Y)`. Besides the index hints, `hints_carry` /
  `carry_pairs` mark the loop-carried upper byte of an add or subtract
  of a byte (`Mov(P, A); ADC|SBC #0; Mov(A, Q)` with P a Phi), which
  `regalloc` pins, P and Q together, to X or else Y after every other
  hint, and `carry_inc` then makes it `BCS skip; DEX`.
- `coalescing.h` — `coalesce_moves`, aggressive (Chaitin-style) move
  coalescing of the pairs a copy joins, so that both ends get one byte,
  and of the pointers copied out of one callee's `F@ret`, so that
  `ret_slot_coalescing` can rename them all to `F@ret`. It keeps the merged classes in a union-find, and absorbs one node's
  edges and `lives_across_call` flag into the other at each merge. Its
  `CoalesceResult.representative` maps every merged name to its
  representative, and `byte_offset` gives the position of a 1-byte
  name merged into a byte of a multi-byte node. The driver expands the
  coloring through that map, so that `apply_coloring` finds every
  original SSA name with its merged color. `byte_edges` adds the
  interference edges of a `DecimalArith` (see `interference.h`).
- `copy_propagation.h` — forward copy propagation on the asm SSA form.
- `backward_copy_propagation.h` — backward copy propagation, which
  makes a single-use temporary's definition store straight to the
  copy's destination. It leaves Pseudo-to-Pseudo coalescing to the
  register allocator. A copy is `Mov(P, A); Mov(A, D)` or one
  memory-to-memory `Mov(P, D)` (each byte of a zp_abi argument), and
  the relocation stops at an `AllocateStack` / `FunctionPrologue`,
  which move SSP.
- `byte_dce.h` — byte-granular dead-code elimination. A packed BCD
  `DecimalArith` goes when no byte it writes is read, and loses its top
  bytes when only they aren't, since a byte depends only on the bytes
  below it.
- `or_zero_absorb.h` — `absorb_zero_load`, which makes each
  non-volatile `Mov(Imm(0), Reg(A)); Or(X, Reg(A))` a `Mov(X, Reg(A))`,
  in the fixed point before coalescing, so that a cleaner chain of
  copies reaches the move coalescing.
- `regalloc.h` — byte-granular register allocation (`color_graph`).
  It colors 1-byte SSA names to zero page from `Pool(start=0x80)` (by
  default caller-saved `[0x80, 0xC0)` and callee-saved `[0xC0,
  0x100)`), and gives multi-byte names contiguous blocks of their
  width. After the hinted names, it offers X and then Y to the Phis at
  loop headers and the joins of computed values
  (docs/optimizations/regalloc.md gives the Phis it leaves out). A
  value is pinned to X or Y only when nothing in its live
  range writes the register, and an operand reached with `LDY #off`
  writes Y. So does a `Pseudo` that `replace_pseudoregisters` puts in
  the frame later, which `optimizer.frame_names` lists for
  `color_graph` (`frame_names`): a soft-stack function's parameters,
  and its address-taken locals unless they get bytes of a private
  pool. Without that list, a shift count can stay in Y across the read
  of a soft-stack parameter (`fuzz.calls` seed 335).
  `compute_address_taken_assignments` raises if a pooled function's
  address-taken local doesn't fit in its pool while Y holds a value. A
  spilled node gets a frame slot as well, so a coloring that spills
  while it keeps a value in Y runs again, pinning included, with the
  spilled names (and the names coalesced into them) added to
  `frame_names`, until a run spills nothing new. Without the second
  run, an array index can stay in Y across the reads of spilled
  values, as it would with eighteen 8-byte values live at once in a
  soft-stack function (cpp/tests/test_asm_regalloc_sim.cpp).
- `apply_coloring.h` — applies the coloring map produced by `regalloc`
  to every operand in the function.
- `cfg.h` — asm-level control-flow graph (basic blocks, dominators,
  natural loops).
- `owned_cfg.h` — `OwnedCfg`, the CFG of cfg.h with blocks that own
  copies of their instructions, for the passes that edit blocks in
  place (SSA construction and destruction).
- `interference.h` — `build_interference`, the asm-level interference
  graph, which is built before coalescing. The bytes one instruction
  writes interfere with each other and with everything live after it,
  dead or not, which matters for `DecimalArith`, the one instruction
  that writes several. Its `dst[k]` also interferes with its source
  bytes of higher index (`decimal_arith.early_write_pairs`), which it
  reads after writing `dst[k]`, and `coalescing.byte_edges` adds the
  same edges. `hwreg_eligibility` keeps every operand of a
  `DecimalArith` out of X and Y, and `regalloc` counts one as writing
  Y.
- `liveness.h` — byte-granular liveness, which interference and DCE
  use.
- `all_operands.h` — `all_operands_in`, every operand of an asm
  instruction in a fixed order, which regalloc, `function_local_sizing`,
  and the driver call.
- `ssa_operands.h` — the operand walks that the passes of the SSA round
  trip share (every operand, and every operand read).
- `optimizer_stage.h`, `regalloc_stage.h`, `ssa_stage.h` — the runners
  of the stage calls that src/passes/stage_registry.cpp registers for
  check-frozen, and the codecs of their values. `optimizer_stage.h`
  covers `asm_optimizer`, `compute_local_bytes`,
  `compute_address_taken_bytes`, `optimize_function`, `apply_coloring`,
  `fold_const_statics`, and `dead_static_elimination`,
  `regalloc_stage.h` covers `compute_liveness`, `build_interference`,
  `coalesce_moves`, `hwreg_eligibility`, and `color_graph`, and
  `ssa_stage.h` covers `to_ssa`, `copy_propagate`,
  `backward_copy_propagate`, `byte_dce`, `absorb_zero_load`,
  `from_ssa`, and `order_parallel_copies`.

## Pipeline shape

```
prog → fold_const_statics                  (program-level, once per call)
     → per function:
         sub1_test_zero_peephole           (on the function alone)
         → explicit_index_tests
         → to_ssa
         → [copy_propagate → backward_copy_propagate
            → byte_dce → absorb_zero_load]*  (until nothing changes)
         → compute_liveness → build_interference
         → coalesce_moves
         → scan_function (hwreg_eligibility)
         → color_graph (byte-granular regalloc)
         → apply_coloring
         → from_ssa
     → apply_dead_static_elimination       (program-level)
     → prog'
```

`sub1_test_zero_peephole` runs first so that the eligibility scan reads
the IR without the compare against zero, which leaves the induction
variable eligible for X or Y. The coloring is applied before SSA
destruction, so that the ordering of the parallel copies finds cycles
between moves at the level of the bytes they name.

A value live across a call prefers a callee-saved byte, and any other
value a caller-saved one. A Pseudo eligible for a hardware register is
assigned `Reg(X)` or `Reg(Y)` instead of a zero-page byte. When the
function has a private pool (see "Call-graph-disjoint ZP allocation"
in [../README.md](../README.md) and
[docs/optimizations/zp_local_pools.md](../../../../docs/optimizations/zp_local_pools.md)),
the regalloc draws colors only from that pool, and the split into
caller-saved and callee-saved bytes doesn't apply.

## Move coalescing and the const-static fold

[docs/optimizations/coalescing.md](../../../../docs/optimizations/coalescing.md)
describes the pairs move coalescing merges, the conditions on each
kind, the byte-level check with Chaitin's rule for a copy, and an
example in which the merges make a loop's add of a byte in place. A
loop counter `for (uint8_t i = 0; i < N; i++)` is the typical case.
Its Phi, its initial value, and its incremented value
share one byte, the copy SSA destruction leaves is a copy of the byte
onto itself, which `asm_emit` drops, and the in-place add that remains
becomes `INC $XX` for a `uchar`, or `INC $XX; BNE done; INC $YY;
done:` for an `int`.

[docs/optimizations/const_static_fold.md](../../../../docs/optimizations/const_static_fold.md)
gives the conditions under which `fold_const_statics` folds a static,
the reads it rewrites, and the cases it leaves alone. The `Mov(Imm,
Pseudo)` shapes it leaves are cleaned up by the forward copy
propagation and DCE of the round trip. A `static` keeps the symbol
invisible at link time, `const` rejects writes to it, and an address
that's never taken means no path at run time reads the storage, so
the storage can go. The canonical case is a memory-mapped device
pointer, `static uint8_t * const hires_page1 = (uint8_t * const)0x2000;`,
where every `LDA hires_page1` (3 bytes) becomes `LDA #$00` (2 bytes),
every `LDA hires_page1+1` becomes `LDA #$20`, and the 2-byte storage
of `hires_page1` disappears from the output.
