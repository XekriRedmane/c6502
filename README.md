# c6502

c6502 is an experimental optimizing C23 compiler for the MOS 6502. It
writes assembly in [dasm](https://dasm-assembler.github.io/)'s syntax,
and it has its own assembler and linker, which write ELF objects and
executables. It's written in C++ and builds one executable,
`c6502cpp`, which holds the compiler, the assembler, the linker, nm,
objdump, a 6502 simulator, and the fuzzers.

## Status

It isn't finished, and the parts listed under "Currently unsupported"
below matter for a program of any size. It's far enough along to
compile three whole Apple II programs. Each one was converted from
its original 6502 assembly into idiomatic C23, and then compiled by
c6502 and linked with a linker script. The tests compare the compiled program with the original
assembly by running both on a simulated Apple II and checking that
they make the same calls to the Monitor, DOS, and the hardware, call
for call. Those runs use files that aren't in this repository (see
"Running the tests").

- [examples/zork](examples/zork/README.md) is the Z-machine
  interpreter of Zork I.
- [examples/lode_runner](examples/lode_runner/README.md) is
  Broderbund's Lode Runner.
- [examples/ali_baba](examples/ali_baba/README.md) is Electronic Arts'
  Ali Baba and the Forty Thieves.

## Currently unsupported

- The runtime library has only the integer helpers. Multiplying,
  dividing, and taking a remainder by a value that isn't a constant,
  and shifting by a variable count, compile to calls of helper
  routines (`mul16`, `udivmod16`, `asl16`, and so on), and so does
  `__c6502_bin_to_bcd` (`bin16_to_bcd`). The linker adds the ones a
  program calls from the runtime library
  (cpp/src/passes/runtime_library.h). Every floating-point operation
  and the 64-bit integer operations call helpers (`fadd`, `mul64`, and
  so on) that have no 6502 code yet. A program that uses them links
  only when `--defsym` gives each such helper's address, so you have
  to write those helpers. The simulator runs its own versions of them,
  written in C++, which is how the tests run such programs.
- The linker can't link a unit compiled with `-O` in which a function
  calls through a function pointer. Under `-O` the linker gives every
  function a private pool of zero-page bytes, shared with the functions
  that can't be running at the same time, and it can't tell which
  functions a call through a pointer reaches. The link stops with this
  error, which names each function that makes such a call.

  ```
  c6502: link error: function(s) in units compiled with -O that call through a function pointer (the linker can't tell which functions such a call reaches, so it can't keep their zero-page bytes apart; compile those units without -O): ['dispatch']
  ```

  Such a program links when its units are compiled without `-O`, or
  when another assembler takes the `-S` text.
- The linker can't link units compiled with `-O` together with units
  compiled without it. Under `-O` a function that qualifies takes its
  arguments in registers and zero-page bytes, while a unit compiled
  without `-O` passes every call's arguments on the soft stack, so a
  call from one kind of unit to the other would pass them in bytes
  that the callee doesn't read. The link stops with this error, which
  names a unit of each kind.

  ```
  c6502: link error: main.o was compiled without -O and add.o with -O, and a program's units have to be compiled the same way. Under -O a function that qualifies for zp_abi takes its arguments in registers and zero-page bytes, and may return a flag, while a unit compiled without -O passes every call's arguments on the soft stack, so a call from one unit to the other would pass its arguments and result in bytes that the other side doesn't read. Compile every unit with -O, or every unit without it
  ```

  The check doesn't cover an assembly file without link metadata,
  such as a hand-written one, or the `-S` text of a unit compiled
  without `-O`, which has none unless the unit has an object aligned
  above 1.
