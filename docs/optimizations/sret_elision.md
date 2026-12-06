# Struct results written in place

`elide_sret_copies` in
[cpp/src/passes/optimization/sret_elision.h](../../cpp/src/passes/optimization/sret_elision.h)
removes the copy of a struct or union that comes back through the
hidden pointer into the local it's assigned to, so that the callee
writes the result there. It runs once over the whole program, after
the TAC optimizer, and only under `-O`.

A struct or union wider than 2 bytes comes back through a pointer
that the caller passes as a hidden first argument
([calling_conventions.md](../calling_conventions.md), "Returning a
struct or union"). Translation to TAC points it at a temporary of the
caller's, and `s = f(...)` then copies the temporary into `s`. For a
3-byte struct in zero page, the copy is 12 bytes.

## Example

```c
#include <stdint.h>

struct cell {
    uint8_t code;
    uint8_t slot;
    bool open;
};

extern uint8_t map[16];
extern uint8_t px;

struct cell at(uint8_t i)
{
    if (i >= 16)
        return (struct cell){.code = 0x60};
    uint8_t code = map[i];
    if (code < 0x40)
        return (struct cell){.code = code};
    return (struct cell){.code = code, .open = true};
}

struct cell probe(uint8_t i)
{
    struct cell c = at(i);
    if (c.open && i == px)
        return (struct cell){.code = 0x2F};
    return c;
}
```

### Before

```
probe:
   STA   __local_probe__0
   STX   __local_probe__1
   LDX   #>__local_probe__addr_%15
   LDA   #<__local_probe__addr_%15
   JSR   at
   LDA   __local_probe__addr_%15
   STA   __local_probe__compound_literal_0
   LDA   __local_probe__addr_%15+1
   STA   __local_probe__compound_literal_1
   LDA   __local_probe__addr_%15+2
   STA   __local_probe__compound_literal_2
   BEQ   .if_end@4
   ...
.if_end@4:
   LDA   __local_probe__compound_literal_0
   LDY   #$00
   STA   (__local_probe__0),Y
   ...
```

### After

```
probe:
   STA   __local_probe__0
   STX   __local_probe__1
   LDX   #>__local_probe__c
   LDA   #<__local_probe__c
   JSR   at
   LDA   __local_probe__c+2
   BEQ   .if_end@4
   ...
.if_end@4:
   LDA   __local_probe__c
   LDY   #$00
   STA   (__local_probe__0),Y
   ...
```

These are two complete compiles, with the pass turned off and on, and
`...` marks the lines they share apart from the slot's name. `at`
writes `c` itself, and the test of `c.open` reads the byte where `at`
left it. `probe` goes from 64 bytes to 54.

## How it works

`GetAddress(T, A); call(A, ...); Copy(T, s)` becomes `GetAddress(s,
A); call(A, ...)`, so the callee writes `s` itself. `T` has to be one
of translation's temporaries, named `%N`, which appears nowhere else,
and `A` has to appear nowhere else either. `s` has to be an automatic
local that isn't a parameter, isn't volatile, and whose address the
function never takes otherwise. Nothing but the hidden pointer can
then reach `s`, so the callee can't read `s` while it writes the
result there. C requires that of `s = f(...)`, since the store into
`s` is sequenced after the call computes its value (C23 §6.5.16p3). A
struct argument is copied into the callee's own parameter before the
call, so `s = f(s)` reads that copy. `s` then has its address taken as
the temporary had, which places it in the caller's pool of zero page
([address-taken locals in zero page](address_taken_zp.md)), and no
function the call reaches uses those bytes.

## When it applies

- Only under `-O`, and only to a struct or union that comes back
  through the hidden pointer.
- The copy of the temporary comes straight after the call, and the
  call is a direct call of a function returning a struct or union, or
  a call through a pointer, with no value of its own.

## What it leaves alone

- A local whose address is taken, since the callee could reach it
  through that pointer while writing it.
- A parameter, and a local with static storage.
- A call that saves the caller's locals around a recursive call
  (`hw_stack_save`), whose restore of `s` would overwrite the result.

## Related

[A pointer returned in zero page](return_in_zero_page.md) gives a
returned pointer a fixed home in the same spirit.
