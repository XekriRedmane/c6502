# The TAC interpreter's limits

- A pass that `fuzz tac-passes` names isn't always a bug of the pass. Before the fixes of 23 Nov 2026 it named to_ssa, from_ssa, and DirectMemberAccess for five chapter programs, and each time the interpreter (cpp/src/tac_sim.h) was the cause: a Phi reading `int c;` before the loop that assigns it, and an `extern` object with no StaticVariable. Run the program by hand and look at what raised before blaming the pass.
- A program whose `main` never returns hangs the interpreter, which has no step limit. A tool that runs the whole corpus through it should be checked first with a timeout per program (a scratch script that runs `c6502cpp fuzz tac-passes PATH` on each program as a subprocess with `timeout=`), which finds such a program in about a minute.

Related: [[codebase/golden-and-frozen-checks]], [[principles/prove-it-works]], [[principles/fix-root-causes]], [[principles/make-checks-show-their-coverage]]
