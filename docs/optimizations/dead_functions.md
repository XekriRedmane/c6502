# Dead function elimination

`drop_dead_functions` in
[cpp/src/passes/optimization/dead_functions.h](../../cpp/src/passes/optimization/dead_functions.h)
drops each function with internal linkage that no call can reach. It
runs once over the whole program under `-O`, right after
[inlining](inline_functions.md), so a function whose last call was
inlined is counted as uncalled, and before ABI selection, the call
graph, zero-page promotion, and the link metadata read the program,
so none of them name the functions it drops.

A header shared by several units often defines small helpers as
`static inline` functions, and each unit that includes the header
gets its own definition of each helper, whether it calls the helper
or not. A function that a configuration's `#if` no longer calls, or
whose calls were all inlined, is left the same way. Without the pass,
each of these is emitted, assembled, and linked.

## Example

```c
#include <stdint.h>

extern const uint8_t LO[192];
extern const uint8_t HI[192];

static inline uint8_t *row_addr(uint8_t s)
{
    return (uint8_t *)(LO[s] | HI[s] << 8);
}

static uint8_t unused_static(uint8_t x)
{
    return x + 1;
}

uint8_t f(uint8_t x)
{
    return x * 3;
}
```

The listings are two complete compiles with `-O`, the first with the
pass replaced by one that returns the program unchanged. The link
metadata is left out of both.

### Before

```
row_addr:
   SUBROUTINE

   TAX
   LDA   LO,X
   STA   row_addr@ret
   LDA   HI,X
   STA   row_addr@ret+1
   RTS

unused_static:
   SUBROUTINE

   CLC
   ADC   #$01
   RTS

f:
   SUBROUTINE

   STA   __local_f__x
   ASL
   CLC
   ADC   __local_f__x
   RTS
```

### After

```
f:
   SUBROUTINE

   STA   __local_f__x
   ASL
   CLC
   ADC   __local_f__x
   RTS
```

## How it works

The pass first marks as live each function that it can't prove
unreachable:

- a function with external linkage, which another unit, or the
  startup code in the case of `main`, may call,
- a function whose address is taken, in an instruction or in a
  static's initializer, since an indirect call can reach it, and
- a function with a `section` or `address` attribute, since a
  linker script can place its section at an address that a loader or
  the hardware jumps to, and an `address` places the function where
  a vector can name it.

It then marks each function that a live function calls directly,
until no more are marked, and drops every function left unmarked.
Since the marking starts from the live functions and follows calls,
a function called only from dropped functions is dropped too, as is
a group of functions that call only each other.

c6502's C has no inline assembly, and no attribute names another
function, so a call and a use of the address are the only ways for
the unit's code to reach a function. A function the linker script
places on purpose has a `section` attribute and is kept.

## Results

Ultima I's TM overlay has `static inline uint8_t *hgr1_row(uint8_t
s)` in tm.h, which seven units include and three call. Each of the
other four units held a 12-byte copy of it, and the pass drops them,
which takes the port's code from 52976 bytes to 52928 (`c6502cpp nm
-S` of each unit's `-c -O` object, without `__zp_init`). Zork, Lode
Runner, and Ali Baba have no static function that nothing calls.

## When it applies

Under `-O`, also when inlining is turned off. A function is dropped
when all of these are true.

- It has internal linkage (`is_global` is false). That includes the
  `@inline.f` copy of an inline definition, which identifier
  resolution makes for the direct calls of `f`.
- No instruction and no static's initializer takes its address.
- It has neither a `section` nor an `address` attribute.
- No function that is kept calls it.

## What it leaves alone

- A function with external linkage, even when nothing in the unit
  calls it.
- A static function in a named section, even when nothing calls it.
  The Ultima I port puts `static` functions in `.text.high`, and all
  of them are called, but a function placed on purpose in a section
  that a linker script puts at an entry point would be reached with
  no call in the unit.
- The objects that only a dropped function read. [Dead static
  elimination](dead_static.md) drops the unreferenced ones of internal
  linkage later, on the asm.

## Related

[Inlining small functions](inline_functions.md) drops a function
whose calls it has all inlined, and this pass drops the ones that
had no call to begin with.
