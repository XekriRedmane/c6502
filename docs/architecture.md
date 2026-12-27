# Architecture

This document describes how c6502 turns a C file into 6502 code. It
covers the order of the stages, the four intermediate representations
(IRs) they pass along, the names the stages make up, and the
conventions the generated code and its runtime follow. Each section
can be read without the others, so a reader looking for one stage
can go straight to it.

The compiler is written in C++, in cpp/, whose build makes the
executable `c6502cpp`. The comments at the top of the larger files
describe their own lowerings, and the calling conventions have
[calling_conventions.md](calling_conventions.md).

## The pipeline

`c6502cpp compile` runs every stage, and `--lex`, `--parse`,
`--resolve`, `--tac`, `-S`, and `-c` stop it at the stage they name.
The labels on the arrows mark the steps that only one of the two
pipelines runs. Those steps are green when only `-O` runs them and
yellow when only the unoptimized pipeline does, and the steps that
both run are blue. Rounded boxes are files.

```mermaid
---
config:
  htmlLabels: false
  flowchart:
    htmlLabels: false
    curve: basis
    padding: 14
    nodeSpacing: 40
    rankSpacing: 40
    wrappingWidth: 400
---
flowchart TD
    classDef file fill:#eaeef2,stroke:#8c959f,color:#1f2328
    classDef both fill:#ddf4ff,stroke:#54aeff,color:#1f2328
    classDef opt fill:#dafbe1,stroke:#4ac26b,color:#1f2328
    classDef noopt fill:#fff8c5,stroke:#d4a72c,color:#1f2328

    src(["`C source file`"]):::file
    pp["`**preprocess**
    cpp/src/preprocessor.cpp, over
    the pcpp port in pcpp_*.cpp
    → text with comments removed and
    macros and includes expanded`"]:::both
    parse["`**parser::parse**
    cpp/src/parser*.cpp, with the
    LALR tables of
    cpp/generated/c99_lalr.cpp
    → c99_ast, with typedef names
    and enumeration constants
    already replaced`"]:::both
    unroll["`**unroll_program**
    cpp/src/passes/optimization_ast
    → loops marked unroll copied out`"]:::opt
    resolve["`**identifier resolution,**
    **string lifting, label resolution,**
    **loop labeling**
    → c99_ast with unique names`"]:::both
    check["`**type_checking::check_program**
    → c99_ast with a type on every
    expression, the symbol table,
    and the struct and union layouts`"]:::both
    tac["`**c99_to_tac::translate_program**
    → tac_ast`"]:::both
    ret["`**return_pointers_in_zero_page**`"]:::opt
    plan["`**plan_zero_page**
    cpp/src/passes/zp_globals.cpp
    → the runtime block's layout
    and the zero-page globals`"]:::both
    t2a["`**tac_to_asm::translate_program**
    → asm_ast with Pseudo operands`"]:::noopt
    rp["`**replace_pseudoregisters**
    each Pseudo becomes a Frame
    or Data operand, frames laid out`"]:::noopt
    peep["`**the peephole fixed point**
    cpp/src/passes/peephole_fixedpoint.cpp`"]:::noopt
    lb["`**register_promises,**
    **expand_long_branches,**
    **then place_zp_globals**`"]:::noopt
    opt["`**optimized_tac, optimized_front,**
    **and optimized_region**
    the TAC optimizer, ABI selection,
    the asm optimizer, and the asm
    passes, ending with place_zp_globals`"]:::opt
    prune["`**prune_unused_locals**
    EQU lines for slots that
    nothing names are dropped`"]:::opt
    a2["`**asm_to_asm2**
    compound instructions expanded
    → asm2_ast`"]:::both
    emit["`**asm_emit::emit_program**
    → dasm text with EQU lines and
    the link metadata comment`"]:::both
    s(["`-S: the .s file`"]):::file
    asmfile(["`.asm or .s input`"]):::file
    obj["`**the assembler**
    cpp/src/binutils/assembler.cpp
    → an ELF object`"]:::both
    ofile(["`.o input`"]):::file
    link["`**the linker**
    cpp/src/passes/linker.cpp
    → an ELF executable`"]:::both

    src --> pp --> parse
    parse -->|"-O"| unroll --> resolve
    parse -->|"no -O"| resolve
    resolve --> check --> tac
    tac -->|"-O"| ret --> plan
    tac -->|"no -O"| plan
    plan -->|"no -O"| t2a --> rp --> peep --> lb --> a2
    plan -->|"-O"| opt --> prune --> a2
    a2 --> emit
    emit --> s
    emit -->|"-c, or a link"| obj
    asmfile --> obj
    obj -->|"no -c"| link
    ofile --> link
```

