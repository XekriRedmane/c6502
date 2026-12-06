# Page loops

`make_page_loops` (the `PageLoops` pass) in
[cpp/src/passes/optimization/page_loops.h](../../cpp/src/passes/optimization/page_loops.h)
rewrites a loop over a 16-bit index as a loop over 256-byte pages,
with a byte index that steps in each pass and pointers that step once
a page. It runs in the TAC fixed-point loop under `-O`, on SSA form,
right after [loop-invariant code motion](licm.md) and before
[induction-variable strength reduction](induction.md), which would
otherwise give each address a 16-bit pointer stepped in every pass.
The unoptimized pipeline doesn't run it.

C written without `<string.h>` copies and clears screens, maps, and
buffers with loops such as `for (uint16_t i = 0; i < n; i++) dst[i] =
src[i];`. Kept as written, each pass steps a 16-bit counter and a
16-bit pointer for each array, and compares the counter's two bytes
with `n`. The 6502 form keeps the index in Y, reads and writes through
`(zp),Y`, and steps only the pointers' high bytes, once every 256
bytes, with the count of pages in X. `INY; BNE` ends each pass.

A *counted loop* here is a loop whose header has one Phi, a counter
that starts at 0 and steps by 1 at the end of each pass, and whose
header ends in the test that leaves the loop once the counter reaches
the *trip count*, a constant or a 16-bit value the loop doesn't
change. The counter's value in each pass is a number from 0 to the
trip count less 1, and the accesses happen in that order.

There are two rewrites.

- A constant trip count from 1 to 256 takes one page. The counter is
  then `ZeroExtend(j)` for a byte `j` in every pass, so the header
  gets a byte Phi for `j` and defines the old counter as its extend,
  and every reader of the counter in the loop stays as it is. The test
  moves to the end of the loop, `j' = j + 1; if (j' != t) goto
  header`, with `t` the trip count's low byte, which is 0 for 256.
  This rewrite places no condition on how the counter is read.
- A larger or variable trip count `n` takes `(n + 255) / 256` pages.
  Each address must be a loop-invariant base plus the counter. The
  first page is the partial one, so that `j` ends every page by
  wrapping to 0. `j` starts at `-n & 0xFF`, each base's pointer starts
  that many bytes below the base, and the first byte accessed is the
  base's. At the end of each page, each pointer steps by 256 and the
  count of pages steps down. A count of 256 pages is held as 0, which
  the test after the decrement reads as 256. A variable `n` of 0 skips
  the loop before any of this, as the original test did.

```
        [if (n == 0) goto exit]          ; a variable n only
        s = -(uint8_t)n                  ; where the first page starts
        pages = (n >> 8) + (s != 0)
        q = base - s                     ; one for each base
  outer:
        j0 = Phi(s, j')
  header:
        j = Phi(j0, j')
        ... the body, with q + ZeroExtend(j) for base + i ...
        j' = j + 1
        if (j' != 0) goto header
        q = q + 256
        pages = pages - 1
        if (pages != 0) goto outer
        goto exit
```

Before either rewrite, the pass merges a nest of two counted loops that
together walk a run of addresses one after another into one loop. The
inner counter `x` runs from 0 to W - 1 and the outer counter `y` from
0 to H - 1, and every address in the inner loop is a loop-invariant
base plus `W * y + x`, as `a[y][x]` is for an array whose rows are W
bytes long. The addresses then take the values base + k for k from 0 to
H * W - 1, in the order the nest made them, so the inner loop becomes
one loop over k with H * W passes, and the outer loop's body runs once.
The array's own shape doesn't matter, only the coefficients of the two
counters in each address. A merged loop of up to 255 passes has a byte
counter, which the indexed loads and stores read in X. A longer one has
a 16-bit counter, which the next round of the pass makes a page loop.

The merge and both rewrites read and write the same bytes in the same order as
the loops they replace, so source and destination arrays that overlap give
the same result, and a volatile access happens as often and in the
same place. A reader of the counter after the loop gets the trip
count, which is the counter's value when the original loop left.

## Example

Both listings are complete `-O` compiles, the first without the pass.

```c
#include <stdint.h>
extern uint8_t HGR2 [[c6502::address(0x4000)]][0x2000];
extern uint8_t SAVE [[c6502::address(0x6000)]][0x2000];
void copy_page2(void) { for (uint16_t i = 0; i < 0x2000; i++) SAVE[i] = HGR2[i]; }
```

### Before

`copy_page2` is 54 bytes. Induction-variable strength reduction gives
each array a pointer that steps in every pass, and the counter is kept
in a slot and in X.

```
   LDA   #<HGR2
   STA   __local_copy_page2__3
   LDA   #>HGR2
   STA   __local_copy_page2__4
   LDA   #<SAVE
   STA   __local_copy_page2__1
   LDA   #>SAVE
   STA   __local_copy_page2__2
   LDA   #$00
   STA   __local_copy_page2__i
   LDX   #$00
   BEQ   .loop@0_start
.copy_page2@rot@0:
   LDY   #$00
   LDA   (__local_copy_page2__3),Y
   STA   (__local_copy_page2__1),Y
   INC   __local_copy_page2__i
   BNE   .inc_done@0
   INX
.inc_done@0:
   INC   __local_copy_page2__3
   BNE   .inc_done@1
   INC   __local_copy_page2__4
.inc_done@1:
   INC   __local_copy_page2__1
   BNE   .loop@0_start
   INC   __local_copy_page2__2
.loop@0_start:
   SEC
   TXA
   SBC   #$20
   BCC   .copy_page2@rot@0
   RTS
```

