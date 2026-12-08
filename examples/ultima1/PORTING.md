# Porting Ultima I to C

This file holds the rules that every translator of the Ultima I port
follows. The original is `main.nw` of
https://github.com/XekriRedmane/ultima1_reveng, a literate program
whose code chunks assemble with dasm into the game's files. The
reverse-engineering project is at `F:/Projects/ultima1_reveng` on
Robert's machine, and its `output/*.asm` (made by `python weave.py`
there) holds the tangled assembly of each program.

The port exists to find out what c6502 should do better. Each C unit
is measured against the original code and data it translates
(`.claude/skills/port-size-loop/`), and the differences turn into
compiler improvements. So the C has to be what a C programmer would
write, and it has to do what the original does.

## The programs and their files

The original is a set of programs, each a ProDOS file. Each program's
C files share a prefix, and each program has a header for what its
files share.

| Program | Loaded at | What it is | C files | Header |
|---|---|---|---|---|
| `u1system` | `$2000` | The launcher, and the file library it installs at `$B700` | `system_*.c` | `system.h`, and `mlib.h` for the file library |
| `u1intro` | `$0800` | The title and the main menu | `intro_*.c` | `intro.h` |
| `makeindata` | `$1E00` | Builds the two title screens, then is discarded | `makeindata*.c` | `makeindata.h` |
| `stuph` | `$0800` | The resident library: glyphs, blitters, keyboard, sound, random numbers, file loading | `stuph_*.c` | `stuph.h` |
| `miu1` | `$7000` | The resident engine: the player's state, strings, text, numbers, commands, the overlay loader | `engine_*.c` | `engine.h` |
| `out`, `twn`, `cas`, `dng`, `spa`, `gen`, `tm` | `$8956` | The seven mode overlays | `out_*.c`, `twn_*.c`, ... | `out.h`, `twn.h`, ... |

`apple2.h` declares the soft switches, the Monitor ROM, the ProDOS
global page, and `prodos_mli()`, and no translator changes it. A
declaration it lacks goes in the program's own header.
`prodos_mli.asm` is the only assembly in the port, because the MLI
takes its arguments from the bytes after its `JSR`, which C can't
write.

`mlib.h` declares the file library that U1.SYSTEM installs at
`$B700`, and `system.h`, `stuph.h`, and `intro.h` include it, so a
unit that includes `stuph.h` or `engine.h` reaches the library too.
Every program that calls the library links its own copy of
`system_mlib.o` and `prodos_mli.o` at `$B700`, as `mlib.h` explains.

The boot block (`boot1`) and the data files (`mapchars`, `tcmaps`,
`nif`) aren't translated. The data files are loaded at fixed
addresses, and the C reads them there through `extern` objects with
`[[c6502::address(...)]]`.

A unit is one `.c` file of about 1,000 to 2,000 bytes of the
original's code, cut along the sections of `main.nw`'s chapter for
its program. A program's header declares what its units share, and
the units of an overlay include `stuph.h` and `engine.h` too, which
declare the library's and the engine's routines and the game's state.

## Writing the C

- Write the C a C programmer would write. Say what a routine computes
  in C's own terms, such as `return col + 64 * row;` where the
  original adds in a loop, and `x * y` where it multiplies by repeated
  addition. Don't write C to steer the code generator. When idiomatic
  C compiles larger than the original, that's the compiler's to fix,
  and the loop measures it.
- Named constants are `constexpr` objects and enums, never `#define`.
  Include guards are the only macros.
- Keep the original's behavior, bugs included, with a comment at each
  bug that says what goes wrong.
- Names are lowercase with underscores for routines and variables,
  formed from the original's labels (`DRAW_MAP` becomes `draw_map`).
  Objects at fixed addresses and constants keep the original's
  uppercase names.
- The original's porting notes (`main.nw`, "Porting notes: the 6502
  idioms", and the porting section at the end of a program's chapter,
  which only `U1.INTRO` has so far) say how each 6502 idiom reads in
  a portable program. In short:
  - A patched `JSR` or `JMP` that dispatches a command becomes a
    `switch`. c6502's linker rejects calls through function pointers,
    so there are none in the port.
  - An operand the code patches becomes a variable.
  - A patched opcode that turns a routine on and off becomes a `bool`.
  - Two entries that differ in the carry or in a skipped `LDA`
    become a parameter, or two functions.
  - Text in the bytes after a `JSR` stays there. A routine that reads
    its text that way takes it in a parameter marked
    `[[c6502::inline_arg(text)]]`, such as `msg_print(const char *text
    [[c6502::inline_arg(text)]])`, and each call passes a string literal,
    which c6502 places after the call's `JSR` as the original does
    (docs/attributes.md, "inline_arg"). That saves the 4 or more
    bytes of the literal's address at each of several hundred calls.
    A routine that falls into `MSG_PRINT` with its caller's text, such
    as `MSG_AT`, `PROMPT_LINE`, or `POPUP_TEXT`, takes its text the same
    way and passes it on with `msg_print(text)` as its last action,
    which c6502 makes a `JMP`. A routine that runs where the runtime
    helpers of that convention aren't in memory, such as U1.SYSTEM's
    `PRINT_INLINE` in page one, takes its text with
    `[[c6502::inline_arg(text, self_contained)]]` and walks it with
    `for (; *text != 0; ++text)`, so that it pulls its return address
    and returns past the NUL itself, as the original does. The other
    arguments after a `JSR` (the file library's paths, the menu
    picker, and the table address that `STR_NTH_CAP` reads) become
    ordinary arguments. `[[c6502::inline_arg]]` would place the
    constant ones after the `JSR`, but most of them are pointers that
    arrive in A and X, where a constant takes as many bytes as it
    does after the `JSR`, and a pointer passed from a variable would
    then take two stores. With the attribute on `str_nth`,
    `str_nth_cap`, `menu_pick`, `file_load_at`, and the file
    library's loads and saves, the program came out 99 bytes larger,
    and no one of them made it smaller once the helper that copies
    the bytes was counted.
  - A value passed or returned in a register or a flag becomes a
    parameter or a return value. A routine that returns two things
    returns a struct, or takes a pointer.
