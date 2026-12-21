# Ultima I, in C

This is Origin Systems' Ultima I: The First Age of Darkness (the 1986
remake) for the Apple II, rewritten in C. The original is the literate
program `main.nw` of https://github.com/XekriRedmane/ultima1_reveng,
whose code chunks assemble with dasm into the game's ProDOS files. The
C is linked once, as one program, and each of those files is written
from the link: the launcher and the file library it installs, the
title, the title-screen builder, the resident library STUPH, the
resident engine MI.U1, and the seven mode overlays that load at `$8956`
one at a time.

The C runs on the stand-in Apple II of `cpp/src/sim/ultima1.h`, which
plays the same keys on the original and on the C and compares what
each does (see "Playing it"). Five of the files are larger than the
span of memory the original's fills, and the linker script puts what
doesn't fit at `$D000`, where ProDOS sits. A real Apple II can't run
the C until the size loop (`.claude/skills/port-size-loop/`) has shrunk
it so that nothing is left there. The stand-in machine has no ProDOS in
memory, and it puts each file's part at `$D000` when the MLI reads the
file.

The C is 0.1% larger than the original's code and data (see "Size").
The code columns alone don't compare, because the text that follows a
`JSR` counts as code in the C's objects and as data in the original's
listings.

## Files

| Files | ProDOS file | What it is |
|---|---|---|
| `system_*.c`, `system.h`, `mlib.h` | U1.SYSTEM, at `$2000` | The launcher, and the file library it copies to `$B700` |
| `intro_*.c`, `intro.h` | U1.INTRO, at `$0800` | The title's animation and the main menu |
| `makeindata*.c`, `makeindata.h` | MAKE.INDATA, at `$1E00` | Builds the two title screens, then is discarded |
| `stuph_*.c`, `stuph.h` | STUPH, at `$0800` | The resident library: glyphs, blitters, keyboard, sound, random numbers, file loading |
| `engine_*.c`, `engine.h` | MI.U1, at `$7000` | The resident engine: the player's state, strings, text, numbers, commands, the overlay loader |
| `out_*.c`, `out.h` | OUT, at `$8956` | The outdoors |
| `twn_*.c`, `twn.h` | TWN | Towns |
| `cas_*.c`, `cas.h` | CAS | Castles |
| `dng_*.c`, `dng.h` | DNG | Dungeons and their wireframe view |
| `spa_*.c`, `spa.h` | SPA | Space flight and combat |
| `gen_*.c`, `gen.h` | GEN | Character generation and the disk formatter |
| `tm_*.c`, `tm.h` | TM | The time machine and the final battle |
| `apple2.h` | | The soft switches, the Monitor ROM, and the ProDOS global page |
| `prodos_mli.asm` | | The call into the ProDOS MLI, the port's only assembly |
| `ultima1.ld` | | The linker script, which places every file's sections |
| `PORTING.md` | | The rules the translators followed |
| `sizes.txt` | | Which of the original's labels each C file translates |

Each `.c` file's header lists the original's routines and tables it
translates and every place it departs from the original. The original's
bugs are kept, each with a comment that says what goes wrong.

The data files `MAPCHARS`, `TCMAPS`, and `NIF` aren't translated, and
the C reads them where the original loads them, through `extern`
objects at fixed addresses. The ProDOS boot block isn't translated
either.

## Building

From `examples/ultima1`, compile each unit to its object and link them
all with `ultima1.ld`. The script's OVERLAYs tell the linker which
files are never in memory together, so that the overlays share `$8956`,
U1.INTRO and MAKE.INDATA share STUPH's addresses, and every file calls
the one copy of STUPH, the engine, the file library, and the runtime's
helpers, with one layout of zero page
(docs/linker_scripts.md, "Overlays").

```sh
C=../../cpp/build/bin/c6502cpp
mkdir -p obj
for f in *.c; do $C compile $f -c -O -o obj/${f%.c}.o; done
$C compile prodos_mli.asm -c -o obj/prodos_mli.o
cd obj
$C compile -T ../ultima1.ld *.o -o ultima1.elf
$C objcopy -O binary -j .sys_entry -j .sys_header -j .launcher -j .page1 -j .mlib \
    ultima1.elf U1.SYSTEM
$C objcopy -O binary -j .page1_over ultima1.elf U1.SYSTEM.over
```

