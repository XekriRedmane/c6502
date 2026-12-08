/*
    stuph_input.c -- the library's map renderer, its keyboard, the
    flashing cursor, and the random number generator.

    Translates from STUPH: KEY_XSAV, KEY_YSAV, ANIM_CNT1, ANIM_CNT2,
    ANIM_CNT3, DITHER_IX, DRAW_MAP, KEY_POLL, KEY_STASH, KEY_DELAY,
    KEY_WAIT, KEY_GET, KEY_GET_ANIM, KEY_CTX, CURSOR_FLASH, RND, and
    RND_STATE.

    The map renderer draws the 19 x 9 tile view a band of 16 scanlines
    at a time. For each band it first turns the band's 19 map cells into
    38 glyph codes, two for each cell, and then copies the glyphs'
    scanlines to the screen. It samples the keyboard once a band, so
    that typing ahead isn't lost while it draws.

    The random number generator is 16 bytes. Each call adds the last
    byte through the first fifteen as a running sum whose carries chain
    from byte to byte, adds the last byte into the first again, and then
    counts the 16 bytes up by one as one big-endian number, so that the
    state never sticks at zero. The first byte is the result. The
    cursor's flashing draws a number each time, so the sequence also
    depends on how long the player takes to type.

    Departures from the original:

    - KEY_GET and KEY_GET_ANIM save and restore the caller's X and Y in
      KEY_XSAV and KEY_YSAV. key_get() and key_get_anim() don't promise
      to give X and Y back, because the saves would cost 13 bytes more
      than their callers would gain.
    - The 38 glyph codes of a band are in zero page from MAPROW_BUF
      ($81) in the original, and in the local array codes here.
    - CURSOR_FLASH keeps its frame in the operand of an LDA, which is
      the variable cursor_frame.
*/
#include "stuph.h"

/* The frames left until the water flows, the castle's flag waves, and
 * the tower's flag waves. */
static uint8_t anim_water = 1;
static uint8_t anim_castle = 3;
static uint8_t anim_tower = 2;
/* The file library's code at $B700, whose bytes pick the creatures'
 * frames, and the index that walks through it. The library's state is
 * among these bytes too, so they're reached through a pointer rather
 * than an object that would overlap the library's objects (mlib.h). */
static const uint8_t *const MLIB_CODE = (const uint8_t *)0xB700;
static uint8_t dither_ix = 1;

static void tile_swap(uint16_t a, uint16_t b)
{
    uint8_t t = TILE_BANK[a];
    TILE_BANK[a] = TILE_BANK[b];
    TILE_BANK[b] = t;
}

void draw_map(void)
{
    uint8_t codes[38];
    uint8_t scanline = 8;
    uint8_t x0 = ZP_PLR_X - 9;
    uint8_t row = ZP_PLR_Y - 4;
    do {
        uint8_t k = KBD;
        if (k & 0x80)
            key_stash(k);
        if (row >= 64) {
            for (uint8_t i = 0; i < 38; i += 2) {
                codes[i] = 0;
                codes[i + 1] = 1;
            }
        } else {
            const uint8_t *cells = MAP_BASE[row];
            uint8_t col = x0;
            for (uint8_t i = 0; i < 38; i += 2) {
                uint8_t c = 0;
                if (col < 64) {
                    c = cells[col] & 0x7E;
                    /* A creature's two frames are codes c and c + 2. */
                    if (c >= 0x20 && c < 0x59)
                        c += MLIB_CODE[++dither_ix] & 2;
                }
                codes[i] = c;
                codes[i + 1] = c + 1;
                col++;
            }
        }
        if (row == ZP_PLR_Y) {
            codes[18] = player_tile;
            codes[19] = player_tile + 1;
        }
        row++;
        const uint8_t *plane = TILE_BANK;
        for (uint8_t n = 16; n != 0; n--) {
            uint8_t *dst = (uint8_t *)((HGR_ROW_LO[scanline] | (HGR_ROW_HI[scanline] ^ ZP_PAGE_XOR) << 8) + 1);
            scanline++;
            for (int8_t i = 37; i >= 0; i--)
                dst[i] = plane[codes[i]];
            plane += 96;
        }
    } while (scanline < 0x98);

    page_flip();
    if (--anim_water == 0) {
        anim_water = 2;
        tile_roll(0);
        tile_roll(1);
    }
    if (--anim_castle == 0) {
        anim_castle = 3;
        tile_swap(0x69, 0xC9);
    }
    if (--anim_tower == 0) {
        anim_tower = 2;
        tile_swap(0x12C, 0x18C);
    }
    /* The ship sparkles on every frame. */
    tile_swap(0xD9, 0x139);
    tile_swap(0xD8, 0x138);
    key_poll();
}

/* ---- The keyboard ------------------------------------------------------- */

void key_poll(void)
{
    uint8_t k = KBD;
    if (k & 0x80)
        key_stash(k);
}

void key_stash(uint8_t k)
{
    if (k == 0xA0)
        ZP_KEY_CNT = 0;
    if (ZP_KEY_CNT >= 4)
        return;
    ZP_KEY_BUF[ZP_KEY_CNT++] = k;
    (void)KBDSTRB;
}

void key_delay(void)
{
    for (uint8_t n = 7; n != 0; n--) {
        key_poll();
        if (ZP_KEY_CNT != 0)
            return;
        delay_256(0x4F);
    }
}

uint8_t key_wait(void)
{
    uint8_t k;
    do
        k = key_get();
    while (k == 0);
    return k;
}

/* Removes the oldest key from the queue, erasing the cursor, and
 * returns it as key_get() describes. */
static uint8_t key_pop(void)
{
    font_draw(' ');
    uint8_t k = ZP_KEY_BUF[0];
    ZP_KEY_CNT--;
    if (k == 0xFF)
        k = 0x88;
    if (k >= 0xE0)
        k ^= 0x20;
    for (uint8_t i = 1; i < 4; i++)
        ZP_KEY_BUF[i - 1] = ZP_KEY_BUF[i];
    return k & 0x7F;
}

uint8_t key_get(void)
{
    accel_nudge();
    cursor_flash();
    key_delay();
    return ZP_KEY_CNT != 0 ? key_pop() : 0;
}

uint8_t key_get_anim(void)
{
    accel_nudge();
    cursor_flash();
    draw_map();
    return ZP_KEY_CNT != 0 ? key_pop() : 0;
}

/* The cursor glyph drawn last, $7C-$7F. */
static uint8_t cursor_frame = 0x7C;

uint8_t cursor_flash(void)
{
    if (--cursor_frame < 0x7C)
        cursor_frame = 0x7F;
    font_draw(cursor_frame);
    return rnd();
}

/* ---- The random number generator ------------------------------------------- */

static uint8_t rnd_state[16] = {
    0x64, 0x76, 0x85, 0x54, 0xF6, 0x5C, 0x76, 0x1F, 0xE7, 0x12, 0xA7, 0x6B, 0x93, 0xC4, 0x6E, 0x1B,
};

uint8_t rnd(void)
{
    uint8_t sum = rnd_state[15];
    uint8_t carry = 0;
    for (int8_t i = 14; i >= 0; i--) {
        uint16_t s = sum + rnd_state[i] + carry;
        sum = (uint8_t)s;
        carry = s >> 8;
        rnd_state[i] = sum;
    }
    rnd_state[0] += rnd_state[15];
    for (int8_t i = 15; i >= 0 && ++rnd_state[i] == 0; i--) {
    }
    return rnd_state[0];
}
