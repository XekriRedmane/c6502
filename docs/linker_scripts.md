# Linker scripts and sections

A program compiled from several source files is linked by
`c6502cpp compile` from their objects. Given a linker script with `-T`, the
linker places the program in memory: which code and data go in ROM
and which in RAM, at what addresses, with what alignment. The script
language is a subset of GNU ld's, so a script written for a GCC
toolchain mostly reads the same.

```sh
cpp/build/bin/c6502cpp compile -O -c main.c io.c   # main.o and io.o
cpp/build/bin/c6502cpp compile -T prog.ld main.o io.o -o prog
cpp/build/bin/c6502cpp objdump -h prog             # where each section went
```

The output is an ELF executable with a loadable segment for each output
section, at its load address. Without `-T`, `.text`, `.rodata`,
`.data`, and `.bss` follow each other from `$0800`, and any other
section comes after them; `-Ttext=ADDR` starts `.text` at `ADDR`
instead.

## Sections

Every function and every object with static storage is placed in a
*section*, named the way GCC names them:

| What | Section |
|---|---|
| a function | `.text` |
| a `const` object, and a string literal | `.rodata` |
| an object whose initial value is all zero, such as `int count;` | `.bss` |
| any other object | `.data` |

`[[c6502::section("name")]]` puts a function or object in a
section of your own:

```c
[[c6502::section(".text.boot")]] void reset(void);
const uint8_t font [[c6502::section(".rodata.font")]][768] = { ... };
uint8_t buffer [[c6502::section(".page")]][256];
```

A section name is letters, digits, `_`, and `.`. Every declaration
that names a section has to name the same one. The attribute goes on
a function or an object with static storage, not on an automatic
local, and not with `zeropage` or `address`, which place a name
themselves. A zero-page object has no section; the linker places
those separately ([attributes.md](attributes.md)).

## A script

```
MEMORY
{
    ram (rwx) : ORIGIN = 0x0800, LENGTH = 0x5800
    rom (rx)  : ORIGIN = 0x8000, LENGTH = 16K
}

SECTIONS
{
    .text : { *(.text.boot) *(.text .text.*) } > rom
    .rodata : { *(.rodata .rodata.*) } > rom
    .page ALIGN(256) : { *(.page) } > rom
    .data : { *(.data .data.*) } > ram AT> rom
    .bss (NOLOAD) : { *(.bss .bss.*) } > ram
    .vectors 0xFFFA : { KEEP(*(.vectors)) }
    __free_ram = ADDR(.bss) + SIZEOF(.bss);
}
```

`MEMORY` names regions with their first address and size. `SECTIONS`
lists the *output sections* in order. Each one collects the input
sections whose names match its patterns, in the order the patterns
are written, and within one pattern in the order of the input files
and of the items in each file. A function or object goes in the first
output section that matches it, so `*(.text.boot)` before
`*(.text .text.*)` puts the boot code first. An item that no output
section matches is a link error.

An output section goes:

- at the address written after its name (`.vectors 0xFFFA`),
- or else, with `> region`, right after the region's previous output
  section, starting at the region's origin,
- or else right after the previous output section.

`ALIGN(n)` after the colon rounds that address up to a multiple of
`n`, a power of two. `AT> region` gives the section a *load address*
in another region: its bytes are stored there, and its code runs at
the first address. `(NOLOAD)` puts no bytes in the program; such a
section can only hold `.bss`-style items, whose initial value is all
zero.

## Overlays

A program larger than memory loads parts of itself over one another
as it runs. Each part that takes another's addresses is an *overlay*,
and every overlay is linked in the one link with the rest of the
program, so that all of them call the same copy of the shared code and
agree on its zero page. `OVERLAY` lists the parts that are never in
memory together, each a *member* with a name and braces around output
sections:

```
SECTIONS
{
    .text : { main.o(.text) io.o(.text) runtime.o(.text) } > ram
    OVERLAY
    {
        town
        {
            .town 0x4000 : { town.o(.text .rodata .data .bss) }
            .town_more : { town_map.o(.rodata) } > high
        }
        dungeon
        {
            .dungeon 0x4000 : { dungeon*.o(.text .rodata .data .bss) }
        }
    }
    .bss (NOLOAD) : { *(.bss) } > ram
}
```

A member holds whatever `SECTIONS` holds, other `OVERLAY`s included.
An `OVERLAY` inside a member describes parts that are loaded while
that member is in memory. Every member starts from the regions' next
free addresses as they were where its `OVERLAY` begins, so `.town_more`
and a section of `dungeon` with `> high` would both start where the
section of `high` before the `OVERLAY` ended. After the `OVERLAY`, a
region's next free address is the highest that any member left.

