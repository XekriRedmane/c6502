# Builtins

A builtin is a name the compiler implements itself. A call of a
builtin looks like a function call, but there's no function behind
it. The compiler types the call by the builtin's own rules and
writes the code for it in place. The names begin with two
underscores, which C99 §7.1.3 reserves for the implementation, so a
program's own names can't collide with them. A program can't declare
one of them, and can't use one as a value, such as by taking its
address.

Five of the builtins this document describes work with packed BCD in
the 6502's decimal mode, the sixth makes a function into a place
that the program restarts at, from any depth of calls, and the last
four are the 6502's instructions for masking interrupts and for
saving and restoring the status register. The functions
of C23's `<stdbit.h>` are builtins too, named `__c6502_stdc_...`, and
[stdbit.md](stdbit.md) describes them. So are C23's `unreachable()`,
named `__c6502_unreachable`, and the three functions of
`<stdckdint.h>`, named `__c6502_ckd_...`, which
[language.md](language.md) describes.

| Builtin | Computes |
|---|---|
| `__c6502_bcd_add(a, b)` | `a + b` in packed BCD |
| `__c6502_bcd_sub(a, b)` | `a - b` in packed BCD |
| `__c6502_bcd_ckd_add(r, a, b)` | `a + b` in packed BCD, stored at `r`, and whether it carried |
| `__c6502_bcd_ckd_sub(r, a, b)` | `a - b` in packed BCD, stored at `r`, and whether it borrowed |
| `__c6502_bin_to_bcd(x)` | the 16-bit `x` as five packed BCD digits |
| `__c6502_reset_stack()` | nothing, and empties both stacks at its function's entry |
| `__c6502_sei()`, `__c6502_cli()` | nothing, and masks (`SEI`) or unmasks (`CLI`) interrupts |
| `__c6502_php()`, `__c6502_plp()` | nothing, and pushes (`PHP`) or pulls (`PLP`) the status register |

The first four are described up to "Limits", the fifth under
"Converting a number to packed BCD", the sixth under "Restarting
at a function", and the last four under "Interrupts and the status
register".

## Packed BCD

*Packed BCD* (binary-coded decimal) holds two decimal digits in each
byte, one in each nibble, with the higher digit in the high nibble.
The byte `0x47` holds 47. A value of several bytes keeps its low byte
first, like every c6502 integer, so the two bytes of the
`uint16_t` 0x0250 hold the digits 0250, and the number is 250. A
`uint32_t` holds eight digits.

The 6502 adds and subtracts such numbers directly. With its decimal
flag set (`SED`), `ADC` and `SBC` treat each byte as two decimal
digits and carry or borrow at 100. Games keep their scores this way,
since drawing a decimal digit is then a matter of shifting out a
nibble, where a binary score has to be divided by ten for each digit.

## Types

Each operand has one of the unsigned integer types `unsigned char`,
`unsigned short`, `unsigned int`, `unsigned long`, and
`unsigned long long` (so `uint8_t` through `uint64_t`). An integer
constant expression whose value isn't negative may have any integer
type, which lets a plain `0x75`, whose type is `int`, be an operand.

The result has the operand type of higher rank, which is what the
usual arithmetic conversions give without the integer promotions. Two
`uint8_t` operands give a `uint8_t`, and a `uint8_t` and a `uint16_t`
give a `uint16_t`, with the `uint8_t` zero-extended. A constant of
signed type takes the other operand's type, and has to fit in it. Two
such constants give the first of `unsigned int`, `unsigned long`, and
`unsigned long long` that holds both.

| Operands | Result type |
|---|---|
| `uint8_t`, `uint8_t` | `uint8_t` |
| `uint8_t`, `uint16_t` | `uint16_t` |
| `uint32_t`, `0x0250` | `uint32_t` |
| `uint8_t`, `0x75` | `uint8_t` |
| `uint8_t`, `0x75u` | `unsigned int`, since `0x75u` has that type |
| `0x99`, `1` | `unsigned int` |