`objcopy` writes each file from its output sections, which this table
lists, from the lowest load address to the end of the highest. A
file's part of the region at `$D000` is written to a file of its own,
since a real Apple II has ProDOS there and can't hold it. `.rest`, the
runtime's helpers, is at `$D000` too and stays in memory throughout.

| File | Output sections | Part at `$D000` |
|---|---|---|
| U1.SYSTEM | `.sys_entry .sys_header .launcher .page1 .mlib` | `.page1_over` |
| U1.INTRO | `.intro_entry .intro` | `.intro_over` |
| MAKE.INDATA | `.mi_entry .mi_low .mi_art .mi_high` | `.mi_over` |
| STUPH | `.font_bank .tile_bank .hgr_rows .plot_tables .code_stubs .int_handler .stuph` | |
| MI.U1 | `.miu1_entry .quit_stub .engine .bootstrap` | `.engine_over` |
| OUT | `.out_entry .out` | `.out_over` |
| TWN, CAS, DNG, SPA, GEN, TM | `.twn_entry .twn`, and so on | |

Neither the objects nor the linked game are checked in.

## Playing it

`c6502cpp game-run ultima1 SCRIPT` plays one of the scripts of
`cpp/src/sim/games.cpp` on the original, with ULTIMA1_DIR set to the
directory of https://github.com/XekriRedmane/ultima1_reveng, and
`--exe obj/ultima1.elf` plays it on the C. Each writes the soft-switch
accesses, Monitor calls, and MLI calls it made, and the tests
"ultima1: program: ..." in `cpp/tests/test_ultima1_sim.cpp` build the
C and compare the two on the scripts `new`, `towns`, `dungeon`,
`space`, and `tm`. The comparison leaves out what differs by one of
the C's departures.

- The program files' bytes, wherever a READ moves them, and in the
  hi-res pages until the program writes over them. MAKE.INDATA shows
  page 2 while its file's bytes are still there.
- The read of KBD in STUPH's SFX_THUD, which the C leaves out
  (`stuph_machine.c`). The original's read doesn't count toward the
  reads of KBD after which a script's key arrives.
- The buffer that U1.VARS is written from, the player block, whose
  address differs (`engine_state.c`).

## Size

In bytes, for each C file and the original's code and data it
translates (the labels `sizes.txt` gives it). The original's split
into code and data comes from its dasm listings: HEX, DC, DS, BYTE,
WORD, and ALIGN lines are data, and every other line that emits bytes
is code. The exception is the first 111 bytes of MI_PAYLOAD_IMAGE,
the unpacker that MAKE.INDATA keeps as a HEX block and runs at $8700,
which count as code (the `runs` line of `sizes.txt`). The C's code
and data are the symbol sizes of each unit's `-c -O` object
(`c6502cpp nm -S`), leaving out the `__zp_init` the linker writes. The
routines that the linker writes for the files that load over one
another, which set each file's zero page when it loads, such as
`__init_spa`, are in no unit's object either. They come to 240
bytes, from 5 for TWN's to 41 each for SPA's and for the one of STUPH
and MI.U1. The difference is that of the C file's code and data
together against the original's. An object is measured before the
link, so a function that ends in `JMP g` counts those 3 bytes even
when the linker places it right before `g` and drops the jump, as it
does wherever it can.

The cycles are those of the scripts `new`, `towns`, `dungeon`,
`space`, and `tm`, played on the original and on the C (above). Each
instruction's cycles go to the unit whose label or function holds its
address, except that the cycles of a runtime helper, such as `mul16`
or `udivmod16`, go to the unit whose call entered the outermost
helper, since the original has no helpers and does that work in its
own routines. The rows at the end break those cycles down by helper,
and the rows above them already count them. A unit with no cycles in
either column runs in none of the scripts. The linker's
routines that set each file's zero page run 1183 of the 1228 cycles in
the row "In no unit".

These commands print the table from the original's listings, the
units' objects, and the link, with ULTIMA1_DIR set.

```sh
for s in new towns dungeon space tm; do
    c6502cpp game-run ultima1 $s --profile <profiles>/orig.$s -o /dev/null
    c6502cpp game-run ultima1 $s --exe obj/ultima1.elf --profile <profiles>/c.$s -o /dev/null
done
cat <profiles>/orig.* > orig.prof
cat <profiles>/c.* > c.prof
bash ../../.claude/skills/port-size-loop/size_table.sh sizes.txt <listings> <objects> \
    orig.prof c.prof obj/ultima1.elf
```

