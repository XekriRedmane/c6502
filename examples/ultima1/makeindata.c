/*
    makeindata.c -- MAKE.INDATA, which builds the two title screens and
    the intro's artwork, and dissolves the publisher's logo onto the
    screen.

    mi_build copies the artwork to $6000, unpacks the castle picture
    onto page 1, has mi_payload unpack the logo to $9600, dissolves the
    logo onto page 2 while page 2 is shown, and waits a few seconds
    unless a key is down. U1.INTRO then animates the castle picture on
    page 1, which isn't shown until its first frame of the horse.

    The castle picture is packed a column at a time, from column 39 to
    column 0, and in each column from line 191 to line 0. The stream's
    first two bytes are two markers, A and B, and after them a byte
    that is neither marker is a byte of the picture. Marker A starts a
    vertical run, followed by a count and a value. Marker B starts a
    block of bytes that is played several times, followed by the
    block's length and the number of times. Runs can be nested in a
    block, and mi_decode gives the exact rules.

    MAKE.INDATA, makeindata.asm: MI_ENTRY, MI_DECOMP, MI_DECODE,
    MI_PAGE_COPY, MI_BUILD, MI_FIZZLE, MI_FIZZLE_MASK, and
    MI_LOGO_BLIT.

    Departures from the original:

    - mi_build is at $1E00, where the file library's BRUN enters the
      program, and MI_ENTRY's JMP to it isn't needed.
    - The original copies its 8 pages at $2000, the logo unpacker and
      its packed logo, to $8700 and runs the unpacker there, because
      unpacking the castle picture overwrites $2000-$3FFF. Here the
      unpacker is mi_payload, and the linker script places it and the
      packed logo above $4000, so nothing is copied.
    - mi_decomp and mi_decode, which run while page 1 is being
      written, are placed above $4000 too, in section .text.high, and
      mi_decode's state is the static variables below, where the
      original keeps it in zero page at $00-$1F, which c6502 keeps for
      its runtime.
    - MI_PAGE_COPY copies 38 whole pages of artwork, which takes 977
      bytes of the castle's packed stream into $822F-$85FF behind the
      artwork. Nothing reads those bytes, and mi_page_copy copies only
      MI_ART_IMAGE's 8751 bytes.
    - The original's decoder keeps its state in bit 7 of two flag
      bytes, which here are the bools in_run and in_back.
    - MI_PAGE_COPY takes its source in X and Y, its destination's high
      byte in A, and its count of pages in MI_PAGES, and mi_page_copy
      takes pointers and a count of bytes.
    - MI_FIZZLE jumps to MI_LOGO_BLIT when a key is down, and here
      mi_fizzle calls mi_logo_blit and returns.
    - The screen holes of page 1, the last 8 bytes of each 128, aren't
      part of any line, and the unpacker leaves them holding the file's
      bytes. The C's file has other bytes at those addresses, so the
      holes differ. Nothing reads them.
    - The settle delay counts the original's passes, but the time a
      pass takes is whatever this compiler's code takes.
*/
#include "makeindata.h"

/* The single-bit masks of the dissolve, for the top three bits of the
 * shift register. */
static const uint8_t MI_FIZZLE_MASK[8] = {
    0x80, 0x40, 0x20, 0x10, 0x08, 0x04, 0x02, 0x01,
};

/* The decoder's state, which carries from one call of mi_decode to the
 * next. */
static const uint8_t *src;     /* the next byte of the stream */
static const uint8_t *back;    /* the start of the repeated block */
static uint8_t val;            /* the run's value */
static uint8_t sent_a;         /* marker A, which starts a run */
static uint8_t sent_b;         /* marker B, which starts a repeat */
static uint8_t run_len;        /* the bytes left in the run */
static uint8_t rep;            /* the repeat's number of lines */
static uint8_t rows;           /* the lines left in this pass of the block */
static uint8_t span;           /* the passes of the block left */
static bool in_run;
static bool in_back;

