# Private local pools

`allocate_function_locals` in
[cpp/src/passes/zp_local_allocation.h](../../cpp/src/passes/zp_local_allocation.h)
gives each eligible function a private run of zero-page bytes for
its body locals, chosen so that no function that can be running at
the same time uses any of them. The size of each run comes from
`compute_local_bytes` in
[cpp/src/passes/function_local_sizing.h](../../cpp/src/passes/function_local_sizing.h).
Both run once in `optimized_front`
(cpp/src/passes/optimized_front.cpp), between two runs of the asm
optimizer, under `-O` only.

Without a private pool, the byte-granular register allocator splits
zero page in two. A value that isn't live across a call goes in
`$80`-`$BF`, which is caller-saved, and a value that's live across a
call goes in `$C0`-`$FF`, which is callee-saved. A function that uses
a callee-saved byte has to save the caller's value in its prologue
and restore it in its epilogue, and that save goes through a
soft-stack frame, so even a zp_abi function picks up the whole
prologue and epilogue. A private pool is disjoint from the bytes of
every function that can be on the call stack with this one, so a
value in it survives any call the function makes, and there's
nothing to save.

The sizes come from a preliminary run of the asm optimizer. That run
uses the caller-saved and callee-saved split, and its output is
discarded once `compute_local_bytes` has counted the distinct `ZP`
bytes each function's coloring uses. `compute_address_taken_bytes`
adds the bytes of each local whose address is taken, so that
[Address-taken locals in zero page](address_taken_zp.md) has room in
the same pool. `allocate_function_locals` then walks the eligible
functions, callers before callees, and gives each one the lowest run
of that many bytes in `$80`-`$BF` that avoids all of these.

- The pools of its transitive callers.
- The parameter bytes of every zp_abi function that's a transitive
  caller or callee, including a zp_abi function declared `extern`.
- Its own parameter bytes.
- The bytes of the zero-page globals.

When every function in the unit has a private pool, the runs come
from all of `$80`-`$FF`, as they do when linking, since none keeps a
value in the callee-saved half across a call. In that case, when no
run there is long enough, the pool takes free bytes below `$80`,
around the runtime's block and the zero-page globals, as the linker
does too, and so do the zp_abi parameter slots.
Memory value propagation follows values only through zero page, so a
pool at an absolute address would leave copies in the unit's code
that the linker can't take out when it moves the pool. In Zork's
`decode.c`, whose zero-page globals take most of `$80`-`$FF`, that
saved 24 bytes. When no run is long enough even there, the pool goes
at `$0200` or above, and its accesses assemble as absolute
instructions. The
final run of the asm optimizer colors each function's values from
its pool alone, and the output names each pool byte
`__local_<function>__<name>` with an `EQU` line.

## Example

```c
unsigned char twice(unsigned char x) { return x + x; }

unsigned char sum2(unsigned char a, unsigned char b) {
    unsigned char t = twice(a);
    return t + twice(b);
}

unsigned char main(void) { return sum2(3, 4); }
```

The "Before" listing comes from the same `-O` compile with
`allocate_function_locals` replaced by one that returns no pools, so
every function uses the caller-saved and callee-saved split. The
"After" listing is the normal `-O` compile.

### Before

```
sum2:
   SUBROUTINE

   PHA
   ; prologue: 0 arg bytes, 2 local bytes, 2 callee-saved bytes
   SEC
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP
   LDY   #$03
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
   LDA   $C0
   LDY   #$01
   STA   (FP),Y
   LDA   $C1
   INY
   STA   (FP),Y

   PLA
   STA   $80
   STX   $C1
   JSR   twice
   STA   $C0
   LDA   $C1
   JSR   twice
   CLC
   ADC   $C0

   ; epilogue
   PHA
   LDY   #$01
   LDA   (FP),Y
   STA   $C0
   INY
   LDA   (FP),Y
   STA   $C1
   CLC
   LDA   FP
   ADC   #$04
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   INY
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA
   RTS
```

### After

```
__local_sum2__b	EQU	$81
__local_sum2__a	EQU	$82

sum2:
   SUBROUTINE

   STX   __local_sum2__b
   JSR   twice
   STA   __local_sum2__a
   LDA   __local_sum2__b
   JSR   twice
   CLC
   ADC   __local_sum2__a
   RTS
```

`b` is live across the first call and `t` across the second, so in
the "Before" listing they're in the callee-saved bytes `$C1` and
`$C0`, and saving those bytes costs `sum2` a frame. `sum2` goes from
101 bytes to 16. The parameters of `sum2` and `twice` arrive in A and
X and take no zero-page bytes. The pool takes `$81`-`$83` because
`main`, a caller of `sum2`, has a 1-byte pool at `$80`. That byte
comes from the preliminary run, and the final code for `main` doesn't
use it. Nor does the final code for `sum2` use `$83`, so it has no
`EQU` line.

## When it applies

A function gets a pool when all of these are true.

- It's defined in the translation unit, so its body can be sized and
  its callees listed.
- Its body has no call through a function pointer, whose target
  could write anywhere.
- It isn't on a cycle of direct calls, unless every call from one
  function on the cycle to another is marked
  `[[c6502::save_hardware_stack]]`. Then the caller saves what's live
  across
  each of those calls on the hardware stack ([saves around a
  recursive call](recursion_saves.md)), and the functions on the
  cycle may share bytes with each other.
- Every function defined in the translation unit that it calls
  directly has a pool too.
- Every function it calls that isn't defined in the translation unit
  uses zp_abi. Such a function is trusted to write only its own
  parameter bytes.

The function doesn't have to use zp_abi itself. A soft-stack function
whose only problem is that its address is taken still gets a pool.

## What it leaves alone

- A recursive function without the attribute, and every function that
  calls it, directly or through other functions. An inner activation
  would write the same bytes as the outer one.
- A function that calls through a pointer, and its callers.
- A function that calls an `extern` function that uses the soft
  stack, and its callers.
- `$C0`-`$FF`. Pools come only from `$80`-`$BF`, the same 64 bytes
  as the zp_abi parameters, and the register allocator uses the
  upper half only in functions without a pool.
- A function whose preliminary coloring used no zero-page bytes and
  that has no address-taken locals. Its pool is empty, and its final
  coloring uses the caller-saved and callee-saved split.

A value that doesn't fit the pool in the final coloring is spilled
to the soft-stack frame, which brings back the prologue. The pool is
sized from the preliminary coloring, so this happens only when the
final coloring needs more bytes than the preliminary one used. That
can happen even when the counts match, because a pointer read through
`(zp),Y` needs two adjacent bytes, and the bytes left free in a pool
of the counted size may not include two adjacent ones. So when the
final coloring of a function with a pool spills a byte value that
the preliminary coloring kept in zero page, `optimized_front`
gives the function one more byte for each such value, allocates the
pools again, and colors again, up to three times
(`pool_shortfalls`, `kPoolRetries`). Without the retries, Lode
Runner's `guard_find_candidate_row_above` would use a frame for one
byte.

## Related

[Default zp_abi](zp_abi.md) places the parameters by the same
call-graph rule, and [Register allocation](regalloc.md) colors each
function's values from its pool.
