# Checking a change to the fuzzers' reducer

- A fresh worktree has no fuzz_out/yarpgen-src/build/yarpgen.exe, and `c6502cpp fuzz yarpgen` stops with "not found". fuzz/build_yarpgen.sh downloads Zig to build it. While fuzz/yarpgen.patch is unchanged since the main tree's build (C:/Users/rober/c6502/fuzz_out/yarpgen-src/build/yarpgen.exe, built 15 Nov 2026), copying that binary into the worktree's fuzz_out/yarpgen-src/build/ gives the same programs, since both were built with Zig's clang against libc++.
- A reducer is compared by breaking a pass in the working tree only (making the TAC constant fold of a subtraction add 1 worked), finding seeds the break makes fail, and reducing each with both reducers on that build. Revert with `git checkout <file>` and rebuild before committing anything.

Related: [[codebase/tac-interpreter]], [[principles/prove-it-works]]
