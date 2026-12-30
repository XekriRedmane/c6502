# Attributes, and how to call ROM routines

c6502 has a few attributes, written in C23's attribute syntax, that
tell the compiler things C itself has no way to say. These include where an object
lives, how a function takes its arguments, and how it returns its
result. A few more go before a statement and change how a loop or a
call compiles. This document explains each attribute, and then shows
how to use the declaration attributes together to call routines that
are already in ROM, such as the Apple II Monitor's `COUT`.

The examples use `uint8_t` and friends from `<stdint.h>`, and `bool`,
which is a keyword in C23.

## Writing an attribute

Attributes go inside double square brackets, as C23 writes them
(§6.7.13). c6502's own carry the prefix `c6502::`, the way GCC's carry
`gnu::`, so another compiler can tell they aren't its own. Several
attributes can share one pair of brackets, separated by commas, and an
attribute can take an integer or string argument in parentheses.

```c
[[c6502::zp_abi, c6502::address(0xFDED)]] void COUT(register uint8_t c);
```

Attributes at the front of a declaration apply to every name it
declares. Attributes right after a name apply to that name alone. The
two places mean the same thing, and a declaration can use both.

```c
[[c6502::zeropage]] uint8_t count;
uint8_t count [[c6502::zeropage]];
uint8_t table [[c6502::zeropage]][16];     // after the name, before [16]
void f [[c6502::zp_abi]] (void);
```

