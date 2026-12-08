# Finding loops in the final asm code

- The final code's control flow graph can be irreducible. `short_jumps` turns a `JMP` into a branch on a flag that earlier instructions set, and the branch's fall-through, which no run takes, is still an edge. In front of a nested pair of loops (`show_anim_line` in examples/lode_runner/wipe.c), the `JMP` to the outer loop's test becomes `BNE` after `LDX #$FF`, and its fall-through enters the outer loop at the inner loop's start. The outer loop then has two entries, and no natural loop that dominators define holds it.
- On 7 Dec 2026 keep_loops.cpp first found loops by dominators, and the outer `keep` loop of wipe.c lost its marks silently under `-O`. Golden showed it, since only one `keep` record appeared for two loops. keep_loops.cpp now builds a loop nesting forest from strongly connected components (Steensgaard's method), which handles several entries.
- A test of a loop analysis should include that wipe.c shape, as test_keep_loops.cpp does. A hand-drawn graph with only one entry to each loop passes either method.

Related: [[codebase/tac-loop-shapes]], [[codebase/golden-and-frozen-checks]]
