# The games' machines

- The examples' linker scripts place sections by object file name (`decode.o(.text ...)` in interpreter.ld), so a build that names its objects `zork-decode.o` links a different program, which once made 8 more calls than the original. Build each example's objects in a directory of their own, named after their units.
- Zork's `text` line in a game run is a CRC of `text()`, which strips each row's trailing spaces, so it can't show rows that differ only in trailing spaces. The screen is 40 by 24, and a scroll or HOME with a window past it throws.

Related: [[principles/make-checks-show-their-coverage]], [[principles/prove-it-works]]