### After

`copy_page2` is 35 bytes. The trip count is a multiple of 256, so the
pointers start at the arrays and `j`, in Y, starts at 0.

```
   LDA   #<HGR2
   STA   __local_copy_page2__3
   LDA   #>HGR2
   STA   __local_copy_page2__4
   LDA   #<SAVE
   STA   __local_copy_page2__1
   LDA   #>SAVE
   STA   __local_copy_page2__2
   LDY   #$00
   LDX   #$20
.copy_page2@pageloop@1:
.loop@0_start:
   LDA   (__local_copy_page2__3),Y
   STA   (__local_copy_page2__1),Y
   INY
   BNE   .loop@0_start
   INC   __local_copy_page2__4
   INC   __local_copy_page2__2
   DEX
   BNE   .copy_page2@pageloop@1
   RTS
```

A clear of a 2-D array of 11 rows of 11 bytes is one loop of 121
passes.

```c
#include <stdint.h>
extern uint8_t T[11][11];
void fill(void) { for (uint8_t y = 0; y < 11; y++) for (uint8_t x = 0; x < 11; x++) T[y][x] = 0; }
```

```
   LDA   #$00
   TAX
.fill@rot@0:
   STA   T,X
   INX
   CPX   #$79
   BCC   .fill@rot@0
   RTS
```

A copy of 256 bytes between two arrays at fixed addresses is the
one-page form. The 16-bit counter becomes `j`, and the two accesses
read it in X.

```c
#include <stdint.h>
extern uint8_t HP [[c6502::address(0xB600)]][256];
extern uint8_t MAP [[c6502::address(0x4000)]][0x1000];
void load_hp(void) { for (uint16_t i = 0; i < sizeof HP; i++) HP[i] = MAP[3328 + i]; }
```

```
   LDX   #$00
.loop@0_start:
   LDA   MAP+3328,X
   STA   HP,X
   INX
   BNE   .loop@0_start
   RTS
```

## When it applies

- The loop is a counted loop, with its counter of 2 bytes. The
  preheader is the block laid out just before the header and has the
  header as its only successor. The latch is the one block in the loop
  that jumps back to the header, with a `Jump` as its last
  instruction. The step of the counter and the copies that carry it
  to the Phi are in the latch, and each is read only by the next, the
  last only by the Phi.
- No block of the loop but the header leaves it, and the block the
  header leaves for has the header as its only predecessor and no
  Phi.
- The test keeps the loop running while `i < t`, `i != t`, or `i <= t`
  holds, for a constant `t` (a trip count of `t`, or `t + 1` for
  `<=`). The compare must read each value of the counter from 0 to the
  trip count as itself, so a signed compare limits the trip count to
  32767, and a compare of the counter's extension to a wider type
  limits it to the counter's range. A variable bound must be an
  unsigned `<` or a `!=`, of the counter itself, by a 16-bit SSA value
  defined outside the loop. A byte counter's test may also be the mask
  test that the jump folds make of `i < 2^n`, which leaves once
  `i & (256 - 2^n)` isn't 0, as `i < 128` tests bit 7.
- The header's instructions between its Phi and its test are pure.
  Those that only compute the test go with it, and the others, such as
  a `ZeroExtend` of the counter that CSE has shared with the body, are
  treated as code of the loop.
- For more than one page, each value in the loop that depends on the
  counter is computed by copies, extends, truncations, adds,
  subtracts, multiplies by a constant, and shifts left by a constant,
  from the counter and from loop-invariant values (an SSA value
  defined outside the loop, an object's address, or a static that is
  `const` and not `volatile`, such as `static uint8_t *const p`). A
  value of one byte must hold its exact value, from 0 to 255, for
  every value of the counter. Each such value is read only in the loop,
  by another such value or as the address of a 1-byte `Load` or
  `Store`, and each address is a base plus the counter, with a
  coefficient of 1. There are at most four bases.
- For a nest, both loops are counted loops with constant trip counts H
  and W, and H * W is at most 65535. The outer loop holds exactly one
  loop, and its blocks outside the inner loop run in a line and hold
  only pure instructions, since they then run once. The values that
  depend on either counter meet the conditions above, and each address,
  computed in the inner loop, is a base plus `W * y + x`.

## What it leaves alone

- A counter read for more than one page in any other way, such as
  `dst[i] = (uint8_t)i`, a call's argument, or the index of a 2-byte
  access, which could cross a page in the middle of its bytes.
- A loop whose counter doesn't start at 0 or doesn't step by 1, a loop
  with a `break` or a `return`, and a loop that counts down.
- A signed `<` against a variable bound, which leaves the loop at once
  for a negative bound.
- More than four bases, since each one takes a 2-byte zero-page
  pointer for the whole loop.
- A nest whose inner loop covers part of a row, such as `x` from 7 to
  9, or whose outer loop holds a call, a store, or a branch around the
  inner loop.
- A function outside SSA form, where the pass does nothing.

## Related

- [Induction-variable strength reduction](induction.md) steps a
  pointer in every pass for the 16-bit addresses of loops this pass
  leaves alone.
- [Indirect-indexed access through a pointer](recognize_indirect_indexed.md)
  makes each access through a page's pointer `(zp),Y`, and
  [indexed access to a static array](static_indexed_access.md) makes
  each access of the one-page form `abs,X`.
