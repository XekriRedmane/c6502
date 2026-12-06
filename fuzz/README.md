# Fuzzers

c6502's fuzzers test the compiler with random programs. Each
generator writes C programs, runs them through every c6502 execution
path, and reports any path that gives a wrong value.

The fuzzers are C++, in cpp/src/fuzz/, and run as `c6502cpp fuzz`
(cpp/src/fuzz/command.h). This directory holds what isn't code, which
is `build_yarpgen.sh`, the script that builds YARPGen, and
`yarpgen.patch`, which the script applies. cpp/README.md's "The
fuzzers" describes the C++ code.

## Running them

Run everything from the repository's root.

```sh
cpp/build/bin/c6502cpp fuzz exprs --start 0 --count 300 -j 12   # in 12 processes
cpp/build/bin/c6502cpp fuzz exprs --start 0 --count 300   # expression semantics
cpp/build/bin/c6502cpp fuzz calls --start 0 --count 300   # calling conventions
cpp/build/bin/c6502cpp fuzz stmts --start 0 --count 300   # control flow, storage
cpp/build/bin/c6502cpp fuzz yarpgen --start 0 --count 100 # YARPGen's programs
cpp/build/bin/c6502cpp fuzz run prog.c dir/               # check given programs
cpp/build/bin/c6502cpp fuzz reduce fuzz_out/calls/calls534.c
cpp/build/bin/c6502cpp fuzz tac-passes fuzz_out/stmts/stmts1549.c  # guilty TAC pass
cpp/build/bin/c6502cpp fuzz programs stmts --start 0 --count 10 --out dir  # just write them
```

Failing programs land in `fuzz_out/<generator>/`, which git ignores. A
seed always generates the same program, so `--start 534 --count 1`
reproduces seed 534. The generators draw from cpp/src/py_random.h, a
copy of CPython's `random`, and the seeds that the tests, brain/, and
docs/ cite reproduce their bugs. golden/fuzz/ holds seeds 0 to
99 of `exprs`, `calls`, and `stmts`, which `check-golden` compiles and
cpp/tests/test_fuzz_generators.cpp checks the generators against.

`-j N` runs the seeds in N processes, one seed to a process (`c6502cpp
fuzz worker`, which writes a record of its seed for the parent), with
the output in seed order. The seeds don't run on threads, since the
compiler keeps some of its state in globals. Those are the switch of
the IR checks (`ir_check::enabled`), the TAC optimizer's observer
(`framework::set_observer`), and the caches of `ir_check`'s CFG shapes
and of `fnmatch`'s compiled patterns. `--verbose` writes a line for
each program that passed too. 300 `stmts` programs take about 39
seconds in one process and 8 with `-j 12`, and 100 `yarpgen` programs
take 15 seconds with `-j 12`.

## IR checks

The runner turns on the IR checks (cpp/src/passes/ir_check.h), which
check the IR after every TAC optimizer pass, at the asm stage
boundaries, and after each peephole sweep. A pass that leaves the IR
inconsistent, such as one that drops the definition of a temporary
that something still reads, then fails right there with
`InternalError: after <pass>, function '<f>': ...`, even when the
program's result would have come out right. The error is an `ERR`
result like any other, so the program is saved.

## Execution paths (cpp/src/fuzz/runner.h)

Every program runs three ways, and main()'s return is compared.

- `tac` is the TAC interpreter on unoptimized TAC.
- `unopt` is the simulator on the program as `-S` compiles it, with
  the soft stack everywhere.
- `opt` is the simulator on the program as `-S -O` compiles it, with
  zp_abi, private pools, and `register` placement.

