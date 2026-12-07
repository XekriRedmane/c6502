# Ultima I, in C

This is Origin Systems' Ultima I: The First Age of Darkness (the 1986
remake) for the Apple II, rewritten in C. The original is the literate
program `main.nw` of https://github.com/XekriRedmane/ultima1_reveng,
whose code chunks assemble with dasm into the game's ProDOS files. Each
of those files is a program of its own here: the launcher and the file
library it installs, the title, the title-screen builder, the resident
library STUPH, the resident engine MI.U1, and the seven mode overlays
that load at `$8956` one at a time.

It doesn't run yet. Nothing plays it, so each translation has been
checked by review against the original and by linking its program, and
every program is larger than the span of memory the original's fills. Each linker script puts what doesn't fit in a region
at `$D000`, where ProDOS sits, and the size loop
(`.claude/skills/port-size-loop/`) shrinks the C until those regions
are empty. U1.INTRO and MAKE.INDATA are the exception to "nothing
plays it": their translator ran both on a 6502 simulator against the
originals and compared the screens and soft-switch accesses.

The C is 5.2% larger than the original's code and data (see "Size").
The code columns alone don't compare, because the text that follows a
`JSR` counts as code in the C's objects and as data in the original's
listings.

## Files

| Files | Program | What it is |
|---|---|---|
| `system_*.c`, `system.h`, `mlib.h`, `u1system.ld` | `u1system`, at `$2000` | The launcher, and the file library it copies to `$B700` |
| `intro_*.c`, `intro.h`, `u1intro.ld` | `u1intro`, at `$0800` | The title's animation and the main menu |
| `makeindata*.c`, `makeindata.h`, `makeindata.ld` | `makeindata`, at `$1E00` | Builds the two title screens, then is discarded |
| `stuph_*.c`, `stuph.h` | `stuph`, at `$0800` | The resident library: glyphs, blitters, keyboard, sound, random numbers, file loading |
| `engine_*.c`, `engine.h` | `miu1`, at `$7000` | The resident engine: the player's state, strings, text, numbers, commands, the overlay loader |
| `resident.ld` | | Links STUPH and the engine alone |
| `out_*.c`, `out.h`, `out.ld` | `out`, at `$8956` | The outdoors |
| `twn_*.c`, `twn.h`, `twn.ld` | `twn` | Towns |
| `cas_*.c`, `cas.h`, `cas.ld` | `cas` | Castles |
| `dng_*.c`, `dng.h`, `dng.ld` | `dng` | Dungeons and their wireframe view |
| `spa_*.c`, `spa.h`, `spa.ld` | `spa` | Space flight and combat |
| `gen_*.c`, `gen.h`, `gen.ld` | `gen` | Character generation and the disk formatter |
| `tm_*.c`, `tm.h`, `tm.ld` | `tm` | The time machine and the final battle |
| `apple2.h` | | The soft switches, the Monitor ROM, and the ProDOS global page |
| `prodos_mli.asm` | | The call into the ProDOS MLI, the port's only assembly |
| `overlay_template.ld` | | The part every overlay's linker script shares |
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

From `examples/ultima1`, compile each unit to its object, and link
each program with its script. An overlay links with STUPH's and the
engine's objects (all but `engine_boot.o`) and with a copy of the file
library, `system_mlib.o` and `prodos_mli.o`, at `$B700`. The file
library is a program of U1.SYSTEM's that the others call, and c6502
can't call a separately linked program's C functions, so each program
that calls it links that copy in place of the one U1.SYSTEM installs.

```sh
C=../../cpp/build/bin/c6502cpp
mkdir -p obj
for f in *.c; do $C compile $f -c -O -o obj/${f%.c}.o; done
$C compile prodos_mli.asm -c -o obj/prodos_mli.o
cd obj
$C compile -T ../u1system.ld system_launcher.o system_mlib.o prodos_mli.o -o u1system.elf
$C compile -T ../resident.ld stuph_*.o engine_*.o system_mlib.o prodos_mli.o -o resident.elf
$C compile -T ../out.ld stuph_*.o engine_modes.o engine_popups.o engine_state.o \
    engine_strings.o engine_text.o system_mlib.o prodos_mli.o out_*.o -o out.elf
```

