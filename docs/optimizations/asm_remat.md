# Rematerialization of staged values

`apply_remat` in
[cpp/src/passes/asm_remat.h](../../cpp/src/passes/asm_remat.h)
replaces a read of a zero-page staging slot with a fresh load from the
place the value came from, which leaves the store into the slot with
no reader. It runs in the peephole fixed point. The fixed point runs
in both pipelines, but the pass can fire only in the optimized one,
because the staging slots it rewrites are the `__local_<fn>__*`
body-local slots that the asm register allocator hands out. The
unoptimized pipeline keeps locals on the soft stack, and it passes no
slot-symbol map, which the pass's second step requires.

After register allocation, a value that has to live across code that
clobbers A is often parked in a body-local slot with `STA` and read
back later with `LDA`. When the value was loaded from an immediate, a
static, or a static indexed by X or Y, and nothing between the store
and the read can change that source, loading the source again gives
the same byte. The pass rewrites the read to load the source. A
second step in the same call then finds every store into a
`__local_*` slot that nothing in the function reads. A store from A,
X, or Y is dropped, and a memory-to-memory store becomes a plain load
into A. The load that fed the dropped store is usually dead too, and
a later pass in the fixed point removes it. In the example below, the
whole change saves 4 bytes and 6 cycles, counted from the listings,
and the function no longer uses its slot.

## Example

```c
#include <stdint.h>
static const uint8_t glyph[8] = {1, 2, 4, 8, 16, 32, 64, 128};
uint8_t plot(uint8_t i, uint8_t *p) {
    uint8_t bits = glyph[i];
    *p = 0;
    return bits;
}
```

### Before

```
   TAX
   LDA   glyph,X
   STA   __local_plot__0
   LDA   __zpabi_plot__p_0
   STA   DPTR
   LDA   __zpabi_plot__p_1
   STA   DPTR+1
   LDA   #$00
   LDY   #$00
   STA   ($80),Y
   LDA   __local_plot__0
   RTS
```

### After

```
   TAX
   LDA   glyph,X
   LDA   __zpabi_plot__p_0
   STA   DPTR
   LDA   __zpabi_plot__p_1
   STA   DPTR+1
   LDA   #$00
   LDY   #$00
   STA   ($80),Y
   LDA   glyph,X
   RTS
```

[Memory value propagation](memory_value_propagation.md) makes the
same kind of rewrite across the whole CFG, and it runs earlier in each
sweep of the fixed point. It discards every fact about slot contents
at a store through a pointer, though, so after the `*p = 0` here the
read is left for this pass. Afterward, [asm dead-store elimination](asm_dead_store.md)
drops the two `DPTR` stores, and `apply_dead_a_arith_elimination`
drops the first `LDA glyph,X` along with the two loads of `p`.

### A high byte parked through X

`cap_food` in `examples/ultima1/twn_drop.c` clamps a 16-bit field to
9999 with `if (player.food > 9999) player.food = 9999;`. The compare
loads the field as `LDA; LDX` and parks the high byte.

```
   LDA   player+120
   LDX   player+121
   STX   __local_cap_food__0
   SEC
   SBC   #$10
   LDA   __local_cap_food__0
   SBC   #$27
```

The pass reads `player+121` again, since nothing stores to that byte
before the read. The stores to `player+120` and `player+121` after the
branch don't matter, because the load and the read are in one block.
The `STX` goes, and with it the `LDX`, which nothing reads any more.

```
   LDA   player+120
   SEC
   SBC   #$10
   LDA   player+121
   SBC   #$27
```

## When it applies

The rewrite starts from a staging store, a `Mov` that isn't volatile
into a `__local_*` slot at offset 0. The value stored is either the
source of a memory-to-memory `Mov`, or the source of the nearest
earlier load into the register stored (A, X, or Y) in the same block.
The backward search for a load into A stops at any other instruction
that writes A, such as an `ADC`, an `AND`, a shift of A, or a `PLA`,
and the search for a load into X or Y at any other write of that
register, such as an `INX` or a transfer. A 16-bit value loaded for an
add or a compare comes in as `LDA m; LDX m+1`, and the high byte is
parked with `STX`, so following X covers it. The source must be one
of the following operands.

- An `Imm`, `ImmLabelLow`, or `ImmLabelHigh` operand, which no
  instruction can change.
- A `Data` operand, when nothing between the load and the read stores
  to the same byte of the same name, stores to an element of that name
  indexed by a register, or stores through a pointer that can reach
  it. Stores to the name elsewhere in the function don't matter, since
  the load and the read are in one block.