`--tac` prints the TAC straight after `c99_to_tac`, or after the TAC
optimizer with `-O`, and doesn't run `plan_zero_page`. The emitted
text goes through one more rewrite, cpp/src/passes/y_peephole.cpp, which
merges neighboring `LDY #n` setups. It works on lines of text, which
is why it isn't a box of its own.

| Stage | Module | Detail |
|---|---|---|
| Preprocessing | `cpp/src/preprocessor.cpp`, `pcpp_*.cpp` | A port of pcpp. `include/` is on the search path. Flags `c6502cpp compile` doesn't know are passed to it. In `#if`, `true` is 1 and `false` is 0, as in C23, and each `_Bool` gets a warning (`cpp/src/diagnostics.h`). |
| Parsing | `cpp/src/parser*.cpp`, `cpp/generated/c99_lalr.cpp`, `cpp/src/lexer.cpp` | LALR, with the AST built as each rule reduces, so that `typedef` names are known while parsing. |
| Name resolution | `cpp/src/passes/identifier_resolution.cpp`, `string_lifting.cpp`, `label_resolution.cpp`, `loop_labeling.cpp` | string_lifting first rewrites designated initializers into positional lists (`cpp/src/passes/designators.cpp`). |
| Type checking | `cpp/src/passes/type_checker*.cpp` | Promotions, conversions, and the symbol table. |
| Translation to TAC | `cpp/src/c99_to_tac*.cpp` | The comment at the top of `c99_to_tac.cpp` maps each C construct to TAC. |
| Translation to asm | `cpp/src/tac_to_asm*.cpp` | The comment at the top of `tac_to_asm.cpp` gives each lowering and each helper's layout. |
| Pseudoregister replacement | `cpp/src/passes/replace_pseudoregisters.cpp` | Replaces each `Pseudo` operand with a concrete operand and lays out each function's frame. |
| The optimizer | `cpp/src/passes/translate_for_codegen.cpp`, `optimized_front.cpp`, `optimized_asm.cpp`, and the rest of `cpp/src/passes/` | `pass_order::listing()` (`cpp/src/pass_order.h`) gives the order of the passes, and `c6502cpp pass-order` prints it. |
| Lowering to asm2 | `cpp/src/passes/asm_to_asm2.cpp` | Expands the compound nodes, such as `FunctionPrologue` and `Ret`, into 6502 instructions. |
| Emit | `cpp/src/asm_emit.cpp` | The comment at the top of the file gives the text for each instruction. |
| Assembling | `cpp/src/binutils/assembler.cpp`, `cpp/src/binutils/elf.cpp` | The object is an ELF32 file, which `cpp/src/binutils/elf.h` describes. |
| Linking | `cpp/src/passes/linker.cpp`, `cpp/src/passes/link_layout.cpp`, `cpp/src/binutils/ld.cpp` | [linker_scripts.md](linker_scripts.md) and "Linking" below |

The simulator's harness (`build_source_sim` in
cpp/src/sim/source_sim.h) compiles the source with the same stages
(`codegen` in cpp/src/passes/codegen_stage.cpp), stopping before
`asm_to_asm2`, so that the tests run the code the command line
writes.

## The four IRs

Each IR is declared in an ASDL file, from which asdlgen
(cpp/tools/asdlgen.h) generates the C++ classes in cpp/generated/. A
sum type is `Type_<name>`, a `std::variant` of its constructors'
structs, and each constructor keeps its ASDL name.