The integer promotions are left out so that a byte of BCD stays a
byte. Under the usual rules a `uint8_t` operand would become a 16-bit
`int`, and the carry out of the byte would land in a second byte of
the result instead of being dropped.

The compiler rejects an operand of signed type (unless it's a
nonnegative constant), a floating operand, a pointer or array, a
structure or union, a `bool`, and a plain `char`. A `bool` can't
hold a BCD result. Plain `char` holds characters, and C99 §6.2.5
lists it among neither the signed nor the unsigned integer types, so
a byte of BCD is an `unsigned char`.

## What they compute

`__c6502_bcd_add(a, b)` is `a + b`, and `__c6502_bcd_sub(a, b)` is
`a - b`, each computed a byte at a time from the low byte up, as the
6502's `CLC` (or `SEC`) and a chain of `ADC` (or `SBC`) compute it. The
carry or borrow out of the top byte is dropped. For operands whose
digits are all 0-9, the result is the sum or difference modulo
100<sup>n</sup>, where n is the number of bytes in the result type.

| Call | Result |
|---|---|
| `__c6502_bcd_add((uint8_t)0x38, (uint8_t)0x45)` | `0x83` |
| `__c6502_bcd_add((uint8_t)0x99, (uint8_t)0x01)` | `0x00`, since 99 + 1 wraps at 100 |
| `__c6502_bcd_sub((uint8_t)0x00, (uint8_t)0x01)` | `0x99`, since 0 - 1 borrows |
| `__c6502_bcd_add((uint16_t)0x0999, 1)` | `0x1000` |
| `__c6502_bcd_sub((uint32_t)0, 1)` | `0x99999999` |

### Digits that aren't decimal

An operand with a nibble above 9 isn't valid BCD, and for such an
operand the result is whatever the NMOS 6502's decimal mode produces.
`__c6502_bcd_add((uint8_t)0x0F, (uint8_t)0x0F)` is `0x14`, for
example. The compiler folds constants, and the simulator and the TAC
interpreter compute, with the same model of the CPU, copied from
py65's `opADC` and `opSBC` (`adc_byte` and `sbc_byte` in
cpp/src/builtin_functions.h). cpp/tests/test_bcd_builtins.cpp checks the C++
model against the simulator's CPU, and the CPU against py65's results
frozen in cpp/tests/frozen/cpu/decimal.txt, for every pair of bytes and
both carries. For the accumulator and
the carry, py65 gives what the NMOS algorithm in Appendix A of
6502.org's "Decimal Mode" tutorial gives. That comes from comparing
the two algorithms, and it hasn't been checked on an NMOS 6502. The
same tutorial gives a different `SBC` for the 65C02, so on a 65C02 a
result for invalid digits may differ from the one the compiler
folds, which hasn't been tried either.

## The carry and the borrow

A program written for the 6502 often tests the carry that a decimal
chain leaves. A food counter that borrows takes a whole unit of food
away, and a move counter whose low byte carries adds one to the bytes
above it. `__c6502_bcd_ckd_add(r, a, b)` stores `a + b` at `*r` and
returns `true` when the addition carries out of the top byte, and
`__c6502_bcd_ckd_sub(r, a, b)` stores `a - b` at `*r` and returns
`true` when the subtraction borrows, which leaves the 6502's carry
clear. The result has type `bool`.

```c
void tick(uint8_t food_cost) {
    if (__c6502_bcd_ckd_sub(&player.food_frac, player.food_frac, food_cost)
        && player.food != 0)
        player.food--;
}
```

The form is that of C23's `ckd_add` and `ckd_sub` (§7.20), which
store the result through their first argument and return whether it
overflowed. That keeps the sum in the type of the object it's stored
in, and leaves the return value free for the carry. A result one byte
wider than the operands, with the carry in its top byte, would have
to be tested and then truncated in two more steps, and it would make
the carry a byte of memory where the 6502 has it in a flag.

`r` points to the type of the operation, one of the unsigned types
an operand may have, and the object it points to can't be `const`.
Each operand is converted to that type, and an operand of a wider
type is an error, unless it's a constant whose value fits.

