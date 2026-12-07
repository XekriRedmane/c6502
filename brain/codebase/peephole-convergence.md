# Dead chains and the peephole fixed point's convergence

- `dead_a_arith` drops an add or subtract whose A and flags are dead, and it keeps a `Compare`. A pass that turns `SEC; SBC m` with a dead A into `CMP m` before `dead_a_arith` has run in the sweep keeps the dead chain of a multi-byte compare alive. On 6 Dec 2026 `carry_compare`, placed early in the sweep and firing when only A was dead, grew golden/O/fuzz/calls84.s by 76 bytes. It runs after `dead_a_arith` and fires only when the carry is read (cpp/src/passes/CLAUDE.md).
- A chain of `LDA x; BNE L` that all branch to the label just after the chain loses one link per sweep. `branch_to_next_drop` drops the last branch, and the load before it is dropped by `dead_a_arith` only in the next sweep. Dropping the dead `CMP #1` that ends such a chain in tests/chapter_18/.../nested_static_struct_initializers.c (`test_implicit_conversions`, 14 links) ran the fixed point past `kPeepholeFixedpointCap` (16 sweeps), and check-golden then deleted that job's golden `.s` file. A rewrite that frees such a chain needs the two passes to finish it in one sweep first.
- To find why a fixed point doesn't converge, print each pass that changes the program in the last few sweeps, with the program's instruction count. A count that falls in every sweep is slow convergence, and a count that repeats is a cycle.
- A `check-golden --update` that deletes golden files (`git status` shows ` D`) means those jobs now fail. Look for deletions before reading the diff.

Related: [[codebase/golden-and-frozen-checks]], [[principles/fix-root-causes]]