| IR | Declared in | Made by | What it holds |
|---|---|---|---|
| `c99_ast` | `c99.asdl` | the parser | Declarations, statements, and expressions in the source's shape. The type checker fills in each expression's `data_type`. |
| `tac_ast` | `tac.asdl` | `c99_to_tac` | Three-address code, a flat list of instructions per function, whose operands are constants and named variables. The width and signedness of each variable come from the symbol table. |
| `asm_ast` | `asm.asdl` | `tac_to_asm` | One instruction for each 6502 instruction, with four compound exceptions, on byte operands. |
| `asm2_ast` | `asm2.asdl` | `asm_to_asm2` | `asm_ast` with the compound instructions expanded, so every instruction is one 6502 instruction. |

### c99_ast

A program is a list of declarations, each a `VarDecl` or a
`FunctionDecl`, and a function definition is a `FunctionDecl` with a
body. Types are `Int()`, `UChar()`, `BitInt(width, is_signed)`,
`Pointer(...)`, `Array(...)`, `FunType(...)`, and so on, with
`Const(...)` and `Volatile(...)` wrapping a qualified type. `typedef` and `enum` never reach the AST,
since the parser puts the types and values in place of the names.

### tac_ast

Every expression is flattened into instructions that write a fresh
temporary, and control flow is `Label`, `Jump`, `JumpIfTrue`,
`JumpIfFalse`, and the fused jumps the optimizer makes (`JumpIfCmp`,
`JumpIfMasked`). `&&`, `||`, and `?:` become jumps here, so no
later IR has a node for them. Every function ends in a `Ret`, and a
`Ret` of zero is added to a body that doesn't end in one. The indexed loads and
stores (`IndexedLoad`, `IndirectIndexedStore`, and the others), which
later become `abs,X` and `(zp),Y` accesses, come from `c99_to_tac`
for some subscripts and from the optimizer's recognizers for the
rest. The optimizer adds `Phi` while a function is in SSA form.

An integer in the TAC is 1 to 8 bytes. C23's bit-precise types
(`_BitInt(N)`, cpp/src/bit_precise.h) take ceil(N/8) bytes, and `c99_to_tac`
restores their padding bits after each operation and then replaces
each one with the type of its storage: a standard integer type for 1,
2, 4, and 8 bytes, and `BitInt(24)`, `BitInt(40)`, `BitInt(48)`, or
`BitInt(56)` for the other sizes, whose constants are `ConstInt24` to
`ConstUInt56`. Every pass after it handles those as whole bytes.

### asm_ast

The 6502 is an 8-bit machine, so every operand is a byte, and
`tac_to_asm` lowers each multi-byte TAC instruction as one sequence
per byte, with the carry flag passed from each byte to the next. A
multi-byte variable is a run of `Pseudo(name, offset)` operands, one
for each byte. The operands are the following.

| Operand | Addressing | Made by |
|---|---|---|
| `Imm(v)` | `#v` | `tac_to_asm` |
| `Reg(A)`, `Reg(X)`, `Reg(Y)` | a register | `tac_to_asm`, and the register allocator's coloring |
| `Pseudo(name, k)` | byte `k` of a variable, not yet placed | `tac_to_asm` |
| `Stack(k)` | `LDY #k` then `(SSP),Y` | `tac_to_asm`, for the arguments of a soft-stack call |
| `Frame(k)` | `LDY #k` then `(FP),Y` | pseudoregister replacement, for parameters and locals in the frame |
| `Data(name, k)` | `name+k`, zero-page or absolute as the address falls | pseudoregister replacement for statics, `tac_to_asm` for zp_abi slots, and the coloring for private-pool bytes |
| `ZP(addr, k)` | a zero-page byte by its number | the coloring, in a function without a private pool |
| `Indirect(k)`, `IndirectY()` | `(DPTR),Y`, with Y loaded or already set | `tac_to_asm`, for loads and stores through a pointer |
| `IndirectZp(addr, k)`, `IndirectZpY(addr)` | `(addr),Y` through a pointer kept in zero page | the peepholes |
| `IndexedData(name, k, X or Y)` | `name+k,X` or `name+k,Y` | `tac_to_asm`, from the indexed TAC instructions, and the peepholes that step an element in place (`INC`, `DEC`, and the shifts take only the X form) |
| `ImmLabelLow(name, k)`, `ImmLabelHigh(name, k)` | `#<(name+k)`, `#>(name+k)` | the address of an object |

