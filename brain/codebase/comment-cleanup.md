# Removing comments with Comment Sicko

- Robert runs `/pstack:no-comments` one directory at a time, each with his approval. TODO.md, "Remove the Python history from code comments and error messages", tracks what's left.
- A comment that describes the C++ by the Python it replaced goes, even in a header. That covers Python names (`_StrTab`, `_split_list`), port history ("group F of step 7"), and pointers to removed files. A copy of Python's behavior can still be a contract with the golden files or the frozen captures, which hold the Python's output, so run `check-golden` and `check-frozen` after removing one.
- A refactor that changes no output still needs tests of its edge cases, since the golden files hold only well-formed compiler output. The bounds checks that replaced binutils' Python slices turned a silently grown section into an `InternalError`.
- Trace a flagged path's callers before calling it dead. The agent took `check-binutils` (checks.cpp) for dead, and `check-frozen` runs it. It took the `Pseudo` case of `sub1_test_zero_peephole` for unreachable, since the peephole fixed point runs after `replace_pseudoregisters`, but `optimize_function` (optimization_asm/optimizer.cpp) runs the same pass before SSA construction, when every operand is still a `Pseudo`.
- A flag that names a hand-written operand or register walk is worth a test before it's triaged as a style issue. One in `promote_loop_carried_to_a` led to two miscompiles ([[codebase/asm-operand-side-effects]]).
- Trimming a clause out of a wrapped comment leaves ragged lines and dangling references ("that output section", "So does"). Read the diff's `+` comment lines for line length and antecedents, since the agent reported every comment rewrapped when about 15 were still ragged.
- Take the counts for a report from `git diff --shortstat`. The agent once gave 3,519 lines deleted where git gave 2,781.
- Several Python-repr idioms already have a C++ helper, such as `asdl::constructor_name` (cpp/src/asdl/runtime.h). Search the runtime before writing a fix for such a flag.
- A refactor that makes a misuse unrepresentable can't be shown failing by reverting it, since the tests no longer compile. Revert only the check the refactor adds, in the same turn of the build lock.
- `check_record` can't test a stage's refusal of a malformed record. `stage_checks::check` turns any exception other than a `CompileError` or an `InternalError` into `exception: <message>`, which no record's output matches, so call the stage's `run_*` function and check what it throws.

Related: [[codebase/golden-and-frozen-checks]], [[codebase/partial-commits]], [[principles/subtract-before-you-add]]
