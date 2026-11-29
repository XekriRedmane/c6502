# Reducing an IR-check failure

- A failure that the IR checks report at compile time reduces fastest with a script that deletes lines while `cpp/build/bin/c6502cpp compile -S -O` of the text, with `C6502_CHECK_IR=1`, still prints the same message. `c6502cpp fuzz reduce` runs every path, the simulator included, at each step. Line deletion took a 131-line fuzz.stmts program (seed 854) to 53 lines, and narrowing by hand from there took a few minutes.
- `c6502cpp compile --tac -O` prints the optimized TAC of the reduced program, which showed the wrong compare at once. The bug was in the compare narrowing of `fold_producer_jumps` (fold_producer_jumps.cpp and cmp_zero_jump_fold.cpp), which followed a global's def index entry as if it were the reaching definition.

Related: [[codebase/tac-interpreter]], [[codebase/compile-command]], [[principles/fix-root-causes]]