/*
    Stores the next byte of the castle picture at row[col]. The paths
    through the original's state machine jump into each other's middles,
    and the gotos follow them.
*/
[[c6502::section(".text.high")]] static void mi_decode(uint8_t *row, uint8_t col) {
    if (in_run)
        goto run;
    if (in_back)
        goto block;
    val = *src;
    if (val == sent_a)
        goto start_run;
    if (val != sent_b) {
        row[col] = val;
        src++;
        return;
    }
    src++;
    rep = rows = *src++;
    span = *src++;
    back = src;
    in_back = true;

block:
    if (*src != sent_a) {
        row[col] = *src++;
        goto tail;
    }
    /* With no lines left in this pass, the run starts over at the start
     * of the block, and the byte there is taken for the marker. */
    if (rows == 0)
        src = back;

start_run:
    src++;
    run_len = *src++;
    val = *src++;
    in_run = true;

run:
    row[col] = val;
    if (--run_len != 0)
        return;
    in_run = false;
    if (!in_back)
        return;
    rows -= 2;
    if (rows == 0)
        goto block;

tail:
    if (--rows != 0)
        return;
    rows = rep;
    if (--span == 0) {
        in_back = false;
        return;
    }
    src = back;
}

/* Returns the address of line on page 1. */
[[c6502::section(".text.high")]] static uint8_t *hgr1_line(uint8_t line) {
    return HGR1 + (line & 7) * 0x400 + (line >> 3 & 7) * 0x80 + (line >> 6) * 0x28;
}

/* Unpacks the picture packed at stream onto page 1, a column at a time
 * from the right, and each column from the bottom up. */
[[c6502::section(".text.high")]] static void mi_decomp(const uint8_t *stream) {
    in_run = false;
    in_back = false;
    rows = 0;
    src = stream;
    sent_a = *src++;
    sent_b = *src++;
    uint8_t col = 39;
    do {
        uint8_t line = 191;
        do {
            mi_decode(hgr1_line(line), col);
        } while (line-- != 0);
    } while (col-- != 0);
}

static void mi_page_copy(uint8_t *dst, const uint8_t *from, uint16_t count) {
    for (uint16_t i = 0; i < count; i++)
        dst[i] = from[i];
}

static void mi_logo_blit(void) {
    for (uint16_t i = 0; i < sizeof HGR2; i++)
        HGR2[i] = LOGO_BUF[i];
}

/*
    Clears page 2, shows it, and dissolves the logo onto it a pixel at a
    time. A 16-bit shift register with its taps at $B400 steps through
    every value but 0, and each value names a pixel. Its low 13 bits are
    the byte's offset in the page and its top 3 bits choose the bit
    from MI_FIZZLE_MASK. The value 0 never comes up, so the first byte
    of the page is copied whole at the end. When a key is down, the
    rest of the logo is copied at once. The key stays in KBD.
*/
static void mi_fizzle(void) {
    for (uint16_t i = 0; i < sizeof HGR2; i++)
        HGR2[i] = 0;
    (void)HIRES;
    (void)MIXCLR;
    (void)TXTPAGE2;
    (void)TXTCLR;
    uint16_t lfsr = 0xFFFF;
    uint16_t count = 0;
    do {
        bool feedback = lfsr & 1;
        lfsr >>= 1;
        if (feedback)
            lfsr ^= 0xB400;
        uint16_t offset = lfsr & 0x1FFF;
        uint8_t mask = MI_FIZZLE_MASK[lfsr >> 13];
        HGR2[offset] = (HGR2[offset] & ~mask) | (LOGO_BUF[offset] & mask);
        if (KBD & 0x80) {
            mi_logo_blit();
            return;
        }
    } while (++count != 0);
    HGR2[0] = LOGO_BUF[0];
}

/* Builds the title screens and the artwork, as the comment at the top
 * of the file describes, and then waits ten times for 32,896 passes of
 * a loop, stopping early when a key is down. */
[[c6502::section(".entry")]] void mi_build(void) {
    __init_makeindata();
    mi_page_copy(ART_BASE, MI_ART_IMAGE, sizeof MI_ART_IMAGE);
    mi_decomp(MI_TITLE_STREAM);
    mi_payload();
    mi_fizzle();
    for (uint8_t i = 10; i != 0; i--) {
        if (KBD & 0x80)
            return;
        (void)DRIVE_OFF;
        uint8_t outer = 0;
        do {
            [[c6502::keep]] for (uint8_t inner = outer; --inner;) {
            }
        } while (--outer);
    }
}
