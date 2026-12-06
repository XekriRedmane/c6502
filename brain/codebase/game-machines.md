# The games' machines

- The examples' linker scripts place sections by object file name (`decode.o(.text ...)` in interpreter.ld), so a build that names its objects `zork-decode.o` links a different program, which once made 8 more calls than the original. Build each example's objects in a directory of their own, named after their units.
- An `event` line of `c6502cpp game-run` ends with `state <digest>`, and the cycle count is the field just before `state`. A script that read the last field as the cycles once reported a 13% speedup from a loop that saves 74,000 cycles. The program runs until it has made the original's number of events, so the cycles at the last event compare two builds of one game. Ali Baba's keys arrive by count of KBD reads, so a faster build doesn't shift where the waits fall. Zork's run has `call` lines with no cycle count, and its `end` line gives `instructions N`, which is the figure to compare between two builds of the interpreter.
- Zork's `text` line in a game run is a CRC of `text()`, which strips each row's trailing spaces, so it can't show rows that differ only in trailing spaces. The screen is 40 by 24, and a scroll or HOME with a window past it throws.

Related: [[principles/make-checks-show-their-coverage]], [[principles/prove-it-works]]