The other overlays link as OUT does, with their own objects and
script, and U1.INTRO and MAKE.INDATA link alone with theirs (U1.INTRO
with the file library's copy too). Neither the objects nor the linked
programs are checked in.

## Size

In bytes, for each C file and the original's code and data it
translates (the labels `sizes.txt` gives it). The original's split
into code and data comes from its dasm listings: HEX, DC, DS, BYTE,
WORD, and ALIGN lines are data, and every other line that emits bytes
is code. The C's code and data are the symbol sizes of each unit's
`-c -O` object (`c6502cpp nm -S`), leaving out the `__zp_init` the
linker writes. The difference is that of the C file's code and data
together against the original's. An object is measured before the
link, so a function that ends in `JMP g` counts those 3 bytes even
when the linker places it right before `g` and drops the jump, as it
does wherever it can.

`bash ../../.claude/skills/port-size-loop/size_table.sh sizes.txt
<listings> <objects>` prints this table from the original's listings
and the units' objects.

| File | Original code | Original data | C code | C data | Difference |
|---|---:|---:|---:|---:|---:|
| `system_launcher.c` | 376 | 282 | 436 | 278 | +8.5% |
| `system_mlib.c` | 734 | 230 | 633 | 221 | -11.4% |
| *u1system* | *1110* | *512* | *1069* | *499* | *-3.3%* |
| `intro_show.c` | 745 | 447 | 908 | 691 | +34.1% |
| `intro_actors.c` | 1143 | 130 | 1324 | 113 | +12.9% |
| *u1intro* | *1888* | *577* | *2232* | *804* | *+23.2%* |
| `makeindata.c` | 501 | 8 | 700 | 10 | +39.5% |
| `makeindata_logo.c` | 0 | 1981 | 135 | 1872 | +1.3% |
| `makeindata_art.c` | 0 | 11384 | 0 | 11384 | +0.0% |
| *makeindata* | *501* | *13373* | *835* | *13266* | *+1.6%* |
| `stuph_banks.c` | 0 | 3459 | 0 | 3459 | +0.0% |
| `stuph_machine.c` | 920 | 71 | 1155 | 42 | +20.8% |
| `stuph_draw.c` | 602 | 17 | 764 | 20 | +26.7% |
| `stuph_input.c` | 479 | 22 | 644 | 16 | +31.7% |
| *stuph* | *2001* | *3569* | *2563* | *3537* | *+9.5%* |
| `engine_boot.c` | 100 | 6 | 113 | 6 | +12.3% |
| `engine_modes.c` | 247 | 997 | 334 | 961 | +4.1% |
| `engine_strings.c` | 0 | 2589 | 0 | 2589 | +0.0% |
| `engine_state.c` | 0 | 534 | 0 | 534 | +0.0% |
| `engine_popups.c` | 1059 | 292 | 1472 | 70 | +14.1% |
| `engine_text.c` | 746 | 19 | 886 | 0 | +15.8% |
| *miu1* | *2152* | *4437* | *2805* | *4160* | *+5.7%* |
| `out_main.c` | 683 | 94 | 1071 | 0 | +37.8% |
| `out_combat.c` | 858 | 295 | 1320 | 54 | +19.2% |
| `out_places.c` | 793 | 1034 | 1371 | 639 | +10.0% |
| `out_world.c` | 1220 | 207 | 1746 | 130 | +31.5% |
| *out* | *3554* | *1630* | *5508* | *823* | *+22.1%* |
| `twn_main.c` | 709 | 247 | 1054 | 76 | +18.2% |
| `twn_combat.c` | 1140 | 175 | 1442 | 16 | +10.9% |
| `twn_drop.c` | 929 | 225 | 1128 | 29 | +0.3% |
| `twn_shops.c` | 426 | 1282 | 761 | 1091 | +8.4% |
| `twn_buy.c` | 786 | 218 | 835 | 96 | -7.3% |
| `twn_sell.c` | 499 | 206 | 611 | 0 | -13.3% |
| `twn_pub.c` | 506 | 1059 | 1652 | 7 | +6.0% |
| *twn* | *4995* | *3412* | *7483* | *1315* | *+4.7%* |
| `cas_main.c` | 794 | 439 | 1197 | 94 | +4.7% |
| `cas_combat.c` | 1283 | 243 | 1574 | 52 | +6.6% |
| `cas_items.c` | 1004 | 328 | 1380 | 34 | +6.2% |
| `cas_king.c` | 573 | 860 | 1460 | 8 | +2.4% |
| *cas* | *3654* | *1870* | *5611* | *188* | *+5.0%* |
| `dng_main.c` | 745 | 376 | 1083 | 70 | +2.9% |
| `dng_view.c` | 1915 | 287 | 1894 | 194 | -5.2% |
| `dng_gen.c` | 360 | 187 | 424 | 185 | +11.3% |
| `dng_combat.c` | 1570 | 514 | 2151 | 113 | +8.6% |
| `dng_monsters.c` | 1072 | 130 | 1271 | 1 | +5.8% |
| `dng_shape.c` | 159 | 2568 | 168 | 2567 | +0.3% |
| *dng* | *5821* | *4062* | *6991* | *3130* | *+2.4%* |
| `spa_main.c` | 1082 | 729 | 1893 | 130 | +11.7% |
| `spa_flight.c` | 1278 | 366 | 1663 | 136 | +9.4% |
| `spa_combat.c` | 1248 | 235 | 1480 | 0 | -0.2% |
| `spa_draw.c` | 1299 | 3693 | 1338 | 3669 | +0.3% |
| *spa* | *4907* | *5023* | *6374* | *3935* | *+3.8%* |
| `gen_main.c` | 1150 | 933 | 2158 | 146 | +10.6% |
| `gen_format.c` | 1107 | 1298 | 1490 | 1049 | +5.6% |
| `gen_image.c` | 0 | 3289 | 0 | 3328 | +1.2% |
| `gen_rwts.c` | 1028 | 54 | 990 | 24 | -6.3% |
| *gen* | *3285* | *5574* | *4638* | *4547* | *+3.7%* |
| `tm_main.c` | 404 | 874 | 1320 | 0 | +3.3% |
| `tm_math.c` | 370 | 12 | 369 | 0 | -3.4% |
| `tm_attack.c` | 700 | 171 | 956 | 43 | +14.7% |
| `tm_spells.c` | 706 | 386 | 1048 | 8 | -3.3% |
| `tm_mondain.c` | 953 | 310 | 1212 | 0 | -4.0% |
| `tm_cells.c` | 686 | 312 | 684 | 281 | -3.3% |
| `tm_render.c` | 1046 | 1193 | 1144 | 1121 | +1.2% |
| *tm* | *4865* | *3258* | *6733* | *1453* | *+0.8%* |
| **Total** | **38733** | **47297** | **52842** | **37657** | **+5.2%** |

The original's bytes that no C file translates are left out of the
table: the jump-vector tables of STUPH and the file library, which
exist so that separately assembled programs can call them, routines
that nothing calls, and padding. They come to 413 bytes of code and
569 of data, and `sizes.txt` gives the reason for each. The runtime
library's helpers that a link adds, such as `mul16`, `bin16_to_bcd`,
and the 55 bytes of `inline_str_arg` and `inline_str_ret` that read
the text after a `JSR`, are outside the units and so outside the
table.

The C's tables are the original's, so the data columns differ mostly
by the text after each `JSR`, which counts as code in the C's objects.
The rest of the difference is in the code. The largest differences are in
OUT and U1.INTRO. The original saves code with techniques the C doesn't copy: operands
patched in place, routines with two entry points, dispatch through
tables of addresses, and arguments other than text placed in the bytes
after a `JSR`.
The rest comes from code the compiler could write better, such as
arithmetic redone on every pass of a loop, a signed byte widened to 16
bits for a comparison with zero, and a `switch` case that does nothing
but call a function compiled as a call and a jump.
