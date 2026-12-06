/*
    The linker script of OUT, the outdoors overlay, made from
    overlay_template.ld (PORTING.md, "Linking").

    OUT links with STUPH's and the engine's objects and the
    stand-in file library, which this script places exactly as
    resident.ld does, so that each of their sections gets the address
    it has in resident.ld's link. engine_boot.o is left out, because
    its startup code belongs at $8956, where the overlay loads over it.

    OUT's region is $8956-$9DC3, the 5,230 bytes of out.bin in
    C:/w/u1orig/. Its entry, out_entry() in out_main.c's section
    .entry, goes at $8956, where engine.h declares overlay_entry. The
    runtime library's helpers, __zp_init, and __spill follow OUT's own
    sections in the region.

    What doesn't fit in the region goes in over, after the sections of
    STUPH and the engine that resident.ld puts there, where
    resident.ld puts engine_boot.o's. OUT's part of over holds 2,357
    bytes, all of out_world.o (2,063 bytes) and out_combat.o's
    read-only data (294 bytes). Without them, the region is too small
    by 2,318 bytes, and with out_world.o alone moved, by 261 bytes.
*/
MEMORY
{
    stuph (rwx) : ORIGIN = 0x15A0, LENGTH = 0x2000 - 0x15A0
    engine (rwx) : ORIGIN = 0x7006, LENGTH = 0x8956 - 0x7006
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
        out_world.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        out_combat.o(.rodata .rodata.*)
    } > over

    .quit_stub 0x7003 : { engine_modes.o(.quit_stub) }

    .engine : {
        engine_modes.o(.text .text.* .data .data.* .bss .bss.*)
        engine_popups.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_state.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_strings.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_text.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > engine

    .entry 0x8956 : { out_main.o(.entry) } > overlay
    .overlay : {
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > overlay
}
