/*
    stuph_draw.c -- the library's drawing: the pixel color, plotting and
    lines for the wireframe views, the text window's scrolling,
    clearing, and presets, the glyph blitter, and the tile roll that
    animates the water.

    Translates from STUPH: COLOR_SET, COLOR_EVEN, COLOR_ODD, PLOT,
    PLOT_PAIR, PLOT_CEVEN, PLOT_CODD, LINE_TO, LINE_AGAIN, TEXT_SCROLL,
    CLR_ROW, CLR_ROW_A, CLR_EOL, WIN_TEXT, WIN_STATS, WIN_FULL,
    WIN_VIEW, CLR_WINDOW, FONT_DRAW, FONT_XSAV, TILE_ROLL2, and
    TILE_ROLL.

    A hi-res color depends on whether the screen byte is even or odd,
    so each color has a mask for even bytes and one for odd bytes. A
    pixel is written by replacing the bits of XMASK_TBL in the screen
    byte with the color mask's.

    Departures from the original:

    - COLOR_SET patches the immediate operands of PLOT's two LDAs,
      which are the variables plot_even and plot_odd.
    - PLOT keeps the screen row's address in ZP_HGR_PTR ($26), and the
      lines' shallow loop plots on the row PLOT last found, which is
      stale when the line starts below the viewport (a row with bit 7
      set). DEATH and SPA's blitter also write $26 in the original, and
      the C of DEATH and the blitter doesn't, so the stale row can
      differ from the original's.
    - TILE_ROLL2 rotates glyphs Y and Y+1, and its one caller,
      DRAW_MAP, passes 0, so draw_map() calls tile_roll() for glyphs 0
      and 1. TILE_ROLL ends by storing the byte that came round to
      plane 0 again, which changes nothing, and tile_roll() leaves that
      store out.
    - FONT_DRAW gives back A as well as X, which it saves in FONT_XSAV.
      font_draw() promises only X, and saves it on the stack.
*/
#include "stuph.h"

/* ---- Plot and line ---------------------------------------------------- */

static const uint8_t COLOR_EVEN[8] = {
    0x00, 0x2A, 0x55, 0x7F, 0x80, 0xAA, 0xD5, 0xFF,
};
static const uint8_t COLOR_ODD[8] = {
    0x00, 0x55, 0x2A, 0x7F, 0x80, 0xD5, 0xAA, 0xFF,
};

/* The color's masks for even and odd screen bytes. */
static uint8_t plot_even = 0x80;
static uint8_t plot_odd = 0x80;

void color_set(uint8_t color)
{
    color &= 7;
    plot_even = COLOR_EVEN[color];
    plot_odd = COLOR_ODD[color];
}

/* Points ZP_HGR_PTR at pixel row y of the viewport on the draw page. */
static void set_plot_row(uint8_t y)
{
    uint8_t s = y + 16;
    ZP_HGR_PTR = (uint8_t *)(HGR_ROW_LO[s] | (HGR_ROW_HI[s] ^ ZP_PAGE_XOR) << 8);
}

/* Plots the dot at pixel column x of the row at ZP_HGR_PTR, unless the
 * column is off the viewport. */
static void plot_dot(uint8_t x)
{
    uint8_t col = XCOL_TBL[x];
    if (col == 0)
        return;
    uint8_t color = (col & 1) ? plot_odd : plot_even;
    uint8_t s = ZP_HGR_PTR[col];
    ZP_HGR_PTR[col] = s ^ ((color ^ s) & XMASK_TBL[x]);
}

/* Plots the dots at columns x and x + 1 of the row at ZP_HGR_PTR, one
 * color pixel. */
static void plot_pair(uint8_t x)
{
    plot_dot(x);
    plot_dot(x + 1);
}

void plot(void)
{
    if (ZP_PY & 0x80)
        return;
    set_plot_row(ZP_PY);
    plot_pair(ZP_PX);
}

void line_to(uint8_t x, uint8_t y)
{
    ZP_LX2 = x;
    ZP_LY2 = y;
    line_again();
}

/* Bresenham's line, with one loop for lines steeper than 45 degrees,
 * which steps a row at a time, and one for the others, which steps a
 * column at a time and finds the row's address only when the row
 * changes. */
void line_again(void)
{
    plot();
    if (ZP_LX2 == ZP_PX && ZP_LY2 == ZP_PY)
        return;
    uint8_t xstep = 1;
    uint8_t ystep = 1;
    uint8_t dx;
    uint8_t dy;
    if (ZP_LX2 >= ZP_PX) {
        dx = ZP_LX2 - ZP_PX;
    } else {
        dx = ZP_PX - ZP_LX2;
        xstep = 0xFF;
    }
    if (ZP_LY2 >= ZP_PY) {
        dy = ZP_LY2 - ZP_PY;
    } else {
        dy = ZP_PY - ZP_LY2;
        ystep = 0xFF;
    }
    if (dy >= dx) {
        uint8_t count = dy;
        uint8_t err = dy >> 1;
        do {
            /* The sum keeps only its low byte, as the original's does,
             * which bends lines with dy above 128. */
            err += dx;
            if (err >= dy) {
                err -= dy;
                ZP_PX += xstep;
            }
            ZP_PY += ystep;
            plot();
        } while (--count);
    } else {
        uint8_t count = dx;
        uint8_t err = dx >> 1;
        do {
            ZP_PX += xstep;
            uint16_t sum = err + dy;
            err = (uint8_t)sum;
            if (sum >= dx) {
                err = (uint8_t)(sum - dx);
                ZP_PY += ystep;
                if (ZP_PY & 0x80)
                    continue;
                set_plot_row(ZP_PY);
            }
            plot_pair(ZP_PX);
        } while (--count);
    }
}