| File | Original code | Original data | C code | C data | Difference | Original cycles | C cycles | Cycles difference |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `system_launcher.c` | 376 | 282 | 550 | 133 | +3.8% | 20670 | 25475 | +23.2% |
| `system_mlib.c` | 734 | 230 | 598 | 221 | -15.0% | 50122 | 32052 | -36.1% |
| *u1system* | *1110* | *512* | *1148* | *354* | *-7.4%* | *70792* | *57527* | *-18.7%* |
| `intro_show.c` | 745 | 499 | 821 | 677 | +20.4% | 665050 | 706165 | +6.2% |
| `intro_actors.c` | 1143 | 78 | 1163 | 79 | +1.7% | 180 | 170 | -5.6% |
| *u1intro* | *1888* | *577* | *1984* | *756* | *+11.2%* | *665230* | *706335* | *+6.2%* |
| `makeindata.c` | 501 | 8 | 558 | 10 | +11.6% | 6375705 | 7669060 | +20.3% |
| `makeindata_logo.c` | 111 | 1870 | 126 | 1872 | +0.9% | 2277715 | 3437840 | +50.9% |
| `makeindata_art.c` | 0 | 11384 | 0 | 11384 | +0.0% | 0 | 0 | n/a |
| *makeindata* | *612* | *13262* | *684* | *13266* | *+0.5%* | *8653420* | *11106900* | *+28.4%* |
| `stuph_banks.c` | 0 | 3459 | 0 | 3459 | +0.0% | 0 | 0 | n/a |
| `stuph_machine.c` | 920 | 71 | 1067 | 31 | +10.8% | 348608507 | 345037154 | -1.0% |
| `stuph_draw.c` | 602 | 17 | 663 | 18 | +10.0% | 32068388 | 41164710 | +28.4% |
| `stuph_input.c` | 479 | 22 | 504 | 16 | +3.8% | 27869107 | 38623649 | +38.6% |
| *stuph* | *2001* | *3569* | *2234* | *3524* | *+3.4%* | *408546002* | *424825513* | *+4.0%* |
| `engine_boot.c` | 100 | 6 | 111 | 6 | +10.4% | 22315 | 37360 | +67.4% |
| `engine_modes.c` | 247 | 997 | 312 | 961 | +2.3% | 2525 | 2333 | -7.6% |
| `engine_strings.c` | 0 | 2589 | 0 | 2589 | +0.0% | 0 | 0 | n/a |
| `engine_state.c` | 0 | 534 | 0 | 534 | +0.0% | 0 | 0 | n/a |
| `engine_popups.c` | 1059 | 292 | 1376 | 70 | +7.0% | 110412 | 115522 | +4.6% |
| `engine_text.c` | 746 | 19 | 796 | 0 | +4.1% | 2915094 | 4745965 | +62.8% |
| *miu1* | *2152* | *4437* | *2595* | *4160* | *+2.5%* | *3050346* | *4901180* | *+60.7%* |
| `out_main.c` | 683 | 94 | 951 | 0 | +22.4% | 1217613 | 1318925 | +8.3% |
| `out_combat.c` | 858 | 295 | 1224 | 58 | +11.2% | 0 | 0 | n/a |
| `out_places.c` | 793 | 1034 | 1293 | 639 | +5.7% | 5620 | 6877 | +22.4% |
| `out_world.c` | 1220 | 207 | 1540 | 130 | +17.0% | 6992 | 7212 | +3.1% |
| *out* | *3554* | *1630* | *5008* | *827* | *+12.6%* | *1230225* | *1333014* | *+8.4%* |
| `twn_main.c` | 709 | 247 | 942 | 76 | +6.5% | 366949 | 510337 | +39.1% |
| `twn_combat.c` | 1140 | 175 | 1261 | 16 | -2.9% | 47316 | 54657 | +15.5% |
| `twn_drop.c` | 929 | 225 | 1056 | 29 | -6.0% | 505 | 429 | -15.0% |
| `twn_shops.c` | 426 | 1282 | 655 | 1091 | +2.2% | 760 | 734 | -3.4% |
| `twn_buy.c` | 786 | 218 | 772 | 96 | -13.5% | 415 | 827 | +99.3% |
| `twn_sell.c` | 499 | 206 | 568 | 0 | -19.4% | 0 | 0 | n/a |
| `twn_pub.c` | 506 | 1059 | 1598 | 7 | +2.6% | 171 | 196 | +14.6% |
| *twn* | *4995* | *3412* | *6852* | *1315* | *-2.9%* | *416116* | *567180* | *+36.3%* |
| `cas_main.c` | 794 | 439 | 1155 | 94 | +1.3% | 148750 | 218705 | +47.0% |
| `cas_combat.c` | 1283 | 243 | 1398 | 52 | -5.0% | 44727 | 50120 | +12.1% |
| `cas_items.c` | 1004 | 328 | 1294 | 34 | -0.3% | 1160 | 1106 | -4.7% |
| `cas_king.c` | 573 | 860 | 1422 | 8 | -0.2% | 246 | 220 | -10.6% |
| *cas* | *3654* | *1870* | *5269* | *188* | *-1.2%* | *194883* | *270151* | *+38.6%* |
| `dng_main.c` | 745 | 376 | 1023 | 70 | -2.5% | 22964 | 8964 | -61.0% |
| `dng_view.c` | 1915 | 287 | 1748 | 194 | -11.8% | 48463 | 92222 | +90.3% |
| `dng_gen.c` | 360 | 187 | 375 | 185 | +2.4% | 7017 | 8900 | +26.8% |
| `dng_combat.c` | 1570 | 514 | 1880 | 113 | -4.4% | 846 | 912 | +7.8% |
| `dng_monsters.c` | 1072 | 130 | 1108 | 1 | -7.7% | 50186 | 59494 | +18.5% |
| `dng_shape.c` | 159 | 2568 | 161 | 2567 | +0.0% | 24475 | 16450 | -32.8% |
| *dng* | *5821* | *4062* | *6295* | *3130* | *-4.6%* | *153951* | *186942* | *+21.4%* |
| `spa_main.c` | 1082 | 729 | 1736 | 130 | +3.0% | 23843 | 29043 | +21.8% |
| `spa_flight.c` | 1278 | 366 | 1530 | 136 | +1.3% | 1973977 | 2360139 | +19.6% |
| `spa_combat.c` | 1248 | 235 | 1381 | 0 | -6.9% | 18120 | 21362 | +17.9% |
| `spa_draw.c` | 1299 | 3693 | 1194 | 3669 | -2.6% | 1686264 | 2373582 | +40.8% |
| *spa* | *4907* | *5023* | *5841* | *3935* | *-1.6%* | *3702204* | *4784126* | *+29.2%* |
| `gen_main.c` | 1150 | 933 | 1984 | 146 | +2.3% | 387555 | 391127 | +0.9% |
| `gen_format.c` | 1107 | 1298 | 1408 | 1049 | +2.2% | 0 | 0 | n/a |
| `gen_image.c` | 0 | 3289 | 0 | 3328 | +1.2% | 0 | 0 | n/a |
| `gen_rwts.c` | 1028 | 54 | 957 | 24 | -9.3% | 0 | 0 | n/a |
| *gen* | *3285* | *5574* | *4349* | *4547* | *+0.4%* | *387555* | *391127* | *+0.9%* |
| `tm_main.c` | 404 | 874 | 1283 | 0 | +0.4% | 341736 | 364752 | +6.7% |
| `tm_math.c` | 370 | 12 | 329 | 0 | -13.9% | 850 | 0 | -100.0% |
| `tm_attack.c` | 700 | 171 | 898 | 43 | +8.0% | 163 | 194 | +19.0% |
| `tm_spells.c` | 706 | 386 | 1015 | 8 | -6.3% | 0 | 0 | n/a |
| `tm_mondain.c` | 953 | 310 | 1184 | 0 | -6.3% | 187818 | 206604 | +10.0% |
| `tm_cells.c` | 686 | 312 | 586 | 281 | -13.1% | 25402 | 28060 | +10.5% |
| `tm_render.c` | 1046 | 1193 | 1078 | 1121 | -1.8% | 168064243 | 169136051 | +0.6% |
| *tm* | *4865* | *3258* | *6373* | *1453* | *-3.7%* | *168620212* | *169735661* | *+0.7%* |
| **Total** | **38844** | **47186** | **48632** | **37455** | **+0.1%** | **595690936** | **618865656** | **+3.9%** |
| `prodos_mli.asm`, in no program | | | | | | | 6072 | |
| *The Monitor and MLI hooks* | | | | | | 4518 | 4518 | +0.0% |
| *In no unit* | | | | | | 0 | 1228 | |
| *All of the runs* | | | | | | 595978837 | 618877474 | +3.8% |
| *The runtime's helpers, counted in the rows above* | | | | | | | 2702525 | |
| `lsr32` | | | | | | | 1486944 | |
| `bin16_to_bcd` | | | | | | | 1055544 | |
| `umul8x8` | | | | | | | 118958 | |
| `mul8` | | | | | | | 23196 | |
| `udivmod8` | | | | | | | 14307 | |
| `udivmod16` | | | | | | | 2254 | |
| `mul16` | | | | | | | 1050 | |
| `udivmod_by8` | | | | | | | 215 | |
| `sdivmod16` | | | | | | | 57 | |

