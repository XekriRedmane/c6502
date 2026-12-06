/*
    Places U1.INTRO where the original was, from $0800, with intro_cold
    (intro_show.o's section .entry) at $0800, where the file library's
    BRUN enters the program. The original fills $0800-$11A4, and the
    region prog is that span.

    Data in .bss has no separate section and is loaded as zeros with the
    code, which gives anim the zeros that the original's V_ variables
    are loaded with.

    The file library, system_mlib.o and prodos_mli.o, is linked in at
    $B700 as u1system.ld places it, as a stand-in for the copy that
    U1.SYSTEM installs there, because c6502 can't call the C functions
    of a separately linked program (mlib.h). It isn't part of
    U1.INTRO's file.

    What doesn't fit in prog goes in the region over, at $D000-$FFEF,
    where ProDOS sits, so that the program can't run until over is
    empty. over holds intro_actors.o's code, 1,755 bytes, because prog
    is 1,327 bytes too small for the program.
*/
MEMORY
{
    prog (rwx) : ORIGIN = 0x0800, LENGTH = 0x11A5 - 0x0800
    mlib (rwx) : ORIGIN = 0xB700, LENGTH = 0xBB00 - 0xB700
    over (rwx) : ORIGIN = 0xD000, LENGTH = 0xFFF0 - 0xD000
}

SECTIONS
{
    .entry 0x0800 : { intro_show.o(.entry) } > prog
    .prog : {
        intro_show.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        intro_actors.o(.rodata .rodata.* .data .data.* .bss .bss.*)
    } > prog
    .mlib 0xB700 : {
        system_mlib.o(.mlib_jmp)
        system_mlib.o(.text .rodata .data .bss)
        prodos_mli.o(.text)
    } > mlib
    .over 0xD000 : {
        intro_actors.o(.text .text.*)
    } > over
    .rest : { *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*) } > prog
}
