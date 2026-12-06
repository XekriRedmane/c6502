/*
    The shared part of an overlay's linker script. An overlay's script,
    <overlay>.ld, is a copy of this file with the three places marked
    EDIT filled in, and with this comment replaced by one that says
    where the overlay goes and how many bytes its part of over holds
    and why (PORTING.md, "Linking").

    The overlay links with STUPH's and the engine's objects and the
    stand-in file library, which this script places exactly as
    resident.ld does, so that each of their sections gets the address
    it has in resident.ld's link. engine_boot.o is left out, because
    its startup code belongs at $8956, where the overlay loads over it.

    The overlay's region starts at $8956 and is as long as the
    overlay's binary in C:/w/u1orig/. OUT's out.bin is 5,230 bytes, so
    OUT's region is $8956-$9DC3. The overlay's entry, a function in a
    section named .entry, goes at $8956, where engine.h declares
    overlay_entry. What doesn't fit in the region goes in over, after
    the sections of STUPH and the engine that resident.ld puts there,
    where resident.ld puts engine_boot.o's. The runtime library's
    helpers, __zp_init, and __spill follow the overlay's own sections
    in the overlay's region.
*/
MEMORY
{
    stuph (rwx) : ORIGIN = 0x15A0, LENGTH = 0x2000 - 0x15A0
    engine (rwx) : ORIGIN = 0x7006, LENGTH = 0x8956 - 0x7006
    /* EDIT: the end of the original overlay. */
    overlay (rwx) : ORIGIN = 0x8956, LENGTH = 0x9DC4 - 0x8956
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
        /* EDIT: the overlay's sections that don't fit in its region,
         * if any. */
    } > over

    .quit_stub 0x7003 : { engine_modes.o(.quit_stub) }

    .engine : {
        engine_modes.o(.text .text.* .data .data.* .bss .bss.*)
        engine_popups.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_state.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_strings.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_text.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > engine

    /* EDIT: the unit that holds the overlay's entry. */
    .entry 0x8956 : { out_main.o(.entry) } > overlay
    .overlay : {
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > overlay
}