The four compound instructions are `FunctionPrologue`, `Ret` (the
epilogue and `RTS` of a function with a frame), `AllocateStack` (the
caller's `SSP -= N` before it pushes arguments), and `DecimalArith`
(a packed BCD add or subtract, which stays one instruction so that
no pass can put code between its `SED` and `CLD`). `Phi` appears only
while the asm optimizer has a function in SSA form. `Return` is a
bare `RTS`.

### asm2_ast

`asm_to_asm2` expands the compound instructions. A `DecimalArith`
becomes `SetDecimal`, a carry setup, an `LDA`, `ADC` or `SBC`, and
`STA` for each byte, and `ClearDecimal`. `PushStatus` and
`PullStatus` keep the carry flag across a frame teardown. `Comment`
and `Blank` lay out the prologue and epilogue in the text.
`LoadAddress` stays one instruction.

## Names the stages make up

The names a stage makes up contain a character a C identifier can't
have, usually `@`, so they never collide with the program's names.

| Name | Example | Made by |
|---|---|---|
| `@N.name` | `@0.total` | identifier resolution, for every variable and parameter without linkage, including a block-scope `static` |
| `@tagN.name` | `@tag1.node` | the parser, for a struct or union tag that hides one of an outer scope, or that a type name defines in the scope of a statement or a parameter list. Identifier resolution then gives the tags of a block the form `@N.name` of a variable. |
| `%N` | `%4` | `c99_to_tac`, for each temporary, entered in the symbol table with its type |
| `str@N` | `str@0` | string lifting, for a string literal made into a static array |
| `.fn@label` | `.sum@done` | label resolution, for a `goto` label |
| `.loop@N`, `.switch@N`, `.case@N`, `.default@N` | `.loop@0_start` | loop labeling, with `_start`, `_continue`, and `_break` added by `c99_to_tac` |
| `name.k` | `@0.total.2` | the TAC optimizer's SSA versions, some of which are left after SSA destruction |
| `name.bB.vN` | `@0.total.2.b0.v1` | the asm optimizer's SSA version `N` of byte `B` |
| `__zpabi_fn__param` | `__zpabi_lt__b_0` | `cpp/src/passes/abi_selection.cpp`, a zp_abi parameter's slot, with `_k` for byte `k` of a wider one |
| `__local_fn__var` | `__local_sum__total` | `cpp/src/passes/zp_slot_naming.cpp`, a byte of a function's private pool, `__local_fn__N` for a temporary. `cpp/src/passes/address_taken_zp.cpp` adds `@2`, `@3`, and so on to an address-taken local whose name an earlier one has, such as a second compound literal. |
| `fn@ret`, `fn@tailN`, `fn@runN` | `sum@run0` | `return_in_zero_page.cpp`, `shared_tails.cpp`, and `outline_runs.cpp` in `cpp/src/passes/` |
| `fn@strN` | `say@str0` | `cpp/src/passes/string_stubs.cpp`, a stub that calls `fn` with an inline string |
| `fn@in` | `str_nth@in` | `cpp/src/passes/inline_args.cpp`, the entry that copies the constant arguments after a call's `JSR` into `fn`'s parameters and runs into `fn` |

Labels that start with `.` are local to the function's `SUBROUTINE`
in dasm, so two functions can use the same one.

## Lowering notes

These are the lowerings that a reader of the output most often has
to recognize. The comment at the top of cpp/src/tac_to_asm.cpp has
the rest.

| C | 6502 code |
|---|---|
| a multi-byte `+` or `-` | `CLC` or `SEC` once, then `LDA; ADC; STA` (or `SBC`) for each byte, low byte first. `LDA` leaves C alone, so the carry passes from byte to byte. |
| `==`, `!=` | `CMP` of each byte, the high byte first, branching out at the first difference |
| `<`, `<=`, `>`, `>=` on signed values | a subtract of each byte, then `BVC` over `EOR #$80` to correct N after an overflow, then `BMI` or `BPL`. `>` and `<=` swap the operands. Against 0, `<` and `>=` test the top byte's sign, and a branch on `>` or `<=` is `LDA top; BMI`, then `ORA` of the other bytes and `BNE` or `BEQ`. |
| the same on unsigned values and pointers | a subtract of each byte, then the carry flag |
| `*p`, `p->m` | the pointer copied to `DPTR`, then `LDY #k; LDA (DPTR),Y`. With `-O`, a pointer kept in zero page is used in place, as `(ptr),Y`. |
| `a[i]` on a static array with a byte index | `LDA a,X` (with `-O`) |
| `*`, `/`, and `%` other than the byte forms below, and a shift by a variable of 4 or 8 bytes | the operands stored in `HARGS`, `JSR` to a helper, the result loaded from `HARGS` (see "The helpers' exchange block"). A `/` and a `%` of the same operands in one straight run share one call, and read the quotient and the remainder from it. With `-O`, a few bits of the shift that lie in one byte of `x` at every count, as in `(x >> 4 * i) & 15`, are read from that byte with `LDA x,Y` and shifted in A, where an estimate finds that smaller than the call. |
| a shift by a constant | inline `ASL` and `ROL` (or `LSR`, `ROR`) chains when that's at most 8 shift instructions, by the rule of `cpp/src/passes/shift_cost.h`, otherwise the loop below for 1 or 2 bytes and a helper for 4 or 8 |
| a shift of 1 or 2 bytes by a variable | the value copied into the result, then `LDX n; CPX #0; BEQ .shift_done@N`, and `.shift_loop@N:` with an `ASL` / `ROL`, `LSR` / `ROR`, or `LDA hi; ASL A; ROR` of the result's bytes, `DEX; BNE .shift_loop@N`. The `CPX` goes after an `LDX`. |
| `/` or `%` of an unsigned byte by a constant | `LDA x; LDX #$FF; SEC; .div_loop@N: INX; SBC #c; BCS .div_loop@N`, with the quotient in X and, after `ADC #c`, the remainder in A. A `/` and a `%` of the same byte share the loop. With `-O`, a promoted byte divided by a constant from 1 to 255 is done this way. |
| a 16-bit `*` of two values from 0 to 255 | `LDA a; STA HARGS; LDA b; JSR umul8x8`, with the high byte in A and the low byte in `HARGS+1` |
| `/` or `%` of an unsigned 2- or 4-byte value by a constant from 1 to 255 | the dividend stored at `HARGS`, then `LDX #w-1; LDA #c; JSR udivmod_by8`, with the remainder in A and the quotient in place of the dividend. A `/` and a `%` of the same value share the call. |
| a call through a pointer | the pointer copied to `DPTR`, then `JSR icall`, and `icall` is `JMP (DPTR)`. The callee's arguments go on the soft stack. With `-O`, a call right before a return from a function with no frame to tear down is `JMP (DPTR)`, or `JMP (ptr)` with no copy when the pointer is in zero page or at a fixed address. A pointer in any other static object keeps the copy, because c6502's linker refuses a unit compiled with `-O` that calls through a pointer, so such a unit links only through its `-S` text and another assembler, which places that object, and nothing keeps it off an address whose low byte is $FF, where the NMOS 6502's `JMP (addr)` reads the target's high byte from the start of the page. The linker keeps every operand of `JMP (addr)` off an address whose low byte is $FF, and rejects one it can't move. |
| a static object | `Data`, with absolute or zero-page addressing, and `DC.B`, `DC.W`, `DC.L`, or `DS.B` for its storage |
| `+`, `-`, `*`, `<<`, unary `-`, or a conversion on a `_BitInt(N)` whose N isn't a multiple of 8 | the operation at the storage width, then an `AND` with the mask of the N bits, and for a signed type an `EOR` and an `SBC` of the sign bit, which copy bit N-1 into the padding. Below the top byte the mask is `$FF` and the sign bit's bytes are 0, and `-O` drops most of those bytes' instructions. |
| `*`, `/`, `%`, or a shift by a variable of a 3-, 5-, 6-, or 7-byte integer | the helper of the next of 4 and 8 bytes, each operand extended in `HARGS` (zero-filled for `*` and `<<`, by its signedness otherwise), and the low bytes of the result loaded back |
| a `<stdbit.h>` call, such as `stdc_leading_zeros(x)` | a loop between `.stdbit_body@N` and `.stdbit_test@N` that shifts a copy of `x` with `LSR` / `ROR` (or `ASL` / `ROL`) until it's zero, and counts the passes with `INC` or `DEC` of a byte (see docs/stdbit.md). A constant argument folds to its result. |
| an automatic aggregate initialized by `= {}`, or the zero bytes a shorter list leaves | the run of zero bytes cleared by constant stores when it's under 9 bytes, and otherwise by a loop, `LDY #n; .clear@N: DEY; LDA #0; STA v,Y; TYA; BNE .clear@N` with `-O`, which takes the object's address in each pass when it's in a soft-stack frame. A static one is `DS.B` in `.bss`. |
| a copy of a struct or union, by assignment, initializer, `return`, or `?:` | a loop for each 256 bytes from the source's place to the destination's when it's at least 4 bytes and neither side is a local, or when it's more than 255 bytes, `LDY #n; .copy@N: DEY; LDA a,Y; STA b,Y; TYA; BNE .copy@N` with `-O` between named objects, and `(zp),Y` for a side reached through a pointer, with no temporary of the struct's size. Otherwise a load and a store of each byte. |

## Runtime conventions

### Zero page

| Bytes | Use |
|---|---|
| `$00`-`$01` | `SSP`, the soft stack pointer |
| `$02`-`$03` | `FP`, the frame pointer |
| `$04`-`$23` | `HARGS`, the helpers' exchange block, 32 bytes |
| `$24`-`$25` | `DPTR`, the pointer scratch for `(DPTR),Y` |
| `$26`-`$7F` | globals marked `[[c6502::zeropage]]`, the globals `-O` promotes, and the slots that don't fit above `$80` |
| `$80`-`$BF` | the register allocator's caller-saved half, and the window zp_abi parameter slots come from |
| `$C0`-`$FF` | the register allocator's callee-saved half |

That's the classic layout, in cpp/src/passes/runtime_layout.cpp. When a
fixed zero-page object (`[[c6502::address(addr)]]` or
`zeropage(addr)` below `$100`) is in `$00`-`$25`, `choose_layout`
sizes `HARGS` to the bytes the program uses and moves the four
names to the lowest free bytes below `$80`. The output binds each name with
an `EQU` line, so the code never depends on the numbers. When every
function in a unit has a private pool, and always when linking, the
slots and pools come from all of `$80`-`$FF`, since no function then
keeps a value in the callee-saved half across a call. A slot that
fits nowhere in zero page goes at `$0200` up, or in a `__spill`
block in `.bss` when linking with a script.

`SSP`, `FP`, `HARGS`, and `DPTR` belong to the runtime, and the
startup code sets `SSP` before calling `__zp_init` and `main`. The
simulator's boot stub (`boot_stub` in cpp/src/sim/runtime.h) is an
example.

### The soft stack and zp_abi

[calling_conventions.md](calling_conventions.md) traces a call
through each convention, with the frame's layout, the prologue, and
the epilogue. The selection rules and the allocation of zp_abi slots
and private pools are in `cpp/src/passes/abi_selection.cpp`,
`zp_slot_allocation.cpp`, and `zp_local_allocation.cpp`, and
[leaf_zp_abi.md](leaf_zp_abi.md) describes the design of the
convention.

A zp_abi function other than `main` takes its leading integer and
pointer parameters in A and then X, as many whole parameters as fit in
the two registers, and the first one-byte integer parameter after them
in Y, unless its declaration names a register or an address for any
parameter. A `static` function takes that parameter in Y only when it
and its calls come out smaller. The rest arrive in their
`__zpabi_fn__param` slots. The callee copies a parameter that arrives
in a register into a local, `__local_fn__param`, which the register
allocator may keep in a register. A call is `LDA #3; JSR f` where an
argument in a slot takes `LDA #3; STA __zpabi_f__n; JSR f`.

### Return values

A 1-byte result comes back in A, and a 2-byte one in A (low) and X
(high). A 4-byte result comes back in `HARGS+8`-`HARGS+11`, and an
8-byte one in `HARGS+16`-`HARGS+23`, which are the slots the
floating-point helpers write their results to, so `return a + b;`
compiles with no copy of the result. A bit-precise type of 3 bytes
comes back from `HARGS+8` up, and one of 5, 6, or 7 bytes from
`HARGS+16` up. A struct or union of 1 to 3 bytes comes back with its
bytes in A, X, and Y in that order, and a wider one through a hidden
pointer to the caller's storage, passed as the first argument. Under
`-O`, a `static` function whose address isn't taken may return its
bytes in another order of those registers, which `optimized_stage`
chooses by compiling the unit with each (passes/return_order.h).
A `return_bool_in_carry` function returns its `bool` in C.

### The helpers' exchange block

A caller stores a helper's inputs at the bottom of `HARGS`, calls it,
and loads the result from the offset below. A helper other than
`udivmod_by8` leaves its inputs as they were, and any helper may use
the rest of `HARGS` as scratch.
Compiled code keeps no value in A, X, Y, `DPTR`, or `HARGS` across a
call, so a helper may overwrite all of them, and a result in `HARGS`
is read right after the call. `w` is the operand's width in bytes, 1, 2, 4, or 8, and the
helper's suffix is `8w` bits, as in `mul16`. An operand of 3, 5, 6,
or 7 bytes goes to the helper of the next of 4 and 8 bytes, extended
to that width (`odd_width_helper_op` in cpp/src/tac_to_asm_arith.cpp).

| Helpers | Inputs | Output |
|---|---|---|
| `mul8` to `mul64` | `a` at `+0`, `b` at `+w` | the low `w` bytes of `a * b` at `+2w` |
| `umul8x8` | a byte `a` at `+0`, a byte `b` in A | the 16-bit `a * b`, its low byte at `+1` and its high byte in A. It leaves Y alone. |
| `udivmod8` to `udivmod64`, `sdivmod8` to `sdivmod64` | the dividend at `+0`, the divisor at `+w` | the quotient at `+2w`, the remainder at `+3w`. The signed ones round toward zero. |
| `udivmod_by8` | an unsigned dividend of 2 to 4 bytes at `+0`, its width less one in X, and a divisor from 1 to 255 in A | the quotient in place of the dividend, and the remainder in A. It keeps the divisor at `+4`. An unsigned `/` or `%` of 2 or 4 bytes by a constant from 1 to 255 calls it. |
| `asl8` to `asl64`, `lsr8` to `lsr64`, `asr8` to `asr64` | the value at `+0`, a 1-byte count at `+w` | the result at `+w+1` |
| `fadd`, `fsub`, `fmul`, `fdiv` | `a` at `+0`, `b` at `+4` | the result at `+8` |
| `dadd`, `dsub`, `dmul`, `ddiv` | `a` at `+0`, `b` at `+8` | the result at `+16` |
| `flt`, `fle`, `dlt`, `dle` | as the arithmetic helpers | 1 or 0 in one byte at `+8` or `+16` |
| `i2f`, `u2f`, `l2f`, `ul2f`, `ll2f`, `ull2f` and the `2d` forms | a 2-, 4-, or 8-byte integer at `+0` | the `float` or `double` right after it |
| `f2i`, `f2u`, `f2l`, `f2ul`, `f2ll`, `f2ull` and the `d2` forms | a `float` or `double` at `+0` | the integer right after it, truncated toward zero |
| `f2d`, `d2f` | the value at `+0` | the result at `+4` or `+8` |
| `bin16_to_bcd` | a 2-byte value at `+0` | its five decimal digits in packed BCD at `+2`-`+4`, the ones in the low nibble of `+2` and the ten-thousands in the low nibble of `+4`. It shifts a copy of the value in `+5`-`+6`. |

`icall`, the trampoline for calls through a pointer, is
`JMP (DPTR)`.

`inline_str_arg` and `inline_str_ret`, which a function with an
`[[c6502::inline_arg(text)]]` parameter calls as it starts and before each
return, touch no byte of `HARGS`. The first returns the address of the
string after the caller's `JSR` in A and X and leaves Y alone, and the
second moves the function's return address past the string, using
`DPTR` to scan it ([calling_conventions.md](calling_conventions.md),
"Strings after the JSR").

`inline_args`, which the entry `fn@in` of a function with
`[[c6502::inline_arg]]` value parameters calls in the helper form,
takes its inputs from the bytes after its own `JSR`, the count n and
then the zero-page address of each parameter byte. It copies the n
bytes after the `JSR` that called `fn@in` to those addresses, and
moves both return addresses past the bytes they pass. It uses `DPTR`
to read both, counts the bytes in `HARGS+0`, and leaves A, X, and Y
as they were ([calling_conventions.md](calling_conventions.md),
"Values after the JSR").

The layouts above are the ones the simulator's hooks read
(cpp/src/sim/runtime.h),
and the 6502 helpers of cpp/src/rtlib/helpers.cpp, which the linker
adds to a program from the runtime library, follow them too.
`helper_footprints` in cpp/src/passes/zp_globals.h gives how many
bytes of `HARGS` each of the 6502 helpers touches, and a helper written
outside the repository and given with `--defsym` has to stay within
those footprints,
because `choose_layout` sizes a moved `HARGS` by them.

## Output format

`asm_emit` writes dasm's syntax. Each function is its name as a label
and a `SUBROUTINE` line, then its instructions, with labels in column
1, opcodes in column 4, and operands in column 10. Before the code
come the `EQU` lines that bind the runtime's names and the slot
symbols, and, with `-O` or `-c`, the link metadata block between
`; @zp-link-meta-begin` and `; @zp-link-meta-end`. The assembler keeps
that block in each object's `.c6502.link` section, and the linker
allocates zero page from it.

## Linking

Each object holds one section for each function and object, its
symbols, its relocations, the link metadata, and the assembly text it
came from (`cpp/src/binutils/elf.h`). The
linker treats every unit's zero-page slots as unplaced and places
them again for the whole program, in this order.

```mermaid
---
config:
  htmlLabels: false
  flowchart:
    htmlLabels: false
    curve: basis
    padding: 18
    nodeSpacing: 40
    rankSpacing: 36
    wrappingWidth: 400
---
flowchart TD
    classDef file fill:#eaeef2,stroke:#8c959f,color:#1f2328
    classDef step fill:#ddf4ff,stroke:#54aeff,color:#1f2328

    objs(["`the units' ELF objects`"]):::file
    lib["`**runtime_library**
    cpp/src/passes/runtime_library.cpp
    the runtime helpers the units call
    and nothing defines, assembled into
    one more unit, runtime.o`"]:::step
    names["`**rename_locals, merge,**
    **validate_eligibility**
    internal names that two units share
    renamed, every unit's link metadata
    merged, zp_abi and pool eligibility
    checked for the whole program`"]:::step
    zp["`**choose_layout, place_zp_objects**
    the runtime block's layout chosen,
    then the zero-page objects placed`"]:::step
    slots["`**allocate_zp_slots,**
    **allocate_function_locals**
    zp_abi slots and private pools
    allocated over the whole call graph,
    from $80-$FF and then the free
    bytes below $80`"]:::step
    asm["`**reassemble**
    units that reached a name in zero
    page that the program puts above $FF
    assembled again from their text`"]:::step
    relax["`**ld::relax, merge_identical,**
    **make_split_tables**
    absolute operands the program puts
    in zero page shortened, duplicate
    tables kept once, and tables in
    byte planes made`"]:::step
    own["`**the linker's own unit**
    __zp_init, with the startup copies
    and clears of a script, and __spill`"]:::step
    lay["`**link_layout::lay_out**
    sections laid out by the script,
    or by default_script from $0800`"]:::step
    exe["`**cpp/src/binutils/ld.cpp**
    relocations applied and the ELF
    executable written, with main
    as its entry`"]:::step
    objs --> lib --> names --> zp --> slots --> asm --> relax --> own --> lay --> exe
```

The runtime library's unit holds only the helpers some unit calls and
none defines, which `--defsym` doesn't give either, and the helpers
those call. Its link metadata gives the `HARGS` bytes they touch, so
the block the linker chooses is large enough for them. A script
places their sections as `runtime.o(.text)` or with a pattern such as
`*(.text)`, and without one they follow the program's code in
`.text`.

The simulator runs the executable (cpp/src/sim/harness.h). A program
linked with the simulator's helper addresses (`sim::defsym_args`)
calls the simulator's copies instead of holding its own.