- An alignment above 1 goes only on an object with static storage
  duration and on a struct or union member. The soft stack and the
  zero-page slots aren't aligned, so it's an error on an automatic
  object, a parameter, or a return value, and so is an `alignas` above
  1 on a compound literal
  ([docs/language.md](docs/language.md#alignas-and-alignof)).
- There's no startup code. Something has to set the soft stack
  pointer `SSP`, call `__zp_init`, and then call `main` (see
  [Zero page](#zero-page) below).
- There's no standard library. The only headers are `<stdint.h>`,
  `<stddef.h>`, `<stdbool.h>`, `<stdalign.h>`, `<stdbit.h>`,
  `<stdckdint.h>`, `<limits.h>`, and two that declare the Apple II
  Monitor's routines, `<apple2/monitor_io.h>` and
  `<apple2/interactive_monitor.h>`.
- Floating point has no 6502 code at all, as described above.
  `long double` and hexadecimal floating constants are rejected, and
  `==` on `float` or `double` compares bit patterns, so `0.0 == -0.0`
  is false.
- Variadic functions, bit-fields, variable-length arrays, and
  `_Complex` are rejected. So are a few initializer forms, such
  as the flat list for a nested array (`int a[2][3] = {1, 2, 3, 4, 5,
  6};`) and a struct member initialized by an expression of struct
  type. Designated initializers work, but without brace elision, so
  an item without a designator can't follow a chain such as `.a.x =
  1`, and an overridden initializer with side effects is rejected.

## Building

1. Install CMake 3.20 or later and a C++20 compiler. On Windows that
   is the Visual Studio 2022 Build Tools, whose CMake is in
   `Common7\IDE\CommonExtensions\Microsoft\CMake`. On Linux it is
   GCC 12 or Clang 14 or later.
2. Clone the repository with
   `git clone https://github.com/XekriRedmane/c6502.git`, and `cd`
   into it.
3. Build the compiler. On Windows:

   ```sh
   cmake -S cpp -B cpp/build -G "Visual Studio 17 2022" -A x64
   cmake --build cpp/build --config Release --parallel --target c6502cpp
   ```

   On Linux:

   ```sh
   cmake -S cpp -B cpp/build -DCMAKE_BUILD_TYPE=Release
   cmake --build cpp/build --parallel --target c6502cpp
   ```

   The executable is `cpp/build/bin/c6502cpp` (`c6502cpp.exe` on
   Windows). Leave out `--target c6502cpp` to build the tests too.
4. Check the build with `cpp/build/bin/c6502cpp check-golden -j 12`.
   It compiles every program of the test corpus and the examples,
   compares the output with the copies under `golden/`, and should
   end with `0 differ`.

## Usage

`c6502cpp compile` takes gcc's flags where the two have the same
options. Run it from the repository's directory, or from anywhere
with the full path to the executable.

```sh
cpp/build/bin/c6502cpp compile prog.c -S             # assembly in prog.s
cpp/build/bin/c6502cpp compile prog.c -S -O          # the same, optimized
cpp/build/bin/c6502cpp compile prog.c -S -O -o -     # to stdout
cpp/build/bin/c6502cpp compile -O -c a.c b.c         # objects a.o and b.o
cpp/build/bin/c6502cpp compile a.o b.o -o prog       # link them
cpp/build/bin/c6502cpp compile -O -T prog.ld a.c b.o -o prog   # both, with a linker script
cpp/build/bin/c6502cpp compile a.o -o prog --defsym fadd=0x9000    # give a helper's address
cpp/build/bin/c6502cpp nm a.o                        # an object's symbols
cpp/build/bin/c6502cpp objdump -d a.o                # disassembly, in dasm's syntax
```

Without `-S` or `-c`, the inputs (C sources, `.asm` files, and
objects) are linked into an ELF executable, `a.out` unless `-o` names
it. Without `-T`, the code starts at `$0800`, and `-Ttext=ADDR` moves
it. Flags the compiler doesn't recognize go to the preprocessor, so
`-D`, `-U`, and `-I` work as usual. `--lex`, `--parse`, `--resolve`,
and `--tac` stop after the stage they name and print what it made.

An error stops the compile with one line on stderr, `<file>: error:
<message>`, and exit status 1. A warning, such as the one for each
use of `_Bool`, is a line `<file>: warning: line N: <message>`, and
the compile goes on.

### An example

```c
#include <stdint.h>

uint8_t table[16];

uint8_t sum(void) {
    uint8_t total = 0;
    for (uint8_t i = 0; i < 16; i++)
        total += table[i];
    return total;
}
```

`cpp/build/bin/c6502cpp compile sum.c -S -O -o -` prints this.

```
SSP	EQU	$00
FP	EQU	$02
HARGS	EQU	$04
DPTR	EQU	$24

; @zp-link-meta-begin
; def sum params= locals=__local_sum__0,__local_sum__total indirect=false in_cycle=false
; item sum section=.text local=false zero=false
; item table section=.bss local=false zero=true
; runtime hargs_size=32 hargs_need=0
; @zp-link-meta-end

sum:
   SUBROUTINE

   LDA   #$00
   LDX   #$00
   BEQ   .loop@0_start
.sum@rot@0:
   ADC   table,X
   INX
.loop@0_start:
   CPX   #$10
   BCC   .sum@rot@0
   RTS

table:
   DS.B  16
```

`total` stays in A and `i` in X for the whole loop, and the result
comes back in A. The `ADC` has no `CLC` in front of it because the
only way to reach it is the `BCC`, which is taken only when C is
clear. The linker reads the comment block, which it uses to place the
function's zero-page bytes when it links several files. The function
is 15 bytes. Without `-O` it's 228 bytes, since every variable and
temporary then lives on the soft stack. With `int` for `total`, `i`,
and the return type, `-O` makes it 48 bytes, for the reason the next
section gives.

## C on the 6502

The C types have these sizes, which differ from their sizes on 32-
and 64-bit machines.

| Type | Size | Range |
|---|---|---|
| `char` | 1 byte | 0 to 255. Plain `char` is unsigned. |
| `signed char` | 1 byte | -128 to 127 |
| `short`, `int` | 2 bytes | -32768 to 32767 |
| `long` | 4 bytes | -2^31 to 2^31 - 1 |
| `long long` | 8 bytes | -2^63 to 2^63 - 1 |
| a pointer | 2 bytes | `$0000` to `$FFFF` |
| `float`, `double` | 4 and 8 bytes | IEEE 754, with no arithmetic code yet |
| `bool` | 1 byte | 0 (`false`) or 1 (`true`). `_Bool` is the same type. |
| `nullptr_t` | 2 bytes | Only `nullptr`, stored as 2 zero bytes. |
| `_BitInt(N)`, `unsigned _BitInt(N)` | ceil(N/8) bytes | -2^(N-1) to 2^(N-1) - 1, or 0 to 2^N - 1, for N up to 64. The bits above the value hold its sign (or 0). |

`<stdint.h>` defines `uint8_t` as `unsigned char`, `int16_t` as
`int`, `int32_t` as `long`, and so on. No object is larger than the
64K address space, so `size_t` is an `unsigned int` and `ptrdiff_t`
an `int`. Since `int` is 16 bits, `40000` is a `long` constant, and
`1 << 16` is undefined.

### Use the smallest type that fits

The 6502 does arithmetic a byte at a time, so every byte of a value
costs code and time. C does no arithmetic in a type narrower than
`int`. Before an operator such as `+` or `<` uses its operands, the
integer promotions (C23 §6.3.1.1) convert each operand whose type
ranks below `int`, such as `bool`, a `char` type, or `short`, to
`int` when `int` can hold all of that type's values, and to `unsigned
int` otherwise. The usual arithmetic conversions then give both
operands one common type, which is the type the operation is done
in. An `int` holds every value of `char`, `signed char`, and
`unsigned char`, so each of those becomes an `int`, and `a + b` on
two `uint8_t`s is a 16-bit add. `-O`
narrows such arithmetic back to one byte when only the low byte is
used, as when the sum is stored in a `uint8_t`, but a value kept in
an `int` stays two bytes everywhere it goes. Declaring a counter, an
index, or a flag `uint8_t` wherever its values fit saves code, as the
example above shows.

A multiplication by a constant power of two becomes a shift, and so
do the division and remainder of an unsigned value by one. A
multiplication by a constant such as 3, 5, 10, or 12, which is the sum
or difference of two powers of two, becomes two shifts and an add or a
subtract. Every other multiplication, division, remainder, and shift
by a variable count calls a helper routine, which the linker adds to
the program from the runtime library.

### Zero page

The first 256 bytes of memory have shorter, faster instructions, and
the 6502 can follow a pointer only if it's in zero page. c6502 keeps
its runtime's bookkeeping in `$00`-`$25` (the soft stack pointer
`SSP`, the frame pointer `FP`, the helper exchange block `HARGS`, and
a pointer scratch `DPTR`), and with `-O` it keeps the functions'
parameters and locals in `$80`-`$FF`. The bytes between, `$26`-`$7F`,
are for globals marked `[[c6502::zeropage]]`, and with `-O` the
compiler moves the busiest scalar globals there itself.

Zero page isn't part of the program's image, so the compiler writes a
routine `__zp_init` that stores those globals' initial values. Your
startup code sets `SSP`, calls `__zp_init`, and then calls `main`. A
program that shares zero page with a ROM or an operating system
declares the bytes those use, and the runtime's block moves out of
their way.

### Calling conventions

Without `-O`, every function keeps its arguments and locals on a *soft
stack*, a stack in main memory reached through `SSP` and `FP` with
`(FP),Y` instructions, which costs a prologue and an epilogue on each
call. With `-O`, each function that qualifies gets its arguments and
locals in fixed zero-page bytes instead, and has no frame at all. A
function qualifies when, among other conditions, it isn't recursive,
doesn't call through a pointer, and doesn't have its address taken.
Two functions that are never active at the same time share those
bytes. `register` on a parameter passes it in A or X, and
`[[c6502::in_y]]` passes it in Y.
[docs/calling_conventions.md](docs/calling_conventions.md) traces a
call through each convention.

Recursion works, on the soft stack. A soft-stack frame holds at most
253 bytes of locals, because its offsets are one byte, and nothing
checks that the soft stack stays clear of the program. Each call in
progress also keeps a 2-byte return address on the 6502's own 256-byte
stack, which limits recursion to about 120 calls deep.

### I/O registers

Declare an I/O register as a `volatile` object at its address.

```c
extern volatile uint8_t KBD [[c6502::address(0xC000)]];      /* bit 7 set: a key is waiting */
extern volatile uint8_t KBDSTRB [[c6502::address(0xC010)]];  /* touch it to clear the key */
extern volatile uint8_t SPKR [[c6502::address(0xC030)]];     /* touch it to click the speaker */
```

A read of a soft switch like `SPKR` generally interacts with hardware,
and usually its value doesn't matter and can be thrown away. Without
`volatile`, the optimizer deletes a read whose value isn't used, so
`(void)SPKR;` compiles to nothing. A loop that waits for a key,
`while (!(KBD & 0x80)) {}`, writes nothing either, so it's deleted
too, and the program goes on without waiting.
With `volatile`, each read in the source is one `LDA` and each write
one `STA`, in the order the source has them, so `(void)SPKR;` is `LDA
SPKR`, and `KBDSTRB = 0;` is a store to `$C010`.

`volatile` doesn't keep a loop that only spends time. C allows a
delay loop with nothing in its body to be deleted, and the optimizer
deletes it. Put `[[c6502::keep]]` before it to keep it, and it
compiles to a count down in X or Y.

```c
[[c6502::keep]] for (uint8_t i = 0xB4; --i;) {
}
```

## Documentation

- [docs/language.md](docs/language.md) says what each C23 feature
  does in c6502: attributes, `bool` and `nullptr`, the empty
  and designated initializers, binary constants, `_BitInt`,
  `constexpr`, `typeof`, `auto`, and enumerations with a fixed type.
- [docs/attributes.md](docs/attributes.md) describes every attribute,
  where each one goes, and the errors the compiler reports, and walks
  through declaring and calling the Apple II Monitor's routines.
- [docs/calling_conventions.md](docs/calling_conventions.md) traces a
  call through the soft stack and through zp_abi, says which
  functions qualify for zp_abi, and gives the costs and limits of
  each.
- [docs/linker_scripts.md](docs/linker_scripts.md) covers sections,
  the subset of GNU ld's script language the linker reads, the
  symbols it defines, and the copies and clears that `__zp_init` does
  at startup.
- [docs/builtins.md](docs/builtins.md) describes the packed BCD
  builtins, which add and subtract with the 6502's decimal mode and
  convert a 16-bit value for printing, `__c6502_reset_stack()`,
  which restarts the program at a function from any depth of calls,
  and the builtins that mask interrupts and save and restore the
  status register with `SEI`, `CLI`, `PHP`, and `PLP`.
- [docs/stdbit.md](docs/stdbit.md) describes C23's `<stdbit.h>` and
  the loops its functions compile to.

## Working on the compiler

[docs/architecture.md](docs/architecture.md) describes the pipeline,
the four intermediate representations, and the runtime conventions.
The comments in the source describe the rest.

### Running the tests

```sh
ctest -j 14 --test-dir cpp/build -C Release --output-on-failure   # everything below
cpp/build/bin/c6502_tests                          # the doctest cases
cpp/build/bin/c6502_tests -tc="parser:*"           # the cases of one module
cpp/build/bin/c6502cpp check-golden -j 12          # the corpus against golden/
cpp/build/bin/c6502cpp check-frozen                # the frozen calls of each pass
```

`ctest` and `c6502_tests` need the whole build, step 3 of "Building"
without `--target`. `check-golden` compares what the compiler gives
for every program of the corpus with the files under `golden/`. After
a change to the output made on purpose, `check-golden --update`
rewrites them, and the diff of `golden/` is the review of the change.
With `C6502_CHECK_IR=1` in the environment, the compiler checks its
IR after every pass. The comparison of c6502's assembler with dasm
runs only where dasm is on the `PATH`.

The runs of the three games read each game's files from its
reverse-engineering project, which isn't in this repository. Set the
variables below to run them. Without them, the runs are reported as
skipped.

| Variable | Names | Runs |
|---|---|---|
| `ZORK_DSK` | `Zork I r15 (4am crack).dsk` from [zorki-r15-reveng](https://github.com/XekriRedmane/zorki-r15-reveng) | two sessions on the compiled interpreter and on Zork's own |
| `LODE_RUNNER_DIR` | the directory of [lode_runner_reveng](https://github.com/XekriRedmane/lode_runner_reveng) | three scripts of keys on the compiled game and on the original |
| `ALI_BABA_DIR` | the directory of [ali_baba_reveng](https://github.com/XekriRedmane/ali_baba_reveng), after its `build.py` | six scripts on the compiled game and on the original |

### The fuzzers

The fuzzers generate random C programs and check that the TAC
interpreter, the unoptimized code, and the optimized code all give
the same result. They're worth running after changing a pass, the ABI
selection, or the register allocator.

```sh
cpp/build/bin/c6502cpp fuzz exprs --start 0 --count 300 -j 12  # expressions, in 12 processes
cpp/build/bin/c6502cpp fuzz calls --start 0 --count 300        # calling conventions
cpp/build/bin/c6502cpp fuzz stmts --start 0 --count 300        # control flow and storage
cpp/build/bin/c6502cpp fuzz loops --start 0 --count 300 -j 12  # loops and goto graphs
cpp/build/bin/c6502cpp fuzz mixed --start 0 --count 300 -j 12  # wide values, structs, and call chains
cpp/build/bin/c6502cpp fuzz aggregates --start 0 --count 300 -j 12  # pointers, structs, unions, and strings
bash fuzz/build_yarpgen.sh                                     # once, before the next line
cpp/build/bin/c6502cpp fuzz yarpgen --start 0 --count 100      # YARPGen's programs
cpp/build/bin/c6502cpp fuzz reduce fuzz_out/calls/calls534.c   # shrink a failing program
```

Failing programs land in `fuzz_out/`. A program whose unoptimized
build runs past the cycle limit, or whose unoptimized run is still
going at `--time-limit` seconds (300 by default) for the whole seed,
counts as "over the limit" when its `-O` build agrees with the TAC
interpreter, and as wrong otherwise. Programs over the limit land in
`fuzz_out/<generator>/over_limit/`, and the summary counts them by
which paths ran past which limit. A seed stopped at the time limit
before its unoptimized run, a compile included, counts as wrong.
`c6502cpp fuzz` with no arguments prints the usage of each of its
forms.

### The IR classes

The C++ IR classes in `cpp/generated/` are generated from the four
`.asdl` files by asdlgen (`cpp/tools/asdlgen.h`), which the build runs
when an `.asdl` file or the tool changes. After editing an ASDL file,
build the compiler and commit the files in `cpp/generated/` that the
build rewrote. `cpp/build/bin/asdlgen --check cpp/generated c99.asdl
tac.asdl asm.asdl asm2.asdl` checks that the checked-in files match
what asdlgen writes.
