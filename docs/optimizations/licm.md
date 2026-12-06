# Loop-invariant code motion

`hoist_loop_invariants` (the `HoistLoopInvariants` pass) in
[cpp/src/passes/optimization/licm.h](../../cpp/src/passes/optimization/licm.h)
moves an instruction whose operands don't change inside a loop out to
the loop's preheader, so it runs once instead of on every iteration.
The instructions it moves are the extends, `Truncate`, `Binary`,
`Unary`, and `GetAddress`, none of which has a side effect or can
trap. It runs in the TAC fixed-point loop under `-O`, on SSA form,
right after [common subexpression elimination](cse.md) and before
[induction-variable strength reduction](induction.md). The unoptimized
pipeline doesn't run it.

The usual source is a subscript of a multi-dimensional array, part of
which a loop doesn't change. `ART[step][line][col]` in a loop over
`col` computes `&ART + step * 1333 + line * 31` on every pass, and
`step * 1333` is a call of `mul16`. Moved out, the address is
computed once, and the loop reads `(p),Y` with `col` in Y.

Moving an instruction isn't always worth it, because a value computed
before the loop has to be kept somewhere for the whole loop, and an
instruction on a path that a pass doesn't always take runs once more
than it would have. The pass sorts each instruction into one of three
kinds.

- An extend or `Truncate` of a value defined outside the loop always
  moves. It lowers to byte copies, plus a fill byte for an extend, so
  it never costs more outside the loop than inside it.
- A 2-byte `Binary` or `Unary`, and one that lowers to a helper call
  or a loop (a multiply, a divide, a remainder, a shift by a variable
  or by a constant for which `inline_shift_ok` returns false, a
  floating-point operation, or `BinToBcd`), moves by itself. A 2-byte
  result is stored to memory wherever it's computed, so reading it
  from memory in the loop costs no more than computing it there did.
- Anything else moves only when a moved instruction reads it. A byte
  result used once can stay in A between its computation and its
  reader, and kept across the loop it would cost a store and a load.
  A `GetAddress`, or an address plus or minus constants, is a
  link-time constant that the loop reads as immediate operands. A
  wider value that costs no helper would take its width in zero page
  across the loop. An extend of a value of this kind moves only with
  a reader too, since moving it would take that computation along.

In a loop that makes a call, a 2-byte `Binary` or `Unary` moves by
itself only when it lowers to a helper call or a loop. A value kept across a call
has to sit in bytes that the callee leaves alone, or be saved and
restored, which costs more than computing a 2-byte value again.

## Example

```c
#include <stdint.h>
extern const uint8_t ART[4][43][31];
uint8_t out[31];
void row(uint8_t step, uint8_t line) {
    for (uint8_t col = 0; col < 31; col++)
        out[col] = ART[step][line][col];
}
```

### Before

```
Label(.row@ssa_block@0)
Copy(0uc, %0.1)
Copy(%0.1, @2.col.1)
Label(.loop@0_start)
Phi(@2.col.2, [PhiArg(.row@ssa_block@0, @2.col.1), PhiArg(.loop@0_continue, @2.col.3)])
ZeroExtend(@2.col.2, %1.1)
JumpIfCmp(>=, @2.col.2, 31uc, .loop@0_break)
GetAddress(ART, %3.1)
ZeroExtend(@0.step, %4.1)
Binary(*, %4.1, 1333, %5.1)
Binary(+, %3.1, %5.1, %6.1)
ZeroExtend(@1.line, %7.1)
Binary(*, %7.1, 31, %8.1)
Binary(+, %6.1, %8.1, %9.1)
Copy(%1.1, %10.1)
Truncate(%10.1, %11.1)
ZeroExtend(%11.1, %12.1)
Binary(+, %9.1, %12.1, %13.1)
Load(%13.1, %14.1)
Copy(%1.1, %15.1)
Truncate(%15.1, %16.1)
IndexedSymbolStore(out, %16.1, %14.1, 0)
Label(.loop@0_continue)
Copy(@2.col.2, %17.1)
Binary(+, @2.col.2, 1uc, %18.1)
Copy(%18.1, @2.col.3)
Jump(.loop@0_start)
Label(.loop@0_break)
Ret()
```

