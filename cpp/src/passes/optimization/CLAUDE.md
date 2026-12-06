# cpp/src/passes/optimization/CLAUDE.md

[README.md](README.md) describes the TAC optimizer: each file, each
pass's place in the driver, and the per-function pipeline. Each pass's
own document is docs/optimizations/<header stem>.md.

## Adding or moving a pass

These have to change together.

- The pass's entry in `make_driver` (optimizer.cpp), with its name and
  `class_name`. A program-level pass is called from
  `../translate_for_codegen.cpp` instead.
- Its stage signature, `tac_<name>`, in `tac_stage.cpp`. Every pass in
  the driver has one, and check-frozen replays the captures through it.
- Its document in docs/optimizations/, both of that directory's
  indexes in its README.md, and its module in `kModules` in
  cpp/tests/test_optimization_docs.cpp. The test reads the order from
  `pass_order::listing()` and fails until the pipeline-order list
  matches it.
- The roster and the pipeline diagram in README.md here.
- golden/, with `c6502cpp check-golden -j 12 --update`, when the
  output changes on purpose. Then run ctest, which runs check-golden,
  check-frozen, and the doctest cases.

## Invariants that no check enforces

- A pass that rebuilds a `FunctionCall` copies `noreturn` and
  `hw_stack_save`. The call graph reads both, and a lost flag gives a
  wrong graph with no error.
- A pass that rebuilds an `IndexedLoad` keeps `offset` and `plane`,
  and one that rebuilds an `IndexedSymbolStore` keeps `offset`. A
  nonzero `plane` changes where every byte after the first is read.
- `var_visit.uses_in` counts the object an `IndexedLoad` or
  `IndexedSymbolStore` names as a read. Copy folding and DSE rely on
  that to keep the copy that fills a struct read that way. Use
  `uses_in`, `defs_in`, and `count_uses` from var_visit.h rather than
  writing a local version, so that every pass counts a new instruction
  kind the same way.
- A rewrite that reads an operand at a later position than the
  original instruction did (each narrowing, `narrow_widened_arith`,
  `phi_offset`) is correct only when that operand is SSA-renamed or
  unchanged in between. A global's one definition in a function may come after its
  read, so a non-SSA name with one definition doesn't qualify.

## Order that must not change

- `narrow_widened_arith` runs after `sink_and_past_branch`. Reversed,
  sink's four-instruction trio no longer matches, and the AND result
  spills across the branch.
- `recognize_indirect_indexed` runs after the fixed point, and
  `static_indexed_access` before it, so that a pointer that folds to a
  constant gets absolute,X and not `(zp),Y`.
- `apply_row_address_tables` runs before `optimize_program`, because
  strength reduction turns the multiply it matches into shifts.
- `inline_functions` runs before `return_pointers_in_zero_page`, so
  every later pass reads only the functions left.
- `split_three_way_compares` and `fold_short_circuit_jump` run after
  SSA destruction. The first adds edges that would need Phi arguments,
  and the second's pattern is split across a Phi before destruction.
- `rotate_signed_countdown_loops` runs before SSA construction, where
  it fixes up one counter's def/use chain and has no Phi web to copy.

## Choices that look wrong

- Copy propagation keeps a `Copy` that changes signedness at one
  width, because `/`, `%`, `>>`, and ordering compares take their
  signedness from the operand. Several passes look through such a
  `Copy` on purpose.
- `phi_constant_fold` doesn't take an extend, because `rotate_in`
  looks for a byte Phi of 0 and 1.
- LICM moves a byte add, or any other byte operation, only when a
  moved instruction reads it, since a byte result used once can stay
  in A, and kept across the loop it costs a store and a load.
- Induction-variable strength reduction leaves `base + ZeroExtend(i)`
  alone. `recognize_indirect_indexed` and the indexed loads already
  read it with `i` in Y or X, which a stepped pointer can't beat.
- `extend_add_chain` refuses a `SignExtend` index. X and Y are
  unsigned, so `p[-1]` would address `p + 255`.
- Strength reduction makes the two-term multiply only when every
  shift is inline at the destination's width, so that a `mul*` call is
  never traded for an `asl*` call.
- `step_on_edge` leaves a copy into another variable alone. Moving it
  saves nothing, and it made Zork's `instr_sread` 24 bytes longer.
- Copy folding leaves a `Phi` alone. Redirecting `Phi.dst` would make
  SSA destruction write copies into a name that isn't SSA-renamed.
