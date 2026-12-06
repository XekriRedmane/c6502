/*
    Places MAKE.INDATA where the original was, from $1E00, with mi_build
    (makeindata.o's section .entry) at $1E00, where the file library's
    BRUN enters the program.

    Unpacking the castle picture writes all of page 1, $2000-$3FFF, and
    the dissolve clears page 2, $4000-$5FFF, so where each piece goes
    depends on when it runs.

      low   $1E00-$1FFF  mi_build, the decoder's state, and the code
                         and data the script doesn't name. Neither page
                         lies here, so nothing here is overwritten. This
                         is the original's code span.
      art   $2000-       MI_ART_IMAGE, which mi_build copies to $6000
                         before page 1 is written. It is 8751 bytes, so
                         it runs past $4000.
      high  after art    MI_TITLE_STREAM, the decoder (makeindata.o's
                         section .text.high), and the logo's unpacker
                         and packed logo (makeindata_logo.o). These are
                         read or run while page 1 is written and before
                         page 2 is cleared, so they have to lie between
                         $4000 and $5FFF, which art's size gives them.

    The original's file runs to $5434, and the program has to end below
    $6000, where the artwork goes. The link fails with a message if a
    region overflows.

    Data in .bss has no separate section and is loaded as zeros with the
    code.
*/
MEMORY
{
    low (rwx) : ORIGIN = 0x1E00, LENGTH = 0x2000 - 0x1E00
    image (rwx) : ORIGIN = 0x2000, LENGTH = 0x6000 - 0x2000
}

SECTIONS
{
    .entry 0x1E00 : { makeindata.o(.entry) } > low
    .art : { makeindata_art.o(.rodata.art) } > image
    .high : {
        makeindata_art.o(.rodata.title)
        makeindata.o(.text.high)
        makeindata_logo.o(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > image
    .low : {
        *(.text .text.* .rodata .rodata.* .data .data.* .bss .bss.*)
    } > low
}
