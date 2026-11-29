# examples/CLAUDE.md

[README.md](README.md) describes the examples, the three game ports,
and how Zork's program counters are translated.

## Adding a new example

The `compile-example` skill (project-local) wraps the canonical
compile command. Type `/compile-example <name>` to compile
`examples/<name>.c` with `-O` and compare the text with
golden/O/examples/<name>.s. The golden files hold a job for each
example in each mode (cpp/src/golden.h), and an example that has none
isn't checked by `check-golden`. A new example's jobs are added to
each mode's manifest by hand, and `check-golden --update` then fills
in what they give (cpp/README.md, "The golden files").

Before translating more of Zork's code, read README.md's "Translating
Zork's code", and declare the program counters as `uint24_t` the way
`zork.h` does.

## The game ports' READMEs

A port of a game (Zork, Lode Runner, Ali Baba) has a README that
compares the C with the original. Robert set two conventions for it.

- It doesn't list the compiler changes the port needed. The commits
  and docs/ record those.
- Its size table has the original's code, the original's data, the C
  program's code, the C program's data, and the difference of the
  totals (code plus data) from the original's, in percent. To split
  the original into code and data, assemble it with dasm and read the
  listing. HEX, DC, DS, and BYTE lines count as data, and a macro's
  bytes count with the line that invokes it.
