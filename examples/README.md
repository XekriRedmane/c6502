# Examples

This directory holds real-world C sources that exercise the compiler
end to end. The `.c` files at the top level are single routines of
Apple II game code, except page_table.c, a table of reversed bytes
that `alignas(256)` places at the start of a page, and aligned_locals.c,
which has automatic objects with alignments up to 256. The four
subdirectories are whole Apple II games ported to C from
reverse-engineered listings, and each is linked from several units
with linker scripts.

## The single-routine examples

The expected `-S -O` output of each `<name>.c` is
golden/O/examples/<name>.s, which `c6502cpp check-golden` compares
with the compiler's output. This command writes the same text.

```sh
cpp/build/bin/c6502cpp compile examples/<name>.c -S -O -o <name>.s
```

The golden copies are short enough (typically under 500 lines) that a
reader can read one end to end and see what `-O` produces on
representative game code. Loop unrolling for `[[c6502::unroll]]`
loops is part of `-O`, and there is no separate `--unroll` flag.

The example corpus is biased toward Apple II game-engine workloads,
such as HUD strip painting, sprite blitting, audio tone generation,
enemy AI advancement, and hit-entity refresh. Many put
`[[c6502::zp_abi]]` on their leaf helpers to exercise the
call-graph-disjoint zero-page allocator.

## The game ports

golden/O.txt holds each unit's `-S -O` text and golden/links.txt each
linked program's digest. The plays of each game on a stand-in Apple II
read files from its reverse-engineering project, which isn't in this
repository, and the root README's "Running the tests" gives the
variables that name them. cpp/tests/test_zork_interpreter_sim.cpp,
cpp/tests/test_lode_runner_sim.cpp, and cpp/tests/test_ali_baba_sim.cpp
play the games.

[zork/](zork/README.md) is all of `output/main.asm` of
https://github.com/XekriRedmane/zorki-r15-reveng, Zork I's (r15) whole
interpreter, in eleven C files and a shared header, `zork.h`, linked by
a linker script, `interpreter.ld`, into a program that runs from
`$0800` around DOS's RWTS and loads the story after itself. Each `.c`
file's header quotes the lines of `main.asm` it translates.
cpp/tests/test_zork_interpreter.cpp checks that the listing of the
linked executable, `c6502cpp objdump -D`, is `interpreter.asm`, which
is the only `.asm` file in examples/. When `ZORK_DSK` names the
game's disk image, `Zork I r15 (4am crack).dsk` from that repository,
cpp/tests/test_zork_interpreter_sim.cpp plays two sessions on it and
on Zork's own interpreter (read from the same image) and compares
every Monitor and RWTS call. Its README compares it with Zork's code.

[lode_runner/](lode_runner/README.md) is `main.asm` of
https://github.com/XekriRedmane/lode_runner_reveng, Broderbund's Lode
Runner for the Apple II, in twelve C files and a shared header,
`lode_runner.h`, which names the original's zero-page bytes and the
tables its memory image keeps in place. The linker script,
`lode_runner.ld`, puts the program where the original's code was, from
`$6000`, with `format_patch` (editor.c's section `format_patch`) at
`$8E00`, where the game's DOS jumps when the editor formats a disk.
What doesn't fit there yet goes in `$9000`-`$9AFF`, which the original
never touches. Each `.c` file's header quotes the lines of `main.asm`
it translates and lists its departures from the original. When
`LODE_RUNNER_DIR` names the reverse-engineering project's directory
(which holds `main.bin`, `lode_runner.do`, and `main.asm`),
cpp/tests/test_lode_runner_sim.cpp plays three scripts on the linked
program and on the original, on the stand-in Apple II in
cpp/src/sim/lode_runner.h, and compares every soft-switch access and
RWTS call. There's no checked-in listing of the linked program. The
program's zero-page `static` variables, such as editor.c's
`kbd_entry_index`, get their initial values from the `__zp_init` that
the linker writes, which neither `cold_start` nor `main` calls, so the
harness runs it first. Its README describes how the program is built
and compared, and each file's size against the original's.

[ali_baba/](ali_baba/README.md) is the literate `main.nw` of
https://github.com/XekriRedmane/ali_baba_reveng, Electronic Arts' Ali
Baba and the Forty Thieves for the Apple II, in fourteen C files and a
shared header, `ali_baba.h`. The game's code and its HRCG text engine
are C, and the copy-protection interpreter at `$0500-$07FF`, the disk
code at `$B300-$BFFF`, and the boot loader stay the original's, called
at their addresses. The tables that sit among the original's code are
in the units, so `ali_baba.ld` puts the program in the spans the
original's code and tables filled, plus `$A900-$B2FF`, which the
original never touches. `UNITS.md` records which routines and tables
each unit has and the decisions behind the header, and `notes/` has
each unit's departures and size by routine. When `ALI_BABA_DIR` names
the reverse-engineering project's directory (after its `build.py` has
made `output/main.bin`, `main.asm`, and `main.sym`),
cpp/tests/test_ali_baba_sim.cpp plays six scripts on the linked
program and on the original, on the stand-in Apple II in
cpp/src/sim/ali_baba.h with the Disk II of cpp/src/sim/disk2.h, and
compares every soft-switch access, Monitor call, and call into the
disk code, and the disks they leave. Its README describes the
comparison and each file's size against the original's.

