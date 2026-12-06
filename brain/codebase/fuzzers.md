# Checking a change to the fuzzers' reducer

- `fuzz reduce --tac-opt` on YARPGen's seed 70485 printed nothing for 30 minutes and was killed. A deletion can leave a loop that never ends, and the TAC interpreter has no step limit ([[codebase/tac-interpreter]]). A scratch line-deletion script that ran `fuzz tac-passes` on each candidate with a 20-second subprocess timeout reduced it in a few minutes.
- A reduction checked only by `fuzz tac-passes` drifted: it deleted `arr_9`'s definition, and the interpreter then read the undefined extern differently from the optimized TAC. Requiring each candidate's `fuzz run` to give an integer `opt` result that differs from `tac` kept the reduction on the real bug, since a program with an undefined symbol doesn't link for `opt` unless the optimizer removed every read of it.
- A YARPGen seed whose `-O` path is wrong usually shows as `rejected` in `fuzz yarpgen` once fixed, because the unoptimized frame is over 253 bytes. `fuzz run` on the same file prints FAIL for that frame error, so read its `opt=` against `tac=`.
- A reducer is compared by breaking a pass in the working tree only (making the TAC constant fold of a subtraction add 1 worked), finding seeds the break makes fail, and reducing each with both reducers on that build. Revert with `git checkout <file>` and rebuild before committing anything.

Related: [[codebase/tac-interpreter]], [[principles/prove-it-works]]