The chain leaves the carry in C, and the result reads it there. With
`-O`, a test of the result branches on the flag right after the
chain's `CLD`. When `r` is the address of a static object, or of a
member of one at a constant offset, and the same object or member is
an operand, the chain writes the result over it. With
`player.food_frac` at `player+119`, `tick` above starts this way.

```
tick:
   STA   __local_tick__food_cost
   SED
   SEC
   LDA   player+119
   SBC   __local_tick__food_cost
   STA   player+119
   CLD
   BCS   .if_end@2
```

A result that isn't tested at once is the flag shifted into a byte,
`LDA #0; ROL A`, and for a subtraction then `EOR #1`.

## Constants

When both operands are constants, the compiler computes the result
itself, in both pipelines, and no decimal-mode code is written. The
optimizer also folds a call whose operands become constants after
propagation. A call with constant operands is an integer constant
expression, so it can initialize a static object, label a `case`, or
size an array.

```c
static uint16_t bonus = __c6502_bcd_add(0x0999, 1);   /* 0x1000 */
```

A checked form with constant operands stores the folded result and
is the folded carry or borrow. It stores through its first argument,
so it isn't a constant expression.

## The code they compile to

Each call becomes one chain of decimal-mode arithmetic.

```
    SED
    CLC                 ; SEC for __c6502_bcd_sub
    LDA a               ; byte 0
    ADC b               ; SBC for __c6502_bcd_sub
    STA result
    LDA a+1             ; byte 1, and so on up
    ADC b+1
    STA result+1
    CLD
```

That's 3 bytes plus 6 per byte of the result when the operands are in
zero page. Each operand is read where it lives, as a zero-page or
absolute byte, an immediate (`ADC #$00` for the high bytes of a
zero-extended operand), or a soft-stack slot, whose access begins
with `LDY #off`. An array element at a variable index is copied into
a temporary byte first, and so is a value the optimizer would
otherwise keep in a register. With `-O`, a one-byte chain reads its
left operand from such an element, and writes its result into one,
through the index register, so that `cnt[i] = __c6502_bcd_add(cnt[i],
1)` is `SED; CLC; LDA cnt,X; ADC #$01; STA cnt,X; CLD`. Under `-O`, an
assignment of the result to an operand's own bytes, as in `score =
__c6502_bcd_add(score, points)`, also writes them in place, for a
global, a static object's member, or an element at a constant index,
and the bytes of the result that nothing reads are left out of the
chain, from the top down.

## The decimal flag

The decimal flag is set only across the `ADC` or `SBC` chain. The
`SED` comes right before the `CLC` or `SEC`, and the `CLD` right after
the last `STA`. No other instruction runs between them. That leaves
out an address computation, which would use `ADC`, a call, and any
instruction the compiler adds for its own purposes, such as a spill.

The compiler arranges this by keeping the whole chain as one
instruction (`DecimalArith`) through every pass that works on
instructions, so none of those passes can put code inside the chain
or move part of it out. The chain is spelled out as single
instructions only on the way to the assembler's text. With
`C6502_CHECK_IR=1`, a check after that step fails the compile when a
`SED` isn't followed by exactly that shape and a `CLD`, or when a
`CLD` appears anywhere else.

Everywhere outside these chains, compiled code computes correctly
only with the decimal flag clear. The Apple II Monitor's reset
routine clears it.

### Interrupts

An NMOS 6502 doesn't clear the decimal flag when it takes an
interrupt. An interrupt that arrives during a chain runs its handler
with the flag set, and every `ADC` and `SBC` in the handler then
computes in decimal, which breaks ordinary arithmetic and address
computations. A program with interrupt handlers that do arithmetic
must clear the flag at the start of each handler, with `CLD` as its
first instruction (the `RTI` at the end restores the flag), or else
mask interrupts around each call of a builtin. In a handler that
calls compiled code, the `CLD` goes before the call, since the
compiled code computes in binary only with the flag clear. The 65C02
clears the flag itself when it takes an interrupt.

## Example: a score

Lode Runner keeps its score in four bytes of zero page, eight BCD
digits, and adds the points for each piece of gold or each guard as a
BCD constant. `examples/lode_runner/screen.c` does it this way.

```c
#include <stdint.h>

