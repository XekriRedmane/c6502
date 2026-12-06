/*
    stuph.h -- the resident library STUPH: what the engine and the seven
    overlays call and read, and what the library's own units share.

    STUPH is the game's platform layer, loaded at $0800-$1FFF for the
    whole session. It holds the font and the map tiles, the hi-res
    address tables, double-buffered page flipping, the text window and
    its glyph blitter, the map renderer, the keyboard's type-ahead
    queue, the sound effects and their queue, the random number
    generator, plotting and line drawing, and the loader that caches
    files on /RAM. The original reaches it through 34 JMPs at $1583.
    In C every caller calls the routine by name, so the table isn't
    translated, and each vector's routine is declared below under its
    label in lowercase, with C parameters and return values in place of
    registers and flags.

    Terminology. The draw page is the hi-res page that drawing goes to,
    and the shown page is the one on the screen. ZP_PAGE_XOR is $00 when
    the draw page is page 1 ($2000) and $60 when it's page 2 ($4000).
    ZP_PAGE_TGL is $60 while the game double-buffers and $00 when every
    draw goes to one page. The text routines write both pages (the draw
    page and the draw page XOR ZP_PAGE_TGL), so text survives a flip.
    The map viewport and pixel graphics go to the draw page alone.

    A text row is 8 scanlines, so text row r starts at scanline 8r. The
    screen is 40 columns of 7-pixel screen bytes by 24 text rows. The
    text window is the Monitor's, MON_WNDLFT through MON_CV below.
    font_draw() draws nothing in a column past the window's right edge,
    but rows aren't clipped, so text can be drawn on a row outside the
    window, as menu_pick() does with its title.

    The file library at $B700 belongs to U1.SYSTEM, which installs it.
    The declarations of it here are the ones this library and the engine
    use, at the addresses of the original's vectors. They have to match
    system.h's when that header exists.
*/
#ifndef ULTIMA1_STUPH_H
#define ULTIMA1_STUPH_H

#include <stdbool.h>
#include <stdint.h>

#include "apple2.h"

/* ---- Zero page the library shares with the game ---------------------- */

/* The player's map column and row (0-63), the center of draw_map()'s
 * view. The overlays that draw a map set them before calling
 * draw_map(). */
extern uint8_t ZP_PLR_X [[c6502::address(0x00)]];
extern uint8_t ZP_PLR_Y [[c6502::address(0x01)]];

/* The pen of plot(), line_to(), and line_again(), a pixel column 0-255
 * and a pixel row 0-127 of the 256 x 128 viewport. Column x is screen
 * dot x + 12, so column 0 is bit 5 of screen byte 1, and row y is
 * scanline y + 16. plot() skips columns 0, 1, 254, and 255, and any
 * row with bit 7 set. line_again() still plots the dots of a shallow
 * line (more columns than rows) that fall on a row with bit 7 set,
 * except the first dot on that row, on the row it plotted last, as the
 * original does. line_to() and line_again() leave the pen at the
 * line's end, so that chained calls draw a polyline. */
extern uint8_t ZP_PX [[c6502::address(0x06)]];
extern uint8_t ZP_PY [[c6502::address(0x07)]];
/* The end of the last line_to(), which line_again() draws to. */
extern uint8_t ZP_LX2 [[c6502::address(0x08)]];
extern uint8_t ZP_LY2 [[c6502::address(0x09)]];

/* The Monitor's text window and cursor, which every text routine of the
 * library and the engine uses. The window is MON_WNDWDTH columns from
 * column MON_WNDLFT, and rows MON_WNDTOP through MON_WNDBTM - 1. The
 * cursor's column MON_CH counts from the window's left edge, and its
 * row MON_CV counts from the top of the screen. */
extern uint8_t MON_WNDLFT [[c6502::address(0x20)]];
extern uint8_t MON_WNDWDTH [[c6502::address(0x21)]];
extern uint8_t MON_WNDTOP [[c6502::address(0x22)]];
extern uint8_t MON_WNDBTM [[c6502::address(0x23)]];
extern uint8_t MON_CH [[c6502::address(0x24)]];
extern uint8_t MON_CV [[c6502::address(0x25)]];