The program loads a member's sections by its own means, such as
reading a file. A section in a member may still have a load address
(`AT` or `AT>`), which places its bytes in the file that holds the
member, but `__zp_init` doesn't copy a member's sections to where
they run, since the member may not be in memory when the program
starts.

GNU ld's `OVERLAY` has a different form, whose members are single
output sections that start at one address. A program that keeps
several sections at fixed addresses in each part, and loads one part
inside another, can't be described in it, so c6502 reads its own form
and refuses GNU's.

The linker checks three things about members.

- Two output sections that share an address, at their run addresses
  or at the load addresses of two sections with `AT`, fail the link
  unless they're in two members of one `OVERLAY`. A section's load
  bytes may lie where another section runs, as when a program copies
  part of its file elsewhere before it loads the next file over it.

  ```
  c6502: link error: output sections .town ($4000-$40FF) and .data ($4080-$408F) overlap. Only the sections of two members of one OVERLAY, which are never in memory together, may share addresses
  ```

- A reference from one section to a name defined in another fails the
  link unless the second section is in memory whenever the first is:
  outside every `OVERLAY`, or in the same members as the first, or in
  members the first is inside. So the members may call the code
  outside them, and that code can't call into a member.

  ```
  c6502: link error: town.o refers to `fight` from output section .town in OVERLAY member `town`, and output section .dungeon, which holds `fight`, is in OVERLAY member `dungeon`. The two members are never in memory together
  ```

- `__spill`, the block that holds the parameter and local bytes that
  don't fit in zero page, has to be outside every `OVERLAY`, since a
  function anywhere may use it.

A program enters a member through an address it doesn't name, such as
a jump to the address an overlay loads at, and the linker can't see
those calls. So the zero-page bytes of a function in a member are its
own while any function outside the member is running: they're never
the bytes of a function outside the member, and the usual sharing
between functions that never call each other applies only among the
functions of one member, and among those outside every `OVERLAY`. A
function in one member and a function in another member of the same
`OVERLAY` may have the same bytes, since they're never in memory
together. The tables of row addresses that the linker keeps one copy
of (below) are merged only into a copy that is in memory whenever the
merged one is.

A zero-page global belongs to the members that every unit naming it
lies in, and two globals of two members of one `OVERLAY` may have the
same bytes.

Loading a member's file sets neither its zero-page globals nor its
`NOLOAD` sections, and `__zp_init` writes neither, since the member
may not be in memory when the program starts. So for each member, the
linker writes a routine named `__init_` and the member's name, such as
`__init_town`, which stores the initial value of each zero-page global
whose innermost member is that member, a global with no initializer
taking zero, and clears the member's `NOLOAD` sections. The member's
code declares the routine and calls it where the member starts, each
time the program loads the member, so that the member starts with the
values it would have if zero page were part of its file. A global of
an outer member keeps its value while an inner member comes and goes.
The routine clears memory through the first four bytes of `HARGS`, as
`__zp_init` does, and changes A and Y.

```c
void __init_town(void);

void town_entry(void)
{
    __init_town();
    /* ... */
}
```

The routine is in a section `.text.__init_town` of an object with the
path of the first unit that names it, so a pattern for that unit's
`.text.*` places it with the caller. A pattern that names the section,
such as `town_main.o(.text.__init_town)` in an output section outside
the `OVERLAY`, places it anywhere that's in memory whenever the member
is. A member with nothing to set gets a routine only when some unit
names it, and that routine is a lone `RTS`.

A member with something to set fails the link when no unit names its
routine, and two members of one name fail it, since their routines
would have the same name.

```
c6502: link error: OVERLAY member `town` has zero-page objects with initial values (`count`), which loading the member doesn't set, and no unit calls `__init_town`, the routine the linker writes to set them. Call it where the member starts
c6502: link error: two OVERLAY members are named `town`, so their routines that set their initial values would both be `__init_town`
```

`c6502cpp objcopy` writes the bytes of chosen output sections as a
file of their own, from the lowest load address of the sections to the end
of the highest, with zero bytes in the gaps, so that each part of the
program becomes the file the program loads:

```sh
cpp/build/bin/c6502cpp objcopy -O binary -j .town game.elf TOWN
```

## Functions that fall into each other

