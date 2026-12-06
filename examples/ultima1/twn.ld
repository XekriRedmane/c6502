/*
    Links TWN, the town overlay, which loads at $8956 over the engine's
    startup code. This script is overlay_template.ld with its three
    places filled in (PORTING.md, "Linking").

    TWN links with STUPH's and the engine's objects and the stand-in
    file library, which this script places exactly as resident.ld
    does, so that each of their sections gets the address it has in
    resident.ld's link. engine_boot.o is left out, because its startup
    code belongs at $8956, where the overlay loads over it.

    TWN's region is the span of the original's twn.bin, 8,461 bytes,
    $8956-$AA62. Its entry, twn_entry() in twn_main.o's section .entry,
    goes at $8956, where engine.h declares overlay_entry. The runtime
    library's helpers, __zp_init, and __spill follow TWN's own sections
    in the region. TWN reads TCMAPS at $4000, MAPCHARS at $B000, and
    its live map at $B400, none of which is in its region.

    What doesn't fit in the region goes in over, after the sections of
    STUPH and the engine that resident.ld puts there. TWN's part of
    over holds 1,241 bytes, twn_shops.o's data, which is mostly the
    shops' 48 names. The region is 1,154 bytes too small for TWN
    without them.
*/
MEMORY
{
    stuph (rwx) : ORIGIN = 0x15A0, LENGTH = 0x2000 - 0x15A0
    engine (rwx) : ORIGIN = 0x7006, LENGTH = 0x8956 - 0x7006
    overlay (rwx) : ORIGIN = 0x8956, LENGTH = 0xAA63 - 0x8956
    mlib (rwx) : ORIGIN = 0xB700, LENGTH = 0xBB00 - 0xB700
    over (rwx) : ORIGIN = 0xD000, LENGTH = 0xFFF0 - 0xD000
}

SECTIONS
{
    .font_bank 0x0800 : { stuph_banks.o(.font_bank) }
    .tile_bank 0x0C00 : { stuph_banks.o(.tile_bank) }
    .hgr_rows 0x1200 : { stuph_banks.o(.hgr_rows) }
    .plot_tables 0x1380 : { stuph_banks.o(.plot_tables) }
    .code_stubs 0x1583 : { stuph_machine.o(.code_stubs) }
    .int_handler 0x1594 : { stuph_machine.o(.int_handler) }

    .stuph : {
        stuph_banks.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        stuph_machine.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        stuph_draw.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        stuph_input.o(.rodata .rodata.* .data .data.* .bss .bss.*)
    } > stuph

    .mlib 0xB700 : {
        system_mlib.o(.mlib_jmp)
        system_mlib.o(.text .rodata .data .bss)
        prodos_mli.o(.text)
    } > mlib

    .over 0xD000 : {
        stuph_input.o(.text .text.*)
        engine_modes.o(.rodata .rodata.*)
        twn_shops.o(.rodata .rodata.*)
    } > over

    .quit_stub 0x7003 : { engine_modes.o(.quit_stub) }

    .engine : {
        engine_modes.o(.text .text.* .data .data.* .bss .bss.*)
        engine_popups.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_state.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_strings.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_text.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > engine

    .entry 0x8956 : { twn_main.o(.entry) } > overlay
    .overlay : {
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > overlay
}
