# Loops that step a pointer

- `walking_y` (cpp/src/passes/walking_y.cpp) reached 4 of the 29 loops that round 3's `LDY0_PTRINC` scan counted in Ultima I, 18 bytes against the 87 that the scan estimated. Most of the others call a routine that writes Y (`putch`, `line_to`, `shape_scale`), use Y for a second index (`death`'s column), or read the pointer after the loop (`print_name_at`'s first loop, whose pointer the second loop goes on reading). Count a loop's calls and other uses of Y before estimating what keeping Y across the loop saves.
- A pass that removes an `LDY` from a loop takes away what `y_peephole` knew about Y after the loop. `y_peephole` follows Y on the emitted text from the last label, so an access just after the loop's exit had no `LDY` of its own while the loop's last load was in front of it. Zork's `main` grew 2 bytes that way until `walking_y` rewrote those accesses itself.
- The `ORA #$00` that tests a byte again after a pointer's `INC` appears only in a later sweep, where `redundant_load` turns a reload of the byte into it. Run once after `walking_y`, `test_before_step` missed `map_refresh`'s, and it runs in the sweep for that reason.
- Moving a step past the test in the sweep can let `rotate_loop_test` rotate the loop, which brings a call into the loop's range. `msg_print` then lost `walking_y`'s hoisted load, and came out 1 byte longer than when `test_before_step` ran after `walking_y`.

Related: [[codebase/pointer-loads]], [[codebase/peephole-convergence]], [[codebase/size-table-and-link]]