/* Eight BCD digits, the tens and units in SCORE[0]. */
extern uint8_t SCORE [[c6502::zeropage(0x8E)]][4];

/* Adds a BCD number of points, 0x0250 for 250, to SCORE. */
void add_to_score(uint16_t bcd_points) {
    uint32_t *score = (uint32_t *)SCORE;
    *score = __c6502_bcd_add(*score, bcd_points);
}
```

`SCORE` stays an array of bytes, because the code that draws the
score reads it a byte, two digits, at a time. The pointer gives the
addition all four bytes as one `uint32_t`. With `-O`, `bcd_points`
arrives in A and X, and `add_to_score` stores it in two bytes of its
own, since the chain reads no operand from a register. The rest is the
chain.

```
add_to_score:
    STA __local_add_to_score__bcd_points_0
    STX __local_add_to_score__bcd_points_1
    SED
    CLC
    LDA SCORE
    ADC __local_add_to_score__bcd_points_0
    STA SCORE
    LDA SCORE+1
    ADC __local_add_to_score__bcd_points_1
    STA SCORE+1
    LDA SCORE+2
    ADC #$00
    STA SCORE+2
    LDA SCORE+3
    ADC #$00
    STA SCORE+3
    CLD
    RTS
```

The score wraps from 99999999 to 0. To stop it at the top, a program
can add with `__c6502_bcd_ckd_add`, which returns `true` when the sum
wrapped, and then set the score to 0x99999999.

## What the compiler rejects

| Mistake | Why it's an error |
|---|---|
| A call with other than two arguments, or three for a checked form | Each builtin takes two operands, and a checked form takes the pointer to its result first. |
| A checked form whose first argument isn't a pointer, points to a `const` object, or points to a type other than `unsigned char`, `unsigned short`, `unsigned int`, `unsigned long`, and `unsigned long long` | The result is stored in the object it points to, in that object's type. |
| An operand of a checked form whose type is wider than the type the first argument points to, unless it's a constant that fits | Its high digits would be dropped without a word. |
| An operand of signed type that isn't a nonnegative constant | A BCD digit has no sign, and a negative value would be taken as its 2's complement bytes. |
| A floating operand, a pointer or array, or a structure or union | Only an integer holds packed BCD. |
| A `bool` or plain `char` operand | A `bool` can't hold the result, and a byte of BCD is an `unsigned char`. |
| An operand of a bit-precise type, such as `unsigned _BitInt(8)` | The builtins take the standard unsigned types, whose sizes are the whole bytes of BCD digits. A cast to one gives the operand that type. |
| A negative constant | It has no BCD form. |
| A constant that doesn't fit in the result type | Its high digits would be dropped without a word. Cast the other operand to a wider type to widen the result. |
| A declaration of a builtin's name, as a function, an object, or a parameter | The name is the implementation's, and a call would still reach the builtin. |
| A builtin's name used other than in a call | There's no function whose address could be taken. |
| `[[c6502::save_hardware_stack]]` on a statement whose only call is a builtin | A builtin isn't a call, so there's nothing to save around. |

## Limits

The operands are integers. There's no BCD type, so nothing stops a
program from mixing a BCD value with binary arithmetic, as C would
allow with any other encoding kept in an integer.

A `register` local can't be an operand under `-O`. It has to stay in
Y, which the chain can't read, and the compile stops with an error
that says the value can't be pinned to Y. A `register` parameter can
be one, since it's copied into a byte of zero page when its register
won't do.

`ADC` and `SBC` leave N, Z, and V unreliable in an NMOS 6502's decimal
mode, and the compiler reads none of them after the chain. It reads C,
whose value is the decimal carry, only for a checked form. A test of
the result, such as `if (__c6502_bcd_add(a, b) == 0)`, loads the
result again and tests it in binary.

## Converting a number to packed BCD

`__c6502_bin_to_bcd(x)` gives the five decimal digits of a 16-bit
value in packed BCD, which is what a program needs to print a binary
number. Each digit is then a nibble to shift or mask out, where
printing from binary takes a division by ten for each digit.

| Call | Result |
|---|---|
| `__c6502_bin_to_bcd(0)` | `0x00000` |
| `__c6502_bin_to_bcd(1234)` | `0x01234` |
| `__c6502_bin_to_bcd(65535)` | `0x65535` |
| `__c6502_bin_to_bcd(-1)` | `0x65535`, since -1 converts to 65535 |
| `__c6502_bin_to_bcd(70000L)` | `0x04464`, since 70000 converts to 4464 |

### Types

The argument may have any integer type, and it's converted to
`unsigned int` as an assignment would convert it. A 16-bit value
passes unchanged, a narrower one is extended, a negative value is
taken modulo 65536 (so -1 is 65535), and a wider one keeps its low 16
bits (so 70000 is 4464). A floating argument, a pointer or array, and
a structure or union are errors, as is a call with other than one
argument.

The result is an `unsigned long`. Bits 0-3 hold the ones, bits 4-7
the tens, and so on up to the ten-thousands in bits 16-19. Bits 20-31
are 0. Seen as bytes, low byte first, the result is the ones and tens,
then the hundreds and thousands, then the ten-thousands, and a zero
byte.

### Constants

A constant argument gives a constant result, in both pipelines, and
no code is written for the call. The optimizer also folds a call
whose argument becomes a constant. A call of a constant is an integer
constant expression, so it can initialize a static object, label a
`case`, or size an array.

```c
static uint32_t limit = __c6502_bin_to_bcd(9999);   /* 0x09999 */
```

### The helper

Any other call stores the argument in `HARGS` and calls the runtime
helper `bin16_to_bcd`, which the linker adds to the program from the
runtime library (`--defsym` can give another address for it).

| `HARGS` bytes | What they hold |
|---|---|
| `+0`-`+1` | the value, low byte first, unchanged by the call |
| `+2` | the tens (high nibble) and the ones (low nibble) |
| `+3` | the thousands and the hundreds |
| `+4` | the ten-thousands in the low nibble, and 0 in the high nibble |
| `+5`-`+6` | a copy of the value, which the helper shifts to 0 |

The helper doubles a BCD number once for each bit of the value, from
the top bit down, with that bit as the carry into the doubling. After
the top n bits the BCD number holds the value of those n bits, so
after all 16 it holds the value. Doubling is an `ADC` of each BCD byte
to itself in decimal mode.

```
    LDA HARGS       ; copy the value to HARGS+5..6
    STA HARGS+5
    LDA HARGS+1
    STA HARGS+6
    SED
    LDA #0
    STA HARGS+2     ; the BCD number := 0
    STA HARGS+3
    STA HARGS+4
    LDX #16
