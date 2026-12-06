# What a TAC loop pass sees in the fixed point

- A pass placed before dead-store elimination in the fixed point sees, in the first round, a header Phi for every local declared in the loop's body (`t` in `uint8_t t = a[y][x];`), which nothing reads. A pattern that matches only a header with one Phi doesn't match the loop then, and `reduce_induction_strength`, later in the same round, rewrites the loop first, so the pattern never matches. `make_page_loops` drops such Phi webs from its working copy (`without_dead_phis` in page_loops.cpp).
- CSE runs before LICM and the loop passes, and it merges the body's `ZeroExtend(y)` with the header's, so a header instruction can be read in the body. A pass that rebuilds a header has to keep the instructions that the test doesn't own.
- The jump folds write `i < 2^n` on a byte as `JumpIfMasked` of the top bits (`i < 128` tests 0x80, `i < 8` tests 0xF8), and a loop test can be that, a `JumpIfCmp`, or a compare and a `JumpIfTrue` / `JumpIfFalse`.
- `uses_in` and `defs_in` (var_visit.h) return `string_view`s into the instruction they're given. Calling one on a temporary, such as `uses_in(ir::Type_instruction{phi})` in a range-for, leaves the views dangling, and on 6 Dec 2026 that made a liveness walk drop live Phis, which the IR check reported as "Phi reads X, which nothing defines". Pass a reference to an instruction that outlives the loop.
- `compile --tac` prints the TAC as nested constructors, one field to a line. A scratch script that parses the dump and prints one instruction a line (`dst = Kind operands`) made each loop readable in a screen; keep one in the task's scratch directory, since the repository holds none.

Related: [[codebase/compile-command]], [[codebase/reducing-ir-check-failures]], [[codebase/tac-interpreter]]
