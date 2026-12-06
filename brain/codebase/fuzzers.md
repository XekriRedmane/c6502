# Checking a change to the fuzzers' reducer

- A reducer is compared by breaking a pass in the working tree only (making the TAC constant fold of a subtraction add 1 worked), finding seeds the break makes fail, and reducing each with both reducers on that build. Revert with `git checkout <file>` and rebuild before committing anything.
- `c6502cpp fuzz reduce` keeps the whole result triple as the failure's signature. When the unoptimized pipeline fails with "frame offset ... out of range" or "local_bytes ... out of range" and only `opt` differs from `tac`, removing almost any line fixes the frame and changes the signature, so the reducer returns the program unchanged. A script that drops one statement at a time while `opt` still differs from `tac` (ignoring `unopt`), run through `c6502cpp fuzz run <file> <dir>`, reduced exprs seed 70314 from 13 lines to 2 statements on 5 Dec 2026.
- `fuzz tac-passes` names the TAC pass that changes the result, and prints "no TAC pass changes main()'s result" when the bug is in the asm stages. No environment variable dumps the asm between peepholes, so the asm bug has to be found by reading the `-S` output, as the stale carry under `inc_peephole`'s INC was.

Related: [[codebase/tac-interpreter]], [[principles/prove-it-works]]