A parameter's attributes go after its name, or in front of the
parameter: `uint8_t n [[c6502::in_x]]` and `[[c6502::in_x]] uint8_t n`
are the same. The
[statement attributes](#statement-attributes) go in front of a
statement, as in `[[c6502::unroll]] for (...)`.

C23 also lets attributes follow a function's parameter list, a `*`, an
array's `]`, or the type specifiers, where they apply to that type.
c6502 doesn't accept them there, and reports a syntax error.

The compiler rejects a `c6502::` name it doesn't know, the same
attribute twice in one declaration, an attribute used where it doesn't
apply, such as `zeropage` on a function, and a c6502 attribute written
without its prefix. Each of these is a compile error that names the
declaration.

C23's standard attributes are accepted where C23 allows them:
`deprecated`, `maybe_unused`, `nodiscard`, `noreturn`, and
`fallthrough`, the last as `[[fallthrough]];` in a switch. Only
`noreturn` (or `_Noreturn`) changes anything. Under `-O`, the
code after a call to a function that any declaration marks with it is
dropped, and the call becomes a `JMP`.
A `[[noreturn]]` function that returns anyway, which C23 leaves
undefined, returns to code that may not be there. `unsequenced` and `reproducible` go after a parameter list,
so c6502 rejects them. An attribute with any other prefix, such as
`[[gnu::cold]]`, is ignored, as C23 says it should be, and so are its
arguments. Those arguments can't contain braces.

## The attributes

| Attribute | Goes on | What it does |
|---|---|---|
| `zp_abi` | a function | Passes arguments in zero page and in A and X instead of on the soft stack. |
| `return_bool_in_carry` | a function returning `bool`, or a struct of a value and a `bool` | Returns the `bool` in the carry flag. |
| `zeropage` | an object with static storage | Places the object in zero page at an address the compiler picks. |
| `zeropage(addr)` | an object with static storage | Places the object in zero page at `addr`. |
| `address(addr)` | a function, or an `extern` object | Names code or memory that's already at `addr`. |
| `preserves_x`, `preserves_y` | a function | Says the function returns X (Y) as it found it. |
| `in_a`, `in_x`, `in_y`, and pairs such as `in_ay` | a parameter | Names the register (or two, low byte first) the parameter arrives in. |
| `in_carry` | a `bool` parameter | Passes the argument in the carry flag. |
| `zeropage(addr)` | a parameter that isn't `register` | Passes the argument in zero page at `addr`. |
| `inline_arg(text)` | a parameter that is a pointer to a const character type | Places the string literal argument in the bytes after the caller's `JSR`. |
| `inline_arg` | an integer or pointer parameter | Places a constant argument in the bytes after the caller's `JSR`. |
| `section("name")` | a function, or an object with static storage | Puts it in a section of that name, for a linker script to place. |

### `zp_abi`

By default, a function takes its arguments on c6502's *soft stack*, a
stack in main memory that the compiler manages with the `SSP` and `FP`
pointers. That works for every function, but every argument costs
several instructions to write and to read.

A `zp_abi` function takes its arguments in the A, X, and Y registers
and in zero page instead. When its declaration names no register and
no address for any parameter, its leading integer and pointer
parameters arrive in A and then X, as many whole parameters as fit in
the two registers, the first one-byte integer parameter after them in
Y, and the rest in zero page. So `f(uint8_t a, uint8_t b)` takes `a`
in A and `b` in X, `f(const char *s)` takes the low byte of `s` in A
and the high byte in X, and `f(const char *s, uint8_t n)` takes `n`
in Y. A `static` function takes a parameter in Y only when that makes
it and its calls smaller ([calling_conventions.md](calling_conventions.md),
"Arguments in A, X, Y, and zero-page bytes"). `main` takes its
parameters in zero page.

When the declaration has `register` parameters, they alone go in
registers, and the others in zero page. The first `register` byte
goes in A and the second in X, so `register uint8_t a, register
uint8_t b` puts `a` in A and `b` in X, and `register uint16_t v` puts
the low byte in A and the high byte in X. A parameter can name its
register instead, with `in_a`, `in_x`, or `in_y` (see below), and
then the other parameters go in zero page unless they name a register
too. A pointer can't be a `register` parameter by position, but it can
name its registers.

The return value doesn't depend on the attribute. A `char`-sized
result comes back in A, and an `int`-sized one or a pointer comes back
with its low byte in A and its high byte in X. Anything wider comes
back in the zero-page block called `HARGS`.

With `-O`, every function that can use `zp_abi` gets it, so
you rarely need to write it on a function you define. Writing it
anyway makes the compiler report an error when the function can't
use it, for instance because it's recursive. On a ROM routine, though,
the attribute is required, as explained below.
[calling_conventions.md](calling_conventions.md) describes both
conventions in detail.

### `in_a`, `in_x`, and `in_y`

These go on a parameter, after its name, and say which register it
arrives in. A 2-byte parameter names two, low byte first: `in_xy`
puts the low byte in X and the high byte in Y. The pairs are `in_ax`,
`in_ay`, `in_xa`, `in_xy`, `in_ya`, and `in_yx`. The parameter is then
a register parameter, so `register` is optional, and it can be any
integer or pointer with one byte for each register named.

```c
// DOS's RWTS takes its parameter block's address with the low byte
// in Y and the high byte in A.
[[c6502::zp_abi, c6502::return_bool_in_carry, c6502::address(0x2900)]]
bool RWTS(struct iob *iob [[c6502::in_ya]]);

bool read_sector(void) { return RWTS(&iob); }
```

```
read_sector:
   LDA   #>iob
   LDY   #<iob
   JMP   RWTS
```

A parameter of a routine at a fixed address, or of a function whose
declaration names a register or an address for any parameter,
arrives in Y only when it names Y. A `register` parameter without the
attribute still goes in A, then X, skipping a register another
parameter names, so `register uint8_t k` next to an `in_xy` parameter
arrives in A. A function the compiler
compiles can take parameters this way too. It copies each one into a
local as it starts, which stays in the register when the body allows
and is in its zero-page pool otherwise, so a register parameter takes
no zero-page byte of its own. A pointer always goes in the pool, as
two adjacent bytes, since the 6502 reads through a pointer only in
zero page.

### `in_carry`

This goes on a `bool` parameter, after its name, and passes the
argument in the carry flag, set for `true` and clear for `false`.
Assembly routines often take a flag this way, since setting or
clearing the carry takes one byte and loads and stores leave it
alone. Ultima I's TICK charges a turn and makes the step's sound when
it's entered with the carry set.

```c
void tick(uint8_t food_cost, uint8_t moves, bool thump [[c6502::in_carry]]);

void rest(void) { tick(0x05, 0x50, false); }

volatile bool loud;
void step(void) { tick(0x01, 0x10, loud); }
```

```
rest:
   LDX   #$50
   LDA   #$05
   CLC
   JMP   tick

step:
   LDA   loud
   LSR
   LDX   #$10
   LDA   #$01
   JMP   tick
```

The caller puts a constant argument in the carry with `SEC` or `CLC`
after it has loaded the other arguments, right before the `JSR`. Any
other argument is a `bool`, which holds 0 or 1, and the caller shifts
it into the carry with `LSR` before it loads the others. An argument
that a subtraction decides can arrive in the carry from that
subtraction. Ultima I passes `t < 3` as `LDA #3; CLC; SBC t`, whose
carry is set when `t` is less than 3.

The function reads the flag as it starts, into a local or the
hardware stack, and a test of the parameter before anything changes
the carry becomes a `BCC` or `BCS`.

The parameter takes no register, so the function's other parameters
arrive where they would without it. `tick` takes `food_cost` in A and
`moves` in X. One parameter of a function can have the attribute, in
any position.

The attribute gives the function the `zp_abi` convention, as a
parameter that names a register does. With `-O`, a function that
can't use it, such as a recursive one or one whose address is taken,
is an error. Without `-O`, a function the compiler compiles takes
every argument on the soft stack, this one too, so the attribute
changes the code only for a routine at a fixed address.

Every declaration of the function has to carry the attribute on the
same parameter, since a caller that sees a declaration without it
would put the argument in a register or in zero page. The linker
checks this across source files too.

### `zeropage(addr)` on a parameter

Some routines take an argument in a zero-page location rather than in
a register. Zork's `cout_string`, for instance, prints the string
whose address is in `SCRATCH2`, at `$E6`. On a parameter,
`zeropage(addr)` says the argument is passed there:

```c
[[c6502::zp_abi, c6502::address(0x1D34)]]
void cout_string(const char *s [[c6502::zeropage(0xE6)]],
                 uint8_t count [[c6502::in_x]]);

void show(void) { cout_string("DEFAULT = ", 10); }
```

```
show:
   LDA   #<str@0
   STA   __zpabi_cout_string__s_0
   LDA   #>str@0
   STA   __zpabi_cout_string__s_1
   LDX   #$0A
   JMP   cout_string
```

where `__zpabi_cout_string__s_0` and `__zpabi_cout_string__s_1` are
bound to `$E6` and `$E7`. A call stores the argument there and jumps,
so the program needs no global for it. The compiler keeps its own
zero-page bytes, and the runtime's block, off the bytes such
parameters use. Two functions may take parameters at the same bytes,
and a zero-page object may cover them too. The attribute goes on a
parameter that isn't `register` and doesn't name a register. On a routine with `address` the
routine has to be `zp_abi`, as with `register` parameters.

A function you define can take a parameter this way too, and then
assembly code that calls it knows where to put the argument. Written
in C, Zork's `cout_string` keeps its convention, and with `COUT1`
declared `preserves_x, preserves_y` it compiles to Zork's own code:

```c
void cout_string(const char *s [[c6502::zeropage(0xE6)]],
                 uint8_t count [[c6502::in_x]]) {
    uint8_t i = 0;
    do { COUT1(s[i] | 0x80); i++; } while (--count != 0);
}
```

```
cout_string:
   LDY   #$00
.loop@0_start:
   LDA   (__zpabi_cout_string__s_0),Y
   ORA   #$80
   JSR   COUT1
   INY
   DEX
   BNE   .loop@0_start
   RTS
```

The function reads the parameter where it arrives, as it would one in
bytes the compiler picked. If something the function calls might
store an argument at the same bytes (a function with a `zeropage(addr)`
parameter there, or a function defined in another source file, which
might call one), the function first copies the parameter into a local
of its own. Like a `register` parameter, a `zeropage(addr)` parameter
needs the function to use `zp_abi` (with `-O`), so a function
that can't, such as a recursive one, is an error. Without `-O`,
calls between functions the compiler compiles pass every argument on
the soft stack, as they do for `register` parameters. Each declaration
of the function has to give the parameter the same address.

The compiler doesn't see a zero-page object that covers the bytes as
the same memory as the parameter, so the function shouldn't read or
write such an object while it still needs the parameter.

To share bytes between C functions, you don't need the attribute. Give
two functions that never run at the same time a pointer parameter
each, and the compiler gives both the same bytes: callers write the
pointer where the callee reads it, as Zork's code does with
`SCRATCH2`. A function that passes its own parameter on to another
shares that one's bytes, and a caller that passes a local and still
needs it afterwards can keep it in the callee's bytes when the callee
leaves them alone.

### `inline_arg`

Hand-written 6502 programs often print a message with a subroutine
that takes its text from the bytes right after the `JSR`. The caller
writes `JSR PRINT` followed by the text and a terminator, and the
routine reads the text through its own return address and returns to
the byte after the terminator. Each call then costs the 3 bytes of the
`JSR`, where passing the text's address costs 4 or more bytes of loads
on top. Ultima I's `MSG_PRINT`, ProDOS's MLI (with a parameter block
in place of text), and many games' print routines work this way.

The attribute has two forms. `inline_arg(text)` takes a string
literal, as the sections below describe up to "Values after the
JSR", and `inline_arg` with no `text` takes a constant integer or
pointer, as that section describes.

`[[c6502::inline_arg(text)]]` on a parameter gives a function that
convention. The parameter is a pointer to a const character type, and
every call passes a string literal. The caller writes `JSR f` and then
the literal's bytes, its NUL included. The function's body reads the
parameter as it would any pointer, and the function returns to the
byte after the NUL.

```c
#include <stdint.h>

extern uint8_t CH [[c6502::address(0x24)]];
extern uint8_t CV [[c6502::address(0x25)]];
void putch(uint8_t c);

void msg_print(const char *text [[c6502::inline_arg(text)]]) {
    for (uint8_t c; (c = (uint8_t)*text++) != 0;)
        putch(c);
}

void msg_at(uint8_t col, uint8_t row, const char *text [[c6502::inline_arg(text)]]) {
    CH = col;
    CV = row;
    msg_print(text);
}

void title(void) {
    msg_at(10, 2, "ULTIMA");
    msg_print("PRESS A KEY");
}
```

With `-O`, the callers compile to this.

```
title:
   LDX   #$02
   LDA   #$0A
   JSR   msg_at
   DC.B  $55, $4C, $54, $49, $4D, $41, $00
   JSR   msg_print
   DC.B  $50, $52, $45, $53, $53, $20, $41, $20, $4B, $45, $59, $00
   RTS
```

`msg_at` takes `col` in A and `row` in X, as it would if `text` weren't
a parameter at all. The last call stays a `JSR` with an `RTS` after
it, because `msg_print` reads its text through the return address that
the `JSR` pushes.

The functions compile to this.

```
msg_print:
   JSR   inline_str_arg
   STA   __local_msg_print__text_0
   STX   __local_msg_print__text_1
.loop@0_start:
   LDY   #$00
   LDA   (__local_msg_print__text_0),Y
   ...
   JSR   putch
   JMP   .loop@0_start
.loop@0_break:
   JSR   inline_str_ret
   RTS

msg_at:
   STA   CH
   STX   CV
   JMP   msg_print
```

`inline_str_arg` and `inline_str_ret` are runtime helpers that the
linker adds to the program as it does the multiply and divide helpers.
`inline_str_arg` returns the text's address, one more than the return
address on the hardware stack, in A (low byte) and X, the way a pointer
parameter would arrive. `inline_str_ret` scans the text for its NUL and
replaces the return address on the stack with the NUL's address, so
that the `RTS` lands on the byte after it. Neither pulls the return
address off the stack. `inline_str_arg` reads it and `inline_str_ret`
rewrites it where the `JSR` put it, just above the helper's own return
address. No byte of the function's then lies below the stack pointer,
where the pushes of an interrupt between the two calls could overwrite
it. `msg_at` reads `text` only to pass it on, so it calls neither
helper, and `JMP msg_print` leaves the original return address for
`msg_print` to read, which is what Ultima I's `MSG_AT` does by falling
into `MSG_PRINT`.
[calling_conventions.md](calling_conventions.md), "Strings after the
JSR", traces a call byte by byte.

#### The self-contained form

`inline_str_ret` reads the string a second time to find its NUL. In
a function whose own loop stops at the NUL, that second read can be
left out, and hand-written print routines such as Ultima I's
`PRINT_INLINE` leave it out. They pull the return address off the
hardware stack, step a pointer through the string, and push the
pointer back when it reaches the NUL. c6502 calls this the
*self-contained form*, and the helper calls above the *helper form*.
Written so that its loop stops with `text` on the NUL, `msg_print`
compiles to this with `-O`.

```c
void msg_print(const char *text [[c6502::inline_arg(text)]]) {
    for (; *text != 0; ++text)
        putch((uint8_t)*text);
}
```

```
msg_print:
   PLA
   STA   __local_msg_print__text
   PLA
   STA   __local_msg_print__1
   INC   __local_msg_print__text
   BNE   .sink@0
   BEQ   .loop@0_start
.msg_print@rot@0:
   JSR   putch
   INC   __local_msg_print__text
   BNE   .sink@0
.loop@0_start:
   INC   __local_msg_print__1
.sink@0:
   LDY   #$00
   LDA   (__local_msg_print__text),Y
   BNE   .msg_print@rot@0
   LDA   __local_msg_print__1
   PHA
   LDA   __local_msg_print__text
   PHA
   RTS
```

The two `PLA`s take the return address that the caller's `JSR`
pushed, low byte first, which is the address of the `JSR`'s last byte,
one before the string. The `INC` after them makes `text` the string's
address, and the `BEQ` takes the carry into the high byte. When the
loop finds the NUL, `text` points at it, and the function pushes
`text` as the return address, high byte first. The `RTS` adds 1 to the
address it pulls, so it goes on at the byte after the NUL. The caller
is the same in both forms.

The self-contained form calls no runtime helper, so it suits a
function that runs where the helpers aren't in memory, such as code
that a program copies to page one and calls after the rest of the
program has been overwritten.

##### The rule

The form is correct only when the parameter points at the string's NUL
at every return. The compiler takes it only when it can show that from
the body, by these three rules, in which `text` is the inline-string
parameter.

1. The body changes `text` only with `++text` or `text++`. It doesn't
   assign to it, change it with a compound assignment such as `+=`,
   decrement it, or take its address.
2. The body doesn't pass `text` on to another function's inline-string
   parameter. It may copy `text`, or pass it to an ordinary pointer
   parameter, since neither changes `text`.
3. Every `return`, and the end of the body when control can reach it,
   is reached only on paths where the last thing that happened to
   `text` was a test that found the byte it points at to be zero. A
   `++` of `text` after that test, on any path, breaks the rule.

A test, for rule 3, is the condition of an `if`, `while`, `do`, or
`for`, the condition of `?:`, or an operand of `&&`, `||`, or `!`,
when it is one of these expressions, possibly with casts around it.

- `*text` or `text[0]`, alone or compared with 0 by `==` or `!=`.
- A local that holds `*text`, alone or compared with 0. A local holds
  `*text` from `c = *text`, `(c = *text) != 0` in a condition, or a
  declaration `uint8_t c = *text;`, until the local is assigned again
  or `text` changes. A local whose address is taken, or that is
  `static`, never counts.

A `switch` on `*text` or on such a local enters its `case 0:` with the
byte found to be zero. The other cases and `default` don't count as a
test. A path through a `goto` is followed like any other, and a call
of a function declared `[[noreturn]]` ends its path.

A `++` before the test is allowed, so `while (*text) putch(*text++);`
meets the rule. Its loop ends when the byte that `text` points at
after its last step is zero. `while ((c = *text++) != 0)` breaks rule
3, since the `++` after the test leaves `text` one byte past the NUL.
`for (; (c = *text) != 0; ++text)` walks the same bytes and meets the
rule. A function that copies `text` and walks the copy, as in
`for (const char *q = text; *q; q++)`, breaks rule 3 too, since no
test reads through `text` itself.

##### When `-O` takes the form

With `[[c6502::inline_arg(text)]]` and no `self_contained`, `-O` chooses the form
for each source file as a whole. The functions the file defines that
read their string, or that reach a return without passing the string
on, take the self-contained form together when every one of them
meets the rule and that form adds fewer bytes to them than the helper
form adds plus the 55 bytes of the two helpers. The file then calls
neither helper. Otherwise they all take the helper form, because a
function adds fewer bytes in the helper form whenever the helpers are
in the program anyway. A function that only passes its string on takes
neither form, since the function it passes the string to reads the
original return address. "Cost" below gives the bytes of each form.

The compiler compiles one source file at a time, so it counts the
helpers' bytes in a file whose functions all meet the rule even when
another file of the program calls the helpers. In such a program the
self-contained form costs its functions a few bytes each, which buys
the cycles that "Cost" gives.

Without `-O` the function takes its string as a pointer on the soft
stack, as "Without `-O`" below describes, and has neither form.

##### `self_contained`

`[[c6502::inline_arg(text, self_contained)]]` requires the self-contained
form. A function with it that breaks the rule is an error that names
the rule it breaks, or the return the proof fails at, as the `return`
statement's place among the body's `return` statements counted from
the top, or the end of the body. The check runs in both pipelines, so
a program that compiles without `-O` also compiles with it, although
without `-O` the parameter is a pointer. A function that only passes
its string on has no form to take, and is accepted. Use the argument
for a function that mustn't call the helpers, such as one that runs
where they aren't in memory.

The argument changes how the function's definition is compiled and
not how it is called, so the declarations of a function may differ in
it. The definition takes the self-contained form when any declaration
in its source file has the argument, and the linker doesn't compare it
between files.

"Cost" below gives the bytes and cycles of each form.

#### What the parameter, the argument, and the function have to be

- **The parameter** is a pointer to `const char`, `const signed char`,
  or `const unsigned char`. The pointer itself may be `const`. The
  pointee has to be const because the bytes sit in the program's code.
  A function has at most one such parameter, since one string can
  follow a `JSR`. The attribute goes on the parameter, after its name or
  in front of it, and takes `text`, or `text, self_contained` ("The
  self-contained form" above). It can't go on a
  `register` parameter or share the parameter with `in_*` or
  `zeropage(addr)`.
- **The argument** of every call is a string literal, such as `"HI"`,
  `"\x7F\x05"`, or `""`. A cast to the parameter's pointer type is
  allowed, as in `(const uint8_t *)"AB"` for an `unsigned char`
  parameter, since C doesn't convert a `char` literal to
  `const unsigned char *` implicitly. The literal can't hold a NUL
  before its end, because the function returns to the byte after the
  first NUL, and the rest of the literal would run as code.
  Nothing else is allowed, including a pointer variable, an array, a
  compound literal, and a `static const` array. C leaves the identity
  and lifetime of a string literal to the implementation and forbids
  writing to it, so a copy after each `JSR` is a correct implementation
  of the literal. The other arguments have no such licence. An array
  is an object whose address a program may compare or keep, a compound
  literal's object can be written when it isn't const, and either one
  may hold no NUL or more than one. Each call carries its own copy of
  its literal, except where `-O` shares one copy among calls that pass
  the same literal to the same function (see "A literal passed at
  several calls" below).
- **The one exception to the literal** is the calling function's own
  inline-string parameter, passed on as its last action, as `msg_at`
  passes `text`. The call has to be `return g(..., text, ...);`, a call
  statement followed by `return;` in the same block, or a call
  statement that ends the function, or ends a branch of an `if`, a
  block, a labeled statement, or the body of a `switch` that does. So
  `if (k) g(text);` and `if (k) g(text); else h(text);` at the end of a
  function count, and so do `case 1: g(text); return;` and a call that
  ends the last case of a `switch` that ends the function. A call in a
  case that falls through into the next case, or in a loop with no
  `return;` after it, doesn't count. A function that passes its string
  on can't assign to the parameter, increment it, or take its address
  anywhere in its body, since the function it passes the string to
  reads the bytes after the original `JSR`, whatever the parameter
  holds. A function that only reads its string may advance the
  parameter, as `msg_print` does. With `-O`, the call becomes a `JMP`.
  It has to, because a `JSR` would push a return address that the
  callee would read in place of the original one. The call never
  returns to the function, so the compiler puts the function's exit
  right after it, whatever other paths reach the return. The call
  can't become a `JMP` when the function converts the call's result or
  uses it before returning it, as in `return (int)g(text);` for a `g`
  that returns a byte, or when the two functions return the result in
  different places, as when only one of them returns its `bool` in the
  carry. Either is an error (see below). The parameter may also go to
  an ordinary pointer parameter of any function, at any point, like
  any pointer.
- **The function** isn't `main`, which the startup code calls with no
  string after the `JSR`. Its address can't be taken, so it can't be
  called through a pointer, which would pass a pointer. Every
  declaration of it has to put the attribute on the same parameter,
  and the linker checks that the units agree. Under `-O`, it has to be
  able to use `zp_abi`, as a function with a `register` or
  `zeropage(addr)` parameter has to, so a recursive function, one that
  calls through a function pointer, or one that calls a soft-stack
  function without a private pool is an error. c6502 has no variadic
  functions, so that case can't arise.

#### The other parameters

The inline-string parameter takes no register and no zero-page byte.
The other parameters arrive as they would if it weren't in the list.
Without `register`, `in_*`, or `zeropage(addr)` on any of them, the
leading ones go in A and then X, and the first one-byte integer
parameter after those in Y (in a `static` function, only when that
saves bytes), so `msg_at(col, row, text)` takes `col` in A and
`row` in X, and `f(text, n)` takes `n` in A. With those attributes,
each parameter arrives where its declaration says. The caller sets up
the other arguments and then writes `JSR f` and the string, so the
string is always the last thing at the call, wherever the parameter
is in the list.

`inline_str_arg` leaves Y alone, so a parameter that arrives in Y can
stay there. The parameters that arrive in A and X are copied into the
function's locals before the call of `inline_str_arg` overwrites
those registers. In the self-contained form the two `PLA`s overwrite
only A, so the parameter that arrives in A is copied first, and those
in X and Y can stay where they are.

#### Without `-O`

Without `-O`, calls between functions the compiler compiles pass every
argument on the soft stack, as they do for `register` and
`zeropage(addr)` parameters. A call passes the literal's address like
any pointer, and the function reads its parameter from its frame. A
function compiled without `-O` that passes its string on to a routine
at a fixed address that takes an inline string is an error, since the
function has no `JSR` with a string after it to pass on.

#### Routines at a fixed address

A ROM routine that takes its text after the `JSR` is declared with the
attribute, `zp_abi`, and `address`. Its other parameters arrive as
they would at any such routine. With no `register`, `in_*`, or
`zeropage(addr)` on any of them, the leading ones take A and then X,
none takes Y, and a parameter left over is an error. With those
attributes, each one has to name its register or zero-page byte. The
calls place the string after the `JSR` in both pipelines.

```c
[[c6502::zp_abi, c6502::address(0xD200)]]
uint8_t rom_sum(const char *s [[c6502::inline_arg(text)]],
                uint8_t k [[c6502::in_x]]);
```

#### With the other attributes and conventions

- **The return value.** `inline_str_ret`, and the pushes of the
  self-contained form, run before the function puts its result in A,
  X, Y, `HARGS`, or the carry, so they disturb no result. A struct of
  more than 3 bytes comes back through the hidden pointer, which
  arrives in A and X or in its slots as usual.
- **`return_bool_in_carry`, and the N and Z flags** that `-O` promises
  at the return of a function returning a byte. Both are set by the
  instructions after `inline_str_ret` or the pushes, so a function can
  have either. `LDA` and `PHA` leave the carry as it was.
- **`preserves_x` and `preserves_y`** mean what they mean for any
  function. Under `-O`, though, a function you define that has an
  inline string can't change the register it promises, in either
  form, because the save would go on the hardware stack above the
  return address that the function finds its string through.
- **`[[noreturn]]`.** A call of a noreturn function with an inline
  string stays a `JSR` with its string, where a call of any other
  noreturn function can become a `JMP`.
- **Tail calls.** In a function with an inline string, a call right
  before a bare `return` or a return of the call's result is preceded
  by the call of `inline_str_ret`, ahead of the call's arguments, so
  that `-O` can make the call a `JMP`. A call of a function with an
  inline string, with its literal, can't become a `JMP`, and is a
  `JSR` and an `RTS`. A call that passes the string on has no
  `inline_str_ret` before it, since its callee returns past the
  string, and it's the one call that has to become a `JMP`. In the
  self-contained form the function's return address isn't on the
  hardware stack between the `PLA`s and the pushes, so no call in the
  function can become a `JMP` to another function. The pushes always
  come between the last call and the `RTS`, which keeps the `JSR`, and
  a tail that `-O` shares between functions starts after them or holds
  them whole.
- **`save_hardware_stack`.** Under `-O`, a function with an inline
  string can't be recursive, so no call in it can be marked. A
  recursive function may call one, and its pushes around a marked call
  of itself are pulled before any other call.
- **Interrupts.** In the helper form the return address stays on the
  hardware stack from the call to the return, and the helpers find it
  relative to the stack pointer. In the self-contained form it's in
  the parameter between the `PLA`s and the pushes, and nothing of the
  function's lies below the stack pointer. An interrupt handler that
  leaves the stack as it found it, as every handler has to, can run at
  any point in either form.
- **Jump tables.** A `switch` whose cases call such a function keeps
  each call in its case, where a case that only calls a function with
  no argument in a register can become an entry of the table. A
  `switch` inside a self-contained function dispatches through the
  stack as any jump table does, and leaves it as it found it.
- **Inlining.** `-O` never inlines a function with an inline string.

#### Cost

Each call saves the bytes that would load the literal's address, 4 for
a pointer that arrives in A and X and 8 for one in zero-page bytes, and
the 4 cycles of the loads into A and X. A call that would otherwise
end its function as a `JMP` saves 1 byte less, since it becomes a
`JSR` and an `RTS`. The literal's bytes are the same in both
conventions when each literal is passed once. A literal passed at
several calls is in the program once in a pointer convention, and once
per call here, unless `-O` shares it through a stub, as the next
section describes.

The function pays for each form in the code below, beyond what it
would run to take the same pointer in A and X. The `STA`s that store
the pointer in the self-contained form take the place of the pointer
form's `STA` and `STX`, so they aren't counted. A function that only
passes its string on pays for neither form.

| | Helper form | Self-contained form |
|---|---|---|
| At the start | `JSR inline_str_arg`, 3 bytes and 37 cycles | two `PLA`s and the increment, 8 bytes and 16 cycles, or up to 7 more when the increment carries into the high byte |
| Before each return | `JSR inline_str_ret`, 3 bytes and 60 cycles, plus 12 for each byte of the string before the NUL and a few more where its `(DPTR),Y` read crosses a page | `LDA; PHA; LDA; PHA`, 6 bytes and 12 cycles |
| Once in the program | the two helpers, 16 and 39 bytes | nothing |

The helper form reads the string a second time to find its end, which
is where its cycles go. For `msg_print`, which spends hundreds of
cycles drawing each character, that is a few percent. The
self-contained form costs a function 5 more bytes at its start and 3
more at each return, and saves about 69 cycles at each call and 12
for each byte of the string. Its loop can give a few of them back.
The pointer has to be up to date at the return, so the loop steps it
with `INC` and reloads Y, where the helper form's loop can step Y,
which takes about 5 cycles more for each byte of the string. A
function that copies its string into an array with
`for (; *s; ++s) out[n++] = *s;` ran 107 cycles faster for each call
with `"HELLO"` in the self-contained form. `-O` weighs only the bytes
when it chooses between the forms ("When `-O` takes the form" above),
so for a function whose cycles matter, `self_contained` requires the
form.

#### A literal passed at several calls

With `-O`, the calls in a source file that pass the same literal to
the same function share one copy of it. The compiler puts the call and
the string in a subroutine of their own, a *stub*, as hand-written
6502 code does, and each of those calls calls the stub instead.

```c
void miss(void) { msg_print("MISSED!"); }
void swing(uint8_t hit) {
    if (hit) msg_print("HIT!"); else msg_print("MISSED!");
    putch('.');
}
```

```
miss:
   JMP   msg_print@str0

msg_print@str0:
   JSR   msg_print
   DC.B  $4D, $49, $53, $53, $45, $44, $21, $00
   RTS

swing:
   ORA   #$00
   BEQ   .if_else@1
   JSR   msg_print
   DC.B  $48, $49, $54, $21, $00
   JMP   .if_end@0
.if_else@1:
   JSR   msg_print@str0
.if_end@0:
   LDA   #$2E
   JMP   putch
```

`"HIT!"` is passed at one call only, so that call keeps its copy.
`msg_print` reads the string after the stub's `JSR`, the way it reads
one after any caller's, and returns past it to the stub's `RTS`, which
returns to the caller. A call that would end its function with a `JSR`
and an `RTS` becomes a `JMP` to the stub, as in `miss`, and the stub's
`RTS` then returns to that function's caller. A stub of a `[[noreturn]]`
function ends with the string, since nothing returns to it.

`JSR`, `JMP`, and `RTS` change no register and no flag. The other
arguments, which the caller puts in A, X, Y, and zero page before the
call, reach the function as they would without the stub, and the
result comes back in A, X, `HARGS`, the carry, or N and Z as it would.

- **What's shared.** The calls of one stub pass the same bytes to the
  same function, from functions in the same section. A function in a
  section of its own, which a linker script may place apart or load at
  another time, keeps the copies of its calls, or gets stubs of its own
  in its section.
- **Across source files.** Each source file makes its own stubs. When
  several files make a stub with the same bytes that calls the same
  function, the linker keeps one copy and points every file's calls at
  it. A stub that calls a `static` function is kept apart from one
  that calls another file's function of the same name. A literal that
  each file passes at only one call stays after that call, since no
  file makes a stub for it.
- **When.** A literal of S bytes, its NUL included, takes 3 + S bytes
  at each call. A stub takes 4 + S bytes, or 3 + S with no `RTS`, and
  each call that uses it 3, one fewer where a `JMP` takes the place of
  a `JSR` and an `RTS`. The compiler makes a stub only when that's
  fewer bytes, which takes a literal of 4 characters or more passed at
  two calls, 2 or more at three calls, 1 or more at four, and the empty
  string at six.
- **The cost.** A call through a stub takes 12 more cycles, for the
  stub's `JSR` and `RTS`, and a `JMP` to a stub takes 3 more, against
  the 97 cycles or more that the helpers already take at each call of
  a function that reads its string, or the 28 of the self-contained
  form. While the function runs, the stub's return address takes 2
  more bytes of the hardware stack. A self-contained function pulls
  the stub's return address and returns to the stub's `RTS` as it
  would to any caller.
- **Turning it off.** No attribute or option turns the sharing off
  under `-O`. Without `-O` no stub is made.

#### When not to use it

- When the string comes from a variable, a table, or a computation at
  any call. Such a call is an error.
- When the function is called in a loop where cycles matter more than
  bytes and can't take the self-contained form, since every call in
  the helper form pays roughly 100 cycles and 12 for each byte.
- When the same literal is passed at many calls that `-O` can't share,
  such as calls from functions in different sections. Each such call
  holds its own copy, where a pointer convention holds one.
- When the function changes the parameter and also passes it on,
  which the rules above forbid.

For a `static` function whose every call passes a literal, `-O` makes
the choice without the attribute when the calls save more than the
function costs in its form. The compiler tries two choices against
choosing no function: the functions whose calls save more than the
helper form costs them, and the functions that meet the rule of the
self-contained form and whose calls save more than that form costs
them. It keeps the one that makes the source file smallest, counting
the helpers' bytes as "When `-O` takes the form" does, and the
functions it chooses then take their form with the file's other
functions as that section describes.

#### Values after the JSR

`[[c6502::inline_arg]]` with no `text` goes on an integer or pointer
parameter. A call that passes a constant there writes the constant's
bytes after its `JSR`, low byte first, where it would otherwise load
them and store them in the parameter's zero-page bytes. Ultima I's
`MENU_PICK` takes a count and two table addresses this way, and its
file library takes the addresses and lengths of a load or a save.

```c
#include <stdint.h>

extern const uint8_t STR_WEAPONS[];
extern uint8_t owned_weapons[16];
uint8_t ready_weapon;

uint8_t menu_pick(uint8_t current, uint8_t count [[c6502::inline_arg]],
                  const uint8_t *owned [[c6502::inline_arg]],
                  const uint8_t *names [[c6502::inline_arg]]);

void ready_w(void) {
    ready_weapon = menu_pick(ready_weapon, 15, owned_weapons, STR_WEAPONS);
}

void ready_any(uint8_t count, const uint8_t *owned, const uint8_t *names) {
    ready_weapon = menu_pick(ready_weapon, count, owned, names);
}
```

With `-O`, the two callers compile to this.

```
ready_w:
   LDA   ready_weapon
   JSR   menu_pick@in
   DC.B  $0F
   DC.B  <owned_weapons
   DC.B  >owned_weapons
   DC.B  <STR_WEAPONS
   DC.B  >STR_WEAPONS
   STA   ready_weapon
   RTS

ready_any:
   STA   __zpabi_menu_pick__count
   LDA   __zpabi_ready_any__owned_0
   STA   __zpabi_menu_pick__owned_0
   ...
   LDA   ready_weapon
   JSR   menu_pick
   STA   ready_weapon
   RTS
```

The bytes after `ready_w`'s `JSR` take the place of 20 bytes of
`LDA #` and `STA`. `menu_pick@in` is the function's *entry*, a short
routine that the compiler puts right before `menu_pick` in the source
file that defines it. The entry copies the bytes after the `JSR` into
`menu_pick`'s parameters, moves the return address past them, and runs
into `menu_pick`. `ready_any` passes arguments that aren't constants,
so it stores them in those parameters itself and calls `menu_pick`
directly, as it would without the attribute. Any argument is
therefore allowed, and the body of `menu_pick` reads its parameters as
ordinary ones in zero page. `current` arrives in A, as it would if the
other parameters weren't in the list.

A call goes through the entry when every argument at a parameter with
the attribute is a constant after `-O` has folded it. A constant is an
integer, the address of an object or a function with static storage
(a string literal included), or such an address plus a constant
offset, as in `&table[2]` or `rec.items` for a static `rec`. A call
with any other argument at one of those parameters writes all of them
itself.

The bytes of the parameters with the attribute follow the `JSR` in the
order of the parameter list. A function may also have an
`inline_arg(text)` parameter. Its string goes after the values, so it
has to come after every parameter with `inline_arg` in the list, since
only its NUL marks where the bytes after the `JSR` end. A call with a
literal there and constants at the value parameters writes the values
and then the string. A call with an argument that isn't a constant
writes the string alone and calls the function itself, which then
reads its string from right after the `JSR`.

##### The entry's two forms

Like a function with an inline string, the entry takes a *helper
form*, which calls a runtime helper, or a *self-contained form*, which
doesn't. In the helper form the entry is a call of `inline_args`
followed by a descriptor, the number of bytes and the zero-page
address of each.

```
menu_pick@in:
   JSR   inline_args
   DC.B  $05
   DC.B  <__zpabi_menu_pick__count
   DC.B  <__zpabi_menu_pick__owned_0
   ...
menu_pick:
```

`inline_args` copies the bytes after the caller's `JSR` to the
addresses in the descriptor, moves its own return address past the
descriptor and the caller's past the bytes, and keeps A, X, and Y as
they were. The self-contained form copies the bytes itself.

```
menu_pick@in:
   STA   HARGS
   PLA
   STA   DPTR
   PLA
   STA   DPTR+1
   LDY   #$05
   LDA   (DPTR),Y
   STA   __zpabi_menu_pick__names_1
   DEY
   ...
   LDA   (DPTR),Y
   STA   __zpabi_menu_pick__count
   LDA   DPTR
   CLC
   ADC   #$05
   STA   DPTR
   LDA   DPTR+1
   ADC   #$00
   PHA
   LDA   DPTR
   PHA
   LDA   HARGS
menu_pick:
```

The two `PLA`s take the return address, which points at the `JSR`'s
last byte, so the bytes are at 1 to 5 past it in `DPTR`. The entry
pushes the address 5 past it, the last of the bytes, and the function's
`RTS` adds 1 and goes on at the instruction after them. A parameter
that arrives in A or Y waits in `HARGS` or `HARGS+1` while the entry
uses those registers, and one in X stays there. The entry of a
function with `preserves_y` keeps Y in `HARGS+1` the same way, and
no entry changes X.

With `-O`, each source file chooses one form for its entries, the one
that adds fewer bytes, counting `inline_args`'s 88 bytes once against
the helper form. `[[c6502::inline_arg(self_contained)]]` on a value
parameter makes that function's entry take the self-contained form
whatever the file chooses, for a function that runs where the helper
isn't in memory. As with an inline string, the argument changes only
how the definition is compiled, so declarations may differ in it.

##### When the entry is made

A function with external linkage gets its entry whenever a file
defines it with `-O`, since a file that calls it through the entry
can't tell whether the defining file would make one. The linker keeps
every function in the files it's given, so the entry is in the program
even when no call uses it. A `static` function gets its entry only
when its calls through the entry save more bytes than the entry takes,
and its calls otherwise store their arguments as they would without
the attribute.

The entry ends with `JMP menu_pick`, which `-O` drops when the entry
sits right before the function. It stays when another function of the
file already runs into the function, which costs the entry 3 bytes and
each call 3 cycles.

##### What the parameter and the function have to be

- **The parameter** is an integer or a pointer, of any size. A struct,
  a union, an array, a `float`, and a `double` are errors. The
  attribute can't share the parameter with `register`, `in_*`, or
  `zeropage(addr)`.
- **The function** isn't `main`, which the startup code calls with a
  `JSR` that no bytes follow. Every declaration of it has to put the
  attribute on the same parameters, and a file that calls the function
  through its entry links only with a file that defines it with the
  attribute, since only that file makes the entry. The linker reports
  a missing `f@in` with a note that says so. Under `-O` the function
  has to be able to use `zp_abi`, so taking its address, recursion,
  and the other things that keep a function from `zp_abi` are errors.
  A routine at a fixed address can't have the attribute, since the
  entry is made beside a function's definition and such a routine has
  none. A function can't have both the attribute and an `in_carry`
  parameter, since both forms of the entry change the carry before
  the function reads it.
- **Without `-O`**, calls pass every argument on the soft stack, the
  attribute changes nothing, and no entry is made.

##### Cost

At a call through the entry, each byte of a constant costs 1 byte
after the `JSR`, in place of the `LDA #` and `STA` that store it,
which take 4 bytes, or 2 when the byte before it left the same value
in A. The entry and the helper cost these.

| | Helper form | Self-contained form |
|---|---|---|
| The entry, for n bytes | 4 + n bytes | 22 + 5n bytes, and 4 more for a parameter in A and for a parameter in Y or a `preserves_y` |
| Each call through it | 120 + 40n cycles, and 6 more for each return address that steps into the next page | 38 + 10n cycles, and 6 more for a parameter in A and for a parameter in Y or a `preserves_y` |
| Once in the program | `inline_args`, 88 bytes | nothing |

The stores that the bytes replace take about 5 cycles a byte, so a
call through the entry is slower by most of the cycles above. For
`menu_pick`, whose 5 bytes take the self-contained form in a file that
defines no other entry, each call saves 15 bytes and takes about 60
more cycles, and the entry takes 51 bytes.

A parameter with the attribute always arrives in zero page. Without
the attribute, the leading parameters arrive in A, X, and Y, where a
constant takes 2 bytes a byte to load, so the bytes after the `JSR`
save 1 byte a byte there, against 3 for a parameter that would arrive
in zero page anyway. A call that passes a value from a variable then
stores it in zero page, which takes 2 bytes a byte more than loading a
register. A function whose arguments would arrive in registers saves
bytes only when its calls with constants far outnumber the others.
Ultima I's `str_nth`, which takes a table in A and X and a number in
Y, came out larger with the attribute, as did its menu picker and
file loads.

### `return_bool_in_carry`

A function declared with this attribute returns its result in the
carry flag, set for true and clear for false, instead of in A. The
function has to return `bool`; an `unsigned char` or
`char` return is an error. When a caller tests the
result with `if`, the compiler branches on the flag with `BCC` or
`BCS` instead of first turning it into a number.

```c
[[c6502::return_bool_in_carry]] bool is_digit(uint8_t c) {
    return c >= '0' && c <= '9';
}
```

Every declaration of the function has to carry the attribute, since a
caller compiled without it would read A. You can't take the
function's address, because a call through a pointer reads A.

Under `-O`, a `static` function returning `bool` gets the same
convention without the attribute when every call to it branches on
the result or returns it from another such function, and its address
isn't taken. A `bool` function with external linkage gets it whenever
it's zp_abi, since every unit can make that choice from the
declaration, and the linker checks that the units agree. Such a function returns
`unsigned char` to keep its result in A.

#### A value and a flag

Many assembly routines return a value in A and a flag in the carry,
such as a character and "end of string", or a table index and "not
found". C has one return value, so such a function returns a struct
with exactly two members. The first is the value, a `char`, `unsigned
char`, `signed char`, `int`, or `unsigned int`. The second is the
flag, a `bool`. The value comes back in A (an `int` in A and X) and
the flag in the carry, and no memory is involved.

```c
struct zchar { uint8_t code; bool end; };

[[c6502::return_bool_in_carry]] struct zchar next_zchar(void) {
    struct zchar r;
    r.code = buffer[pos++];
    r.end = r.code == 0xFF;
    return r;
}

void print_all(void) {
    for (;;) {
        struct zchar c = next_zchar();
        if (c.end)
            break;
        print_code(c.code);
    }
}
```

The function sets the carry from the flag and then loads the value,
because loading A (and X) leaves the carry alone:

```
   LDA   r+1      ; the flag
   CMP   #1       ; carry set if the flag is 1
   LDA   r        ; the value
   RTS
```

The value member can't be a pointer. A function that returns
only a pointer returns it in A and X, but the carry-flag struct's
value member is limited to integers.

### `zeropage` and `zeropage(addr)`

An object in zero page takes a 2-byte instruction to read or write
instead of a 3-byte one, and a pointer in zero page can be used
directly in an `(zp),Y` access.

```c
uint8_t num_entries [[c6502::zeropage]];            // compiler picks, in $26-$7F
[[c6502::zeropage(0xBA)]] uint8_t *z_header_addr;   // $BA and $BB
```

The bare form takes the lowest free bytes from `$26` to `$7F`. The
address form can be anywhere from `$26` to `$FF`. The bytes below
`$26` belong to the runtime (see "Limits" below), and a byte from
`$80` up is taken out of the compiler's own zero-page pool.

Zero page isn't part of the program file that gets loaded, so the
compiler writes a routine called `__zp_init` that stores each
zero-page object's initial value. The program's startup code has to
call `__zp_init` before `main`.

With `-O`, the compiler also moves the busiest scalar globals
into the zero-page bytes left below `$80`, without the attribute. The attribute
is still the way to be sure a variable gets one of them. The compiler
leaves an object with an alignment above 1
([language.md](language.md#alignas-and-alignof)) where it is, since
the linker places zero-page objects without aligning them. For the
same reason, `zeropage` with no address on such an object is an error,
and `zeropage(addr)` takes it only at an address that's a multiple of
its alignment.

A program in several source files declares a shared object in a
header and defines it in one file, as with any global:

```c
// counters.h
extern uint8_t hits [[c6502::zeropage]];

// counters.c
#include "counters.h"
uint8_t hits [[c6502::zeropage]] = 0;
```

A file that only declares `hits` doesn't give it an address, but its
code still reaches `hits` with the 2-byte zero-page instructions, and
under `-O` it reads through a pointer declared this way with `(p),Y`,
as the file that defines it does. The linker
places every file's bare `zeropage` objects for the whole program,
keeps each `zeropage(addr)` object where it was declared, and writes
one `__zp_init` that stores them all. It's an error to define the
object in two files, to declare it with different sizes or addresses,
or to declare it `extern` with no address in a program that never
defines it.

### `address(addr)`

`address` says that a name refers to something that's already at a
fixed address and that the program doesn't define. It can name a ROM
routine, or a piece of memory such as an I/O register, a Monitor
variable, or a table in ROM.

```c
[[c6502::zp_abi, c6502::address(0xFDED)]] void COUT(register uint8_t c);
extern volatile uint8_t KBD [[c6502::address(0xC000)]];
```

The compiler writes `COUT EQU $FDED` and `KBD EQU $C000` at the top of
its output and nothing else for them. A call is then just `JSR COUT`,
and a read is just `LDA KBD`.

On an object, `address` requires `extern`, and no declaration of the
object may give it an initial value, because the program doesn't own
that memory. An object below `$100` is treated like an `extern`
`zeropage(addr)` object, so its bytes are kept out of the compiler's
pool. Declare memory that the hardware changes, such as `KBD`, as
`volatile`, so that every read in the source becomes a read in the
output. An object with an alignment above 1 takes `address` only at a
multiple of its alignment.

### `preserves_x` and `preserves_y`

The compiler assumes a call changes X and Y, so a value it keeps in
X across a call has to be saved before the call and reloaded after
it. Many ROM routines leave X or Y alone, though. `preserves_x` and
`preserves_y` say so, and the compiler then keeps the value in the
register across the call.

```c
[[c6502::zp_abi, c6502::preserves_x, c6502::preserves_y, c6502::address(0xFDF0)]]
void COUT1(register uint8_t c);
```

Here is Zork's loop that prints its output buffer, from
`dump_buffer_to_screen` in `examples/zork/output.c`. It
keeps the index in X.

```c
for (uint8_t x = 0; x != BUFF_END; x++)
    COUT1(BUFF_AREA[x]);
```

Without `preserves_x`, the loop saves X before each call and reloads
it after.

```
   LDX   #$00
   BEQ   .loop@0_start
.dump_buffer_to_screen@rot@0:
   LDA   BUFF_AREA,X
   STX   __local_dump_buffer_to_screen__x
   JSR   COUT1
   LDX   __local_dump_buffer_to_screen__x
   INX
.loop@0_start:
   CPX   BUFF_END
   BNE   .dump_buffer_to_screen@rot@0
```

With it, the save and reload are gone. The loop then has the
instructions of Zork's hand-written one, which tests at the top with
`CPX BUFF_END; BEQ` and jumps back with `JMP`. The compiler moves the
test to the bottom, so each pass through the loop takes one branch.

```
   LDX   #$00
   BEQ   .loop@0_start
.dump_buffer_to_screen@rot@0:
   LDA   BUFF_AREA,X
   JSR   COUT1
   INX
.loop@0_start:
   CPX   BUFF_END
   BNE   .dump_buffer_to_screen@rot@0
```

On a routine with `address`, the compiler trusts the declaration.
Calling a routine declared `preserves_x` that changes X anyway is
undefined behavior, so declare only what the routine's code shows.
`<apple2/monitor_io.h>` declares what the ROM listings show for each
Monitor routine. A function that returns an `int`, a pointer, or any
other 2-byte value can't be `preserves_x`, because the high byte of
its result comes back in X, and one that returns a 3-byte struct or
union can't be `preserves_y` either, because the third byte comes
back in Y.

#### On a function you define

On a function written in C, the attribute is a promise that the
compiler keeps. A caller compiled with `-O` then keeps its values in
the register across the call, as it does for a ROM routine. A caller
compiled without `-O` relies on the attribute only for a routine with
`address`, but the function keeps its promise in either case.

The compiler keeps the promise in one of two ways, and takes the
first that works.

1. When no instruction in the function writes the register, the
   function needs no extra code. A call counts as a write unless the
   callee promises the register too, or the callee is defined in the
   same source file and writes the register nowhere, by the same test.
   The frame of a function on the soft stack is torn down through X
   and Y, so a function compiled without `-O` usually fails this test.
2. Otherwise the function saves the register on the hardware stack on
   entry and restores it at each return. For X alone the save is
   `TXA; PHA` (2 bytes, 5 cycles), and the restore is `PLA; TAX`
   (2 bytes, 6 cycles). When A holds an argument at the entry or the
   result at a return, the save or restore keeps A in Y meanwhile, as
   in `TAY; PLA; TAX; TYA`, which adds 2 bytes and 4 cycles. When Y is
   promised too, or holds the high byte of the result, A waits in
   `DPTR` instead, which adds 4 bytes and 6 cycles. Y alone is the
   mirror image, and both registers cost the sum of the two.

A call at the end of the function stays a `JMP` when the callee makes
the same promise and takes no argument in the register, or when the
function keeps its promise the first way, since the callee then
returns the register to the original caller unchanged. Any other call
at the end becomes a `JSR`, followed by the restore and an `RTS`.

Every unit that declares the function has to give it the same
attributes. The link fails when the unit that defines the function
and a unit that calls it disagree, because the caller relies on the
promise that its own declaration makes.

Under `-O`, a function that returns a byte sets N and Z from it at
its return, with a `TAX` when the last instruction doesn't already do
that. A function that promises X does it with `TAY` instead, and a
function that promises both X and Y does it with `ORA #$00`, which is
a byte longer. A restore that ends by loading A sets the flags
already, so the function often needs neither.

### One-byte enums

An enum's type is `int`, two bytes, which makes every variable,
parameter, and struct member of that type cost two bytes and every
operation on it two bytes' work. C23's fixed underlying type gives an
enum the size of the type after its `:`, and its constants that type
too, so `sizeof RUN` is 1 here:

```c
typedef enum : uint8_t { IDLE, RUN, STOP } state;
enum dir : int8_t { LEFT = -1, NONE, RIGHT };

struct actor { state s; enum dir d; uint8_t x; };   // 3 bytes
```

A value the type can't hold is an error.

### `section("name")`

`section` puts a function or an object with static storage in a
named section instead of the one it would go in (`.text`, `.rodata`,
`.data`, or `.bss`). A linker script given to `c6502cpp compile -T`
then decides where the section goes in memory:

```c
[[c6502::section(".text.boot")]] void reset(void);
uint8_t buffer [[c6502::section(".page")]][256];
```

Every declaration that names a section has to name the same one, and
the attribute can't go with `zeropage` or `address`. Without `-T` it
has no effect. An object keeps its alignment in a section of its own,
so `alignas(256) uint8_t buffer [[c6502::section(".page")]][256];`
starts a page wherever the script puts `.page`, and the link fails when
the script fixes its address at one that doesn't start a page.
[linker_scripts.md](linker_scripts.md) describes
sections and scripts.

## Statement attributes

Three of c6502's attributes go before a statement inside a function,
where C23 §6.8 allows an attribute list.

| Attribute | Goes before | What it does |
|---|---|---|
| `unroll` | a `for` loop | Unrolls the loop completely. |
| `keep` | a `for` loop | Keeps a loop that computes nothing, such as a delay loop. |
| `save_hardware_stack` | an expression statement, a `return`, or a declaration | Lets a recursive call save its caller's locals on the 6502's hardware stack. |

```c
[[c6502::unroll]] for (uint8_t i = 0; i < 4; i++)
    row[i] = v + i;
```

The attribute can share the loop's line, as above, or sit on the line
before it. `unroll` and `save_hardware_stack` take effect only under
`-O`, and without it the code compiles as if they weren't there. A
misplaced one is an error either way. `keep` keeps its loop in one
page in both pipelines, and keeps it from dead-loop elimination, which
runs only under `-O`.

A statement attribute anywhere else is an error whose message names
the place it goes. That covers `unroll` or `keep` before a `while`
loop, any of the three on a function or at file scope, and any of them
before a label.
C23 gives the attributes before a label to the label, so `L:
[[c6502::keep]] for (...)` is the way to mark a labeled loop. No
standard attribute applies to a statement, and the other `c6502::`
attributes don't either.

The compiler ignores a `#pragma` such as `#pragma once` or one meant
for another compiler, as C99 §6.10.6 allows.

### `unroll`

```c
uint8_t row[4];

void fill(uint8_t v) {
    [[c6502::unroll]] for (uint8_t i = 0; i < 4; i++)
        row[i] = v + i;
}
```

The loop is replaced by one copy of its body per iteration, with `i`
replaced by that iteration's value in each copy. The copies need no
compare, branch, or increment, and a constant index lets `row[i]`
use the element's address directly. The cost is code size, which
grows with the number of iterations.

The loop has to have a simple shape the compiler can count:

- The `for` declares one automatic integer variable, initialized to a
  constant.
- The condition compares that variable with a constant using `<`,
  `<=`, `>`, or `>=`.
- The step is `++`, `--`, `+= K`, or `-= K`, with `K` a positive
  constant.
- The body has no `break`, `continue`, `goto`, or label, and doesn't
  change the variable or take its address.
- The loop ends within 256 iterations.

A marked loop that doesn't fit this shape is a compile error, since
the attribute states that the loop is to be unrolled.

### `keep`

Under `-O`, dead-loop elimination deletes a loop whose only effect is
on variables that nobody reads afterwards. A delay loop is exactly
that, and its effect is the time it takes:

```c
void sound_delay1(uint8_t count) {
    do {
        [[c6502::keep]] for (uint8_t i = 0xB4; --i;) {
        }
    } while (--count);
}
```

`keep` makes dead-loop elimination leave the loop alone, and so do the
two passes that move loads and stores out of loops. The two passes
that change where a loop counting down steps its counter and how it
tests the counter's end leave the loop alone too, along with every
loop nested in it, so that a delay loop keeps its timing. They don't
recognize a `keep` loop that a `goto` enters in the middle. The other
optimizations still apply to it, so the loop may compile to fewer
instructions than a straightforward translation.

On the 6502 a taken branch costs one more cycle when its target is in
another 256-byte page than the instruction after the branch, so a loop
that crosses a page takes one more cycle each time round than the same
loop inside one. A `keep` loop therefore lies in one page, in both
pipelines: every byte from its first instruction through its last,
and the address after its last, share the high byte of their address.
No branch from one part of the loop to another then crosses a page, and
the loop takes the same time wherever the program puts it.

The compiler marks the loop's bytes in the object, and the linker puts
zero bytes in front of its function when the loop would otherwise
cross a page, the fewest that move it into one (a delay loop of `DEY`
and `BNE` takes at most 3). The function's own code isn't changed, and
the bytes are never run. [linker_scripts.md](linker_scripts.md#loops-kept-in-one-page)
says where the linker can pad. A loop inside another `keep` loop lies
in one page too, as does the outer one. The link fails, with a message
that names the loop by its place among the function's `keep` loops,
when:

- the loop takes 256 bytes or more;
- its function is the first item of an output section or the first
  after an assignment in a linker script, where the script fixes the
  address, and the loop crosses a page there;
- two `keep` loops of one function, or of functions that fall into one
  another, can't each lie in a page at once;
- the padding runs the section past the end of its region, or past an
  address a later `. = ...` in the section gives.

Some of a loop's time still depends on things the rule doesn't cover.
A branch that leaves the loop can cross a page on its way out, which
costs one cycle once. An indexed read such as `LDA table,X` costs one
more cycle when the index carries it into the next page, which depends
on the data. The instructions the compiler chooses for the loop can
change from one version of the compiler to the next, so a delay that
has to be exact in cycles still belongs in assembly. Hand-written
assembly is outside the rule, since the linker knows nothing of its
loops.

### `save_hardware_stack`

This attribute is for recursive functions. Use it only after reading
the cautions below.

#### What it does

A function that calls itself, directly or through other functions,
normally keeps its locals in zero-page bytes that it shares with
other functions on the same terms as everyone else: it saves the
ones it uses when it starts and restores them when it returns. It
does that on every call, including the calls that don't recurse,
and it saves them in a soft-stack frame.

The attribute marks calls that recurse. When every call that can
recurse is marked, the function instead gets zero-page bytes of its
own, as a non-recursive function does. Around each marked call, the
caller pushes each local that's still used after the call onto the
hardware stack, and pulls them back after the call:

```c
void print_zstring(void) {
    ...
            uint8_t locked = LOCKED_ALPHABET;
            uint8_t state = ZDECOMPRESS_STATE;
            load_packed_address();
            [[c6502::save_hardware_stack]] print_zstring();
            ZDECOMPRESS_STATE = state;
            LOCKED_ALPHABET = locked;
    ...
}
```

compiles to

```
   LDA   LOCKED_ALPHABET
   PHA
   LDA   ZDECOMPRESS_STATE
   PHA
   JSR   load_packed_address
   JSR   print_zstring
   PLA
   STA   ZDECOMPRESS_STATE
   PLA
   STA   LOCKED_ALPHABET
```

and the function no longer saves anything when it starts or ends. In
Zork's `print_zstring` (examples/zork/zstring.c) this made
the function 180 bytes smaller, measured in the example it came from,
and faster on every call.

#### Where it goes

The attribute goes inside a function, just before one of these:

- an expression statement, such as `f(x);` or `y = f(x) + 1;`,
- a `return` statement, such as `return a + f(x);`,
- a declaration in a block, such as `int r = f(x);`.

On a declaration it goes at the front, where a declaration's leading
attributes go: `[[c6502::save_hardware_stack]] int r = f(x);`. C23
says those apply to the names the declaration declares, but c6502
reads this one as applying to the calls in the declaration's
initializers. After a declaration's name, on a function declaration,
on a typedef, at file scope, and in the first clause of a `for`, it's
an error.

It marks every call in that statement or declaration, and each of
them has to be a direct call that can recurse, that is, a call to a
function that can call the caller back. A call to any other function,
a call through a function pointer, or a statement with no call at
all is an error. Before an `if`, a loop, or a block, the attribute is
also an error, because it would cover the calls in the statements
nested inside.

The attribute takes effect only when every call that can recurse is
marked. If a function `f` calls `g` and `g` calls `f`, both calls
need it. If one is unmarked, the functions compile as they would
without the attribute. The attribute also has no effect on a function
that couldn't get its own zero-page bytes anyway, such as one that
calls through a function pointer.

Parameters, and locals whose address is taken, stay on the soft
stack, where each call has its own copy. They aren't pushed.

The calls have to be in one source file. The linker accepts
such a cycle, which the link metadata marks call by call, and reports
any other recursion as an error. examples/zork links
`print_zstring` this way.

#### Cautions

**The compiler can't check that the hardware stack is big enough.**
How deep your recursion goes isn't fixed at compile time, so the
attribute is your promise that it's shallow enough. That's why it isn't on by
default.

The 6502's hardware stack is a single 256-byte page, `$0100`-`$01FF`.
Every call in progress already keeps a 2-byte return address there.
With the attribute, every call in progress also keeps the bytes it
pushed until the call returns. A recursive call that saves 7 bytes
uses 9 bytes of hardware stack per level, so 20 levels take 180
bytes. The rest of the program uses the stack too:

- the return addresses of the calls that led to the recursion,
- the runtime helpers and the soft-stack epilogue, which push a few
  bytes for a moment,
- an interrupt handler, which can run at any point and pushes at
  least 3 bytes, plus whatever it pushes itself,
- ROM routines you call, such as the Monitor's, which may use the
  stack too.

**Running out of hardware stack fails silently.** The stack pointer
wraps around within page 1, and the next push overwrites the oldest
bytes on the stack, usually the return addresses of the outermost
calls. Nothing reports it. The program returns to the wrong place,
often much later, and the crash points nowhere near its cause.

**You may push more than you expect.** Every local that's still
needed after the call is pushed, along with any value the compiler
keeps in a temporary across the call, and a `long` local takes 4
bytes. To see the exact number, compile with `-S -O`
and count the `PHA`s before the marked `JSR`.

Use the attribute when you know the recursion is shallow.

Without the attribute, recursion keeps everything but return addresses
on the soft stack, which can grow much larger than 256 bytes. That's
slower, but it doesn't depend on how deep the recursion goes. [The
calling conventions guide](calling_conventions.md#limits) covers the
limits of both stacks.

## Calling a ROM routine

A ROM routine was written long before your program, so the compiler
has to be told three things about it.

1. **Where it is.** That's `address(addr)`.
2. **How it takes its arguments and returns its result.** The
   Monitor routines in this document take their argument in A, and
   return their result in A. Some routines use X as well, or report
   their result in the carry flag. That's `zp_abi` with `register`
   parameters, and `return_bool_in_carry` for a carry result.
3. **What else it changes.** The compiler assumes a call changes A, X,
   Y, and every flag, so nothing needs to be declared about those,
   though declaring `preserves_x` or `preserves_y` lets the compiler
   keep a value in that register across the call. The zero-page
   bytes the ROM uses do need declaring, as "Sharing zero page with
   the Monitor" below explains.

### Example: `COUT`

`COUT` prints the character in A. In the Apple IIe ROM, `COUT` is a
jump through the output hook `CSW` at `$36`, which normally points at
`COUT1`. Here is `COUT1`.

```
COUT1   CMP #$A0        ; below $A0?
        BCC COUTZ
        AND INVFLG      ; apply the inverse / flash mask
COUTZ   STY YSAV1
        PHA
        JSR VIDWAIT     ; put it on the screen
        PLA
        LDY YSAV1
        RTS
```

The character arrives in A, and nothing comes back, which gives
this declaration.

```c
[[c6502::zp_abi, c6502::address(0xFDED)]] void COUT(register uint8_t c);
```

`register` puts `c` in A, `zp_abi` makes the compiler honor
`register`, and `address` says where `COUT` is.

### A small program

`<apple2/monitor_io.h>` declares `COUT` the same way, along with `HOME`,
`RDKEY`, `COUT1`, and `WAIT`, and the Monitor's zero page.

```c
#include <apple2/monitor_io.h>

void print(const char *s) {
    while (*s)
        COUT(*s++ | 0x80);      // the Apple II screen wants the high bit set
}

int main(void) {
    HOME();                     // clear the screen
    print("PRESS A KEY");
    uint8_t key = RDKEY();      // wait for a key; it comes back in A
    COUT(key);
    return 0;
}
```

With `-O`, the output starts with an `EQU` line for each
name the header declares, and `main` compiles to the following.

```
main:
   SUBROUTINE

   JSR   HOME
   LDX   #>str@0
   LDA   #<str@0
   JSR   print
   JSR   RDKEY
   JSR   COUT
   LDX   #$00
   TXA
   RTS
```

`RDKEY` leaves the key in A and `COUT` reads it from A, so the
compiler passes it along without storing it anywhere. The calls work
the same way without `-O`, although the code around them is
longer.

`HOME` and `RDKEY` take no arguments, but they still get `zp_abi`.
Without it, the compiler assumes they follow its soft-stack
convention. A soft-stack function may use the compiler's zero-page
scratch bytes, so any function that calls one can't use `zp_abi`
itself, and it gets a full soft-stack prologue and epilogue instead
of a bare `RTS`.

### Status in the carry flag

Some ROM and DOS routines report success or failure in the carry
flag. For such a routine, add `return_bool_in_carry` and declare the
result `bool`. A routine that also returns a value in A, such as a
byte read from disk, returns a struct of the value and the `bool`
(see "A value and a flag" above).

```c
// A routine at $6000 that sets the carry flag when it fails.
[[c6502::zp_abi, c6502::return_bool_in_carry, c6502::address(0x6000)]]
bool disk_read(register uint8_t track, register uint8_t sector);
void report_error(void);

void load_catalog(void) {
    if (disk_read(17, 0))
        report_error();
}
```

### Memory locations

Hardware registers and Monitor variables are `extern` objects with an
address.

```c
extern volatile uint8_t KBD     [[c6502::address(0xC000)]];  // last key, high bit = new
extern volatile uint8_t KBDSTRB [[c6502::address(0xC010)]];  // any access clears the strobe
extern uint16_t CSW             [[c6502::address(0x36)]];    // output hook

uint8_t wait_key(void) {
    while (!(KBD & 0x80))       // wait for a key
        ;
    uint8_t k = KBD;
    KBDSTRB;                    // any access clears the strobe
    return k & 0x7F;
}
```

Because `KBD` is `volatile`, the loop reads it on every pass, and
`KBDSTRB;` reads `KBDSTRB` even though the value isn't used. With
`-O`, `wait_key` compiles to the following.

```
wait_key:
   SUBROUTINE

.loop@0_continue:
   LDA   KBD
   BPL   .loop@0_continue
   LDA   KBD
   STA   __local_wait_key__0
   LDA   KBDSTRB
   LDA   __local_wait_key__0
   AND   #$7F
   RTS
```

Without `volatile`, the compiler could read `KBD` once and reuse the
value, and the loop would keep testing that one value after a key
arrives.

### Sharing zero page with the Monitor

c6502's runtime keeps four things of its own in zero page. `SSP` and
`FP` are the soft stack and frame pointers, `HARGS` is where the
runtime's helpers for multiplication, division, shifts, and floating
point take their arguments, and `DPTR` is a pointer the compiler
uses to reach memory through a pointer variable. Normally they sit
at `$00` to `$25`.

The Monitor uses some of those same bytes. It keeps its text window
in `$20` to `$23` and the cursor position, `CH` and `CV`, in `$24`
and `$25`. Every time compiled code wrote `DPTR`, the cursor would
move. In the `print` function above, each pass through the loop
stores the string pointer into `DPTR`, so the next character would
appear somewhere else.

To prevent that, the program declares the bytes the Monitor owns,
and the compiler moves its own block out of their way.
`<apple2/monitor_io.h>` declares, as `extern` objects with `address`,
every zero-page byte that the Monitor routines a program calls use.
Those are the text, keyboard, line-input, lo-res graphics, and delay
routines, and the interrupt entry. A source file that calls the
Monitor includes it. For the program above, the runtime's
block moves to `$00`-`$06`, clear of the cursor.

```
HARGS	EQU	$00
SSP	EQU	$01
FP	EQU	$03
DPTR	EQU	$05
CH	EQU	$24
CV	EQU	$25
```

`HARGS` is one byte here because the program calls no helper. When
the block moves, the compiler sizes `HARGS` to what the program
uses, so a program with a 32-bit division gets 22 bytes. Zero-page
globals without an address go in the bytes left over.

The header names the Monitor variables a program is likely to use:
the window (`WNDLFT`, `WNDWDTH`, `WNDTOP`, `WNDBTM`), the cursor
(`CH`, `CV`), `BAS`, `GBAS`, `COLOR`, `INVFLG`, `PROMPT`, and the
I/O hooks `CSW` and `KSW`. For instance, `CH = 0;` moves the cursor
to the left edge of the window. The other bytes are covered by
arrays named `__monitor_*`.

The Monitor's interactive part, which is its command loop and
memory tools, the disassembler, register display and `BRK`
handling, cassette I/O, and the power-up slot scan, uses more zero
page: `$00`-`$01`, `$2F`, `$31`, `$34`, `$3A`-`$44`, `$46`-`$47`, and
`$49`. A program that calls those routines, or stops at a `BRK` and
then continues, also includes `<apple2/interactive_monitor.h>`, which
reserves those bytes as well. A program that only calls the routines
in `<apple2/monitor_io.h>` never reaches that code, so those bytes are
free for its own use.

The disassembler has no zero-page bytes to itself. It shares `$2C`
to `$2E` with the lo-res graphics routines and `$2F` with the
cassette routines.

The same approach works for other system software. A header for DOS
or Applesoft would declare the zero-page bytes that software uses,
and a program that includes it keeps them free. The bytes are free
for the whole program or for none of it, because the Monitor writes
`CH` no matter which source file called `COUT`. So every source file
in a program that calls the Monitor should include the header.

A header also lets every source file declare the routines the same
way, and the compiler checks that all declarations of a name agree.
When several source files are compiled separately and linked,
each routine's name is bound once, and the link fails if two
files give a name different addresses.

## What the compiler rejects

Each of these stops the compile with a message that names the
declaration and the reason. `c6502cpp compile` prints it on one line, as
`<file>: error: <message>`, and exits with status 1.

```
$ cpp/build/bin/c6502cpp compile rom.c -S
rom.c: error: function 'f' has `preserves_x` but returns an int, whose high byte comes back in X
```

| Mistake | Why it's an error |
|---|---|
| A function with `address` that also has a body | The code is already at that address. |
| An object with `address` that isn't `extern`, or has an initial value | The program doesn't own that memory, so it can't define it. |
| Two different addresses for the same name | The compiler can't tell which one is right. |
| Two `address` objects that overlap | The optimizer assumes different names are different memory. |
| Reserved zero-page bytes that leave no room below `$80` for the runtime's block | The runtime needs `HARGS` and three 2-byte pointers in zero page, and the compiler's own pools use `$80`-`$FF`. |
| A `register` parameter on a function with `address` but no `zp_abi` | Without `zp_abi`, arguments go on the soft stack, which the ROM routine doesn't read. |
| A `zp_abi` routine with `address` and a parameter that has neither `register`, `in_*`, nor `zeropage(addr)`, when another parameter has one of them or the parameters don't all fit in A and X | That parameter would go in a zero-page byte the compiler picks per program, and that address isn't in the routine's code. |
| A `zeropage(addr)` parameter on a function that can't use `zp_abi` with `-O`, such as a recursive one | Only `zp_abi` passes arguments in zero page. |
| Declarations of a function that give a parameter different addresses, or `zeropage(addr)` on only some of them | A caller would store the argument where the function doesn't read it. The linker checks this across source files too. |
| `zeropage(addr)` on a `register` parameter, without an address, or past `$FF` | The parameter arrives either in a register or in zero page, at one address. |
| Two parameters that name the same register | A register holds one value. |
| A pair on a 1-byte parameter, or one register on a 2-byte one | Each byte needs its own register. |
| `in_*` on a struct, a union, or an array | Only an integer or a pointer is passed in registers. |
| `in_carry` on a parameter that isn't a `bool` | The carry flag holds one bit. |
| `in_carry` on two parameters of one function | There's one carry flag. |
| `in_carry` on some declarations of a function but not all, or on different parameters, in one unit or across units | A caller that sees a declaration without it puts the argument in a register or in zero page. |
| `in_carry` on a function that can't use `zp_abi` with `-O`, such as a recursive one or one whose address is taken | Only `zp_abi` passes an argument in a flag. |
| A pointer declared `register` without `in_*` | A `register` parameter by position takes A, then X, for numbers; name the registers for a pointer. |
| A `zp_abi` routine with `address` that returns more than 2 bytes | Those come back in `HARGS`, where the routine doesn't put them. A pointer comes back in A and X, as a 2-byte integer does. |
| A `zp_abi` routine with `address` that returns a struct or union of more than 3 bytes | It would come back through a hidden pointer to the caller's storage, which the routine doesn't read. |
| Taking the address of a `zp_abi` routine with `address` | A call through a pointer passes its arguments on the soft stack. |
| `preserves_x` on a function that returns an `int`, an `unsigned int`, a pointer, or a 2-byte `_BitInt` | The high byte of the result comes back in X. |
| `preserves_x` or `preserves_y` on a function you define that has an `inline_arg(text)` parameter and changes the register, under `-O` | The save would go on the hardware stack above the return address that the function finds its string through. |
| `preserves_x` or `preserves_y` on the declarations of a function in some source files but not others | A caller relies on the promise its own declaration makes. The linker reports it. |
| `return_bool_in_carry` on some declarations of a function but not all | A caller compiled without it would read A instead of the carry flag. |
| `return_bool_in_carry` on a function returning a struct that isn't one value of 1 or 2 bytes followed by one `bool` | Only that shape fits in A, X, and the carry flag. |
| `preserves_x` on a routine that returns a struct whose value is an `int` or `unsigned int` | The high byte of the value comes back in X. |
| `preserves_x` on a routine that returns a struct or union of 2 or 3 bytes | Its second byte comes back in X. |
| `preserves_y` on a routine that returns a struct or union of 3 bytes | Its third byte comes back in Y. |
| `inline_arg` with an argument other than `text` and `self_contained` | `text` places a string literal after the `JSR`, and `self_contained` requires the self-contained form. |
| `inline_string` | The attribute is spelled `inline_arg(text)`. |
| `inline_arg(text)` on a `register` parameter, beside `in_*` or `zeropage(addr)`, on a function, or on an object | It names a parameter whose argument follows the `JSR`, which is neither a register nor a byte in zero page. |
| `inline_arg(text)` on two parameters of one function | One string can follow a `JSR`. |
| `inline_arg(text)` on a parameter that isn't a pointer to `const char`, `const signed char`, or `const unsigned char` | The argument is a string literal, whose bytes sit in the code. |
| `inline_arg(text)` on `main` | The startup code calls `main` with no string after the `JSR`. |
| `inline_arg(text)` on some declarations of a function but not all, or on different parameters, in one unit or across units | A caller that sees one declaration places the string after its `JSR`, and a caller that sees the other passes a pointer. |
| An argument at an `inline_arg(text)` parameter that isn't a string literal or the caller's own inline string | The bytes after the `JSR` have to be known when the call is compiled. |
| A string literal there with a NUL before its end | The function returns to the byte after the first NUL, so the rest would run as code. |
| Taking the address of a function with an `inline_arg(text)` parameter | A call through a pointer passes a pointer. |
| A function that passes its inline string on other than as its last action, or that changes the parameter or takes its address while passing it on | The function it passes the string to reads the bytes after the original `JSR` and returns past them to the original caller. |
| A call that passes the caller's inline string on and can't become a `JMP` under `-O`, such as one whose result is converted before it's returned | Only a jump leaves the original return address on top of the hardware stack. |
| A function with `inline_arg(text, self_contained)` on some declaration whose body assigns to the parameter, changes it with a compound assignment, decrements it, takes its address, or passes it on to another function's inline-string parameter, or reaches a `return` or the end of the body on a path where the last thing that happened to the parameter wasn't a test that found `*text` zero, in either pipeline | The self-contained form pushes the parameter as the return address, so it has to point at the string's NUL at every return. The message names the rule broken, or the return the proof fails at by its place among the `return` statements, counted from the top of the body, or the end of the body. |
| A function with an `inline_arg(text)` parameter that can't use `zp_abi` with `-O`, such as a recursive one, and a routine with `address` and an `inline_arg(text)` parameter but no `zp_abi` | Only `zp_abi` passes no argument on the soft stack for the string. |
| A function compiled without `-O` that passes its inline string on to a routine with `address` | Without `-O` the function takes its string as a pointer, and has no `JSR` with a string after it. |
| `inline_arg` with no `text` on a parameter that isn't an integer or a pointer | The bytes after the `JSR` are a constant's, which only an integer or an address has. |
| `inline_arg` with no `text` on a parameter after an `inline_arg(text)` parameter | The string goes last after the `JSR`, since only its NUL marks where the bytes end. |
| `inline_arg` with no `text` on `main` | The startup code calls `main` with a `JSR` that no bytes follow. |
| `inline_arg` with no `text` on a routine with `address` | The entry that copies the bytes is made beside a function's definition, and the routine has none. |
| `inline_arg` with no `text` on a function with an `in_carry` parameter | The entry that copies the bytes after the `JSR` changes the carry before the function reads it. |
| `inline_arg` with no `text` on some declarations of a function but not all, or on different parameters | A caller that sees one declaration calls the entry, and the function that the other declares has none or reads other bytes. |
| Taking the address of a function with an `inline_arg` parameter, or any other use that keeps it from `zp_abi` with `-O` | The parameters are in zero page, where only `zp_abi` passes them. |
| `unroll` or `keep` before anything but a `for` loop, or both on one loop | They describe a `for` loop, and an unrolled loop leaves no loop to keep. |
| A `keep` loop of 256 bytes or more, one that crosses a page where a linker script fixes its function's address, two `keep` loops that can't each lie in a page at once, or padding that runs a section past its region (link errors) | A `keep` loop has to lie in one page, so that no branch in it takes the extra cycle of crossing one. |
| `save_hardware_stack` before an `if`, a loop, or a block | It would cover the calls in the statements nested inside. |
| `save_hardware_stack` on a statement or declaration without a call, or on a call that can't recurse | There's nothing for it to save around. |
| A statement attribute on a declaration other than one in a block, or before a label | It applies to a statement, and C23 gives the attributes before a label to the label. |

## Limits

**The 80-column firmware.** On an Apple IIe, `HOME`, `CLREOL`,
scrolling, and keyboard input continue into the 80-column firmware
at `$C100`. The Monitor headers cover the bytes the Monitor ROM
listing shows, and any zero page that firmware uses isn't covered.

**Linking.** The linker chooses where the runtime's zero-page block
goes for the whole program, around every file's zero-page objects, so
a file that includes `<apple2/monitor_io.h>` links with one that
doesn't.

**Registers.** The loop-counter optimizations, the register
allocator (so a `register` local can stay in Y across a call to
`COUT1`), and the redundant-load pass (an `LDX #k` repeated after the
call) keep a value in X or Y across a call declared `preserves_x` or
`preserves_y`. Other optimizations still treat the call as changing
the register, which is correct but may leave a reload in.

**Arguments.** A ROM routine can take at most 3 bytes of arguments,
in A, X, and Y. A routine that takes an argument in a zero-page
location needs the argument stored into an `address` object before
the call.
