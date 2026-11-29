# Commuted ADC, AND, and ORA

`apply_adc_commute` in
[cpp/src/passes/adc_commute.h](../../cpp/src/passes/adc_commute.h)
rewrites `STA temp; ...; LDA mem; CLC; ADC temp; STA mem` so that the
`ADC` reads `mem` and the `LDA mem` goes away. It runs in the peephole
fixed point, which both pipelines run, but no program in the test
corpus makes it fire in the unoptimized pipeline, where the spill slot
is on the soft stack and the pass accepts only a `Data` or `ZP` one.

A compound assignment `mem += v`, with `v` just computed into A,
spills A to a temporary, loads `mem`, and adds the temporary. A
still holds `v` when the `LDA mem` runs, and addition is
commutative, so `ADC mem` computes the same sum without the load.
`AND` and `ORA` are commutative too and get the same rewrite. The
pass leaves the `STA temp` in place, and `asm_dead_store` deletes it
on a later sweep when nothing else reads `temp`. For an absolute
`mem` and a zero-page `temp`, the rewrite saves 2 bytes and 3 cycles,
and the store's removal saves 2 bytes and 3 more.

## Example

```c
unsigned char total;
unsigned char sample(void);
void accumulate(void) {
    total += sample();
}
```

### Before

```
accumulate:
   JSR   sample
   STA   __local_accumulate__0
   LDA   total
   CLC
   ADC   __local_accumulate__0
   STA   total
   RTS
```

### After

```
accumulate:
   JSR   sample
   STA   __local_accumulate__0
   CLC
   ADC   total
   STA   total
   RTS
```

The final output is `JSR sample; CLC; ADC total; STA total; RTS`.

## When it applies

- The window opens with a non-volatile `STA temp`, where `temp` is a
  `Data` or `ZP` operand.
- Any number of instructions may follow before the load, as long as
  each is a `Mov`, `INC`, `DEC`, `CLC`, `SEC`, `CMP`, or `BIT`, leaves
  A alone as it's emitted, and has no operand that `may_alias` says
  could address `temp`. This band admits the `LDX` or `LDY` that sets
  up an indexed `mem`.
- Next is a non-volatile `LDA mem`, where `mem` is a `Data`, `ZP`,
  `abs,X` / `abs,Y`, or `(zp),Y` operand, optionally followed by `CLC`
  or `SEC`. A `(zp),Y` operand's `LDY #k` moves from the load to the
  operation with only the `CLC` or `SEC` between, so Y ends the same.
  `E->level |= h(x)` is `JSR h; LDY #$0A; ORA (E),Y; STA (E),Y` (see
  [a compound assignment's call first](calls_first.md)).
- Then comes an `ADC`, `AND`, or `ORA` of `temp` into A. A store of
  the result back to `mem`, as `mem += v` makes, may follow, but
  needn't: in `print_zstring` (examples/zork/zstring.c),
  `get_alphabet() + z` is `STA t; LDA z; CLC; ADC t` without the
  rewrite and `CLC; ADC z` with it.

The rewrite keeps `v` in A through the band, so an instruction
counts as writing A when it's emitted through A. That's a `Mov` into
A, a `Mov` into memory from an immediate or from memory (`LDA #imm;
STA dst`), an X / Y transfer (`TXA; TAY`), and anything with a
soft-stack or indirect operand, whose expansion can use A and loads
Y. So in

```c
void accumulate(void) {
    unsigned char v = sample();
    other = 7;
    total += v;
}
```

the `LDA #$07; STA other` between the spill and the load keeps the
pattern from matching, and the code stays `STA
__local_accumulate__0; LDA #$07; STA other; LDA total; CLC; ADC
__local_accumulate__0; STA total`.

## A byte that X or Y holds

`LDA #k; CLC; ADC m` becomes `TXA; CLC; ADC #k` when X holds the byte
`m`, and the same with Y, `AND`, and `ORA`
(`apply_register_copy_commute`, which `apply_adc_commute` runs after
its own rewrite). The load may be of a byte `n` in memory in place of
the constant, when it isn't a volatile access, and `ADC n` then reads
it one instruction later. X holds `m` when the straight-line code
before the load last stored X there or loaded X from it (not as a
volatile access), and nothing since has written X or may have written
`m`. A store through a pointer counts unless `m` is out of every
pointer's reach (`asm_aliasing.unreachable_by_pointer`), and a label,
a call, or an instruction of any other kind ends the search. The
operation is commutative, so A and every flag come out the same.

A byte divided by a constant leaves the quotient in X
([a byte divided by a constant](byte_divide.md)). In Ali Baba's
`load_scene_from_disk`, once its `%` and `/` share one loop, `0x11 +
s / 13` comes out of the peephole fixed point as `STX t; LDY #$05;
STA (P),Y; LDA #$11; CLC; ADC t` without this rewrite and as `LDY
#$05; STA (P),Y; TXA; CLC; ADC #$11` with it, after the `STX t` that
nothing reads any more goes.

## What it leaves alone

- A subtract. `total -= sample();` keeps `LDA total; SEC; SBC
  __local_accumulate__0`, because `SBC` isn't commutative.
- An `EOR`, whose asm atom has a different shape.
- A band holding a call, a push or pull, a branch, a label, or any
  other instruction outside the list above.
- Any volatile load or store in the window.

## Related

[Asm dead store](asm_dead_store.md) deletes the spill that this pass
leaves unread.