Hand-written 6502 code often ends one routine where the next begins,
so that the first runs into the second without a `JMP`. Zork's
`read_next_sector` sets the buffer and runs into
`inc_sector_and_read`, which steps the sector and runs into
`read_from_sector`. In C each one is a function that ends by calling
the next, `return inc_sector_and_read();`, which the compiler turns
into `JMP inc_sector_and_read`.

Within an output section, the linker puts each function that ends
with a `JMP` to another function of the section right before that
one, and drops the `JMP`. When several functions end by jumping to
the same one, the first of them in the section's order is the one
placed in front of it, and the others keep their `JMP`s. A chain of
such functions is laid down where its first function would have
been. Apart from these chains, the only functions that move are those
the linker reorders to keep loops off the ends of pages, which a
section below describes. A function whose jump would close a loop,
such as two functions that each end by jumping to the other, keeps its
`JMP`. No item moves across an assignment inside the section
(`. = ...` or `sym = .;`), since an assignment marks an address.

A hand-written assembly file has no link metadata, so nothing tells
the linker which of its functions run on into the next with no `JMP`.
Its functions keep their order and the places the script gives them,
and nothing goes between two that are neighbors. A function of another
file that ends with a `JMP` to the first of them still moves in front
of them and loses the `JMP`, and the last of them still loses a `JMP`
to a function that may move, which then follows it. A chain that holds
them is laid down where they are. A `.s` file that `-S` writes holds
its link metadata as comments, which assembling it keeps, so its
functions move as a compiled file's do.

Under `-O` the compiler makes the same pairs inside each file before
the link, from the functions that end with a `JMP` to a function of
the same file and section, and drops their `JMP`s from the object. It
chooses among several functions that jump to one so as to make as
many pairs as it can, and otherwise takes the first in the file. The
object's link metadata names each pair, and the linker keeps the two together
and puts no other function in front of the second. The linker then
joins the chains of different files, and the functions the compiler
left out.

In Zork's interpreter (examples/zork) this removes 28
`JMP`s, 84 bytes. Two of the pairs are functions of different units:
`print_obj` in `objects.c` falls into `print_zstring` in `zstring.c`,
and `store_and_branch_on@tail0`, the tail that `store_and_branch_on`
in `objects.c` shares with another function and falls into, falls
into `branch` in `decode.c`.

Moving a function changes its address. For a section whose order
matters, `(NOREORDER)` after the section's name keeps the order that
the files give, and then only a function already right before the one
it jumps to loses its `JMP`.

```
.text (NOREORDER) : { *(.text .text.*) } > rom
```

`(NOREORDER)` isn't part of GNU ld's script language. A file compiled
with `-O` gives its functions in the order the compiler chose, so a
function whose place within a file matters, such as the entry of a
boot sector, goes in a section of its own.

## Loops kept in one page