loop:
    ASL HARGS+5     ; the top bit of the copy into C
    ROL HARGS+6
    LDA HARGS+2     ; the BCD number := 2 * itself + C
    ADC HARGS+2
    STA HARGS+2
    LDA HARGS+3
    ADC HARGS+3
    STA HARGS+3
    LDA HARGS+4
    ADC HARGS+4
    STA HARGS+4
    DEX
    BNE loop
    CLD
    RTS
```

The value is at most 65535, so `HARGS+4` is at most `$06` before its
last doubling, and no carry leaves it. The helper is 46 bytes, and a
call takes 712 cycles with its `JSR` and `RTS`, whatever the value,
or 727 when the loop's `BNE` crosses a page. The caller's code for the
call is the stores of the argument, the `JSR`, and a load and store
for each result byte it keeps.

The helper sets the decimal flag for its loop and clears it before it
returns. Compiled code otherwise sets the flag only across one
`DecimalArith` chain, and with `C6502_CHECK_IR=1` the check after
`asm_to_asm2` holds the helper to its own rule, a `CLD` right before
each `RTS`. An interrupt during the loop runs its handler with the
flag set, as described under "Interrupts" above.

### Example: printing a number

The program below prints a number with the Apple II Monitor's `COUT`,
with no leading zeros. Ali Baba's `num_to_decimal`
(examples/ali_baba/text.c) is written the same way, and dropped from
125 bytes to 96 when it changed from dividing by each power of ten to
this.

```c
#include <stdint.h>
#include <apple2/monitor_io.h>

