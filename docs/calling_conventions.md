# Calling conventions

A *calling convention* is the agreement between a function and the
code that calls it about where the arguments go, where the function
keeps its locals, and where the result comes back. c6502 has two.

- **The soft stack.** Arguments and locals go on a stack in main
  memory that the compiler manages itself. Any function can use it,
  including a recursive one, but every access costs a few cycles.
- **zp_abi.** Arguments and locals go in zero-page bytes fixed for
  each function, and the function has no frame at all. It's faster
  and smaller, but only a function that meets some conditions can
  use it.

## Which convention a function gets

| Compiled | Function | Convention |
|---|---|---|
| without `-O` | any | soft stack |
| with `-O` | qualifies for zp_abi (see "Which functions qualify") | zp_abi |
| with `-O` | doesn't qualify | soft stack |
| either way | declared with `[[c6502::address(...)]]` | what its declaration says |

With `[[c6502::zp_abi]]` on a function, the compiler reports an
error when the function doesn't qualify, instead of giving it the
soft stack. A routine at a fixed address, such as a ROM routine,
takes its convention from its declaration alone (see
[attributes.md](attributes.md)).

## Return values

Results come back the same way under both conventions.

| Result | Where |
|---|---|
| 1 byte (`char`, `bool`) | A |
| 2 bytes (`int`, `unsigned int`, a pointer) | low byte in A, high byte in X |
| a struct or union of 1 to 3 bytes | its first byte in A, its second in X, its third in Y |
| a struct or union wider than 3 bytes | the caller's memory, through a pointer the caller passes (see "Returning a struct or union") |
| any other type wider than 2 bytes | the zero-page block `HARGS` |
| `bool` from a `return_bool_in_carry` function | the carry flag |
| a struct of a value and a `bool` from a `return_bool_in_carry` function | the value in A (and X), the `bool` in the carry flag |
| nothing (`void`) | nothing |

A result in `HARGS` has to be picked up right after the call, before
anything else uses `HARGS`.

Under `-O`, a `static` function whose address isn't taken may return
the bytes of a 2- or 3-byte result in another order of the same
registers, since every call of it is in its own unit. The compiler
compiles the unit with the other orders and keeps one only when the
unit comes out smaller, so a tie keeps the order of the table. A
function returning in the carry flag, one that takes an inline string,
and one at a fixed address keep the order of the table.

Ultima I's `cell_rand` returns a struct of a cell's x and y and its
code, the result of a call of `cell_type`. With the order of the
table, it moves the code from A to Y before loading x and y, and
`mon_spawn`, which tests the code and passes x and y on in X and Y,
moves all three again after each call. `cell_rand` returns x in X, y
in Y, and the code in A instead, which makes `cell_rand` and
`mon_spawn` smaller and `find_land`, which returns x and y in A and
X, larger.

Under zp_abi, a function that returns a one-byte integer in A also
returns with N and Z set from it, so a caller that tests the result
branches straight after the `JSR`, as in `JSR next_key; BEQ none`,
where it would otherwise spend 2 bytes and 2 cycles on `ORA #$00`.
Most functions end by loading the result into A or computing it there,
which sets the two flags, and the compiler puts a `TAX` before a
return that ends otherwise, such as one after a call of a routine at
a fixed address, which sets its flags as its own code does. The
`TAX` is 1 byte and 2 cycles, and X holds nothing at the return of a
function whose result is one byte. Every unit makes the same choice
from the declaration, as it does for the carry return, and the linker
rejects units that disagree. A function returning in the carry flag,
a routine at a fixed address, a function whose declaration names a
register or a zero-page address for a parameter, and `main` don't
make this promise, and neither does a `static` function when none of
its calls tests the result or returns it. A routine written in
assembly that returns a byte is declared with its registers named,
as `in_a` and the like, unless it keeps the promise itself.

### Returning a struct or union

A struct or union of 1 to 3 bytes comes back in registers, its first
byte in A, its second in X, and its third in Y, so a function that
returns two byte values in a struct costs no more than one that
returns an `int`. The caller stores the registers into its copy of
the result and reads the members from there, and under `-O` a member
can stay in its register, as `open` does in `use` below.

```c
#include <stdint.h>
#include <stdbool.h>

uint8_t cells[18][38];
struct cell { uint8_t code; bool open; };

struct cell probe(uint8_t col, uint8_t row) {
    struct cell c = {0x60, false};
    if (col >= 38 || row >= 18) return c;
    c.code = cells[row][col];
    c.open = c.code >= 0x60;
    return c;
}

uint8_t use(uint8_t col) {
    struct cell c = probe(col, 3);
    return c.open ? c.code : 0;
}
```

```
use:
   LDX   #$03
   JSR   probe
   STA   __local_use__col
   TXA
   BNE   .cond_end@4
   LDA   #$00
   STA   __local_use__col
.cond_end@4:
   LDA   __local_use__col
   RTS
```

`probe` ends with `TAX` for `open` and `LDA` of `code`, and `use`
tests `open` straight from X.

The caller of a function that returns a 3-byte struct stores Y and X
before A, since a store to the soft stack is `LDY #off; STA (FP),Y`.
A soft-stack function's epilogue keeps Y on the hardware stack across
the teardown of its frame, as it keeps A and X. A function that
returns a 3-byte struct can't be `preserves_y`.

A struct or union of 4 or more bytes comes back through a pointer.
The caller passes the address of a temporary of the result's type as
a hidden first argument, ahead of the declared ones, and the
function's `return` copies its value through that pointer. The caller
then reads the members from the temporary. The temporary lives until the end of
the full expression, so `f().m = 1` is rejected.

Under `-O`, `s = f(...)` passes the address of `s` itself when `s` is
a local whose address isn't taken, and a function that returns a
local can keep that local in its caller's storage, so that `return s`
copies nothing.

