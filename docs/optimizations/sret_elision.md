# Struct results written in place

`elide_sret_copies` in
[cpp/src/passes/optimization/sret_elision.h](../../cpp/src/passes/optimization/sret_elision.h)
removes the copies of a struct or union that comes back through the
hidden pointer, so that the callee writes the result where it ends
up. It runs once over the whole program, after the TAC optimizer, and
only under `-O`.

A struct or union wider than 2 bytes comes back through a pointer
that the caller passes as a hidden first argument
([calling_conventions.md](../calling_conventions.md), "Returning a
struct or union"). Translation to TAC points it at a temporary of the
caller's, and `s = f(...)` then copies the temporary into `s`. A
`return s;` copies `s` through the function's own hidden pointer. For
a 3-byte struct in zero page, the first copy is 12 bytes and the
second 16, and a function that passes on a callee's result unchanged
pays for both.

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
   STY   __local_probe__i
   LDA   #<__local_probe__addr_%15
   LDX   #>__local_probe__addr_%15
   JSR   at
   LDA   __local_probe__addr_%15
   STA   __local_probe__compound_literal_0
   LDA   __local_probe__addr_%15+1
   STA   __local_probe__compound_literal_1
   LDA   __local_probe__addr_%15+2
   STA   __local_probe__compound_literal_2
   BEQ   .if_end@4
   LDA   __local_probe__i
   CMP   px
   BNE   .if_end@4
   LDA   #$2F
   ...
   RTS
.if_end@4:
   LDA   __local_probe__compound_literal_0
   LDY   #$00
   STA   (__local_probe__0),Y
   LDA   __local_probe__compound_literal_1
   INY
   STA   (__local_probe__0),Y
   LDA   __local_probe__compound_literal_2
   INY
   STA   (__local_probe__0),Y
   RTS
```

### After

```
probe:
   STA   __local_probe__0
   STX   __local_probe__1
   STY   __local_probe__compound_literal_1
   JSR   at
   LDY   #$02
   LDA   (__local_probe__0),Y
   BEQ   .if_end@4
   LDA   __local_probe__compound_literal_1
   CMP   px
   BNE   .if_end@4
   LDA   #$2F
   ...
   RTS
.if_end@4:
   RTS
```

These are two complete compiles, with the pass turned off and on, and
`...` marks the lines they share. `c` lives in the storage of
`probe`'s caller. A and X still hold its address at the `JSR`, so `at`
writes it there, `c.open` is read through the pointer, and `return c`
has nothing left to copy. `probe` goes from 66 bytes to 38. `i`
arrives in Y, and with the pass on, the byte that keeps it is named
after the `0x2F` literal, because a pool byte takes the name of the
first source variable colored to it and the literal's stores now go
straight through the pointer.

## How it works

The pass makes two rewrites of each function, in this order.

The first is at the caller. `GetAddress(T, A); call(A, ...); Copy(T,
s)` becomes `GetAddress(s, A); call(A, ...)`, so the callee writes
`s` itself. `T` has to be one of translation's temporaries, named
`%N`, which appears nowhere else, and `A` has to appear nowhere else
either. `s` has to be an automatic local that isn't a parameter,
`register`, or volatile, and whose address the function never takes
otherwise.
Nothing but the hidden pointer can then reach `s`, so the callee can't
read `s` while it writes the result there. That matches the meaning
of `s = f(...)` in C, where the store into `s` is sequenced after the
call computes its value (C23 §6.5.16p3). A struct argument is copied into the
callee's own parameter before the call, so `s = f(s)` reads that copy.
`s` then has its address taken as the temporary had, which places it
in the caller's pool of zero page ([address-taken locals in zero
page](address_taken_zp.md)), and no function the call reaches uses
those bytes.

The second is in a function that returns through the hidden pointer
`P`. A local `s` that one of its returns returns can live in the
caller's storage `*P` for the whole function.

- Each `Store(s, P)` before a `Ret` goes.
- A member access `IndexedLoad(s, k)` or `IndexedSymbolStore(s, k)`
  becomes the same access through `P`, an `IndirectIndexedLoad` or
  `IndirectIndexedStore`.
- A copy of the whole of `s`, in or out, becomes a `Store` or a `Load`
  through `P`.
- A call that the first rewrite made return into `s` gets `P` as its
  hidden argument.

The caller passes the address of a temporary of its own, the address
of a local that the first rewrite keeps out of every other name's
reach, or its own hidden pointer, so no other name in the function or
in its callees reaches `*P`. A return of any other value stores that
value through `P` when `s` is no longer read, since a `Ret` follows
the store.

A member access through `P` takes `LDY #k; LDA (P),Y`, 2 bytes more
than `LDA s+k`, and a whole copy through it takes about a byte more
per byte. The pass weighs those against the copies at the returns,
about 4 bytes for each byte of `s` at each one, and picks the local
that saves the most. The accesses through `P` are slower too, by up
to 4 cycles each, since `LDY #k` takes 2 and `LDA (P),Y` takes 2 more
than `LDA s+k`. The copies they replace more than make up for that
when each return path reads a member or two.

`s` has to be filled whole somewhere, by a call or by a copy. The
members of `result` in `return_one_double`, `return_one_int_nested`,
and `return_xmm_and_gp` in the chapter tests' `union_retvals.c` are
stored with constants, and the asm optimizer already writes each
constant straight through the pointer at the return and drops the
local. Moving those locals made each function a byte larger. The
function also has to keep its parameters in zero page, which
`select_abi` decides, since a soft-stack function copies `P` from its
frame into `DPTR` for each access. Moving the local of the soft-stack
`pass_params_and_return_in_mem` in the same file made it 158 bytes
larger. `optimized_tac` calls `select_abi` on the TAC it gives the
pass, and `optimized_front` later makes the same choice, since no pass
in between changes the parameters, the calls, or the functions whose
address is taken.

## When it applies

- Only under `-O`, and only to a struct or union that comes back
  through the hidden pointer.
- At the caller, the copy of the temporary comes straight after the
  call, and the call is a direct call of a function returning a struct
  or union, or a call through a pointer, with no value of its own.
- In the callee, `P` appears only in the stores before the returns,
  and every mention of `s` is one of the forms above. A member access
  with a variable index has to be of one byte at offset 0, and one
  with a constant index has to reach all its bytes with Y.

## What it leaves alone

- A local whose address is taken, since the callee could reach it
  through that pointer while writing it.
- A parameter, a `register` local, and a local with static storage.
- A call that saves the caller's locals around a recursive call
  (`hw_stack_save`), whose restore of `s` would overwrite the result,
  and every return-slot rewrite in a function that makes such a call.
- A local that's passed whole as an argument, or that the function
  copies through a pointer other than `P`.
- A returned local that only member stores fill, and every returned
  local of a soft-stack function.

## Related

[A pointer returned in zero page](return_in_zero_page.md) gives a
returned pointer a fixed home in the same spirit. [Indirect-indexed
access through a pointer](recognize_indirect_indexed.md) describes the
accesses through `P`.