/* Prints `n` in decimal with no leading zeros. Digit k of the BCD
 * number, 0 for the ones, is in the low nibble of packed[k / 2] for
 * an even k and in the high nibble for an odd one. */
void print_number(uint16_t n) {
    uint32_t bcd = __c6502_bin_to_bcd(n);
    uint8_t packed[3] = {
        (uint8_t)bcd, (uint8_t)(bcd >> 8), (uint8_t)(bcd >> 16),
    };
    bool started = false;
    for (uint8_t k = 5; k-- != 0;) {
        uint8_t byte = packed[k / 2];
        uint8_t digit = (k & 1) ? byte >> 4 : byte & 0x0F;
        if (digit != 0 || started || k == 0) {
            COUT(0xB0 + digit);     /* '0' is $B0 in high-bit ASCII */
            started = true;
        }
    }
}
```

With `-O` it's 81 bytes. The three result bytes go to a local array,
which the loop indexes with Y, `LDA packed,Y`, after `LSR` puts the
low bit of `k` in C to pick the nibble.

```
print_number:
    STA   HARGS
    STX   HARGS+1
    JSR   bin16_to_bcd
    LDA   HARGS+2
    STA   __local_print_number__packed
    LDA   HARGS+3
    STA   __local_print_number__packed+1
    LDA   HARGS+4
    STA   __local_print_number__packed+2
    ...
.print_number@rot@0:
    LSR
    TAY
    LDA   __local_print_number__packed,Y
    BCC   .cond_else@0
    LSR
    LSR
    LSR
    LSR
    ...
```

Shifting the whole `uint32_t` left by 4 for each digit reads more
simply, but a 32-bit shift by 4 calls the helper `asl32`, and the
function grows to 107 bytes.

## Restarting at a function

A game often goes back to its main loop or its title screen from deep
inside a command, and drops every call it was in. In assembly that's
`LDX #$FF`, `TXS`, and a `JMP` to the loop. In C, the loop's function
starts with `__c6502_reset_stack()`, and any code restarts the loop
by calling the function.

```c
[[noreturn]] void main_loop(void) {
    __c6502_reset_stack();
    for (;;) {
        do_command(read_key());
    }
}
```

The call sits at the function's entry so that every way into the
function empties the stacks, the first entry and each restart alike.
The function sets S to `$FF`, and, when the program uses the soft
stack, sets the soft stack pointer back to where the startup code put
it, before it runs anything else. The
callers' return addresses, frames, and arguments are then gone, and
none of the callers runs again. Under `-O`, a call of the function is
a `JMP`, as a call of any `[[noreturn]]` function without arguments
is. Without `-O` it's a `JSR`, whose return address the reset
discards.

### What the compiler rejects

| Mistake | Why it's an error |
|---|---|
| The call anywhere but as the first statement of a function's body, including inside a cast or another expression | The reset has to come before the function uses either stack, or it would discard the function's own frame. |
| A call with arguments | There's nothing to pass. |
| A function that isn't declared `[[noreturn]]` by any of its declarations | The code after a call of the function never runs, and the compiler treats a call as abandoning its caller only when the callee is declared `[[noreturn]]`. |
| A function that returns a value | It has no caller to give the value to. |
| A function with parameters | Its callers can pass the arguments on the soft stack, which the reset discards before the function reads them. |
| A path through the function that reaches a `return` or the end of its body | The reset discarded the return address that the `RTS` would pop, so the `RTS` would continue after whatever address the bytes at `$0100` and `$0101` hold. Each path has to end in an endless loop or in a call of a `[[noreturn]]` function. A loop counts as endless only when its condition is a constant, such as `for (;;)` or `while (1)`. |
| A link of a unit whose reset leaves SSP alone with a unit that uses the soft stack | See below. |

