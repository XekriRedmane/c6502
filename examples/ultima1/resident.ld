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
    overlay address. engine_boot.c's startup code goes at $8956 itself,
    where the first overlay loads over it.

    The runtime library's helpers (runtime.o), __zp_init, and __spill
    go in the engine's region, with everything else the script doesn't
    name.

    The file library, system_mlib.o and prodos_mli.o, is linked in at
    $B700 as u1system.ld places it, as a stand-in for the copy that
    U1.SYSTEM installs there, because c6502 can't call the C functions
    of a separately linked program (mlib.h). STUPH's own two MLI calls,
    which allocate and free its interrupt handler, go through the
    stand-in's prodos_mli.

    An overlay's script places these sections the same way and leaves
    out engine_boot.o, whose startup code would take the overlay's
    $8956.

    The C doesn't fit the original's spans yet. The region stuph runs
    117 bytes past $1FFF, into hi-res page 1. The region engine runs
    844 bytes past $8955, over the startup code at $8956 and the start
    of every overlay. The region boot runs 15 bytes past $89BC, the end
    of the original's startup code. The lengths below allow exactly that
    much.
*/
MEMORY
{
    stuph (rwx) : ORIGIN = 0x15A0, LENGTH = 0x2000 - 0x15A0 + 117
    engine (rwx) : ORIGIN = 0x7006, LENGTH = 0x8956 - 0x7006 + 844
    boot (rwx) : ORIGIN = 0x8956, LENGTH = 0x89BD - 0x8956 + 15
    mlib (rwx) : ORIGIN = 0xB700, LENGTH = 0xBB00 - 0xB700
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
        stuph_input.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > stuph

    .mlib 0xB700 : {
        system_mlib.o(.mlib_jmp)
        system_mlib.o(.text .rodata .data .bss)
        prodos_mli.o(.text)
    } > mlib

    .miu1_entry 0x7000 : { engine_boot.o(.miu1_entry) }
    .quit_stub 0x7003 : { engine_modes.o(.quit_stub) }

    .engine : {
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > engine

    .bootstrap 0x8956 : { engine_boot.o(.bootstrap) } > boot
}