/* ---- The text window ------------------------------------------------- */

/* Returns the address of scanline s at the window's left edge, on page
 * 1. */
static uint16_t window_row(uint8_t s)
{
    return (HGR_ROW_LO[s] | HGR_ROW_HI[s] << 8) + MON_WNDLFT;
}

void text_scroll(void)
{
    uint8_t bottom = MON_WNDBTM - 1;
    MON_CV = bottom;
    uint8_t last = bottom * 8;
    uint8_t s = MON_WNDTOP * 8;
    do {
        uint8_t *dst1 = (uint8_t *)window_row(s);
        uint8_t *dst2 = (uint8_t *)((uint16_t)dst1 ^ ZP_PAGE_TGL << 8);
        const uint8_t *src = (const uint8_t *)window_row(s + 8);
        uint8_t x = MON_WNDWDTH;
        do {
            x--;
            uint8_t b = src[x];
            dst1[x] = b;
            dst2[x] = b;
        } while (x != 0);
    } while (++s < last);
    clr_row();
}

/* Clears text row row of the window from MON_CH to its right edge on
 * both pages, then polls the keyboard. */
static void clear_row_from_cursor(uint8_t row)
{
    uint8_t s = row * 8;
    uint8_t *dst1 = (uint8_t *)(window_row(s) ^ ZP_PAGE_XOR << 8);
    uint8_t background = 0x80 ^ ZP_INVERSE;
    for (uint8_t n = 8; n != 0; n--) {
        uint8_t *dst2 = (uint8_t *)((uint16_t)dst1 ^ ZP_PAGE_TGL << 8);
        uint8_t x = MON_CH;
        do {
            dst1[x] = background;
            dst2[x] = background;
        } while (++x < MON_WNDWDTH);
        dst1 += 0x400;
    }
    key_poll();
}

/* Clears text row row of the window, both pages, and sets MON_CH to
 * 0. */
static void clr_row_a(uint8_t row)
{
    MON_CH = 0;
    clear_row_from_cursor(row);
}

void clr_row(void)
{
    clr_row_a(MON_CV);
}

void clr_eol(void)
{
    if (MON_CH >= MON_WNDWDTH) {
        key_poll();
        return;
    }
    clear_row_from_cursor(MON_CV);
}

void win_text(void)
{
    MON_WNDWDTH = 30;
    MON_WNDLFT = 0;
    MON_WNDBTM = 24;
    MON_WNDTOP = 20;
    MON_CV = 20;
    MON_CH = 0;
}

void win_stats(void)
{
    MON_WNDWDTH = 9;
    MON_WNDLFT = 31;
    MON_WNDBTM = 24;
    MON_WNDTOP = 20;
    MON_CV = 20;
    MON_CH = 0;
}

void win_full(void)
{
    MON_WNDWDTH = 40;
    MON_WNDBTM = 24;
    MON_WNDLFT = 0;
    MON_WNDTOP = 0;
    MON_CV = 0;
    MON_CH = 0;
}

void win_view(void)
{
    MON_WNDWDTH = 38;
    MON_WNDBTM = 19;
    MON_WNDLFT = 1;
    MON_WNDTOP = 1;
    MON_CV = 1;
    MON_CH = 0;
}

void clr_window(void)
{
    uint8_t row = MON_WNDTOP;
    MON_CV = row;
    do
        clr_row_a(row);
    while (++row < MON_WNDBTM);
}

/* ---- The glyph blitter and the tile roll ------------------------------- */

void font_draw(uint8_t c)
{
    if (MON_CH >= MON_WNDWDTH)
        return;
    uint8_t glyph = c & 0x7F;
    uint8_t s = MON_CV * 8;
    uint16_t addr = (window_row(s) ^ ZP_PAGE_XOR << 8) + MON_CH;
    if ((addr & 1) && glyph < 0x1A)
        glyph++;
    uint8_t *dst1 = (uint8_t *)addr;
    for (uint8_t i = 0; i < 8; i++) {
        uint8_t *dst2 = (uint8_t *)((uint16_t)dst1 ^ ZP_PAGE_TGL << 8);
        uint8_t b = FONT_BANK[i][glyph] ^ ZP_INVERSE;
        *dst1 = b;
        *dst2 = b;
        dst1 += 0x400;
    }
}

void tile_roll(uint8_t g)
{
    uint8_t carry = TILE_BANK[15 * 96 + g];
    for (uint8_t s = 0; s < 16; s++) {
        uint8_t b = TILE_BANK[s * 96 + g];
        TILE_BANK[s * 96 + g] = carry;
        carry = b;
    }
}