/* The type-ahead queue. ZP_KEY_BUF holds ZP_KEY_CNT keys (0-4), oldest
 * first, each as KBD gave it, with bit 7 set. */
extern uint8_t ZP_KEY_BUF [[c6502::zeropage(0x74)]][4];
extern uint8_t ZP_KEY_CNT [[c6502::zeropage(0x78)]];
/* The sound effects that page_flip() plays at the end of the frame.
 * ZP_SFX_Q holds ZP_SFX_CNT effect codes (0-4), oldest first. */
extern uint8_t ZP_SFX_Q [[c6502::zeropage(0x79)]][4];
extern uint8_t ZP_SFX_CNT [[c6502::zeropage(0x7D)]];
/* XORed into every byte the text routines write: $00 draws white on
 * black, and $7F draws inverse video. */
extern uint8_t ZP_INVERSE [[c6502::zeropage(0x7E)]];
/* The draw page and the double-buffering toggle (see Terminology). */
extern uint8_t ZP_PAGE_XOR [[c6502::zeropage(0x7F)]];
extern uint8_t ZP_PAGE_TGL [[c6502::zeropage(0x80)]];

/* ---- The library's tables and flags ---------------------------------- */

/* The font: 128 glyphs of 8 scanlines, one screen byte wide, stored
 * scanline-major, so scanline s of glyph g is FONT_BANK[s][g]. Glyphs
 * $20-$7B are ASCII. Glyphs $00-$19 are the border's terrain strips in
 * pairs, and font_draw() draws glyph g + 1 in place of any glyph g
 * below $1A at an odd screen byte, so that the strips' colors line up.
 * Glyphs $7C-$7F are the four frames of the flashing cursor. TWN and
 * CAS exchange the whole bank with their MAPCHARS bank at $B000 to
 * draw a town's or castle's map, and exchange the two back afterward.
 * The linker script keeps it at $0800, where the original's is. */
extern uint8_t FONT_BANK[8][128];

/* The map tiles: 96 glyphs of 16 scanlines, scanline s of glyph g at
 * TILE_BANK[96 * s + g]. Map cell code c draws as glyphs c (left) and
 * c + 1 (right), 14 x 16 pixels, and draw_map() ignores bits 0 and 7
 * of the code. draw_map() rotates and swaps bytes of
 * it to animate the water, the flags, and the ship. At $0C00. */
extern uint8_t TILE_BANK[16 * 96];

/* The page-1 address of each of the 192 scanlines, low and high bytes.
 * XOR the high byte with ZP_PAGE_XOR for the draw page. Text row r
 * starts at scanline 8r, and pixel row y of plot()'s viewport is
 * scanline y + 16. At $1200 and $12C0. */
extern const uint8_t HGR_ROW_LO[192];
extern const uint8_t HGR_ROW_HI[192];

/* plot()'s column tables, indexed by pixel column 0-255. XCOL_TBL gives
 * the screen byte (2-37), or 0 for columns 0, 1, 254, and 255, which
 * plot() skips. XMASK_TBL gives the pixel's bit in that byte, with bit
 * 7 set, so that the color's bit 7 replaces the byte's. At $1380 and
 * $1480. */
extern const uint8_t XCOL_TBL[256];
extern const uint8_t XMASK_TBL[256];

/* The current continent's map, 64 x 64 cell codes, MAP_BASE[row][col],
 * which OUT expands there and draw_map() draws. GEN loads the save
 * file there (its GAME_VARS) before copying it into the player block. */
extern uint8_t MAP_BASE [[c6502::address(0x6000)]][64][64];

/* $00 when the player has turned sound off, $FF when on. sound_set()
 * writes it, and the engine copies it to and from the player block. On
 * a IIgs it picks the speed (see sound_set()). sfx_play() plays effects
 * whatever its value. */
extern uint8_t sound_on;
/* $00 when sound effects are off, $FF when on. sfx_play() plays
 * nothing while it's $00. */
extern uint8_t sfx_on;
/* The map cell code that draw_map() draws at the player's cell, the
 * tile of the player's transport. */
extern uint8_t player_tile;