A result is an int, or a string starting with `ERR` or `TIMEOUT`.
An error is `ERR <class>: <message>`, with the first 120 characters of
the message. A rejection by the compiler is named by its error class
(`TypeCheckError`, `ZpLocalAllocationError`, ...), a
failed IR check or another compiler bug is `InternalError`, an
assembler error `AssemblerError`, a hook's error its class, and the
simulated CPU's error, such as a read of a word at $FFFF, `CpuError`.
`disagreements` names the wrong paths. When a program states its
correct result (`exprs` does, and a hand-written file can with a
`// expect: N` line), every path is checked against it. Otherwise the
TAC result is the reference and only `unopt` and `opt` are checked.

The fuzz command counts a program that only an asm path rejects with
a known backend limit as "rejected" and doesn't save it. The limits
(`is_backend_limit`) are an unoptimized frame over 253 bytes, which
about 1 in 12 `exprs` programs reach, and a frame offset past 255,
since the soft-stack frame is addressed through `(FP),Y`. Any other
asm-path error is a failure. A front-end rejection is saved as a
failure, because the generators only produce valid C.

## `exprs`

`exprs` writes eight random expressions over six variables of random
integer types, each compared inside the program against a value computed in C++
under C99's rules with c6502's widths, in `asdl::Int` (128 bits).
main() returns a bitmask of wrong expressions, so the expected result is 0.
The generator throws away expressions with undefined behavior (signed
overflow, division by zero, bad shift counts, left shift of a
negative value). The six variables are globals in half the seeds and
`check()` parameters in the other half, which covers static
initializers and zp_abi parameters.

Its programs find front-end and codegen bugs in conversions,
promotions, signedness, comparisons, and multi-byte arithmetic. They
don't exercise control flow or calls beyond the one call to `check`.

Half the seeds add three of C23's bit-precise types, `_BitInt(N)` or
`unsigned _BitInt(N)` of random widths from 1 to 64, to the types the
variables, casts, and constants draw from.
cpp/src/fuzz/bit_precise_types.h has their rules (no promotion, rank
by width below a standard type of the same width, and the usual
arithmetic conversions), which `stmts` uses too. Whether a seed has
them, and which, come from a random stream of their own
(`choose_bit_precise`), so that a seed's other draws don't depend on
them. The unoptimized frames of the seeds that have them are larger,
since restoring a bit-precise value's padding takes temporaries. Of
seeds 0 to 199, 15 of the 93 programs with bit-precise types passed
the 253 bytes and were counted as rejected, and none of the 107
without them did.

## `calls`

`calls` writes three to six functions in a DAG, with a recursive function and a
function called through a pointer in some seeds (both stay on the
soft stack), `register` parameters and locals on the functions that
will get zp_abi, pointer parameters to callers' locals, calls inside
loops, and globals updated across calls. Locals stay live across the
calls on purpose. About 30% of the functions return `bool`, and half
the calls to them are `if` conditions, so the carry-flag return is
checked both as a value and as a branch. Half of those functions
carry `[[c6502::return_bool_in_carry]]`, and the rest return in the
carry flag under `-O` when they're zp_abi, by the compiler's
choice (cpp/src/passes/carry_return_choice.h). Those choices come from
random streams of their own (`crng`, and `arng` for the attribute),
so that the rest of a seed's program doesn't depend on them.