The original's bytes that no C file translates are left out of the
table: the jump-vector tables of STUPH and the file library, which
exist so that separately assembled programs can call them, routines
that nothing calls, and padding. They come to 413 bytes of code and
569 of data, and `sizes.txt` gives the reason for each. The runtime
library's helpers that a link adds, such as `mul16`, `bin16_to_bcd`,
and the 55 bytes of `inline_str_arg` and `inline_str_ret` that read
the text after a `JSR`, are outside the units, so their bytes are
outside the table, but their cycles count in the units that call
them.

The C's tables are the original's, so the data columns differ mostly
by the text after each `JSR`, which counts as code in the C's objects.
The rest of the difference is in the code. The largest differences
are in OUT and U1.INTRO. The original saves code with techniques the C
doesn't copy, which are operands patched in place, routines with two
entry points, dispatch through tables of addresses, and arguments
other than text placed in the bytes after a `JSR`. The rest comes from
code the compiler could write better, such as arithmetic redone on
every pass of a loop, a signed byte widened to 16 bits for a
comparison with zero, and a `switch` case that does nothing but call a
function compiled as a call and a jump.

In cycles, STUPH's inner loops make most of the difference. The
original's DRAW_MAP, FONT_DRAW, TEXT_SCROLL, CLR_EOL, and PLOT_PAIR
patch their own operands, writing the screen address or the source
row they work on into an absolute `LDA` or `STA`, or a color into an
immediate `LDA`. The C keeps those addresses in pointers and reads and
writes through `(zp),Y`, which takes a cycle more for each access, and
the compiler doesn't patch operands, so `stuph_input.c` and
`stuph_draw.c` stay over the original. In `draw_map`, whose loop
`dst[i] = plane[codes[i]]` needs both X and Y, the compiler also moves
the index into Y through a zero-page byte on every pass. In `stuph_draw.c`
the compiler's loops also redo work whose result doesn't change from
one pass to the next, such as copying the low byte of `dst1` into
`dst2` in `font_draw` and loading `background` in
`clear_row_from_cursor`. `tm_render.c` calls `hgr1_row`, a 12-byte
function, for each scanline it draws, where BLIT_LINE reads the tables
of row addresses in line, and two backward branches of its blit loop
cross a page, which costs 1.95 million cycles over the scripts.
`makeindata.c` computes the address of each screen line from its
three bit fields, `(line & 7) * 0x400 + (line >> 3 & 7) * 0x80 +
(line >> 6) * 0x28`, for each of the 38,400 bytes it decodes, where
MI_DECOMP builds the address with ROR and ROL. Of the units that call
helpers, `engine_text.c` spends the most in them. Its `print_digits`
shifts a 32-bit BCD number with `lsr32` for each digit it prints,
`bcd >> (4 * i)`, which takes 1.49 million cycles. `dng_view.c`
computes `view_depth * dng_dx` with `mul8`, where DNG_MARCH adds
DNG_DX in a loop. `twn_main.c` and `cas_main.c` index the map, 38
cells to a row, with a multiply by `umul8x8`, where the original adds,
and exchange the town's glyphs with the font's through two pointers,
a byte at a time, where FONT_SWAP addresses the four pages directly.
