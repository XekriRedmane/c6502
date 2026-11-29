# include/CLAUDE.md

[README.md](README.md) describes the headers. This file holds what a
change to them has to keep.

- `BITINT_MAXWIDTH` in `limits.h` has to equal
  `bit_precise::kBitIntMaxWidth` (cpp/src/bit_precise.h), which the
  parser and the lexer check N against. No test compares the two.
  Raising either past 64 also needs runtime helpers wider than 8
  bytes.
- `stdbit.h` repeats `size_t` and the exact- and minimum-width
  typedefs of `stddef.h` and `stdint.h`, as C23 §7.18.1p1 specifies.
  A change to one of those typedefs has to be made in both headers,
  or a program that includes both gets conflicting typedefs.
- Every zero-page byte the Monitor routines touch has to be declared
  in `apple2/monitor_io.h` or `apple2/interactive_monitor.h`, because
  the compiler places its runtime block and zero-page globals on any
  byte left out, and no test checks the lists against the ROM. The
  comments in the two headers cite the listings the bytes come from.
  Two zero-page objects can't overlap, so a new byte goes in its own
  object or extends a `__monitor_*` one.
- A routine gets `preserves_x` or `preserves_y` only when every path
  through it in those listings leaves the register unchanged. The
  compiler trusts the attribute, and a wrong one miscompiles every
  caller that keeps a value in the register across the call.