- An `IndexedData` operand, when nothing between the load and the read
  stores to any byte of its name, stores through a pointer that can
  reach it, or writes the index register.
  An operand lowered with an `LDY #off` setup (`Frame`, `Stack`,
  `Indirect`, `IndirectZp`) counts as a write to Y.

From the staging store, the pass scans forward in the same block and
rewrites every `Mov` that reads the slot and isn't volatile. The scan
stops at a label, a jump or branch, a call, a return, a
`FunctionPrologue`, an `AllocateStack`, a `LoadAddress`, or any
instruction that writes the slot.

A store through a pointer (`(DPTR),Y` or `(zp),Y`) or an indexed
store to a raw address, between the load and the read, counts as a
possible write to the static. The exception is a static with internal
linkage whose address the program never forms, by an `ImmLabelLow` or
`ImmLabelHigh` operand, a `LoadAddress`, or an `AddressInit` in some
static's initializer. No pointer can point into such a static. The
example above is rewritten because `glyph` is `static` and only ever
read as `glyph,X`. With a global `g`, the function `uint8_t f(uint8_t
*p) { uint8_t t = g; *p = 7; return t; }` keeps its slot, since `g`
can be reached from another translation unit, and `f(&g)` after `g =
3` returns 3. A store to another static indexed by X or Y doesn't
count, because in a valid program it stays inside that static. The
pass has no access to `const` qualifiers, so a global `const` table
loses the rewrite across a pointer store as well.

The second step drops or shortens a non-volatile `Mov` into a
`__local_*` slot at offset 0 when no instruction in the function reads
the slot's address. The addresses are compared through the slot-symbol
map, so a slot that forms one byte of a pointer pair for an
`(zp),Y` access counts as read. A slot whose address is built
anywhere in the function, by an `ImmLabelLow`, an `ImmLabelHigh`, or a
`LoadAddress`, is kept, since a pointer can read it without naming it.

A `Mov` of a constant or a memory byte into memory, `Mov(#k, M)` or
`Mov(M, N)`, emits as `LDA src; STA dst`, so it counts as the
producer of A, with `src` its value. A search that passed over it
would take an earlier load for A's value, and `Mov(#$80, l19); STA t`
would then be rematerialized as that earlier value.

## What it leaves alone

- A slot updated in place after the store. `glyph[i] + 1` compiles to
  `STA __local_plot__0; INC __local_plot__0`, and the `INC` ends the
  scan, so the later `LDA __local_plot__0` stays.
- A read with a call between it and the store, such as `bits =
  glyph[i]; tick(); return bits;`. The callee can write the static,
  and it clobbers X and Y.
- A read with a store through a pointer between it and the store,
  when the static is global or its address is taken anywhere in the
  program, as with `t = g; *p = 7; return t;`.
- A read in a different block from the store, since the scan is
  block-local. Memory value propagation covers some of these.
- A value loaded from the soft stack or through a pointer (`Frame`,
  `Stack`, or any indirect operand), because the frame pointer or the
  pointer bytes may change before the read.
- A value produced by arithmetic in A, because no single operand
  reproduces it.
- A volatile load or store at either end.
- A read into the index register of an indexed source, such as `LDX
  local` after `LDA tab,X; STA local`. The 6502 has no `LDX abs,X` or
  `LDY abs,Y`.
- A read from a source that costs more than the slot (`costs_more`),
  while the store into the slot has to stay. A load of an absolute
  byte or of an `abs,X` / `abs,Y` element takes 3 bytes, a byte and a
  cycle more than a load of a zero-page slot, so such a rewrite pays
  for itself only through the store into the slot, 2 bytes, which then
  has to go. The pass makes it for at most two reads
  (`kMaxDearerReads`), and only when every read of the slot in the
  function is rewritten (`store_dies`) or no path from the store reads
  the slot before storing to it again (`asm_dead_store.mem_dead_after`).
  In the second case the pass drops the store itself, since the slot
  holds other values elsewhere in the function. Ultima I's `mon_hit`
  (`examples/ultima1/out_combat.c`) parks the high bytes of two fields
  in `__local_mon_hit__0` four times, so no one store's reads are all
  the reads of the slot, and the second case drops each store. A
  source in zero page, or an immediate, costs what the slot costs, and
  the pass rewrites a read from one whatever else reads the slot.

## Related

[Memory value propagation](memory_value_propagation.md) does the
CFG-wide version of the rewrite. [Asm dead-store
elimination](asm_dead_store.md) and [dead A
arithmetic](dead_a_arith.md) clean up after it.
