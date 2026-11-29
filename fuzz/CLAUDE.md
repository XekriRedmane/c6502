# fuzz/CLAUDE.md

[README.md](README.md) describes the generators, the execution paths,
the reducer, and `tac-passes`, with the commands.

Run the fuzzers after changing a pass, the ABI selection, or the
register allocator.

## Keeping the generators stable

- A seed must keep naming the same program, since the tests, brain/,
  and docs/ cite seeds as reproductions of their bugs.
  cpp/tests/test_fuzz_generators.cpp checks only seeds 0 to 99 against
  golden/fuzz/. A new random choice in a generator therefore draws
  from a random stream of its own, as `choose_bit_precise`, `crng`,
  `arng`, and `stmts`'s `volatile` RNG do, so that the older draws
  stay where they were.
- `calls` puts `register` only on the functions that
  `soft_stack_functions` (cpp/src/fuzz/calls.cpp) leaves off the soft
  stack, which it computes from the compiler's zp_abi rules. If the
  ABI eligibility rules in cpp/src/passes/abi_selection.cpp change,
  update `soft_stack_functions` to match, or the fuzzer reports the
  compiler's rejections as failures.
- `-j` runs one process per seed on purpose. The compiler keeps the
  IR checks' switch, the TAC optimizer's observer, and some caches in
  globals, so the seeds can't share a process's threads.

## Triaging a failure

- Check a reduced program by hand for undefined behavior that an
  operand replacement brought in, such as a shift by too many places
  or signed overflow. The reducer rules out only falling off the end
  of a function that returns a value.
- When a `stmts` program is wrong in every path, the TAC interpreter
  included, the reducer is no help, because it keeps the original's
  `// expect:` line while it reduces away the computation. Remove
  suspects by hand instead, as the `volatile` bug was found by taking
  `volatile` off one declaration at a time.
- Run `tac-passes` first. When no TAC pass changes the result, the bug
  is in `tac_to_asm` or an asm pass, and README.md's `tac-passes`
  section says how to find which.
