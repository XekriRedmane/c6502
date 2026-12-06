# Byte loads through a pointer

- A byte `Load(p)` and an `IndirectIndexedLoad(p, 0)` read the same byte but lower differently. `translate_load` emits an `Indirect{0}` operand, and `translate_indirect_indexed_load` emits `LDY #0` and `IndirectY`, so the asm passes schedule and pair the two forms differently. On 6 Dec 2026, rewriting every byte `Load(p)` as `IndirectIndexedLoad(p, 0)` in `recognize_indirect_indexed` made the golden programs 105 bytes longer in all, 52 smaller and 9 larger, with arrow.c 128 bytes longer and classify_params.c 106. The rewrite was dropped. Only a `Copy` of a pointer that SSA didn't rename is read that way (`through_copy`).
- Folding `p + 0` to a `Copy` turned `p[0]` into a plain `Load(p)`, which CSE then merged with an earlier `*p`. Merging two loads keeps the byte in a zero-page temporary, `STA t` and then `ADC t`, which is 2 bytes longer than reading it again with `ADC (p),Y`. Ali Baba's `display_message` in text.c grew that way. A pass that adds a load-merging opportunity should expect small growth of this kind in the games.

Related: [[codebase/golden-and-frozen-checks]], [[codebase/compile-command]], [[codebase/game-machines]]