The last rule is checked by the linker, and the others by the
compiler.

### What the reset sets

`LDX #$FF` and `TXS` empty the hardware stack, which leaves X at
`$FF`.

When the program uses the soft stack, the reset also stores
`__ssp_init` into SSP, which takes four more instructions and eight
more bytes through A. `__ssp_init` is the value that the startup code
gives SSP. The program defines it with `--defsym` or in its linker
script, and the simulator's links define it as `$7FFF`. Whether the
reset sets SSP depends on the unit that holds the function.

- Without `-O`, the reset always sets SSP, since every function with
  a frame or arguments keeps them on the soft stack.
- With `-O`, the reset sets SSP when a function of the unit has a
  frame on the soft stack, passes arguments on it ("Which functions
  qualify" in [calling_conventions.md](calling_conventions.md) lists
  when a function does), or has an automatic object of an alignment
  above 1 there ("The aligned area" in the same file). The code of a
  program without any of these never uses SSP, so its reset is the two
  instructions, and the program needn't define `__ssp_init`. The unit's
  link metadata names each function whose reset leaves SSP alone, and
  the linker rejects a program in which another unit compiled by c6502
  uses the soft stack. A hand-written assembly file that moves SSP
  carries no metadata, so the linker's check doesn't cover it.

FP isn't set. A function with a frame saves FP and sets it in its
prologue, which runs after the reset, and that's the only state of FP
the compiled code reads.

### What the reset leaves alone

- The decimal flag and the interrupt disable flag keep the values
  they had at the call. Compiled code runs correctly only with the
  decimal flag clear, and the BCD builtins clear it again before any
  call can run (see "The decimal flag"). A restart from an interrupt handler leaves
  interrupts masked, as the 6502 masked them on taking the interrupt,
  since the `RTI` that would unmask them never runs. A program that
  restarts from a handler has to unmask interrupts itself, with
  `__c6502_cli()` (see "Interrupts and the status register").
- A and Y hold whatever they held at the call, and A holds `__ssp_init`'s
  high byte when the reset sets SSP. Compiled code reads no register
  at a function's entry other than its parameters, and the function
  has none.
- Static objects, zero-page globals, and the zero-page bytes of the
  abandoned functions keep their values. The bytes of page 1 below
  the new S keep the abandoned return addresses until the stack grows
  over them again.

### How the rest of the compiler treats the restart

A call of the function is a call of a `[[noreturn]]` function without
arguments, which the compiler already takes to abandon its caller.
Under `-O`, the code after the call is dropped, and liveness ends at
the call, so no value of the caller is kept for after it. The call
graph leaves the call out, so the function and its callers can share
zero-page bytes, and a restart of a function that's still running
isn't recursion. The link metadata leaves the call out too, for the
same reason.

The reset itself goes into the function after every optimization
pass, as the first instruction, ahead of the prologue. No pass runs
on it, so none can move code ahead of it or into another function,
and with `C6502_CHECK_IR=1` a check rejects a reset anywhere else.

The TAC interpreter drops every frame of the call when the function
is entered and runs it as the only frame, so a program that restarts
many times doesn't reach the interpreter's depth limit.

## Interrupts and the status register

Four builtins each compile to the one 6502 instruction of their name.
None takes an argument or gives a value.

| Builtin | Instruction | Bytes | Cycles |
|---|---|---|---|
| `__c6502_sei()` | `SEI`, which masks interrupts | 1 | 2 |
| `__c6502_cli()` | `CLI`, which unmasks them | 1 | 2 |
| `__c6502_php()` | `PHP`, which pushes the status register on the hardware stack | 1 | 3 |
| `__c6502_plp()` | `PLP`, which pulls it back | 1 | 4 |

A program masks interrupts around code that an interrupt handler
mustn't run in the middle of, such as an update of a counter the
handler also changes, or a loop whose timing makes a sound.

```c
#include <stdint.h>

/* The vertical-blank handler decrements it. */
volatile uint8_t ticks;

/* Returns the ticks counted since the last call, and starts over. */
uint8_t take_ticks(void) {
    __c6502_sei();
    uint8_t n = ticks;
    ticks = 0;
    __c6502_cli();
    return n;
}
```

