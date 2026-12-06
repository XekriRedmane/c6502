# Induction-variable strength reduction

`reduce_induction_strength` (the `ReduceInductionStrength` pass) in
[cpp/src/passes/optimization/induction.h](../../cpp/src/passes/optimization/induction.h)
keeps a 16-bit value that a loop computes from its counter in a
variable of its own, which the loop steps by a constant on each pass.
It runs in the TAC fixed-point loop under `-O`, on SSA form, right
after [loop-invariant code motion](licm.md). The unoptimized pipeline
doesn't run it.

An *induction variable* is a loop counter, a Phi in the loop's header
whose value from inside the loop is its own value plus a constant
`step`. A value is *affine* in the counter `i` when the loop computes
it as `scale * i + base`, where `scale` is a constant and `base` is a
sum of constants and loop-invariant values. A row of a 2-D array is
the usual case. `BANK[s * 96 + g]` in a loop over `s` multiplies `s`
by 96 on every pass, with a loop of eight shift-and-add steps, and
adds `g` and the array's address to the product. Each pass's address
is the last one plus 96, so the pass keeps the address in a variable
that starts at `&BANK + g` and adds 96 to it at the end of each pass.
A 16-bit index into two arrays, as in `dst[i] = src[i]`, works the
same way, with two pointers that step by one.

All the arithmetic is modulo 2^16, where `scale * (i + step) + base`
equals `scale * i + base + scale * step` exactly. The one exception is
a counter of one byte that the value zero-extends, since the byte
wraps from 255 to 0 where its 16-bit extension doesn't. The pass then
requires the loop's header to end in the test that leaves the loop,
so that every pass that steps the counter has passed the test, and
requires that test to keep the counter from wrapping. With `i < N`
holding in the loop, the counter is at most N - 1, and N - 1 + step
must be at most 255.

## Example

```c
#include <stdint.h>
extern uint8_t BANK[16 * 96];
void roll(uint8_t g) {
    uint8_t carry = BANK[15 * 96 + g];
    for (uint8_t s = 0; s < 16; s++) {
        uint8_t b = BANK[s * 96 + g];
        BANK[s * 96 + g] = carry;
        carry = b;
    }
}
```

### Before

```
Label(.roll@ssa_block@0)
...
ZeroExtend(@0.g, %2.1)
...
Copy(%6.1, @2.s.1)
Label(.loop@0_start)
Phi(@1.carry.2, [PhiArg(.roll@ssa_block@0, @1.carry.1), PhiArg(.loop@0_continue, @1.carry.3)])
Phi(@2.s.2, [PhiArg(.roll@ssa_block@0, @2.s.1), PhiArg(.loop@0_continue, @2.s.3)])
ZeroExtend(@2.s.2, %7.1)
JumpIfCmp(>=, @2.s.2, 16uc, .loop@0_break)
GetAddress(BANK, %9.1)
Copy(%7.1, %10.1)
Binary(*, %10.1, 96, %11.1)
Copy(%2.1, %12.1)
Binary(+, %11.1, %12.1, %13.1)
Binary(+, %9.1, %13.1, %14.1)
Load(%14.1, %15.1)
Copy(%15.1, @3.b.1)
GetAddress(BANK, %16.1)
Copy(%7.1, %17.1)
Binary(*, %17.1, 96, %18.1)
Copy(%2.1, %19.1)
Binary(+, %18.1, %19.1, %20.1)
Binary(+, %16.1, %20.1, %21.1)
Store(@1.carry.2, %21.1)
Copy(@3.b.1, @1.carry.3)
Label(.loop@0_continue)
Copy(@2.s.2, %22.1)
Binary(+, @2.s.2, 1uc, %23.1)
Copy(%23.1, @2.s.3)
Jump(.loop@0_start)
Label(.loop@0_break)
Ret()
```

### After

```
Label(.roll@ssa_block@0)
...
ZeroExtend(@0.g, %2.1)
...
Copy(%6.1, @2.s.1)
GetAddress(BANK, %14.1.pre0)
Binary(+, %14.1.pre0, %2.1, %14.1.pre1)
Label(.loop@0_start)
Phi(@1.carry.2, [PhiArg(.roll@ssa_block@0, @1.carry.1), PhiArg(.loop@0_continue, @1.carry.3)])
Phi(@2.s.2, [PhiArg(.roll@ssa_block@0, @2.s.1), PhiArg(.loop@0_continue, @2.s.3)])
Phi(%14.1.iv0, [PhiArg(.roll@ssa_block@0, %14.1.pre1), PhiArg(.loop@0_continue, %14.1.ivn0)])
ZeroExtend(@2.s.2, %7.1)
JumpIfCmp(>=, @2.s.2, 16uc, .loop@0_break)
...
Copy(%14.1.iv0, %14.1)
Load(%14.1, %15.1)
Copy(%15.1, @3.b.1)
...
Copy(%14.1.iv0, %21.1)
Store(@1.carry.2, %21.1)
Copy(@3.b.1, @1.carry.3)
Label(.loop@0_continue)
Copy(@2.s.2, %22.1)
Binary(+, @2.s.2, 1uc, %23.1)
Copy(%23.1, @2.s.3)
Binary(+, %14.1.iv0, 96u, %14.1.ivn0)
Jump(.loop@0_start)
Label(.loop@0_break)
Ret()
```