About 30% of the other functions return a struct or union, one of
1 or 2 bytes, which comes back in A (and X), or one of 3 or 7 bytes,
which comes back through the hidden sret pointer
([calling_conventions.md](../docs/calling_conventions.md), "Returning
a struct or union"). A function builds its result member
by member or as a compound literal, and a caller reads it whole into
a local, inside a loop or not, or reads one member straight from the
call. Those choices, and every member's value after the first, come
from a stream of their own, `srng`. The first member's value is the
expression the function would return if it returned a scalar, so the
rest of the seed's program is the same as without them.

Under `-O`, the first one-byte parameter that a declaration leaves
out of A and X arrives in Y
([calling_conventions.md](../docs/calling_conventions.md), "Arguments
in A, X, Y, and zero-page bytes"). To give that convention more
cases, half the functions with a pointer parameter take it first, so
that it fills A and X, about 30% of the functions take an extra
`unsigned char py` after their other parameters, and about 30% are
`static`, which take such a parameter in Y only when that makes them
and their calls smaller. The pointer's place, `py`, `static`, the
argument each call passes for `py`, and the expression a body adds
`py` to come from a stream of their own, `yrng`. `py` is never
declared `register`, since the draw from `rng` that decides
`register` for it would shift every later draw from `rng`, and the
seed's other choices would then depend on whether it has `py`.

About 30% of the functions that -O gives zp_abi, and that aren't
called through a pointer, take a parameter
`const char *ps [[c6502::inline_string]]`, first or last, whose
string literal argument each call writes after its `JSR`
([attributes.md](../docs/attributes.md#inline_string)). Most of them
add the string's bytes into a local, and the others never read it,
so that the function calls only `inline_str_ret`. In about 30% of the
seeds, two more functions take one: `ssum` returns a sum over its
string and a byte parameter, and `sfwd` passes its own string on to
`ssum` as its last action, which -O makes a `JMP`. Any function may
call both. The literals include the empty string, a tab byte of
Ultima I's text, and bytes with bit 7 set. Those choices come from a
stream of their own, `irng`, and the argument drawn for `ps` takes no
draw from `rng`, so the rest of a seed's program is the same as
without them.

In half the seeds that have `rec`, it keeps a 1-byte and a 4-byte
local live across its recursive call, marked
`[[c6502::save_hardware_stack]]`, so it gets a private pool and saves
them on the hardware stack (cpp/src/passes/recursion_saves.h). That
choice has its own random stream too.

Half the seeds add two bit-precise types, `_BitInt(N)` or `unsigned
_BitInt(N)`, to the types of the globals, parameters, returns, locals,
and casts, from a stream of their own like the choices above. The TAC
interpreter is the reference, so the generator has no model of
their rules. A 3-byte return comes back in `HARGS`, as a 4-byte one
does, and a bit-precise parameter of 1 or 2 bytes can be a `register`
parameter.

The generator computes which functions end up on the soft stack (any
function that reaches `rec` or the pointer call, `soft_stack_functions`
in cpp/src/fuzz/calls.cpp) and only puts `register` on the others,
because `register` is allowed only on a zp_abi function and the
compiler rejects it otherwise.

## `stmts`

`stmts` writes random statement bodies for a few helper functions and `main`, with
`if` / `else`, `for` / `while` / `do` loops nested up to three deep,
`switch` with fall-through and `default`, `break`, `continue`, early
`return`, and the assignment operators (`++` / `--` both ways and the
compound assignments) as statements and with their value used. The
objects are locals (some passed to a helper by pointer), block
statics, globals, zero-page globals, `*gp` through a global pointer,
array elements, and struct members, across all eight integer types.
About a quarter of the scalar globals, statics, and locals are
declared `volatile`, chosen with a second RNG so that the qualifier
doesn't change the rest of a seed's program. An object whose address
is taken (a `*gp` target, or a local of a type some helper takes by
pointer) stays plain. `mix()` folds values into a checksum that main
returns.

Half the seeds add two bit-precise types, `_BitInt(N)` or `unsigned
_BitInt(N)`, weighted like `long`, with the rules of
cpp/src/fuzz/bit_precise_types.h, chosen by `choose_bit_precise`.

The generator builds a tree, renders it, and runs the same tree in its
own interpreter under C's rules, so the program carries `// expect:
N` and every path, the TAC interpreter included, is checked against
it. Undefined behavior is ruled out by construction (one modification
per expression, on an object nothing else in the statement names, and
loop counters the body never writes) or, for signed overflow and bad
shifts, by the interpreter stopping, in which case the seed draws
another program. A function is capped at
`kStmtsPerFnUnderFrameLimit` statements so the unoptimized frame stays
under 253 bytes.

When a program is wrong in every path, the TAC interpreter included,
the reducer is no help, because it keeps the `// expect` line while it
reduces away the computation. The suspects are then removed by hand,
such as by taking `volatile` off one declaration at a time.

## `yarpgen`

`yarpgen` runs programs from YARPGen
(https://github.com/intel/yarpgen), Intel's generator of UB-free
random C, which is still maintained. Its tests
are loop nests over arrays and scalars of every integer type, with
the values of every expression checked against undefined behavior by
YARPGen's own model of C. Build it once with `bash
fuzz/build_yarpgen.sh`, which clones the pinned commit into
`fuzz_out/yarpgen-src`, applies `fuzz/yarpgen.patch`, downloads Zig
into `fuzz_out`, and compiles YARPGen with Zig's clang, so nothing
but CMake and Ninja has to be installed. The comment at the top of
the script gives the reason for Zig's clang over MSVC. YARPGen's
programs depend on the standard library's distributions, so a seed
names the same program only in builds against the same library, and
the script builds against libc++.

The patch makes the model's `int` 16 bits (`-DYARPGEN_INT_BITS=16`),
so a program YARPGen accepts is well-defined for c6502. Without it,
shifts by 16 to 31 and `int` overflow it had ruled out at 32 bits
would be undefined here. The patch also writes `min` / `max` as C99
macros instead of GNU statement expressions, and adds
`--max-loop-iters` and `--max-stmts`. YARPGen's own unit tests still
assume a 32-bit `int`, so the build script builds only the
generator.

`merge` (cpp/src/fuzz/yarpgen.h) turns a test's `init.h`, `func.c`,
and `driver.c` into one program. `main` returns the checksum folded to
15 bits instead of printing it, and `size_t` is `unsigned int`.
YARPGen's C output spells the boolean type `_Bool`, which draws C23's
deprecation warning, but the runner collects no warnings, so they
don't count against a program. The TAC result is the reference. Most
of the programs have frames over 253 bytes without -O, so the
runner counts them as rejected and compares only the optimized path
against TAC.

## `reduce` (cpp/src/fuzz/reduce.h)

The reducer does line-based delta reduction, then replaces `((a) op
(b))` with one operand, and keeps a change when the program still
fails the same way (the same wrong paths, and each path still
compiling or erroring as before). `--tac-opt` reduces against
"optimized TAC simulates differently from unoptimized TAC" instead,
which is faster and isolates TAC-optimizer bugs. The result is
written next to the input as `<name>.min.c`.

A candidate whose run on the TAC interpreter reaches the end of a
function that returns a value, other than `main`, is never kept
(`falls_off_end`, which appends a call of an undefined function to
each such body and runs the program). Using such a function's value
is undefined (C99 6.9.1p12), so every result is allowed. Without this
check, a reduction can empty a function whose result a caller still
uses, which leaves a disagreement that means nothing. The reducer doesn't rule out the other kinds of undefined
behavior an operand replacement can bring in, such as a shift by too
many places or signed overflow, so a reduced program has to be
checked for them by hand. The reducer never removes a `// expect:`
line, and it compares each candidate's results with the original's
expected value.

## `tac-passes`

`tac-passes` simulates the whole program with the TAC interpreter
after every TAC optimizer pass (the observer of the TAC optimizer's
driver, cpp/src/passes/optimization/driver.h, through
`tac_sim_modes::first_changing_pass`). It prints the first pass, and
the function, after which `main` returns something other than it did
on unoptimized TAC. The IR checks are on when `C6502_CHECK_IR=1` is
set. The interpreter (cpp/src/tac_sim.h) runs the optimizer's own
instructions and the SSA form between passes, so this works on any
program, without reducing it first.

If no TAC pass changes the result but the `-O` path is still wrong,
the bug is in `tac_to_asm` or an asm pass. Then turn off the asm
passes one at a time, by taking the call of each out of
cpp/src/passes/peephole_fixedpoint.cpp or
cpp/src/passes/optimized_asm.cpp in a build of your own, until the
result comes out right.