`__c6502_cli()` at the end unmasks interrupts whether or not they were
masked when the function was called. A function that may be called
with interrupts already masked saves the status register first, and
puts it back at the end, so it leaves the interrupt disable flag as it
found it.

```c
void play_tone(uint8_t pitch) {
    __c6502_php();
    __c6502_sei();
    tone(pitch);
    __c6502_plp();
}
```

With `-O`, `play_tone` stores `pitch` before the `PHP` and loads it
into A again for the call, since the compiler takes each builtin to
change A (see below).

### What the compiler keeps in place

The compiler takes each of the four builtins to read and write every
object that a call of an unknown function could, so it moves no load
or store of such an object from one side of the builtin to the other,
and it doesn't reuse a value loaded before the builtin after it, even
from an object that isn't `volatile`. The `__c6502_sei()` and the
`__c6502_cli()` around a piece of code therefore mask interrupts for
exactly that code. A local whose address the function never takes is
one that no interrupt handler can reach, and the compiler may keep its
value in a register across a builtin.

The compiler also takes each builtin to change A, as a call does, so a
value that's in A before one and needed after it is kept in X, Y, or
memory over it. None of the four instructions changes A, so this costs
a store and a load that the instruction itself doesn't need. X and Y
keep their values.

`PLP` sets every flag from the byte it pulls, so after
`__c6502_plp()` no flag holds what the code before it set. Compiled
code reads no flag across a builtin, and it runs correctly only with
the decimal flag clear, which it is at every `__c6502_php()` (see
"The decimal flag"), so the decimal flag that `PLP` puts back is clear
too.

### Pairing PHP with PLP

`PHP` and `PLP` move the hardware stack, which also holds the return
addresses that `JSR` pushes and `RTS` pulls. So a function's
`__c6502_php()` calls are pulled by `__c6502_plp()` calls in the same
function, and the compiler checks that each path through the function
pairs them.

- Each path into a statement has pushed the same number of bytes with
  `__c6502_php()` and not yet pulled them, so that the code after it
  finds its own bytes on the stack whichever way it came.
- No path reaches a `__c6502_plp()` with no byte pushed.
- Each path reaches a `return`, or the end of the function's body,
  with every byte pulled. The `RTS` would otherwise pull a pushed
  status register as part of its return address.
- A path that ends in a call of a `[[noreturn]]` function may leave
  bytes pushed, since nothing returns through them.

A loop is one statement, so a loop whose body pushes more than it
pulls is an error. A pair nested inside another pair is fine, and so
is a pair in a loop.

The compiler's own uses of the hardware stack take a pushed status
register into account. A byte it keeps on the stack with `PHA` and
`PLA` across some code, in place of a byte of zero page, is never
kept across an unpaired `PHP` or `PLP`.

### What the compiler rejects

| Mistake | Why it's an error |
|---|---|
| A call with arguments | There's nothing to pass. |
| A use of the call's value | There's no value. |
| A path that returns, or reaches the end of the body, with a byte that `__c6502_php()` pushed | The `RTS` would pull it as part of its return address. |
| A path that reaches `__c6502_plp()` with nothing pushed | `PLP` would pull a byte of the caller's return address into the status register. |
| Two paths that meet having pushed different numbers of bytes | The code after them couldn't know where its return address is. |
| A declaration of one of the names | The name is the implementation's, as with the other builtins. |

The compiler checks the pairing in both pipelines, and each of its
errors names the function.

### Limits

C has no interrupt handler, so these builtins don't make one. A
handler written in C is a function that an assembly routine calls,
and the assembly routine starts with `CLD` and ends in `RTI` (see
"Interrupts" under "The decimal flag"). A program that restarts at a
function from an interrupt handler (see "Restarting at a function")
unmasks interrupts with `__c6502_cli()` after the reset, since the
reset has to be the function's first statement.

The TAC interpreter takes no interrupts and has no status register, so
it runs the four builtins as doing nothing.