### After

```
Label(.row@ssa_block@0)
Copy(0uc, %0.1)
Copy(%0.1, @2.col.1)
GetAddress(ART, %3.1)
ZeroExtend(@0.step, %4.1)
Binary(*, %4.1, 1333, %5.1)
Binary(+, %3.1, %5.1, %6.1)
ZeroExtend(@1.line, %7.1)
Binary(*, %7.1, 31, %8.1)
Binary(+, %6.1, %8.1, %9.1)
Label(.loop@0_start)
Phi(@2.col.2, [PhiArg(.row@ssa_block@0, @2.col.1), PhiArg(.loop@0_continue, @2.col.3)])
ZeroExtend(@2.col.2, %1.1)
JumpIfCmp(>=, @2.col.2, 31uc, .loop@0_break)
Copy(%1.1, %10.1)
Truncate(%10.1, %11.1)
ZeroExtend(%11.1, %12.1)
Binary(+, %9.1, %12.1, %13.1)
Load(%13.1, %14.1)
Copy(%1.1, %15.1)
Truncate(%15.1, %16.1)
IndexedSymbolStore(out, %16.1, %14.1, 0)
Label(.loop@0_continue)
Copy(@2.col.2, %17.1)
Binary(+, @2.col.2, 1uc, %18.1)
Copy(%18.1, @2.col.3)
Jump(.loop@0_start)
Label(.loop@0_break)
Ret()
```

The multiplies and the adds are 2 bytes wide, so they move by
themselves, and the multiplies would call a helper or run a loop on
every pass. The extends of the parameters move because an extend of
a value defined outside the loop always does, and the `GetAddress`
moves because a moved add reads it. The add of the column stays,
since the column changes on every pass, and later passes turn it
into a read through `(p),Y`. The loop of the final code is 12
bytes, and `row` shrinks from 94 bytes to 83.

```
.row@rot@0:
   TXA
   TAY
   LDA   (__local_row__0),Y
   STA   out,X
   INX
   CPX   #$1F
   BCC   .row@rot@0
```

## When it applies

- The loop is a natural loop whose header has exactly one predecessor
  outside the loop. That predecessor is the preheader, and it must
  have the header as its only successor and contain at least one
  instruction, so the moved code runs only on the way into the loop.
- The instruction is an extend, a `Truncate`, a `Binary`, a `Unary`,
  or a `GetAddress` anywhere in the loop body, and its dst is an SSA
  value.
- Each operand is a Constant, or an SSA value that no instruction in
  the loop defines. An instruction whose operand was defined by a
  moved instruction becomes movable in turn, so chains move together.
- Without a symbol table, which some unit tests pass, only the
  extends and `Truncate` move, since the width of a value is unknown
  without it.

Inner loops are taken first, so that what moves out of an inner loop
into its preheader can move on out of the loop around it in the same
call. The moved instructions go at the end of the preheader, in front
of its final jump if it has one, in an order that puts each
definition before its readers.

## What it leaves alone

- A byte operation that no moved instruction reads, such as the `a +
  b` of `while (n--) sum += (uint8_t)(a + b);`.
- An address plus a constant that no moved instruction reads, such as
  `&arr + 12` in a loop that adds the counter to it.
- A 2-byte add of invariants in a loop that calls a function.
- An operation on a static or an address-taken local, such as `sum +=
  g * 3` with a global `int g`. Those names aren't SSA values, so the
  pass can't show that the loop doesn't change them.
- A load, even of memory the loop doesn't write. The pass doesn't
  track memory.
- A loop entered from more than one block outside it, or whose
  preheader branches somewhere other than the header.

## Related

[Induction-variable strength reduction](induction.md) runs right after
this pass and turns the parts of an address that change by a constant
on each pass into a variable of their own. [Split
tables](split_tables.md) reads a table whose element's address this
pass moved out of a loop. [Asm-level LICM](asm_licm.md) hoists
constant stores out of loops in the 6502 assembly. [Common
subexpression elimination](cse.md) runs just before this pass.
[Indirect-indexed access](recognize_indirect_indexed.md) runs after
the fixed point and makes a pointer plus a constant offset, which it
moves out of its loop by these rules (`hoist_loop_invariants_of`).