- The library's jump-vector table at `$1583` exists so that separately
  assembled programs can call the library. In C every caller calls the
  routine by name, so the table isn't translated.
- c6502 rejects recursion. Where the original's routines can call
  each other in a cycle, the port breaks the cycle and the file's
  header says how.
- The original's scratch bytes in zero page and elsewhere become
  locals, parameters, and return values. Zero-page bytes that hold
  state across calls, or that the library and the game share, are
  declared once, in the header of the program that owns them, with
  `[[c6502::zeropage(addr)]]` at the original's address, so that
  the compiler places nothing there.

## Data

- A table, string, or variable that's in the original's program is
  defined in the C unit that uses it, so that it counts in that unit's
  data, and a table that several units use is defined in one of them
  and declared in the header. Variables with no initial value in the
  original's sense (its `DS` areas and stale bytes that the code
  writes before reading) are defined without an initializer.
- Copy every table from the original's bytes with a script, never by
  hand. The reference binaries are in the project's `reference/`
  directory, and the `.sym` file of a dasm build gives each label's
  address. Keep the script in your scratch directory, not in the
  repository.
- A struct whose layout is a file's layout (the player's state, saved
  as `/U1.PLAYER`, and the world's, saved as `/U1.VARS`) keeps every
  byte in place, and a static assertion checks its size.
- Data in another file (the map at `$6000`, the town and castle maps,
  the glyph banks that `MAPCHARS` overlays, the hi-res pages, the
  live map at `$B400`) is reached through `extern` objects at its
  address.
- Text keeps the original's encoding, so that a string's bytes are the
  original's. Where the original's text is ASCII with bit 7 set, the
  C uses string literals and the routine that prints sets the bit, or
  uses an array of the bytes, whichever reads better where it's used.

## Each file

Each `.c` file opens with a comment that says what the file does,
lists the original's routines and tables it translates (the program
and the labels), and lists every place it departs from the original,
each with the reason. Each routine has a comment that says what it
does, in the third person ("Draws the map..."), and the body has
comments only where the reason for a step can't be read from the
code. `examples/ali_baba/*.c` and `examples/lode_runner/*.c` show
the style.

## Sizes

`sizes.txt` maps each unit to the labels of the original it
translates, as ranges in the listing's order, with a `program` line
for each program. Every label of a program is in some unit's range.
A label the port leaves out, such as the vector table, goes in a range
whose unit is `-`, with the reason in a comment. Each translator adds
the lines for their own units, under their program's `program` line.

```
program stuph 0x0800
stuph_text.c   stuph  SCROLL_UP   CLR_WINDOW
-              stuph  VECTORS               # callers call the routines by name
```

`size_table.sh` prints the table and reports any label that no range
covers.

## Building

From `examples/ultima1`, each unit compiles with

```sh
../../cpp/build/bin/c6502cpp compile <unit>.c -c -O -o <dir>/<unit>.o
```

and each program links with its linker script, `<program>.ld`, which
places the program where the original's was.

### Linking

Each region of a linker script is the span the original's program
occupies, and the link fails with a message when a region's contents
don't fit. What doesn't fit goes in a region named `over`, at
`$D000-$FFEF`, which is where ProDOS sits, so that the program can't
run until `over` is empty. The script assigns units to `over` one by
one, or one kind of section of a unit at a time (such as
`engine_modes.o(.rodata .rodata.*)`), and its comment says how many
bytes `over` holds, which units are there, and by how much each
region is too small without them. As the loop shrinks the C, units
move back out of `over`.

An overlay's script, `<overlay>.ld`, is a copy of
`overlay_template.ld` with its three `EDIT` places filled in. That
template holds these parts.

- STUPH's and the engine's sections, placed exactly as `resident.ld`
  places them, so that each has the address it has in `resident.ld`'s
  link. `engine_boot.o` is left out, because its startup code belongs
  at `$8956`, where the overlay loads over it.
- The stand-in file library, `system_mlib.o` and `prodos_mli.o`, at
  `$B700` (`mlib.h`).
- The overlay's own region, which starts at `$8956` and is as long as
  the overlay's binary in `C:/w/u1orig/`. OUT's `out.bin` is 5,230
  bytes, so OUT's region is `$8956-$9DC3`.
- The overlay's entry, a function in a section named `.entry`, at
  `$8956`, where `engine.h` declares `overlay_entry`.
- `over`, with the sections of STUPH and the engine that `resident.ld`
  puts there first, and the overlay's own after them, where
  `resident.ld` puts `engine_boot.o`'s. The runtime library's helpers,
  `__zp_init`, and `__spill` follow the overlay's sections in the
  overlay's region.

The overlay links with its own objects, the stand-in library, and
every object of STUPH and the engine except `engine_boot.o`.

```sh
c6502cpp compile stuph_banks.o stuph_machine.o stuph_draw.o stuph_input.o \
    engine_modes.o engine_popups.o engine_state.o engine_strings.o engine_text.o \
    system_mlib.o prodos_mli.o out_*.o -T out.ld -o out.elf
```

Compile each unit with `C6502_CHECK_IR=1` in the environment too,
which checks the compiler's IR after every pass. A compile that fails
or a check that fires is a compiler bug. Write the smallest C that
shows it into your scratch directory, work around it in the unit with
a comment that starts `TODO: compiler bug`, and report it, so that it
gets fixed.
