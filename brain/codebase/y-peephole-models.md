# y_peephole and the passes that rely on it

- `y_peephole` runs on the emitted text, after every asm pass, and drops or shortens `LDY #k` lines. The asm passes take the flags of an `LDY #k` from `KnownStateAnalysis` as if the text keeps it, and `short_jumps` turns a `JMP` into a branch on them. `y_peephole` therefore keeps an `LDY #k` whose N and Z a branch or a promised return may read, and drops one only when an instruction that sets N and Z comes before any reader. Dropping such a load where Y already held k left the flags of an earlier instruction in place of those of the `LDY`. It keeps an `LDY #k` before every `RTS` too, which costs 2 bytes in Ultima I, since the emitter doesn't know which functions promise their N and Z (nz_return.h).
- `walking_y` (`rewrite_loop`) counts the loads that `y_peephole` keeps, to decide whether a loop rewrite saves bytes, so a wrong prediction there only costs size.
- `y_peephole` keeps Y across a `.` label that only branches and `JMP`s above it name, when every way in carries one value.
- The simulator's assembler (cpp/src/sim/assembler.cpp) takes every label as a name of the whole program, so a pass that makes labels names them after the function, as `.f@rot@0` and `.f@reroll@0` are. A counter that restarts in each function gave two functions `.reroll@0`, and 33 of the 76 ctest entries failed with "duplicate label" while check-golden passed.

Related: [[codebase/walking-pointer-loops]], [[codebase/peephole-convergence]], [[codebase/golden-and-frozen-checks]]
