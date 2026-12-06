/*
    Places U1.INTRO where the original was, from $0800, with intro_cold
    (intro_show.o's section .entry) at $0800, where the file library's
    BRUN enters the program.

    The original fills $0800-$11A4, and the C is larger, so the region
    runs to $1E00, where INTRO_COLD loads MAKE.INDATA and below which
    the program has to end. The link fails with a message if the
    program runs past it.

    Data in .bss has no separate section and is loaded as zeros with the
    code, which gives anim the zeros that the original's V_ variables
    are loaded with.
*/
MEMORY
{
    prog (rwx) : ORIGIN = 0x0800, LENGTH = 0x1E00 - 0x0800
}

SECTIONS
{
    .entry 0x0800 : { intro_show.o(.entry) } > prog
    .prog : {
        intro_show.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        intro_actors.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > prog
}
