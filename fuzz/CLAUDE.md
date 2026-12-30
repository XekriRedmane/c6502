# fuzz/CLAUDE.md

Run the fuzzers after changing a pass, the ABI selection, or the
register allocator.

## Keeping the generators stable

- A seed must keep naming the same program, since the tests, brain/,
  and docs/ cite seeds as reproductions of their bugs.
  cpp/tests/test_fuzz_generators.cpp checks only seeds 0 to 99 of
  `exprs`, `calls`, and `stmts`, and 0 to 19 of `loops`, `mixed`,
  `aggregates`, and `split`, against golden/fuzz/. A new random choice
  in a generator therefore draws from a random stream of its own, as
  `choose_bit_precise`, `crng`, `arng`, and `stmts`'s `volatile` RNG
  do, so that the older draws stay where they were.
- A new shape that adds to an existing program, even from a stream of
  its own, changes the programs of the seeds that draw it. Such a
  shape is drawn only from a high seed on, as `mixed`'s reads of a few
  bits at a variable shift are from `mixed::kFieldSeeds`
  (cpp/src/fuzz/mixed.h). `c6502cpp fuzz mixed --start 1000000000`
  runs them. Its sums of bit fields of a byte are drawn from
  `mixed::kPackSeeds` on, and `--start 2000000000` runs them. The
  loops that `loops` counts down through 0 are drawn from
  `loops::kCountdownSeeds` on, and `fuzz loops --start 1000000000`
  runs them. The aligned objects and members of `aggregates` are drawn
  from `aggregates::kAlignSeeds` on, and `fuzz aggregates --start
  1000000000` runs them. The aligned automatic objects, parameters, and
  results of cpp/src/fuzz/aligned_automatic.cpp are in the programs from
  `aggregates::kAutoAlignSeeds` on, and `fuzz aggregates --start
  2000000000` runs them. From `aggregates::kTagSeeds` on, a program holds
  only functions that define struct tags again in type names and nested
  scopes (cpp/src/fuzz/struct_tags.h), and `--start 3000000000` runs
  those. From `aggregates::kNestedTagSeeds` on, the types of members
  define struct tags too, and `--start 4000000000` runs those. From
  `aggregates::kAnonymousSeeds` on, a program compares types that have
  anonymous members with types whose members all have names
  (cpp/src/fuzz/anonymous_members.h), and `--start 5000000000` runs
  those. From `aggregates::kBraceSeeds` on, initializers leave out some
  of their braces (cpp/src/fuzz/initializer_braces.h), and `--start
  6000000000` runs those. From `aggregates::kEveryTagSeeds` on, a program
  is one of cpp/src/fuzz/struct_tags.h again, with struct tags also
  defined in the types of parameters and in the first clause of a `for`
  and some structs defined twice in one scope, and `--start 7000000000`
  runs those. From `aggregates::kCompatibleSeeds` on, a program defines
  the same struct or union in many scopes and uses one of the types where
  another is required (cpp/src/fuzz/compatible_structs.h), and `--start
  8000000000` runs those. From `aggregates::kUpdateSeeds` on, the
  initializers of cpp/src/fuzz/initializer_braces.h also override part of
  what a string or an expression of struct or union type initializes,
  and `--start 9000000000` runs those.
- `calls` puts `register` only on the functions that
  `soft_stack_functions` (cpp/src/fuzz/calls.cpp) leaves off the soft
  stack, which it computes from the compiler's zp_abi rules. If the
  ABI eligibility rules in cpp/src/passes/abi_selection.cpp change,
  update `soft_stack_functions` to match, or the fuzzer reports the
  compiler's rejections as failures.
- Each seed runs in a worker process of its own on purpose, with any
  `-j`. The compiler keeps the IR checks' switch, the TAC optimizer's
  observer, and some caches in globals, so the seeds can't share a
  process's threads, and a worker that runs past `--time-limit` can be
  stopped without stopping the run.

## Programs of several units

A `split` program is one text with a `// c6502-unit` line before each
unit (`units_of` in cpp/src/fuzz/runner.h). The TAC interpreter runs
the whole text as one unit, and the two asm paths compile each unit
with `-c` and link them, so a static name that two units both define
makes the interpreter's run fail. `fuzz run` on the text links its
units the same way, and a failing program is also reproduced by
cutting it at those lines into files and compiling and linking them.

## Triaging a failure

- Check a reduced program by hand for undefined behavior that an
  operand replacement brought in, such as a shift by too many places
  or signed overflow. The reducer rules out only falling off the end
  of a function that returns a value.
- When a `stmts` program is wrong in every path, the TAC interpreter
  included, the reducer is no help, because it keeps the original's
  `// expect:` line while it reduces away the computation. Remove
  suspects by hand instead, such as by taking `volatile` off one
  declaration at a time.
- Run `tac-passes` first. When no TAC pass changes the result, the bug
  is in `tac_to_asm` or an asm pass. Find the asm pass by taking the
  passes' calls out of cpp/src/passes/peephole_fixedpoint.cpp or
  cpp/src/passes/optimized_asm.cpp one at a time, in a build of your
  own, until the result comes out right.