[ultima1/](ultima1/README.md) is `main.nw` of
https://github.com/XekriRedmane/ultima1_reveng, Origin Systems' Ultima
I (the 1986 remake) for the Apple II. Each of the original's ProDOS
files is a program of its own here, with its own C files, header, and
linker script: the launcher and its file library, the title, the
title-screen builder, the resident library STUPH, the resident engine
MI.U1, and the seven mode overlays. No harness plays it, and golden/
doesn't hold its units. It exists for the size loop
(`.claude/skills/port-size-loop/`), which compares each C file with
the original's code and data and improves the compiler where the C is
larger. Its `PORTING.md` holds the rules its translators followed, and
its README holds the size table.

## Translating Zork's code

Zork's program counters are 24-bit byte addresses, and the interpreter
declares them as `uint24_t`, a `struct { uint16_t lo; uint8_t hi; }`
in its `zork.h`, rather than as the separate bytes `output/main.asm`
names. A new translation of Zork's code declares them the same way, so
that the units agree and code that reads them stays plain C.

- `Z_PC` (`$8A`) keeps Zork's byte order, low, high, top, so its
  addresses are Zork's. `Z_PC` / `Z_PC+1` are the low and high bytes
  of `Z_PC.lo`, and `Z_PC+2` is `Z_PC.hi`. A save file holds these
  three bytes (`instr_save`, `instr_restore`), unchanged.
- `Z_PC2` (`$91`) is in a different order from Zork's. Zork keeps it
  high byte first, with `Z_PC2_H` at `$91`, `Z_PC2_HH` at `$92`, and
  `Z_PC2_L` at `$93`. The interpreter keeps it low byte first like
  `Z_PC`, with the low byte at `$91`, the high byte at `$92`, and the
  top byte at `$93`. Zork's names then map onto the C as follows.
  - `Z_PC2_L` is `(uint8_t)Z_PC2.lo`,
  - `Z_PC2_H` is `(uint8_t)(Z_PC2.lo >> 8)`,
  - `Z_PC2_HH` is `Z_PC2.hi`,
  - the story page, which Zork copies out as the word at `Z_PC2_H`
    (`MOVW Z_PC2_H, SCRATCH2`), is `(Z_PC2.lo >> 8) | ((uint16_t)
    Z_PC2.hi << 8)`, and
  - the three `MOVB`s between `Z_PC` and `Z_PC2` are one assignment,
    `Z_PC2 = Z_PC;`.

  Zork's other code that touches `Z_PC2` (`load_address` at line
  2428, which `print_addr`, `print_paddr`, and the object printer go
  through) does so by name, a byte at a time, so it works with this
  order once its three `EQU`s are changed. Zork's binary as it is
  doesn't work with it, because its `load_address` would write the
  bytes where the C doesn't look for them. `Z_PC2` isn't in a save
  file.
- `TMP_Z_PC` (`$F0`) is copied from `Z_PC` in the same order (`MOVW
  Z_PC, TMP_Z_PC; MOVB Z_PC+2, TMP_Z_PC+2`), so it would be a
  `uint24_t` with Zork's addresses. The copy is for a debugger, and
  the interpreter leaves it out (decode.c's header), so `zork.h`
  doesn't declare `TMP_Z_PC`.

Zork's `INY; STY Z_PC2_L; BEQ` to step the low byte and carry into
the rest is `Z_PC2.lo++; if ((uint8_t)Z_PC2.lo == 0) { ...; if
(Z_PC2.lo == 0) Z_PC2.hi++; }`, which compiles to `INC Z_PC2; BNE`.
