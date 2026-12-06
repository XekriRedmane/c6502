/*
    The linker script of TM, the time machine overlay, a copy of
    overlay_template.ld (PORTING.md, "Linking").

    TM's region is $8956-$A910, the 8,123 bytes of tm.bin. TM's part of
    over is tm_attack.o, 1,083 bytes, which holds the Attack command,
    the victory, and pick_dir(). Without it, the overlay's sections run
    past the end of the region by 937 bytes. With it, 137 bytes of the
    region are left.

    The overlay links with STUPH's and the engine's objects and the
    stand-in file library, which this script places exactly as
    resident.ld does, so that each of their sections gets the address
    it has in resident.ld's link. engine_boot.o is left out, because
    its startup code belongs at $8956, where the overlay loads over it.

    The overlay's entry, tm_entry() in section .entry, goes at $8956,
    where engine.h declares overlay_entry. What doesn't fit in the region goes in over, after
    the sections of STUPH and the engine that resident.ld puts there,
    where resident.ld puts engine_boot.o's. The runtime library's
    helpers, __zp_init, and __spill follow the overlay's own sections
    in the overlay's region.
*/
MEMORY
{
    stuph (rwx) : ORIGIN = 0x15A0, LENGTH = 0x2000 - 0x15A0
    engine (rwx) : ORIGIN = 0x7006, LENGTH = 0x8956 - 0x7006
    overlay (rwx) : ORIGIN = 0x8956, LENGTH = 0xA911 - 0x8956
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
        tm_attack.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > over

    .quit_stub 0x7003 : { engine_modes.o(.quit_stub) }

    .engine : {
        engine_modes.o(.text .text.* .data .data.* .bss .bss.*)
        engine_popups.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_state.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_strings.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_text.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > engine

    .entry 0x8956 : { tm_main.o(.entry) } > overlay
    .overlay : {
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > overlay
}