Under zp_abi, the hidden pointer is the function's first parameter,
so it arrives in A and X as a leading pointer does, and the declared
parameters follow it, with the first one-byte integer parameter in
Y. The caller's temporary is a local whose address is taken, which
goes in the caller's zero-page bytes, so the pointer
is a pair of immediates. Neither the function nor its callers need
the soft stack, which matters for a program whose startup code never
sets `SSP`.

```c
struct big { unsigned char a; unsigned int b; unsigned char c; };
unsigned char tab[16];

struct big make(unsigned char i) {
    struct big r;
    r.a = tab[i];
    r.b = tab[i + 1] * 3u;
    r.c = i;
    return r;
}

unsigned char use(unsigned char i) {
    struct big x = make(i);
    return x.a + x.c;
}
```

```
make:
   STA   __local_make__1
   STX   __local_make__2
   STY   __local_make__i
   LDX   __local_make__i
   ...
   LDA   tab,X
   LDY   #$00
   STA   (__local_make__1),Y
   LDA   __local_make__r_1
   INY
   STA   (__local_make__1),Y
   LDA   __local_make__r_2
   INY
   STA   (__local_make__1),Y
   TXA
   INY
   STA   (__local_make__1),Y
   RTS

use:
   TAY
   LDA   #<__local_use__addr_%14
   LDX   #>__local_use__addr_%14
   JSR   make
   LDA   __local_use__addr_%14
   CLC
   ADC   __local_use__addr_%14+3
   RTS
```

`make` stores the pointer into a zero-page pair of its own, since the
6502 writes through a pointer only with `(zp),Y`, and `i` arrives in
Y because the pointer has taken A and X. `make` stores `i` before it
writes through the pointer, which changes Y. `use` reads `x.a` and
`x.c` from its temporary, `__local_use__addr_%14`, and has no copy of
`x` of its own. The two functions take 68 bytes, against 182 with
both on the soft stack.

The pointer's two slots are named after position 0,
`__zpabi_make__0_0` and `__zpabi_make__0_1`, so an unnamed declared
parameter is named by its position counted from 1. An unnamed second
parameter of `make` would be `__zpabi_make__2`. When a parameter of
the function is declared `register` or given a zero-page address, the
pointer arrives in those two slots in place of A and X, and no
parameter arrives in Y unless the declaration names it.

A `return_bool_in_carry` function returns a struct of a value and a
`bool` in A, X, and the carry flag instead, whatever its size
([attributes.md](attributes.md)).

## The soft stack

A C program keeps each function's arguments and local variables
somewhere, and a recursive function has a separate copy of them for
each call that's in progress. The 6502's own stack is a poor fit for
that. It's a single 256-byte page at `$0100`-`$01FF`, and the only
ways to reach into it are `PHA` / `PLA` and the stack-pointer
transfers, so there's no way to read "the third byte of my frame"
directly.

So c6502 keeps a second stack in main memory, which it manages
itself, called the *soft stack* here. The 6502's stack still holds
what it's good at, which is return addresses (`JSR` / `RTS`) and
values saved for a few instructions (`PHA` / `PLA`). Arguments,
locals, and the bookkeeping that links one call's storage to the
next all go on the soft stack.

| | Hardware stack | Soft stack |
|---|---|---|
| Where | `$0100`-`$01FF` | main memory, below an address the startup code picks |
| Holds | return addresses, short-lived `PHA` saves | arguments, locals, saved frame pointers |
| Pointer | the 6502's S register | `SSP`, two bytes in zero page |
| Reached with | `PHA`, `PLA`, `JSR`, `RTS` | `LDY #offset` then `LDA (SSP),Y` or `LDA (FP),Y` |

### Two pointers, SSP and FP

`SSP`, the soft stack pointer, is a 2-byte pointer in zero page. The
soft stack grows downward, toward lower addresses, the same way the
hardware stack does. `SSP` always points at the next *free* byte, so
the byte pushed most recently is at `SSP+1`, the one before it at
`SSP+2`, and so on.

`SSP` moves whenever something is pushed, for instance when a
function sets up the arguments for a call it's about to make. If a
function found its locals relative to `SSP`, their offsets would
change in the middle of the function. So each function that has a
frame also sets `FP`, the frame pointer, once at the start, and finds
everything relative to `FP`, which doesn't move until the function
returns.

Both are reached the 6502's indirect-indexed way. To read the byte
at `FP+5`, the code loads 5 into Y and uses `(FP),Y`.

```
   LDY   #$05
   LDA   (FP),Y
```

That's why the Y register is scratch in compiled code. Almost any
access to an argument or a local changes it.

