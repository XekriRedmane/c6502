# cpp/src/passes/optimization_asm/CLAUDE.md

[README.md](README.md) describes the asm optimizer, its files, and the
order of its steps.

## Adding or moving a step

- Each step in `optimize_function` and `optimize_program`
  (optimizer.cpp) is announced with `pass_order::ran`, and
  cpp/tests/test_optimization_docs.cpp compares that order with the
  pipeline-order list in docs/optimizations/README.md. A new step takes
  that call, its place in the list, its document, and its module in
  `kModules`, or the test fails.
- A step that check-frozen replays has its runner in
  `optimizer_stage.cpp`, `regalloc_stage.cpp`, or `ssa_stage.cpp`.
- Update the roster and the pipeline in README.md here.
- Both runs of the optimizer, the preliminary one that sizes the pools
  and the final one, go through the same code, so a change shows up in
  each function's pool size as well as in its code.

## Pitfalls

- `explicit_index_tests` adds a `CPX #0` / `CPY #0` that looks
  redundant. Don't remove it. The passes here treat a move into X or Y
  as a copy that sets no flags, and coloring can make it a move of X to
  itself, which emits nothing, so a branch on its flags would read
  stale flags. `redundant_compare` drops the compare later where the
  load survives.
- Any operand that `asm_emit` lowers with an `LDY #off` setup writes Y,
  and so does every `Pseudo` that `replace_pseudoregisters` will put in
  the frame. Such a Pseudo is still a `Pseudo` here, so `frame_names`
  has to list it, or the regalloc keeps a value in Y across it. A shift
  count kept in Y across a soft-stack parameter's read (`fuzz.calls`
  seed 335) and an array index kept in Y across spilled 8-byte values
  (cpp/tests/test_asm_regalloc_sim.cpp) are two cases of it.
- A `DecimalArith` writes several bytes and reads its higher source
  bytes after writing `dst[k]`. Its extra edges come from
  `decimal_arith.early_write_pairs` and are added in two places,
  `build_interference` and `coalescing.byte_edges`. A change to one
  takes the same change in the other.
- `backward_copy_propagation` leaves Pseudo-to-Pseudo copies to
  coalescing and the regalloc on purpose, and stops at an
  `AllocateStack` or `FunctionPrologue` because they move SSP.
