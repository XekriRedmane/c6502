# cpp/src/sim/CLAUDE.md

This file holds what a change here has to keep.

- The CPU copies py65 1.2.0, py65's departures from the NMOS 6502
  included, because every expected value and cycle count in the tests
  was taken on py65. Don't correct one of those departures toward the
  real chip. The single steps and decimal-mode results in
  cpp/tests/frozen/cpu/ were recorded on py65, and nothing in the
  repository can write them again, so they stay the reference.
- The instructions' semantics are `Core` in cpu_core.h. `Cpu` runs it
  on bytes, and the proof of the effects table
  (cpp/tests/test_asm_effects.cpp) runs it on the symbolic bytes of
  cpp/tests/symbolic_6502.h. A flag or value that depends on data is
  computed with `select`, and a jump that depends on data goes through
  `decide` or `jump_target`, since a symbolic condition has no
  conversion to `bool`, and an `if` on one doesn't compile. The game
  runs in the tests run on `Cpu`, so a change to `Core` is timed on
  `c6502cpp game-run` against the build before it.
- `instruction_size` and `assemble` have to give the bytes that
  `asm_to_asm2` and `asm_emit` produce, since the passes that measure
  code (`long_branches`, `short_jumps`, `outline_runs`, `shared_tails`,
  `tail_merge`, `rotate_loop_test`, and others in cpp/src/passes/)
  read the sizes from here. A change to a lowering in
  cpp/src/passes/asm_to_asm2.cpp, such as the prologue, the `Ret`, or
  `expand_decimal_arith`, needs the matching change here.
- The games' machines decode each instruction's soft-switch access
  before it runs (`game::soft_switch_access`) and don't use the CPU's
  read and write callbacks on purpose. The callbacks would also see
  accesses such as `JMP ($C0xx)`, which the decoding leaves out, so
  switching to them would change the events that the game tests
  compare between the original and the C program.
- The game tests run only where ZORK_DSK, LODE_RUNNER_DIR,
  ALI_BABA_DIR, and ULTIMA1_DIR are set, and doctest reports them as
  skipped otherwise.
  Set them before checking a change to a machine (tests/CLAUDE.md
  gives the values on Robert's machine).
- The runtime's addresses are the same for every layout, and the
  helpers follow one another from `$E000`. A change to the runtime or
  to a helper's size moves them, and the `define @sim_defsyms` line at
  the top of golden/links.txt is a literal copy of `defsym_args` that
  has to be updated by hand (cpp/src/rtlib/CLAUDE.md).
- A chapter program added to `sim_skips()` in
  cpp/tests/sim_chapters.cpp needs an entry in docs/sim_findings.md
  that gives the reason.
