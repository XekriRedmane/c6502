/*
    Links the resident library STUPH and the resident engine MI.U1
    alone, with the overlay's entry, overlay_entry, left at $8956
    (engine.h). The two programs are loaded separately, STUPH at
    $0800-$1FFF and MI.U1 from $7000, and this script places each where
    the original's is.

    STUPH keeps the original's layout up to its vector table: the font
    at $0800, the map tiles at $0C00, the scanline tables at $1200, and
    plot()'s column tables at $1380. stuph_machine.c's code stubs take
    the vector table's place at $1583, and its interrupt handler
    follows at $1594, the address its INT_PARM gives ProDOS. The rest of
    the library's units fill the region stuph, to $1FFF.

    MI.U1 starts with miu1_entry at $7000, which jumps to $8956, and
    engine_modes.c's QUIT_STUB at $7003, the address quit_jump is
    declared at. The rest of the engine fills the region engine, to the
    overlay address. engine_boot.c's startup code belongs at $8956
    itself, $8956-$89BC in the original, where the first overlay loads
    over it.

    The runtime library's helpers (runtime.o), __zp_init, and __spill
    go at the end of the engine's region, with everything else the
    script doesn't name. The engine's units are named one by one before
    them, so that an overlay's script, which places the same units the
    same way, gives each the same address.

    The file library, system_mlib.o and prodos_mli.o, is linked in at
    $B700 as u1system.ld places it, as a stand-in for the copy that
    U1.SYSTEM installs there, because c6502 can't call the C functions
    of a separately linked program (mlib.h). STUPH's own two MLI calls,
    which allocate and free its interrupt handler, go through the
    stand-in's prodos_mli.

    Each region is the original's span, and what doesn't fit in it goes
    in the region over, at $D000-$FFEF, where ProDOS sits, so that the
    program can't run until over is empty. over holds 1,805 bytes.
    stuph_input.o's code (689 bytes) is there because the region stuph
    is 106 bytes too small for the library. engine_modes.o's data, the
    skull and the disk names (992 bytes), is there because the region
    engine is 577 bytes too small for the engine. engine_boot.o's
    startup code and its data (124 bytes) are there because the startup
    code is 15 bytes longer than the original's, so nothing is at $8956.
    The startup code comes last in over, so that an overlay's own
    sections can follow the shared ones there.

    An overlay's script places these sections the same way and leaves
    out engine_boot.o, whose startup code would take the overlay's
    $8956 (PORTING.md, overlay_template.ld).
*/
MEMORY
{
    stuph (rwx) : ORIGIN = 0x15A0, LENGTH = 0x2000 - 0x15A0
    engine (rwx) : ORIGIN = 0x7006, LENGTH = 0x8956 - 0x7006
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
        engine_boot.o(.bootstrap .rodata .rodata.*)
    } > over

    .miu1_entry 0x7000 : { engine_boot.o(.miu1_entry) }
    .quit_stub 0x7003 : { engine_modes.o(.quit_stub) }

    .engine : {
        engine_modes.o(.text .text.* .data .data.* .bss .bss.*)
        engine_popups.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_state.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_strings.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        engine_text.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > engine
}
