# AST-level optimization

This directory holds the optimizations that run on the C AST, which
are part of the `-O` pipeline. The only one today is `unroll_program`.
The directory follows the shape of the other optimizer directories
(`cpp/src/passes/optimization_*/`), so that more AST-level
optimizations have a place to go.

## Module roster

- `unroll.h` — `unroll_program`, which runs under `-O` after parsing
  and before identifier resolution. Every for loop marked
  `[[c6502::unroll]]` (with the shape `init=const; cond=var<const;
  step=var=var+const` and an iteration count known at compile time) is
  fully unrolled in place. The trip count follows C. The induction
  variable wraps at its own width and signedness, and the condition
  compares in the type of the usual arithmetic conversions. A marked
  loop that never ends (the variable repeats a value, as `uint8_t i <=
  255` does) or doesn't match the shape is a one-line `UnrollError`
  compile error.

Unrolling before name resolution gives each unrolled body its own
renamed identifiers for each iteration, and unrolling before type
checking means no `SymbolTable` entries have to be fixed up afterward.
[docs/optimizations/unroll.md](../../../../docs/optimizations/unroll.md)
describes the pass in full, with an example and the cases it leaves
alone.