/* ---- Sound effect codes ----------------------------------------------- */

/* The codes sfx_play() and sfx_queue() take. The names follow their
 * use. */
enum : uint8_t {
    SFX_THUD = 0x00,    /* a short noise burst: the move thump, a hit */
    SFX_RUMBLE = 0x02,  /* a long rumble, played twice at death */
    SFX_NOISE = 0x04,   /* noise with a rising pitch: an explosion */
    SFX_BUZZ = 0x06,    /* a low two-voice buzz */
    SFX_TONE = 0x08,    /* a rising tone: the command beep */
    SFX_SIREN = 0x0A,   /* two voices sweeping together and back */
    SFX_FADE = 0x0C,    /* a long tone falling in pitch */
    SFX_TICK = 0x0E,    /* 16 slow clicks */
    SFX_BLAT = 0x10,    /* 50 fast clicks: the "Huh?" blat */
};

/* ---- The routines behind the vectors ---------------------------------- */

/* Sets up the machine once, at startup. Looks for an AppleMouse card in
 * slots 7 down to 1 and, if one is found, hooks its vertical-blank
 * interrupt, which frame_sync() then waits on. Notes that the machine
 * can read RDVBL when the ROM's ID bytes are $06 at $FBB3 and $E0-$EF
 * at $FBC0, which is so on a IIe or a IIgs and not on a IIc. On a IIgs it saves the speed and runs fast. Empties both
 * queues, sets ZP_PAGE_XOR, ZP_PAGE_TGL, and ZP_INVERSE to 0, and
 * selects hi-res, page 2, and full screen. Graphics mode is
 * selected by the first page_flip(). */
void lib_init(void);
/* Undoes lib_init() before the game leaves. Selects the ROM, sets the
 * full window, clears the screen and selects text mode with the
 * Monitor's HOME and INIT, turns the mouse card's interrupt off and
 * releases it, and puts a IIgs back at the speed lib_init() found. */
void lib_shutdown(void);

/* Loads the file whose pathname mlib_parse_path() last put in MLIB_PATH,
 * at the address its directory entry gives (file_load) or at addr
 * (file_load_at). On a machine with 128K, the file is first looked for
 * as /RAM/<name>, and a file loaded from the disk is then saved there,
 * so that the next load reads no disk. The error buzz is off for the
 * whole call. Returns 0 when the file loaded, else the file library's
 * error code. A failure to save the /RAM copy also returns its error,
 * except error 9 (the volume is full), after which the copy is deleted
 * and 0 returned. A /RAM copy loads at the address it was saved from,
 * where the first load from the disk put it, so file_load_at() puts
 * the file at addr only when it reads the disk. Callers retry through
 * disk_prompt() (engine.h). */
uint8_t file_load(void);
uint8_t file_load_at(void *addr);

/* Copies the shown page onto the draw page, all 8K. */
void page_copy(void);
/* Scrolls the text window up one text row, puts the cursor on the
 * bottom row, and clears that row with clr_row(). The rows are read
 * from page 1 and written to page 1 and to page 1 XOR ZP_PAGE_TGL,
 * whatever the draw page is, which reaches both pages only while the
 * game double-buffers. */
void text_scroll(void);
/* Clears the cursor's row of the text window on both pages, to the
 * background ($80 XOR ZP_INVERSE), and sets MON_CH to 0. */
void clr_row(void);
/* Clears from the cursor to the right edge of the window, on both
 * pages. Leaves the cursor where it was. */
void clr_eol(void);
/* Clears every row of the text window, leaving MON_CV at the top row
 * and MON_CH at 0. */
void clr_window(void);
/* Each sets the text window to one of the screen's regions and puts
 * the cursor at its top left: the whole 40 x 24 screen (win_full); the
 * stats panel, columns 31-39 of rows 20-23 (win_stats); the message
 * area, columns 0-29 of rows 20-23 (win_text); and the inside of the
 * viewport's border, columns 1-38 of rows 1-18 (win_view). The
 * original returns with A = 0, and some overlays store that A, as GEN
 * does into ZP_PAGE_TGL and ZP_PAGE_XOR after WIN_FULL. In C the
 * caller stores 0 itself. */
