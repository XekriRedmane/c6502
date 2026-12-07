# TAC integer constants hold bit patterns

- A signed TAC constant stores its bit pattern, so `ConstChar(255)` is -1 and `ConstInt(65535)` is -1. `bit_precise::make_const` and the type checker write them that way, and `bit_precise::raw_value` returns the pattern.
- A pass that compares a constant with 0, takes its sign, or uses it as a bound reads it with `bit_precise::const_value`, which wraps the pattern to the class's width and signedness. Until 6 Dec 2026 `value_range`'s `int_const` returned the pattern, so `max_value` bounded `-1 >> n` by 255, and `narrow_byte_range` did `1 % (long)(-1 >> n)` on unsigned bytes (fuzz.exprs seed 89077).
- `raw_value` is right where the pattern is what counts. Examples are an AND mask, the significant bytes of a constant, and a product taken modulo 2^width, as in `distribute_constant`.
- A miscompile that `fuzz tac-passes` blames on a narrowing pass can sit in `value_range`, which the narrowing reads. Check the bound that the narrowing relied on before changing the pass.

Related: [[codebase/fuzzers]], [[principles/fix-root-causes]]