The load's address `%14.1` and the store's address `%21.1` have the
same affine form, so both become copies of the one new variable
`%14.1.iv0`. The start value is the form with the counter at 0, which
is `&BANK + g`. The old multiplies and adds have no reader left, and
dead-store elimination removes them in the same round of the fixed
point. The final code for `roll` is 58 bytes, where it was 97, and
each pass adds 96 to a zero-page pointer and reads and writes through
it.

```
.roll@rot@0:
   LDY   #$00
   LDA   (__local_roll__g),Y
   STA   __local_roll__0
   LDA   __local_roll__carry
   STA   (__local_roll__g),Y
   DEC   __local_roll__s
   LDA   __local_roll__g
   CLC
   ADC   #$60
   STA   __local_roll__g
   BCC   .carry_inc@0
   INC   __local_roll__1
.carry_inc@0:
   LDA   __local_roll__0
   STA   __local_roll__carry
   LDA   __local_roll__s
   BNE   .roll@rot@0
```

## When it applies

- The loop is a natural loop with one predecessor outside it, the
  preheader, whose only successor is the header, and one predecessor
  inside it, the latch, which isn't the header. Both start with a
  label.
- The counter is a Phi in the header with one source from the
  preheader and one from the latch. The latch's source is, through
  copies, `i + step` or `i - step` for a constant `step`, and the
  counter is 1 or 2 bytes wide.
- The value is 2 bytes wide and affine in a counter. The forms the
  pass follows are the counter itself, a `ZeroExtend` of an unsigned
  byte counter to 2 bytes, a copy, an add or subtract of a
  loop-invariant value, a multiply by a constant, a left shift by a
  constant, and a negation. A loop-invariant value is a constant, an
  SSA value defined outside the loop, or a value the loop computes
  from those with an extend, a `Truncate`, a copy, a `Binary`, a
  `Unary`, or a `GetAddress`.
- Something other than another affine value of the loop, or a
  `Truncate`, reads the value.
- The value is a pointer, or an integer whose scale isn't a power of
  two. An integer such as `i * 4 + j` is often an index that the
  [narrowing passes](narrow_byte_range.md) compute in one byte, and a
  multiply by a power of two is a few shifts.
- The value doesn't add an unscaled byte counter. `p + ZeroExtend(i)`
  reads as `(p),Y` or `abs,X` with `i` in the index register, which a
  stepped pointer can't beat. An unscaled 2-byte counter qualifies
  when the value adds a loop-invariant value other than a constant
  to it, the step is 1 or -1, and the loop makes no call, since the
  step is then `INC` or `DEC` where the add of the base was a 16-bit
  add.
- A byte counter isn't scaled by a multiple of 256, which only moves
  the byte into the high byte.
- The value doesn't scale a byte counter by the element size of a
  table that [split tables](split_tables.md) may split, an array of
  at most 256 `const` integers or pointers outside zero page and at no fixed
  address. The split table's `LDA lo,X` and `LDA hi,X` read it more
  cheaply than a pointer could.

Values with the same affine form share one variable. A constant part
from 0 to 255 stays out of the variable and is added back where the
value was computed, so that `fw[0x0C]` and `fw[0x11]` share a pointer
and read it through `(zp),Y`. The new names are `<value>.iv<k>` for the
variable, `<value>.ivn<k>` for its next value, and `<value>.pre<k>` for
the start value's temporaries, and they are added to the symbol table
and the set of SSA names.

## What it leaves alone

- A value of one byte, such as `i * 3` used as the index of a table
  of at most 256 bytes.
- `base + ZeroExtend(i)` with no scale, which the indexed addressing
  modes read with `i` in the index register, and `i + c` with no
  scale and a constant `c`, which costs no more than the counter
  itself.
- A byte counter that a test doesn't keep from wrapping, such as
  `do { ... T[i * 3] ... } while (++i != 4);` starting at 250, or one
  compared as a signed byte, which bounds it only from -128 to 127.
- A loop whose header two blocks inside the loop jump back to.

## Related

[Loop-invariant code motion](licm.md) runs just before this pass and
moves the parts of an address that a loop doesn't change to its
preheader. [Strength reduction](strength_reduction.md) rewrites a
multiply by a constant as shifts and adds, inside one pass of a loop.
[A loop counted down to 0](count_down.md) can then count the loop's
counter down, as in the example, where nothing but the test reads it.