void win_full(void);
void win_stats(void);
void win_text(void);
void win_view(void);
/* Fills the map viewport of the draw page, scanlines 8-151 and screen
 * bytes 1-38, with black ($80). */
void view_clear(void);
/* Ends a frame. Waits with frame_sync(), shows the draw page, makes the
 * other page the draw page (ZP_PAGE_XOR ^= ZP_PAGE_TGL), selects
 * graphics, and plays every queued sound effect. */
void page_flip(void);
/* Draws glyph c & $7F of FONT_BANK at the text cursor on both pages,
 * XORed with ZP_INVERSE. Draws nothing when MON_CH is outside the
 * window. Doesn't move the cursor; char_out() (engine.h) does. */
void font_draw(uint8_t c);
/* Draws the 19 x 9 tile view of the map at MAP_BASE centered
 * on ZP_PLR_X, ZP_PLR_Y, with player_tile at the center, then calls
 * page_flip(), animates the tiles, and polls the keyboard. Cells off
 * the map draw as water, and creatures (codes $20-$58) draw one of
 * their two frames at random. */
void draw_map(void);
/* Calls delay_256(79) up to 7 times, polling the keyboard before each
 * call and returning as soon as a key is in the type-ahead queue. */
void key_delay(void);
/* Returns the next byte of the random number generator. */
uint8_t rnd(void);
/* Adds a waiting key to the type-ahead queue. A space empties the queue
 * first, so it cancels the keys typed before it. A key that finds the
 * queue full stays in KBD until there's room. */
void key_poll(void);
/* Waits for a key and returns it the way key_get() does. */
uint8_t key_wait(void);
/* Flashes the cursor once, waits with key_delay(), and returns the
 * oldest key of the queue, or 0 when there's none. The cursor's glyph
 * is erased when a key is returned. The key comes back as 7-bit ASCII,
 * with lowercase letters made uppercase and Delete made backspace
 * ($08). */
uint8_t key_get(void);
/* The same, but waits by drawing a frame of the map with draw_map(),
 * which keeps the world animated while the game waits. */
uint8_t key_get_anim(void);
/* Draws the next frame of the flashing cursor at the text cursor and
 * returns rnd(). The cursor's flashing thus advances the random
 * numbers. */
uint8_t cursor_flash(void);
/* Plays sound effect code effect (SFX_THUD through SFX_BLAT) now. Odd
 * codes, codes above SFX_BLAT, and any code while sfx_on is $00 play
 * nothing. Interrupts are masked while it plays, and on a IIgs with
 * sound_on set it runs at 1 MHz and then fast. */
void sfx_play(uint8_t effect);
/* Queues effect for the next page_flip(). When four are queued, the
 * oldest plays first to make room. When the newest queued effect is
 * SFX_THUD, the new effect is written over it, but the count still
 * grows by one, so the slot after it plays too with whatever code it
 * last held. That's a bug of the original's, kept. */
void sfx_queue(uint8_t effect);
/* Plays and removes the oldest queued effect. Returns true while more
 * effects remain queued, so that `while (sfx_drain())` plays them
 * all. */
bool sfx_drain(void);
/* Selects color 0-7 (the value is taken mod 8) for plot() and the
 * lines. The colors are Applesoft's HCOLOR values, which are black,
 * green, violet, white, black, orange, blue, and white. */
void color_set(uint8_t color);
/* Plots one color pixel, a pair of dots, at the pen (ZP_PX, ZP_PY) on
 * the draw page. */
void plot(void);
/* Draws a line from the pen to (x, y), plotting both ends, and leaves
 * the pen at (x, y). line_again() draws to the (ZP_LX2, ZP_LY2) that
 * the last line_to() stored, or that the caller stored there. */
void line_to(uint8_t x, uint8_t y);
void line_again(void);
/* Sets sound_on to $FF when on is nonzero and $00 when it's zero, and
 * returns the value stored. On a IIgs, sound on runs the machine fast
 * and sound off at 1 MHz. */
