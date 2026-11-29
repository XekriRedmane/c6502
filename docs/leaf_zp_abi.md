# Design of the zp_abi calling convention

Under zp_abi, each parameter byte of a function has a fixed zero-page
address, or arrives in a register, and the call needs no soft-stack
frame. The caller writes each argument byte where the callee reads it,
and neither side changes `SSP` or `FP`. When the function's locals
also fit in zero page, its prologue and epilogue are empty, and the
function is its body followed by `RTS`.

Under `-O`, every function that qualifies gets the convention, and
`[[c6502::zp_abi]]` on a declaration makes it a requirement, so that a
function that doesn't qualify is a compile error. Without `-O`, every
call uses the soft stack, except for a call to a zp_abi routine at a
fixed address. [calling_conventions.md](calling_conventions.md)
describes both conventions for users, and [Default zp_abi calling
convention](optimizations/zp_abi.md) gives the rules for which
functions qualify and what the convention saves. This document
describes how the stages of the compiler carry the convention from
the selection to the final code.

## Why

A soft-stack call costs the caller a 16-bit subtract from `SSP` and an
`LDY` and a `STA (SSP),Y` for each argument byte. The callee's
prologue saves `FP` and points it at the new frame, its epilogue
undoes that, and each parameter read is an `LDY #off` or `INY`
followed by a 5-cycle `LDA (FP),Y`. A parameter in a zero-page byte
is read with a 2-byte, 3-cycle instruction, and the call itself is a
store per argument byte and a `JSR`.

## ParamLayout

Each function's convention is a `ParamLayout`
([cpp/src/passes/abi_selection.h](../cpp/src/passes/abi_selection.h)),
which is one of two shapes.

```
ParamLayout = SoftStackLayout | ZpLayout

SoftStackLayout     Each parameter byte sits in the callee's frame,
                    and the caller pushes the arguments.

ZpLayout            One entry per parameter byte, low byte of the
                    first parameter first:
                      slot_symbols[i]     the byte's slot,
                                          __zpabi_<fn>__<param>, with
                                          _0, _1, ... for a wider one
                      addrs[i]            the address the allocator
                                          gives the slot
                      param_registers[i]  "A", "X", or "Y" for a byte
                                          that arrives in a register
                      pinned[i]           the address that
                                          [[c6502::zeropage(addr)]]
                                          fixes the byte at
```

`select_abi` returns an `Abi`, a map from each function's name to its
`ParamLayout`. A function with no entry, such as an extern that can't
have the convention, is called on the soft stack.

## Where it runs

```
c99_to_tac
    |
    v
TAC optimizer
    |
    v
select_abi, then allocate_zp_slots      -O only
    |
    v  TAC unchanged, plus the Abi map
tac_to_asm                              call sites and register parameters
    |
    v
asm SSA optimizer and register allocation
    |
    v
replace_program_bare_exit               parameter bytes resolved to slots
    |
    v
prologue_synthesis                      frame left out when none is needed
```

The TAC is the same with either convention. The map travels beside
it, and each pass that depends on the convention reads it, so nothing
in the TAC has to record a calling convention.

## The caller's side

`translate_function_call` in cpp/src/tac_to_asm_calls.cpp looks up the
callee's layout. For a `SoftStackLayout` it emits an `AllocateStack`
and a store into the new frame for each argument byte. For a
`ZpLayout`, `zp_arg_writes` emits a `Mov` for each argument byte and
no `AllocateStack`.

A byte that the callee takes in its slot becomes `Mov(src,
Data(slot))`. A source can be in a zero-page byte that is another
argument's destination, as when a function passes its own two
parameters on in the other order. The slot writes are therefore
ordered as a parallel copy, by `order_parallel_copies` in
[cpp/src/passes/optimization_asm/parallel_copies.h](../cpp/src/passes/optimization_asm/parallel_copies.h),
which breaks a cycle of writes with a temporary. A byte that is
already in the callee's slot isn't copied.

A byte that the callee takes in a register becomes `Mov(src, Reg)`,
after all the slot writes, so that the ordering of the slot writes
never meets a register destination. X and Y are loaded before A,
since each of them is loaded through A (`LDA src; TAX`). The `Call`
lists the registers the callee reads, so that liveness counts the
loads into them as read.

A call through a pointer passes its arguments on the soft stack,
because the target's layout isn't known where the call is compiled. A
function whose address is taken anywhere, in its own body included,
can be called that way, so it keeps the soft stack
(`abi_selection::address_taken`).

## The callee's side

`tac_to_asm` lowers a reference to a parameter as a `Pseudo`, the
same with either convention. `replace_program_bare_exit` resolves the
`Pseudo` of a zp_abi parameter byte to `Data` of that byte's slot
symbol, the name the caller wrote to, and the output binds each slot
symbol to its address with an `EQU` line. A soft-stack parameter
resolves to its `Frame` offset instead.

A parameter that arrives in a register has no slot that the body
reads. The function's first instructions copy it into a local of its
own (`register_param_locals` in cpp/src/tac_to_asm.cpp), the copies
from A first, and the register allocator keeps that local in the
register when the body allows. A `zeropage(addr)` parameter is read
at its address, and the function copies it into a local first when
something it calls might store an argument at the same bytes
(`pinned_param_locals`).

The asm register allocator keeps each function's body values off its
own parameter bytes and off the parameter bytes of every zp_abi
function it calls (`blocked_addrs_for` in
[cpp/src/passes/optimization_asm/optimizer.h](../cpp/src/passes/optimization_asm/optimizer.h)).
An argument store before a call therefore can't overwrite a value
that is live across it.

## Which bytes the slots get

`allocate_zp_slots` walks the call graph of the zp_abi functions,
callers before callees, and gives each function the lowest run of
bytes in `$80`-`$BF` that none of its transitive callers uses. Two
functions where neither can reach the other may share bytes, since
they never run at the same time. So a zp_abi function may call other
functions, as long as no call can reach the function again. A
recursive function would overwrite its own arguments, so it keeps the
soft stack. When `$80`-`$BF` has no run that is long enough, the slots
go at `$0200` or above, and the same loads and stores assemble in
their absolute form. The linker allocates the slots again for the
whole program, from the call graph that each object file records.

A function whose parameters take more than 64 bytes, the size of
`$80`-`$BF`, keeps the soft stack. No layout puts the first parameters
in zero page and the rest on the soft stack.

## The frame

A zp_abi function has no soft-stack argument bytes. Its locals go in
its private pool in zero page ([Private local
pools](optimizations/zp_local_pools.md)) when they fit, and then it
has no frame-resident locals either. `replace_program_bare_exit`
returns each function's frame dimensions, the soft-stack argument
bytes, the frame-resident local bytes, and the callee-saved zero-page
bytes, and [prologue synthesis](optimizations/prologue_synthesis.md)
adds a prologue and an epilogue only when one of them is nonzero. A
zp_abi function whose locals don't all fit still gets a frame for
them, and its callers still save the argument pushes.

## The annotation

```c
[[c6502::zp_abi]] int g(int x);

[[c6502::zp_abi]]
int g(int x) {
    return x + 1;
}
```

The attribute goes before the declaration specifiers, as above, or
right after the function's name, as in `int g [[c6502::zp_abi]] (int
x);`. A header that declares the function with the attribute gives
every unit that includes it the same convention. When a function
marked `zp_abi` doesn't qualify, `select_abi` reports an
`AbiSelectionError` that names the function and the reason.