The startup code sets `SSP` before it calls `main`. The simulator's
startup code sets it to `$7FFF`. `FP` has no starting value to set,
because `main`'s own prologue saves whatever is in it and restores it
on the way out. `SSP` and `FP` normally sit at `$00` and `$02`, but
they can move when a program reserves those bytes (see
[attributes.md](attributes.md), "Sharing zero page with the
Monitor"). The output says where they are, in its `SSP EQU` and
`FP EQU` lines.

### A call, step by step

Here is a small program, compiled without `-O` so that every
function uses the soft stack.

```c
int add3(int a, int b) {
    int t = a + b;
    return t + 3;
}

int main(void) {
    return add3(10, 20);
}
```

`add3` has 4 bytes of arguments, two `int`s. It also has 6 bytes of
locals, which are `t` plus two temporaries the unoptimized compiler
makes for the intermediate results.

**1. The caller makes room for the arguments and writes them.** It
subtracts 4 from `SSP`, then writes `a` at `SSP+1` and `SSP+2`, low
byte first, and `b` at `SSP+3` and `SSP+4`.

```
   SEC                  ; SSP -= 4
   LDA   SSP
   SBC   #$04
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   #$0A           ; a = 10
   LDY   #$01
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   LDA   #$14           ; b = 20
   INY
   STA   (SSP),Y
   LDA   #$00
   INY
   STA   (SSP),Y
   JSR   add3
```

`JSR` pushes the return address on the hardware stack. The soft
stack doesn't change.

**2. The callee's prologue builds its frame.** It subtracts 8 from
`SSP`, which is 6 bytes for its locals and 2 for a copy of the
caller's `FP`. It saves the caller's `FP` in those 2 bytes, then sets
`FP` to `SSP`.

```
   ; prologue: 4 arg bytes, 6 local bytes
   SEC                  ; SSP -= 6 + 2
   LDA   SSP
   SBC   #$08
   STA   SSP
   LDA   SSP+1
   SBC   #$00
   STA   SSP+1
   LDA   FP             ; save the caller's FP at SSP+7, SSP+8
   LDY   #$07
   STA   (SSP),Y
   LDA   FP+1
   INY
   STA   (SSP),Y
   LDA   SSP            ; FP = SSP
   STA   FP
   LDA   SSP+1
   STA   FP+1
```

**3. The body reaches everything through `FP`.** The frame now looks
like this, with higher addresses at the top.

```
            +---------------------------+
   FP+12    | b, high byte              |  \
   FP+11    | b, low byte               |   |  arguments, written
   FP+10    | a, high byte              |   |  by the caller
   FP+9     | a, low byte               |  /
            +---------------------------+
   FP+8     | caller's FP, high byte    |  \  saved by the
   FP+7     | caller's FP, low byte     |  /  prologue
            +---------------------------+
   FP+6     |                           |  \
     ...    | t and two temporaries     |   |  locals
   FP+1     |                           |  /
            +---------------------------+
   FP       | next free byte            |  <- FP, and SSP
            +---------------------------+
```

So `a + b` starts like this.

```
   LDY   #$09
   LDA   (FP),Y         ; a, low byte
   CLC
   LDY   #$0B
   ADC   (FP),Y         ; + b, low byte
```

In general, for a function with N bytes of arguments and M bytes of
locals, the locals are at `FP+1` through `FP+M`, the saved `FP` at
`FP+M+1` and `FP+M+2`, and argument byte j at `FP+M+3+j`.

**4. The epilogue takes the frame down.** The result is an `int`, so
it's in A (low byte) and X (high byte). The epilogue saves both on
the hardware stack, because restoring the pointers uses A and X.
It sets `SSP` to `FP + 12`, which is past the locals, the saved `FP`,
and the arguments, all at once. Then it reloads the caller's `FP`
from the frame, and restores the result.

```
   ; epilogue
   PHA                  ; save the result
   TXA
   PHA
   CLC                  ; SSP = FP + 6 + 4 + 2
   LDA   FP
   ADC   #$0C
   STA   SSP
   LDA   FP+1
   ADC   #$00
   STA   SSP+1
   LDY   #$07           ; FP = the caller's FP
   LDA   (FP),Y
   TAX
   INY
   LDA   (FP),Y
   STA   FP+1
   TXA
   STA   FP
   PLA                  ; restore the result
   TAX
   PLA
   RTS
```

The low byte of the caller's `FP` waits in X while the high byte is
read, because `FP` itself has to keep pointing at this frame until
both bytes are read. A result in the carry flag is saved with `PHP` /
`PLP` instead, and a result in `HARGS` isn't saved at all, since the
teardown doesn't touch `HARGS`.

After `RTS`, `SSP` and `FP` are back where they were before the
caller pushed the arguments. The callee removed the arguments, so the
caller has nothing to clean up.

A function with no arguments and no locals has no prologue, and its
epilogue is just `RTS`.

### Taking the address of a local

A local whose address is taken lives in the frame, and its address is
computed when the program runs, as `FP` plus its offset.

```
   CLC                  ; &x, where x is at FP+2
   LDA   FP
   ADC   #$02
   ...
   LDA   FP+1
   ADC   #$00
```

The address stays valid until the function returns, since `FP`
doesn't move until then.

### The soft stack with `-O`

A function that doesn't qualify for zp_abi still keeps most of its
working values in zero page. The compiler's pool is split in two.
`$80`-`$BF` is *caller-saved*, so a value there has to be saved by a
function that reads it again after a call, and `$C0`-`$FF` is
*callee-saved*, so a function that uses one of those bytes saves the
caller's value in its prologue and restores it at the end. A call of
one of the runtime's helpers, such as `mul16` or `sdivmod32`, writes
only `HARGS`, `DPTR`, the hardware stack, and the registers, so a value
can stay in a caller-saved byte across it. The frame
holds the arguments, the saved bytes, and anything whose address is
taken. In this recursive function, `n` is at `FP+3`.

```c
unsigned int fact(unsigned char n) {
    if (n <= 1) return 1;
    return n * fact(n - 1);
}
```

### The aligned area

`FP` can have any value, so the address of an object at a constant
offset from it can be odd, and `-O` gives out zero-page bytes without
regard to alignment. So a function with automatic objects of an alignment
above 1 ([language.md](language.md#alignas-and-alignof)) puts them in
its *aligned area*, a block of the soft stack below its frame. The
area's address is a multiple of the strictest alignment among them, and
each object is at a constant offset from it. In this function, `pair` is
at offset 0 and `row` at offset 16, the next multiple of 16 after the 3
bytes of `pair`.

```c
#include <stdint.h>

void fill(uint8_t *p, uint8_t *q);

uint8_t f(uint8_t i) {
    alignas(2) uint8_t pair[3];
    alignas(16) uint8_t row[5];
    fill(pair, row);
    return row[i];
}
```

Once, at its entry, the function takes the 21 bytes of the area from
`SSP`, and goes on down to an address that's a multiple of 16. It keeps
that address in a local, and leaves `SSP` one below it. This is the
code with `-O`, with the local's bytes named `area` here.

```
   SEC                  ; area = (SSP + 1 - 21) rounded down to 16
   LDA   SSP
   SBC   #$14
   AND   #$F0
   STA   area
   LDA   SSP+1
   SBC   #$00
   STA   area+1
   SEC                  ; SSP = area - 1
   LDA   area
   SBC   #$01
   STA   SSP
   LDA   area+1
   SBC   #$00
   STA   SSP+1
```

The body reaches the objects through that address, as it reaches any
object through a pointer. The stack looks like this in the body, with
higher addresses at the top.

```
            +---------------------------+
            | f's frame, when it has    |
            | one, and its callers'     |
            +---------------------------+
            | 0 to 15 unused bytes      |  that the rounding takes
            +---------------------------+
   area+20  |                           |  \
     ...    | row[0] to row[4]          |   |  at a multiple of 16
   area+16  |                           |  /
            +---------------------------+
   area+15  |                           |
     ...    | padding, 13 bytes         |
   area+3   |                           |
            +---------------------------+
   area+2   |                           |  \
     ...    | pair[0] to pair[2]        |   |  at the area's address
   area     |                           |  /
            +---------------------------+
   area-1   | next free byte            |  <- SSP
            +---------------------------+
```

A call in the body pushes its arguments below `SSP` as usual, and the
callee's frame goes below them. The function gives the area back when it
returns:

- The epilogue of a function that has a frame sets `SSP` from `FP`,
  which frees the area with the frame. An unoptimized function has a
  frame. With `-O`, a function that doesn't qualify for zp_abi has one
  when it takes arguments, or keeps a local or a saved byte there.
- A function without a frame saves `SSP` before it makes the area, and
  puts it back before each return. So a zp_abi function can have an area
  without a frame, and its result comes back in the same place as without
  an area.

With `-O`, `SSP` isn't lowered for the area in a function that calls
nothing, not even a runtime helper, and whose locals fit in zero page.
No other code uses the soft stack while it runs, so `SSP` isn't saved
either. In any program, an interrupt handler that runs compiled code has
to point `SSP` at a stack of its own first, because a prologue and an
epilogue write `SSP` one byte at a time.

A parameter that goes in the area arrives where the convention puts it,
and the function copies it into the area at its entry. A result with an
alignment above 1 is returned like any other, and a caller that gives a
function an address for its result needn't give an aligned one.

Making the area takes these bytes of code and cycles for an alignment A,
whatever the size of the area. The `-O` figures are for a function that
keeps the address and the saved `SSP` in zero page.

| | A from 2 to 128 | A = 256 | A from 512 |
|---|---|---|---|
| `-O`, calling nothing | 15 bytes, 20 cycles | 14 bytes, 18 cycles | 16 bytes, 20 cycles |
| `-O` | 28 bytes, 38 cycles | 23 bytes, 30 cycles | 25 bytes, 32 cycles |
| `-O` without a frame, to save and restore `SSP` | 16 bytes, 24 cycles more | 16 bytes, 24 cycles more | 16 bytes, 24 cycles more |
| without `-O` | 33 bytes, 56 cycles | 26 bytes, 40 cycles | 28 bytes, 42 cycles |

With `-O`, reading a byte of an array in the area is an `LDA (area),Y`,
which takes 5 cycles, or 6 when it crosses a page. An array that starts
at a multiple of 256 and has at most 256 bytes crosses none.

## The zp_abi convention

With `-O`, a function that qualifies gets its arguments in
zero-page bytes set aside for it, keeps its locals in zero page too,
and has no prologue or epilogue. It's a plain body ending in `RTS`.

### Arguments in A, X, Y, and zero-page bytes

A function's leading parameters arrive in A and then X, as many whole
integer or pointer parameters as fit in the two registers. So
`f(unsigned char n)` takes `n` in A, `f(unsigned char a, unsigned
char b)` takes `a` in A and `b` in X, and `f(const unsigned char *s)`
takes `s` in A (the low byte) and X. The first one-byte integer
parameter after those arrives in Y, so `f(const unsigned char *s,
unsigned char n)` takes `n` in Y, and `f(unsigned char a, unsigned
char b, unsigned char c)` takes `c` in Y. The other parameters each
get zero-page bytes set aside for them.

```c
unsigned char inner(unsigned char x) { return x * 2; }
unsigned char other(unsigned char y) { return y + 7; }

unsigned char outer(unsigned char a, unsigned char b) {
    unsigned char t = inner(a);
    return t + other(b) + a;
}

int main(void) { return outer(3, 4); }
```

```
inner:
   ASL
   RTS

outer:
   STA   __local_outer__a
   STX   __local_outer__b
   JSR   inner
   STA   __local_outer__0
   LDA   __local_outer__b
   JSR   other
   ...

main:
   LDX   #$04
   LDA   #$03
   JSR   outer
```

The caller loads the arguments into the registers and calls. A
parameter that arrives in a register has no zero-page byte of its
own. The function copies it into a local as it starts, and the
register allocator keeps that local in a register when the body
allows, as `inner` keeps `x` in A. `outer` reads `a` and `b` after
calls that change A and X, so it stores them in its own bytes first.

Each byte of such a local is placed on its own, so the high byte of a
2-byte parameter can stay in X, where it arrives.
`unsigned int widen(unsigned int y) { return y - k; }` with `k` an
`unsigned char` is `SEC; SBC k; BCS skip; DEX; skip: RTS`. A function
that passes its two byte arguments on in the other order,
`void f(unsigned char a, unsigned char b) { g(b, a); }`, swaps them
through one byte of its own, `STA __local_f__a; TXA; LDX
__local_f__a; JMP g`, since the 6502 can't exchange A and X.

Each argument byte that arrives in a register saves the call a 2-byte
store into a zero-page byte, as in `LDA #$03; STA __zpabi_outer__a`,
and a function that keeps the argument in memory pays 2 bytes once to
store it. A byte in Y saves 2 bytes when the call loads it with `LDY`
from a constant or from memory, and 1 when the call computes it in A,
where `TAY` takes the place of the store. Y is also the register of
`(zp),Y` addressing, so a function that reaches memory through a
pointer before it reads the parameter has to store it first.

Every unit that calls a function has to put its arguments in the same
places, and a unit that only declares a function doesn't see its
body, so a function that other units can call takes its byte in Y
whenever the declaration leaves one. A `static` function's calls are
all in its own unit, and it takes the byte in Y only when that makes
it and its calls smaller. Its calls save the bytes given above, and it spends 2
on a `STY` when it reads the parameter after something that may
change Y or after a label, where a loop may come back around. It keeps
the slot when the two come out even (`y_param_pays` in
cpp/src/passes/abi_selection.cpp).

`main` keeps its parameters in zero-page bytes, since the startup code
that calls it sets no register. So does a function whose declaration
names a register or an address for any parameter, with `register`,
`in_a` and the like, or `zeropage(addr)`, as described below. Its
parameters arrive exactly where those name, and the rest in zero-page
bytes.

Each parameter that doesn't arrive in a register gets a zero-page
byte, named `__zpabi_<function>__<parameter>`, and the output binds
each name with an `EQU` line. A declaration that leaves a parameter
unnamed, as `void put(unsigned char);` does, names its byte by the
parameter's position instead, `__zpabi_put__0`. A multi-byte
parameter gets one byte per byte of its type, with `_0`, `_1`, and so
on after its name, low byte first. The caller stores the argument in
those bytes, and the callee reads it from them.

Spelled plainly, some of these names would collide, so two kinds of
name are spelled with `@`, which no C identifier holds. A function
name that holds `__` or ends with `_` is spelled with each `_` turned
into `@`. Without that escape, `f`'s parameter `g__x` and `f__g`'s
parameter `x` would both be `__zpabi_f__g__x`, and with it the second
is `__zpabi_f@@g__x`. A parameter name that ends with `_` and digits
is spelled with that last `_` turned into `@`, as in `__zpabi_f__a@0`
for `a_0`, so that it can't take the name `__zpabi_f__a_0` of byte 0
of a wider parameter `a`.

```c
unsigned char four(unsigned char a, unsigned char b, unsigned char c,
                   unsigned char d) {
    return a + b + c + d;
}
unsigned char g;
void use(void) { g = four(1, 2, 3, 4); }
```

```
__zpabi_four__d	EQU	$80

four:
   STX   __local_four__b
   STY   __local_four__c
   CLC
   ADC   __local_four__b
   CLC
   ADC   __local_four__c
   CLC
   ADC   __zpabi_four__d
   RTS

use:
   LDA   #$04
   STA   __zpabi_four__d
   LDX   #$02
   LDY   #$03
   LDA   #$01
   JSR   four
   ...
```

### Naming the registers

A parameter declared `register` arrives in a register. The first
`register` byte goes in A and the second in X.

```c
unsigned char add(register unsigned char a, register unsigned char b) {
    return a + b;
}

unsigned char twice(unsigned char v) { return add(v, v); }
```

```
add:
   STX   __local_add__b
   CLC
   ADC   __local_add__b
   RTS

twice:
   TAX
   JMP   add
```

`add` uses `a` straight from A. The 6502 can't add X to A, so the
first thing `add` does is store `b` in one of its local bytes. `v`
arrives in A, so `twice` copies it to X for `add`'s second argument
and jumps to `add`, since nothing is left to do after the call.

A parameter can also name the register it arrives in, with
`[[c6502::in_a]]`, `in_x`, or `in_y` after its name, or for a
2-byte parameter a pair such as `in_xy`, low byte first. That makes it
a register parameter, with or without `register`, and it may be any
integer or pointer with a byte for each register. A declaration that
names a register this way, with `register`, or with a zero-page
address gives no other parameter Y, and neither does the declaration
of a routine at a fixed address, so `in_y` is how to declare a ROM or
DOS routine that takes an argument there. A `register` parameter
without the attribute still goes in A, then X, skipping a register
another parameter names, so a function can take up to three bytes in
registers.
"[`in_a`, `in_x`, and `in_y`](attributes.md#in_a-in_x-and-in_y)" in
attributes.md lists the pairs and shows a call to DOS's RWTS, and
"[What the compiler rejects](attributes.md#what-the-compiler-rejects)"
lists the mistakes it reports.

```c
unsigned char out[2];
unsigned char g;

void put(unsigned char hi [[c6502::in_a]],
         unsigned char lo [[c6502::in_y]]) {
    out[0] = hi;
    out[1] = lo;
}

void show(void) { put(0xC1, g); }
```

```
put:
   STA   out
   STY   out+1
   RTS

show:
   LDY   g
   LDA   #$C1
   JMP   put
```

The caller loads X first, then Y, then A, because loading X or Y goes
through A (`LDA v; TAX`, until a peephole makes it `LDX v`). Without
`-O`, an argument that's on the soft stack is loaded with
`LDY #off; LDA (FP),Y`, which would destroy an argument already in Y.
So when a call passes an argument in Y, the A argument is loaded first
and kept on the hardware stack with `PHA` until X and Y are loaded,
and `PLA` puts it back in A. When the X and Y arguments are constants
or bytes at a fixed address, they're loaded with `LDX` / `LDY`
directly, nothing in between touches A, and a peephole drops the
`PHA` / `PLA`.

A pointer can't be a `register` parameter by position, though it
arrives in A and X when it leads the parameters and nothing in the
declaration names a register. The 6502 reaches memory through a
pointer only with `(zp),Y` addressing, which reads the pointer's two
bytes from consecutive zero-page addresses, so a pointer that arrives
in A and X is stored to zero page before its first use.

```c
unsigned char first(const unsigned char *p) { return *p; }
```

```
first:
   STA   __local_first__p
   STX   __local_first__0
   LDY   #$00
   LDA   (__local_first__p),Y
   RTS
```

That's 4 bytes in `first`, and each call saves the 4 of its two
stores to the pointer's bytes.

A pointer can still name its registers, which is how a routine that
takes one in registers is declared: DOS's RWTS takes its parameter
block's address in Y and A, as `struct iob *iob [[c6502::in_ya]]`.
A function the compiler compiles that takes a pointer this way stores
the two registers into adjacent bytes of its pool as it starts, and
reads through those.

A parameter can also name its zero-page address, with
`[[c6502::zeropage(addr)]]` after its name, so that assembly code
calling the function knows where to put the argument. The parameter's
slot is then at that address. When something the function calls might
store its own argument there, the function copies the parameter into a
local as it starts. See
"[`zeropage(addr)` on a parameter](attributes.md#zeropageaddr-on-a-parameter)"
in attributes.md.

A `bool` parameter can arrive in the carry flag, with
`[[c6502::in_carry]]` after its name. The caller sets the carry last,
with `SEC` or `CLC` for a constant after the register loads, or with
`LDA v; LSR A` before them for a value in memory, since the loads
leave the carry alone. The function copies the flag into a local as
it starts, after the parameters that arrive in registers, with
`LDA #0; ROL A`. The other parameters take A, X, and Y as they would
without it. See
"[`in_carry`](attributes.md#in_carry)" in attributes.md.

### Strings after the JSR

A parameter marked `[[c6502::inline_arg(text)]]` takes a string literal,
whose bytes the caller writes right after its `JSR`
([attributes.md](attributes.md#inline_arg) gives the rules). This
section follows one call through it, with the addresses a program
might have. `title` calls `msg_print("HI")`, and the `JSR` is at
`$0900`.

```
$0900   20 lo hi    JSR   msg_print
$0903   48 49 00    DC.B  $48, $49, $00     "HI" and its NUL
$0906               the code after the call
```

1. The `JSR` pushes `$0902`, the address of its own last byte, high
   byte first, as every `JSR` does, and jumps. The stack pointer S now
   points below the two bytes, so `$0101+S` holds `$02` and `$0102+S`
   holds `$09`. That's the return address R.
2. `msg_print` starts with `JSR inline_str_arg`, which pushes its own
   return address below R. The helper's `TSX` copies S to X, so R is at
   `$0103,X` and `$0104,X`, just above the helper's own. It adds 1 to
   R and returns `$0903`, the address of `H`, in A and X. `msg_print`
   stores them in its local, and from there the body reads the string
   through `(zp),Y` like any pointer. R stays on the stack, where it
   was.
3. Before its return, `msg_print` calls `inline_str_ret`. The helper
   copies R into `DPTR` and steps Y from 1, the string's first byte,
   until `LDA (DPTR),Y` reads 0, at Y = 3. It writes R + Y, `$0905`,
   the NUL's address, over R at `$0103,X` and `$0104,X`, and returns.
   Each time Y wraps from `$FF` to 0, the helper adds 1 to `DPTR`'s
   high byte and goes on scanning, so a string of 255 or more bytes
   before its NUL works too.
4. `msg_print`'s `RTS` pulls `$0905`, adds 1, and goes on at `$0906`,
   the first byte after the string.

No byte of the string's address is written by the caller, and none is
set aside for it. ABI selection gives each of the parameter's two
bytes the register name `S` in the function's layout, which every pass
and the link metadata (`param_regs=...,S,S`) treat as a byte that
arrives in no slot. This `S` names no 6502 register, and in particular
isn't the stack pointer S of the steps above. Only the call's `JSR` and
the bytes after it carry the argument.

A function that passes its own string on, as `msg_at(col, row, text)`
ends with `msg_print(text)`, writes neither helper call around that
call. With `-O` the call becomes `JMP msg_print`, so R is still on top
of the stack when `msg_print` starts, and `msg_print` reads the bytes
after `msg_at`'s caller's `JSR` and returns past them, to `msg_at`'s
caller. `msg_at` calls `inline_str_arg` only if it reads `text` itself.

```
title:
   LDX   #$02
   LDA   #$0A
   JSR   msg_at
   DC.B  $55, $4C, $54, $49, $4D, $41, $00
   ...

msg_at:
   STA   CH
   STX   CV
   JMP   msg_print
```

Under `-O`, calls that pass the same literal to the same function can
share it through a stub, a subroutine that holds `JSR f`, the string,
and an `RTS` ([attributes.md](attributes.md#a-literal-passed-at-several-calls)).
A caller's `JSR` to the stub pushes its own return address, and the
stub's `JSR f` pushes R below it, so the steps above run unchanged
with the stub as the caller. `f` returns to the stub's `RTS`, which
pulls the caller's return address.

A function in the self-contained form
([attributes.md](attributes.md#the-self-contained-form)) runs the
same call without the helpers. Steps 2 and 3 become these, and the
caller's code and step 1 are the same.

2. `msg_print` starts with `PLA` twice, which leaves S where it was
   before the `JSR` and puts R, `$0902`, in its parameter `text`, low
   byte first. An `INC` makes `text` `$0903`, the address of `H`, and
   the body reads the string through `(zp),Y` from there.
3. The loop stops when `text` points at the NUL, `$0905`. Before its
   `RTS`, `msg_print` pushes `text`, high byte first, so `$0101+S`
   holds `$05` and `$0102+S` holds `$09`, as `inline_str_ret` would
   have left them.

### Values after the JSR

A parameter marked `[[c6502::inline_arg]]` with no `text` is an
ordinary zero-page parameter in the function's layout. Its bytes are
slots like any other parameter's, and a caller that stores its
arguments there calls the function as usual. A call whose arguments at
those parameters are all constants calls the function's entry `f@in`
instead, with the bytes after its `JSR`
([attributes.md](attributes.md#values-after-the-jsr) gives the rules).
This section follows one call through the helper form. `ready_w` calls
`menu_pick(ready_weapon, 15, owned_weapons, STR_WEAPONS)`, and the
`JSR` is at `$0900`.

```
$0900   20 lo hi    JSR   menu_pick@in
$0903   0F          DC.B  $0F                     count
$0904   lo hi       DC.B  <owned_weapons, >owned_weapons
$0906   lo hi       DC.B  <STR_WEAPONS, >STR_WEAPONS
$0908               the code after the call
```

1. The `JSR` pushes `$0902`, the address of its own last byte, which
   is the return address R, and jumps to the entry.
2. The entry is `JSR inline_args` followed by its descriptor, `$05`
   and the low byte of the zero-page address of each of the 5
   parameter bytes. The `JSR` pushes the address of its own last byte,
   Q, below R.
3. `inline_args` pushes A, X, and Y, which may hold `menu_pick`'s other
   parameters, and copies S to X. Y is then at `$0101,X`, X at
   `$0102,X`, A at `$0103,X`, Q at `$0104,X` and `$0105,X`, and R at
   `$0106,X` and `$0107,X`. It copies Q to `DPTR`, reads the count at
   Q + 1 into `HARGS`, and pushes the descriptor's addresses from the
   last to the first, so that the first is on top. It adds 6, the
   descriptor's length, to Q.
4. It copies R to `DPTR`, and for Y from 1 to 5 pulls an address into
   X and stores the byte at R + Y there. The pulls leave S where it
   was after the three pushes, so a second `TSX` finds R again, and the
   helper adds 5 to it, which makes R `$0907`, the last of the bytes.
5. It pulls Y, X, and A and returns past the descriptor, to the first
   instruction of `menu_pick`, which the entry runs into.
6. `menu_pick` finds its parameters in its zero-page bytes, and its
   `RTS` pulls `$0907`, adds 1, and goes on at `$0908`.

Steps 3 and 4 use one pointer for both blocks, since the descriptor's
addresses wait on the hardware stack while `DPTR` moves to the bytes.
In the self-contained form the entry does steps 2 to 5 itself. It
pulls R into `DPTR`, copies the bytes from R + 5 down to R + 1, and
pushes R + 5 back, keeping a parameter that arrives in A or Y in
`HARGS` meanwhile.

A function may have an `inline_arg(text)` parameter beside value
parameters, and a call through the entry then writes the string after
the values. The entry leaves R at the last value byte, one before the
string, which is where a call of the function itself leaves it, so the
function reads its string in the same way after either call.

### Locals

A zp_abi function's locals get zero-page bytes by the same call-graph
rule, so a function never shares a byte with one that can be running
at the same time. Their names start with `__local_<function>__`.
`outer`'s `t` and its other temporary are at `$84` and `$85`, clear
of every parameter byte that `inner` and `other` use. A local whose
address is taken gets a zero-page byte too when one is free in the
function's range, and `&x` is then a constant. Otherwise it goes in a
frame on the soft stack.

### Which functions qualify

A function uses zp_abi with `-O` unless one of these is true.

- It can call itself, directly or through other functions.
- Its address is taken, or it calls through a function pointer. The
  function a call through a pointer reaches isn't fixed when the
  program is compiled, so such a call always passes its arguments on
  the soft stack.
- Its arguments don't fit the 64 bytes of zero page set aside for
  them (`$80`-`$BF`).
- It calls a function that uses the soft stack and has no zero-page
  bytes of its own. Such a function may use `$80`-`$BF` as scratch,
  and that's where the caller's own parameters are, so they could be
  overwritten by the call. A soft-stack function that does have its
  own bytes, such as one whose address is taken, or a recursive one
  that saves on the hardware stack, is safe to call.

### Mixing the conventions

A soft-stack function can call a zp_abi function. It stores the
arguments in the callee's zero-page bytes like any other caller. The
recursive `fact` above could call a zp_abi helper that way. The
other direction works only when the soft-stack function has
zero-page bytes of its own, as the last condition above says.

### Across source files

Each source file is compiled on its own, and the parameter and local
bytes it binds with `EQU` lines are only right for that file. So
source files compiled with `-O` are linked by `c6502cpp compile`,
which assigns the bytes for the whole program at once. The linker
may give one byte to two functions that never run at once, whatever
bytes the file gave them, so the optimizer takes the bytes of two
functions of which neither reaches the other for bytes that may be
the same. A function declared `extern` and defined in another file gets
zp_abi on both sides by the same rules, and the linker checks that
the files agree on the size of its parameters and the registers they
arrive in. Each file names the parameter bytes after its own
declaration, so a declaration may name a parameter differently from
the definition, or leave it unnamed. The linker gives each of its
bytes the address of the definition's byte in the same position. The
one thing it rejects is a name that means different bytes in two
files, as when a declaration swaps the names of two parameters of the
same size.

A function can keep a value in the parameter bytes of a function
defined in another file when its declaration makes the parameter
`const`, as in `bool write_page(uint8_t *const buffer);`. The linker
checks, for the whole program, that nothing such a call reaches
writes those bytes, and stops with an error naming the function that
does. A function with external linkage writes a parameter's bytes
only when its source assigns the parameter, so a definition that
never assigns it keeps the promise, whatever the optimizer does with
the function's locals.

Inside one file, a function that passes a value it still needs to a
callee may keep the value in the callee's parameter bytes, and the
callee keeps its parameter there too. While such a value is live, a
call that leaves the file can come back into it and write the bytes.
So the compiler keeps a value there across such a call only when no
function of the file that other files can call, one with external
linkage or whose address is taken, takes a parameter in the bytes or
reaches a function that writes them. A function that reaches the one
holding the value doesn't count, because calling it while that
function runs makes a cycle, which the linker rejects. The link
metadata also records the calls that each value in the bytes is live
across, a callee's own parameter included, and the linker repeats the
check for the whole program.

Each file decides which bytes its functions share, so the files of a
program have to agree on them. A `const` declaration in another file
covers only that function's own parameter, so a value stays across a
call of a function defined in another file only when that function is
the only one in the bytes that another file defines, and no function
that other files can call reaches a function that writes the bytes.
That function keeps its own parameter in the bytes while it runs, so
it goes in a share only when no function that other files can call,
and that doesn't reach it, is in the bytes or reaches a function that
writes them.
Another file may keep a value in a parameter's bytes across a call of
a function that other files can call, so such a function doesn't
share the parameter's bytes with a callee that it passes another
value, and the file takes the parameter to be live across every call
in the function, for each of the rules above. A file that defines a
function that other files can call may put the parameter bytes of a
function it calls in the same share, when it passes its parameter on.
So when a function in the shared bytes is one that other files can
call, and it or the callee is defined in another file, a value stays
there only across calls that pass no arguments to another such
function.

Two functions `G1` and `G2` of one file can also share bytes after the
link, when the file puts `G2`'s parameter in the bytes of a function
`X` of another file, and `X` passes it on to `G1`. A function of the
first file that keeps a value `v` in `G1`'s bytes and calls `G2(w, v)`,
where `w` goes to the parameter shared with `X`, would then store `w`
over `v`, and the store of `w` may come before the copy of `v`. A file
puts at most one function of another file in each set of shared bytes,
so two of its sets meet after the link only when one of them holds a
function of another file and the other a function that other files can
call. So a value in one set of such a pair isn't kept across a call
that passes another value to a parameter in the other set, and it isn't
passed as an argument of such a call.

Every unit of a program has to be compiled with `-O`, or every one
without it, because a unit compiled without `-O` passes every call's
arguments on the soft stack. The linker rejects a program that mixes
the two, with an error that names a unit of each kind. The check
doesn't cover an assembly file without link metadata, such as a
hand-written one, or the `-S` text of a unit compiled without `-O`,
which has none.

The linker handles only programs whose functions all use zp_abi. It
rejects a recursive function and one that calls through a pointer,
with an error that names them. A call to a `[[noreturn]]` function
without arguments isn't recorded in the link metadata, so a cycle
through one isn't recursion to the linker either. It also places the program's
zero-page globals, which keeps their bytes out of the parameter and
local bytes it assigns ([attributes.md](attributes.md)).

## Costs

A soft-stack prologue is 17 instructions, whatever the frame's size.
The epilogue in the `add3` example is 22, counting the `RTS`, and is
4 shorter for a function that returns one byte, since there's no X to
save. Every access to an argument or a local is a `LDY #offset`
followed by the `(FP),Y` instruction. An `LDA (FP),Y` takes 5
cycles, or 6 when the access crosses a page, and `STA (FP),Y` takes
6, plus 2 for the `LDY`.

A zp_abi function has no prologue or epilogue, and an access to an
argument or a local is a zero-page instruction. A zero-page `LDA`
takes 3 cycles and 2 bytes. Passing an argument costs the caller a
store to the callee's byte, or nothing more than loading it, for one
that arrives in a register.

The `add3` example shows the difference. Without `-O` it's
74 instructions, and with `-O`, where it uses zp_abi, it's
13, counting the `RTS` in both.

## Limits

**Frame size.** The offset in `LDY #offset` is one byte, so a
soft-stack frame has to fit in 255 bytes. A function's locals can
take at most 253 bytes, counting the temporaries the unoptimized
compiler makes, and a larger frame stops the compile with an error
such as "local_bytes 310 out of range 0..253". A large array is
better off as a `static` or a global. The aligned area isn't part of the
frame, so its objects don't count toward this limit.

**No overflow check.** The soft stack grows down toward whatever is
below it, which in the simulator is the program's code and data, and
nothing checks that it stays clear. Deep recursion, or large frames
many calls deep, can overwrite them. An aligned area takes up to A - 1
bytes more than its objects for an alignment A, and an area with the
alignment 32768 starts at `$8000`, so `SSP` has to be above it. The
compile stops only for an area that no address leaves room for.

**The hardware stack still counts.** Each call that's in progress
keeps a 2-byte return address on the 256-byte hardware stack, and a
soft-stack epilogue briefly pushes up to 2 more bytes. That caps
recursion at about 120 calls deep, and fewer when other code also
uses the hardware stack, however much room the soft stack has. A call
marked `[[c6502::save_hardware_stack]]` also keeps the bytes
it saved there until it returns, so a call that saves 7 bytes uses 9
per level.

**Calls back from assembly.** An assembly file without link
metadata, such as a hand-written one, gives the linker no record of
what its routines call, so the linker's call graph has no edge from a
routine into C. A C function `f` that calls an assembly routine,
which calls a C function `g` back, then looks to the linker like a
function that never runs at the same time as `g`. The linker may give
`g`'s parameters and locals the zero-page bytes that `f` keeps a value
in across the call, and `g` overwrites the value. The same holds for a
value that `f` keeps in a callee's parameter bytes, as the section on
sharing them above describes. A cycle of calls through assembly isn't
reported as recursion either, and the rules that let a value stay in
shared bytes, and the bytes of a function's result, take every cycle
to be one that the linker rejects. No attribute keeps
the bytes apart. `save_hardware_stack` marks only a call that recurses
within one source file, and a `zeropage(addr)` parameter fixes only
that parameter's bytes. A program whose assembly calls back into C can
be compiled without `-O`, which keeps every call's values in a frame
of its own on the soft stack.

**Zero page runs out.** zp_abi parameters come from the 64 bytes at
`$80`-`$BF`. When a long chain of calls uses more than that, the
bytes past the end are placed in ordinary memory instead. The code
doesn't change, but those accesses take 3-byte absolute instructions.