uint8_t sound_set(uint8_t on);
/* Touches a Disk II soft switch when sound_on is $00, which slows an
 * accelerator board to 1 MHz for a while. With sound on the effects do
 * that themselves. */
void accel_nudge(void);
/* Polls the keyboard, then waits for the next vertical-blank interrupt
 * when there's a mouse card, polling the keyboard as it waits. On a
 * machine that can read RDVBL it waits until RDVBL's bit 7 next falls
 * from 1 to 0, and on any other it returns at once. */
void frame_sync(void);
/* Waits units * (units + 1) / 2 passes of a delay loop at 1 MHz,
 * where units = 0 counts as 256. On a IIgs it drops to 1 MHz around
 * the loop, and elsewhere it first touches a Disk II soft switch to
 * slow an accelerator board. VDELAY isn't one of the vectors, but the
 * engine and the overlays call it at its fixed address, $15E9. */
void vdelay(uint8_t units);

/* ---- The file library at $B700, installed by U1.SYSTEM ---------------- */

/*
    The original's vectors take their arguments from the bytes after the
    JSR, a path either inline or through an inline pointer. In C one
    function stands for both forms. Each returns 0 on success and the
    library's error code on failure. The library buzzes the speaker on an
    error unless bit 7 of MLIB_QUIET is set.

    c6502 links a call to a routine at a fixed address only when the
    routine takes its arguments in registers and zero page (zp_abi), so
    these take the path's address in A (low byte) and X (high byte), a
    load or save address in $F0-$F1, and a save's length in $F2-$F3.
    That convention is this header's choice, and U1.SYSTEM's C file
    library has to take its arguments the same way at these addresses.
*/
/* Loads the file at path at the address its directory entry gives. */
[[c6502::zp_abi, c6502::address(0xB71E)]]
uint8_t mlib_bload(const char *path [[c6502::in_ax]]);
/* Loads the file at path at addr. */
[[c6502::zp_abi, c6502::address(0xB721)]]
uint8_t mlib_bload_at(void *addr [[c6502::zeropage(0xF0)]], const char *path [[c6502::in_ax]]);
/* Writes len bytes from addr to the file at path. A file that doesn't
 * exist is created, with addr as its load address. */
[[c6502::zp_abi, c6502::address(0xB724)]]
uint8_t mlib_bsave(const void *addr [[c6502::zeropage(0xF0)]], uint16_t len [[c6502::zeropage(0xF2)]],
                   const char *path [[c6502::in_ax]]);
/* Deletes the file at path. */
[[c6502::zp_abi, c6502::address(0xB730)]]
uint8_t mlib_destroy(const char *path [[c6502::in_ax]]);
/* Copies the zero-terminated path into MLIB_PATH, for file_load(). */
[[c6502::zp_abi, c6502::address(0xB736)]]
void mlib_parse_path(const char *path [[c6502::in_ax]]);

/* Bit 7 set turns off the error buzz. */
extern uint8_t MLIB_QUIET [[c6502::address(0xB73C)]];
/* The pathname of the last call, as ProDOS takes it, a length byte
 * followed by that many characters. */
extern uint8_t MLIB_PATH [[c6502::address(0xBA79)]][65];
/* The parameter block of the library's MLI READ and WRITE calls. After
 * a load, data_buffer is where the file went and trans_count how many
 * bytes it had. */
struct mli_rw_params {
    uint8_t param_count;
    uint8_t ref_num;
    uint8_t *data_buffer;
    uint16_t request_count;
    uint16_t trans_count;
};
extern struct mli_rw_params PARM_RW [[c6502::address(0xBAF0)]];

/* ---- Shared by the library's own units -------------------------------- */

/* Busy-waits count * (count + 1) / 2 passes, count = 0 counting as
 * 256 (the original's DELAY_256). */
void delay_256(uint8_t count);
/* Adds key k, read from KBD with bit 7 set, to the type-ahead queue
 * (the original's KEY_STASH, KEY_POLL after its read of KBD). */
void key_stash(uint8_t k);
/* Rotates glyph g of TILE_BANK down one scanline, the bottom scanline
 * wrapping to the top (the original's TILE_ROLL). */
void tile_roll(uint8_t g);

#endif