A loop marked `[[c6502::keep]]`, such as a delay loop, has to lie in
one 256-byte page, with the address after its last instruction
([attributes.md](attributes.md#keep) gives the reason). The object
marks each such loop's bytes, and when a function's loop would cross
a page where the function falls, the linker puts zero bytes in front
of the function, the fewest that move the loop into one page. A chain
of functions that fall into each other moves as one, with the bytes in
front of its first function. The bytes count in the output section's
size, and are never run, since the item before them doesn't fall into
the next one.

The linker doesn't move the first item of an output section, nor the
first item after an assignment, since the script gives its address.
A loop there that crosses a page fails the link, and so does one of
256 bytes or more:

```
c6502: link error: the 1st `keep` loop of `f` (u.o) runs from $08FC to $0902, across a page, and the linker can't move `f` from $08F8, where it starts output section .text or follows an assignment. A `keep` loop has to lie in one page, with the address after its last instruction, so that none of its branches takes the extra cycle of crossing a page. Put something else in front of it in the script
```

`(NOREORDER)` doesn't change any of this, since the padding moves
items without reordering them. A section that the padding runs past
the end of its region, or past an address that a later `. = ...` in
the section gives, fails the link with a message that gives the
padding's size.

## Aligned objects

An object with an alignment above 1
([language.md](language.md#alignas-and-alignof)) is an input section
whose ELF alignment is the object's, which `objdump -h` shows for the
object file. The linker puts zero bytes in front of the object, the
fewest that bring its run address to a multiple of its alignment, and
the bytes count in the output section's size, as the padding for
`keep` loops does. The load address of a section with `AT` or `AT>`
isn't aligned, since the program reads the object only where it runs.
An output section that follows the previous section of its region, or
the previous output section, starts where that one ends, so an aligned
first item of the section gets the padding at the section's start.

The linker doesn't move the first item of an output section whose
address the script writes, nor the first item after an assignment
inside a section, and an aligned object there that isn't at a multiple
of its alignment fails the link. An assignment that only sets a symbol
counts too, so a script that writes `start = .;` in front of an aligned
object writes `. = ALIGN(n);` before that, which puts the symbol and
the object at the same address.

```
c6502: link error: `tbl` has the alignment 256, and the linker can't move it from $3001, where it starts output section .data or follows an assignment, to a multiple of 256. Give the section an aligned address, or put something else in front of it in the script
```

Padding that runs a section past the end of its region, or past an
address that a later `. = ...` in the section gives, fails the link as
the padding for `keep` loops does. `(NOREORDER)` doesn't change any
of this. A link without a script lays the sections down from `$0800`
and aligns the objects the same way. An output section of the
executable has the alignment 1 in `objdump -h`, since its address
comes from the script or from the link's origin, and only the objects
in it are aligned.

A unit whose `extern` declaration gives an alignment records it in its
link metadata, and the link fails when the definition in another unit
has a weaker one. When the name is a label of a hand-written assembly
file, a symbol of the script, or a `--defsym`, the link fails when its
address isn't a multiple of the alignment.

```
c6502: link error: `table` is declared in user.o with the alignment 256, and its definition in weak.o has the alignment 1. Give the definition the declaration's alignment (C23 §6.7.6p8)
```

A `.s` file that `-S` writes holds the alignments in its link
metadata, with or without `-O`, so assembling it keeps them. A
hand-written assembly file has no link metadata, so its objects are
aligned to 1.

## Loops kept off the ends of pages

Any taken branch whose target is on another page than the instruction
after it takes a cycle more, so a loop whose branch back crosses a page
pays that cycle on every pass. Where a function falls decides which of
its branches cross, and the linker chooses the order of the functions
it's free to reorder so that fewer of the branches in loops cross. It
adds no bytes to do this, since under `-O` size comes first.

The linker has no profile of the program, so a file compiled with `-O`
weighs each conditional branch by the loops around it, in a `branches`
record of its link metadata. A branch's depth is the number of loops
that hold both the branch and its target. A branch in no loop weighs
nothing, a forward branch at depth 1 weighs 1, a backward branch, which
a loop takes on every pass but its last, weighs twice as much, and each
level of nesting multiplies the weight by 8, up to a depth of 6. A `.s`
file that `-S -O` writes holds the records too, and assembling it keeps
them. A file compiled without `-O` has none, so the linker reorders
nothing for the loops of a program whose files are all compiled
without `-O`. A hand-written assembly file has no link metadata at
all, and its functions stay where the script puts them, as the section
on functions that fall into each other gives.

The linker moves only whole chains of functions that fall into each
other, so every `JMP` it drops stays dropped, and it moves a chain only
among the chains around it that come from the same input statement of
the script. An object, a function with a `keep` loop or with the
pointer of a `JMP (addr)`, a function of a hand-written assembly file,
and the first item of an output section or after an assignment, stay
where they are, and the chains between two of them take the same bytes
in any order, so nothing else moves. A `(NOREORDER)` section keeps its
order.

The search starts from the script's order and, up to 64 times, makes
the best of the moves it tries while one of them lowers the crossing
weight. A move takes one chain out and puts it back at another place.
Only a move that shifts a chain with a crossing branch can lower the
weight, and the search tries moving each such chain to every place,
and every other chain to just before or just after it. It doesn't try
moving a chain from one side of such a chain to a place farther on the
other side, so it can stop while a move of that kind would still lower
the weight. A run of chains in which no branch crosses a page keeps
its order.

In Ultima I (examples/ultima1), the order takes the cycles that the
five game sessions spend on taken branches crossing a page in the C
code from 2,091,228 to 13,746. Two branches of one loop in `anim_frame`
had 1,952,161 of them.

## What's supported

- `MEMORY` regions, `name [(attrs)] : ORIGIN = n, LENGTH = n`, also
  spelled `org`, `o`, `len`, `l`. The attributes are ignored.
- Output sections, `name [address] [(NOLOAD)] : [AT(address)]
  [ALIGN(n)] { ... } [> region] [AT> region]`, with `(NOREORDER)` in
  place of `(NOLOAD)` to keep the order of its functions.
- Inside one: `file(pattern ...)`, `KEEP(file(pattern ...))` (the same,
  since nothing is discarded), symbol assignments, and `. = expr`,
  `. += n` to skip ahead. Patterns use `*`, `?`, and `[...]`. `file`
  is `*` for every input, or a pattern matched against an input
  file's name without its directory, so `zstring.o(.text)` takes
  only that unit's code. A C source or `.asm` file given to the link
  goes by its object's name, `zstring.o` for `zstring.c`.
  examples/zork/interpreter.ld puts the six units that run
  on every Z-machine instruction in the low region this way.
- Symbol assignments `sym = expr;` and `PROVIDE(sym = expr);`, inside
  output sections or between them.
- `OVERLAY { name { ... } ... }` around output sections, assignments,
  and other `OVERLAY`s, as "Overlays" describes.
- Expressions: numbers (`0x` hex, decimal, `K` and `M` suffixes),
  symbols, `.`, `+ - * / & | ^ << >>`, unary `-` and `~`, parentheses,
  `ALIGN(n)`, `ALIGN(expr, n)`, `ORIGIN(region)`, `LENGTH(region)`,
  `ADDR(section)`, `LOADADDR(section)`, and `SIZEOF(section)`.
- Comments `/* ... */` and `//`.

`ENTRY`, `INCLUDE`, `/DISCARD/`, `FILL`, `BYTE`, `SORT`, and `. =`
between output sections are errors.

Every output section's bytes, at its run address and at its load
address, must lie in the 6502's 64K, $0000-$FFFF. A section that
starts below $0000 or runs past $FFFF is an error, such as `section
.bss runs at $1AF1 with 480000 bytes, outside the 6502's address space
($0000-$FFFF)`. An empty section may start at $10000, so the sections
after one that fills memory to the top are no error. Without a script,
an origin (`-Ttext=ADDR`) outside $0000-$FFFF is an error too.

## The runtime library

A multiplication, a division or remainder, and a shift by a variable
count compile to calls of the runtime's helpers, such as `mul16`,
`sdivmod16`, and `asl8`. The linker adds the helpers a program calls
from the runtime library (cpp/src/passes/runtime_library.cpp), as a GCC
toolchain adds routines from libgcc. Only those go in the program,
together with the helpers they call (`sdivmod16` calls `udivmod16`).
The library is one more input file to the link, named `runtime.o`,
with each helper a function in `.text`, so a script places the
helpers by that name:

```
    .runtime : { runtime.o(.text) } > rom
```

A pattern that takes every file's code, such as `*(.text .text.*)`,
takes them too, and a script with neither fails the link on the
first helper it leaves out:

```
c6502: link error: no output section in the script takes `udivmod16` (section .text, runtime.o)
```

Without a script, the helpers follow the program's code in `.text`. A
function that ends with a jump to a helper falls into it when the two
end up next to each other, as with any two functions.

A helper that an assembled file defines, or whose address `--defsym`
gives, isn't taken from the library. That's how the tests run a
program on the simulator's copies of the helpers
(`sim::defsym_args`). A C function with a helper's name, `static` or
not, fails the link, since the compiled calls of the helper would
reach the function, which doesn't take its arguments where the
helper's callers put them:

```
c6502: link error: tm_math.o defines a function `mul16`, which has the name of the runtime helper `mul16` that the compiler calls, so the compiled calls of the helper would reach the function. Rename the function
```

The
helpers for floating point, for 64-bit integers, and for calls
through a pointer have no 6502 code yet, so a program that calls one
links only when `--defsym` gives its address:

```
c6502: link error: a.o: undefined symbol `fadd` (a runtime helper that has no 6502 code in the runtime library yet, so give its address with --defsym)
```

The helpers work in `HARGS`, at the address the linker gives it, and
the linker makes the block as large as the largest of the helpers in
the program needs.

## Symbols

Each output section defines `__name_start` and `__name_end` (its run
addresses), `__name_load` and `__name_load_end` (its load addresses),
and `__name_size`, with the section's dots turned into underscores:
`.text.boot` gives `__text_boot_start`.
`ADDR`, `LOADADDR`, and `SIZEOF` in the script use them, and so can
assembly or C code that declares them `extern`.

## Startup

The boot code calls `__zp_init` before `main` (it initializes the
zero-page globals). With a script, `__zp_init` also copies each
section with `AT>` or `AT(...)` from its load address to its run
address, and fills each `NOLOAD` section with zeros, leaving out the
sections of `OVERLAY` members, which each member's `__init_` routine
clears ("Overlays"), so `.data` in
ROM and `.bss` in RAM hold the values C expects when `main` starts.
The copy uses `DPTR` and the first four bytes of `HARGS`.

## How it works

Each function and object is a section of its own in its object, with
its size, so the linker computes every address itself: a section in a
region starts at the end of the region's previous section, and its
items follow each other. A section that runs past the end of its
region, or whose load bytes run past the end of its load region,
fails the link:

```
c6502: link error: section .text runs past the end of region rom by 12 bytes
```

Before laying the program out, the linker gives each instruction the
addressing mode the program's addresses call for. An absolute operand
the program puts in zero page, such as a global that another unit
moved into zero page, gets its zero-page form, one byte shorter
(`ld::relax` in cpp/src/binutils/ld.h), and a unit that reached a name in zero page
that the program puts above $FF is assembled again from the text the
object keeps. Then it applies each relocation. A segment of the
executable runs at its section's run address and is loaded at its
load address, which is how `.data` goes in ROM to be copied to RAM.

`c6502cpp objdump -D` writes the executable as dasm source, each
output section a `SEG` (`SEG.U` for `NOLOAD`) with its `ORG`, and a
`RORG` for a section with a load address. examples/zork/interpreter.asm
is that listing of Zork's linked interpreter.

## Zero page

The linker lays out zero page for the whole program too. It puts the
runtime's block (`SSP`, `FP`, `HARGS`, `DPTR`) around every file's
fixed zero-page objects, with `HARGS` as large as the largest any file
needs, then the zero-page globals, then the functions' parameter and
local bytes, which may use any free byte from `$80` up, and then any
free byte below `$80`, around the runtime's block and every
zero-page object. A program whose headers reserve most of `$80`-`$FF`,
as examples/zork's does for Zork's own zero page, keeps
its parameters and locals in zero page that way. A parameter or
local that doesn't fit in either goes in `__spill`, a block in `.bss`, which the
script places with the rest of the data. Without a script it goes at
`$0200` up instead. A local byte that no file's code names any more
(the peepholes emptied it after the file sized its pool) gets no
address. Parameter bytes that hold one value for several functions,
possibly in different files, get one address, after the linker checks
that nothing in the program writes them while a value is kept there.

## Names

An internal name, a `static` function or object or a string literal,
belongs to its own source file, and two files may each have one
called `count`. The linker renames each of them after the file it came
from, `count.0` in the first and `count.1` in the second. Two files
defining the same external name is an error.

Each file names a function's zero-page parameter and local bytes after
the function (`__zpabi_f__x`, `__local_f__t`), so when two files each
have a `static` function `f`, the linker renames those bytes with it
(`__zpabi_f__x.0`, `__zpabi_f__x.1`). It renames the function in the
file's call graph too, so the two functions get their bytes as two
functions do. A function that the compiler makes from code several
functions of a file share, a shared tail (`f@tail0`) or an outlined run
(`f@run0`), is an internal name of its file as well.

## Tables several files make

Under `-O`, a file that indexes a 2-D array makes tables of the
array's row addresses, one of their low bytes (`A@lo`) and one of
their high bytes (`A@hi`).
Every file that indexes the array makes the same tables, so the linker
keeps one copy of each. Two tables are the same when they have the
same bytes and their relocations name the same things, an external
name by its spelling and an internal one only within its own file. So
two files' tables of one `extern` array become one table, and the
tables of two files' `static` arrays of one name stay two. The copy
the linker keeps is the first, in the order of the files on the
command line, and it stays where the script puts that file's items.
Every other file's references to its own copy go to the kept one,
with their offsets (`A@hi+1,X`).

Only tables the compiler marks in the file's link metadata
(`merge=true` on the `item` line) are merged. C requires distinct
objects to have distinct addresses, so the linker never merges a
program's own objects, even ones with the same bytes. Nothing takes
the address of a table of row addresses, and nothing writes one, so a
program behaves the same whichever copy its lookups read.

Lode Runner (examples/lode_runner) indexes `LEVEL_MAP` and `LEVEL_BG`
in five files, which made 238 bytes of these tables, and the linked
program keeps the 51 bytes of `level.c`'s.

## Related

[cpp/src/passes/link_script.h](../cpp/src/passes/link_script.h) parses
scripts, [cpp/src/passes/sections.h](../cpp/src/passes/sections.h)
picks each item's section, and
[cpp/src/passes/link_layout.h](../cpp/src/passes/link_layout.h) writes
the layout. [calling_conventions.md](calling_conventions.md) covers
what else the linker does: the zero-page parameter and local bytes of
every function.
