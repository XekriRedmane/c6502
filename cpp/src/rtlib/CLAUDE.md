# cpp/src/rtlib/CLAUDE.md

[README.md](README.md) describes the runtime library. This file holds
what has to change together when a helper changes.

- Check a change to a helper in the simulator first
  (cpp/tests/test_runtime_helpers_sim.cpp,
  test_runtime_library_sim.cpp, and test_bin_to_bcd_sim.cpp for
  `bin16_to_bcd`). Then write cpp/tests/frozen/rtlib_helpers.txt again
  with `c6502cpp helper-dump`, since cpp/tests/test_rtlib_helpers.cpp
  fails until the capture matches the builders.
- test_rtlib_helpers.cpp also lists the helpers in the library's order
  and each one's `HARGS` footprint as literal numbers. A helper that's
  added, removed, or changed in what it touches needs those lists
  edited by hand.
- A helper's `HARGS` layout is written in three places, which are
  `tac_to_asm`'s calls, the comment on the helper's builder, and the
  table in docs/architecture.md, "The helpers' exchange block". The
  tests through linked C catch a mismatch between the first two in
  behavior, but nothing compares the comment or the table with the
  code, so change all three together. A 6502 version written for a
  helper that the simulator runs as a hook (the 64-bit and
  floating-point ones) has to take the layout the hook reads in
  cpp/src/sim/runtime.cpp.
- A helper that sets the decimal flag has to be named in
  `decimal_mode_helpers`, or the IR checks reject its `SetDecimal`.
  test_rtlib_helpers.cpp checks that `bin16_to_bcd` is the only one,
  so a new one updates that case too.
- The simulator lays the helpers down one after another from `$E000`,
  so a helper whose size changes moves the address of every helper
  after it. `sim::defsym_args` follows, but the `define @sim_defsyms`
  line at the top of golden/links.txt is a literal copy of those
  addresses that the golden links pass to the linker, and nothing in
  cpp/src/golden.cpp computes it. Update that line by hand when the
  addresses move.
