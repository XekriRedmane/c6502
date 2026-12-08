/*
    engine_text.c -- the engine's text printers, the screen's frame, the
    number printer, the dice roll, the command reader, and the cost of a
    turn.

    Translates from MI.U1: CAP_FLAG, TICK_FOOD, TICK_MOVE, MSG_GETC,
    MSG_PTR, STR_GETC, STR_PTR, PRINT_HEX, PRINT_DIGIT, CHAR_OUT,
    PUTCH_RTS, PUTCH, PUTCH_NL_COND, PUTCH_NL_COL1, CURSOR_COL1,
    NEWLINE_ALT, NEWLINE, CR, WIN_SHRINK, STR_NTH_CAP, STR_FIRST,
    STR_NTH, MSG_AT, MSG_PRINT, CHAR_REPEAT, DRAW_SCREEN, DRAW_BORDERS,
    BIN2BCD, BCD_POW, PRINT_NUM16, PRINT_NUM8, DIGIT_OUT, NUM_ZSTATE,
    NUM_PAD, DIV10, RND_MOD, KEY_PENDING, PAUSE_ABORTABLE, KEY_ALIAS,
    GET_COMMAND, TICK, TICK_SND, and MOVE_CNT_INC.

    engine.h describes the text's control codes and the name tables.

    Departures from the original:

    - STR_NTH, STR_NTH_CAP, and STR_FIRST take their table from the
      bytes after their JSR, which STR_GETC reads through STR_PTR.
      Here the table is a parameter, read through an ordinary pointer.
    - MSG_PRINT and MSG_AT read the text after their JSR with MSG_GETC,
      through MSG_PTR. msg_print() reads it through its parameter,
      which [[c6502::inline_string]] points at those bytes.
    - STR_NTH_CAP and STR_NTH differ in CAP_FLAG, which STR_NTH_CAP sets
      and the first character clears. Here it's the local cap of
      print_name_at().
    - BIN2BCD converts in decimal mode, adding BCD_POW, the power of two
      of each set bit kept in BCD. bin2bcd() converts with
      __c6502_bin_to_bcd, and returns the digits where BIN2BCD leaves
      them in ZP_BCD. The builtin calls the runtime helper bin16_to_bcd,
      which the linker adds from the runtime library, so the helper's
      46 bytes are in each program that links this unit but not in the
      unit's size.
    - DIGIT_OUT keeps whether a digit has shown in NUM_ZSTATE, which is
      the local shown of print_digits().
    - TICK and TICK_SND are one body entered with the carry clear or
      set, and tick_snd() queues the sound and calls tick(). TICK_FOOD
      and TICK_MOVE hold their arguments, which here are parameters.
    - TICK and MOVE_CNT_INC test the carry out of their decimal-mode
      SBC and ADC. tick() and move_cnt_inc() add and subtract with
      __c6502_bcd_add and __c6502_bcd_sub, and since C can't read the
      carry, they compare the bytes instead.
    - MOVE_CNT_INC carries into FOOD_FRAC, the byte after MOVE_CNT's
      ten, when all nine of MOVE_CNT's upper bytes are 99. move_cnt_inc()
      stops at MOVE_CNT's last byte. The count reaches that point after
      10^20 moves.
    - GET_COMMAND tests only the high byte of DIR_STR_PTR, and the
      overlays clear only that byte. get_command() tests dir_str_ptr
      against nullptr.
    - NEWLINE saves X and Y only around its call of TEXT_SCROLL, and
      newline() saves them on every call.
*/
#include "engine.h"

/* ---- Characters ------------------------------------------------------- */

void char_out(uint8_t c)
{
    font_draw(c);
    MON_CH++;
}

void print_digit(uint8_t d)
{
    d = (d & 0x0F) + '0';
    if (d > '9')
        d += 'A' - '9' - 1;
    char_out(d);
}

void print_hex(uint8_t a)
{
    print_digit(a >> 4);
    print_digit(a);
}

void putch(uint8_t c)
{
    c &= 0x7F;
    if (c < '|')
        char_out(c);
    else if (c == '|')
        newline();
    else if (c == '~')
        putch_nl_col1();
    else if (c == '}')
        putch_nl_cond();
}

void putch_nl_cond(void)
{
    if (MON_CH < 2)
        cursor_col1();
    else
        putch_nl_col1();
}

void putch_nl_col1(void)
{
    newline();
    cursor_col1();
}

void cursor_col1(void)
{
    MON_CH = 1;
}

void newline_alt(void)
{
    clr_eol();
    newline();
}

void newline(void)
{
    if (++MON_CV >= MON_WNDBTM)
        text_scroll();
    cr();
}

void cr(void)
{
    MON_CH = 0;
}

void win_shrink(void)
{
    MON_WNDTOP++;
    MON_WNDBTM--;
    MON_WNDLFT++;
    MON_WNDWDTH -= 2;
    MON_CV = MON_WNDTOP;
    cr();
}

/* ---- Names and messages ----------------------------------------------- */

/* Prints name n of table. When cap is set, the name's first character
 * below '|' ends the capitalizing, and is made uppercase if it's a
 * lowercase letter. */
static void print_name_at(const uint8_t *table, uint8_t n, bool cap)
{
    const uint8_t *p = table;
    for (; n != 0; n--) {
        while (!(*p++ & 0x80)) {
        }
    }
    for (;;) {
        uint8_t c = *p++;
        if (c == 0x7F) {
            MON_CH += *p++;
            continue;
        }
        uint8_t out = c;
        if (cap) {
            out = c & 0x7F;
            if (out < '|') {
                if (out >= 'a' && out <= 'z')
                    out ^= 0x20;
                cap = false;
            }
        }
        putch(out);
        if (c & 0x80)
            return;
    }
}

void str_nth(const uint8_t *table, uint8_t n)
{
    print_name_at(table, n, false);
}

void str_nth_cap(const uint8_t *table, uint8_t n)
{
    print_name_at(table, n, true);
}

void str_first(const uint8_t *table)
{
    print_name_at(table, 0, false);
}

void msg_print(const char *text [[c6502::inline_string(self_contained)]])
{
    for (uint8_t c; (c = (uint8_t)*text) != 0; ++text) {
        if (c == 0x7F)
            MON_CH += (uint8_t)*++text;
        else
            putch(c);
    }
}

void msg_at(uint8_t col, uint8_t row, const char *text [[c6502::inline_string]])
{
    MON_CH = col;
    MON_CV = row;
    msg_print(text);
}

void char_repeat(uint8_t c, uint8_t count)
{
    do
        char_out(c);
    while (--count);
}

/* ---- The screen's frame ------------------------------------------------- */

/* The font's terrain-strip glyphs that draw the frame. */
enum : uint8_t {
    GLYPH_DIVIDER_TOP = 0x02,
    GLYPH_BORDER = 0x04,
    GLYPH_DIVIDER = 0x06,
    GLYPH_RIGHT_EDGE = 0x08,
    GLYPH_LEFT_EDGE = 0x0A,
    GLYPH_DIVIDER_BODY = 0x0C,
    GLYPH_TOP_LEFT = 0x10,
    GLYPH_TOP_RIGHT = 0x12,
};

void draw_screen(void)
{
    win_full();
    clr_window();
    draw_borders();
}

void draw_borders(void)
{
    win_full();
    char_out(GLYPH_TOP_LEFT);
    char_repeat(GLYPH_BORDER, 38);
    font_draw(GLYPH_TOP_RIGHT);
    do {
        MON_CV++;
        cr();
        font_draw(GLYPH_LEFT_EDGE);
        MON_CH = 39;
        font_draw(GLYPH_RIGHT_EDGE);
        key_poll();
    } while (MON_CV != 18);
    MON_CH = 0;
    MON_CV++;
    char_out(GLYPH_BORDER);
    char_repeat(GLYPH_DIVIDER, 38);
    font_draw(GLYPH_BORDER);
    MON_CH = 30;
    font_draw(GLYPH_DIVIDER_TOP);
    do {
        MON_CV++;
        font_draw(GLYPH_DIVIDER_BODY);
    } while (MON_CV < 23);
}

/* ---- Numbers ---------------------------------------------------------------- */

uint32_t bin2bcd(uint16_t value)
{
    return __c6502_bin_to_bcd(value);
}

/* Prints the low ndigits digits of bcd, the most significant first,
 * with num_pad in place of the leading zeros. The last digit always
 * prints. */
static void print_digits(uint32_t bcd, uint8_t ndigits)
{
    bool shown = false;
    for (uint8_t i = ndigits; i-- != 0;) {
        uint8_t d = (bcd >> (4 * i)) & 0x0F;
        if (d != 0 || shown || i == 0) {
            shown = true;
            print_digit(d);
        } else if (num_pad != 0) {
            char_out(num_pad);
        }
    }
}

uint8_t num_pad;

void print_num16(uint16_t value)
{
    print_digits(bin2bcd(value), 5);
}

void print_num8(uint8_t value)
{
    print_digits(bin2bcd(value), 3);
}

uint8_t div10(uint8_t a)
{
    return a / 10;
}

uint8_t rnd_mod(uint8_t limit)
{
    uint8_t r = rnd();
    while (r >= limit)
        r -= limit;
    return r;
}

/* ---- Keys and commands ---------------------------------------------------- */

uint8_t key_pending(void)
{
    key_poll();
    return ZP_KEY_CNT;
}

void pause_abortable(void)
{
    kbd_clear();
    for (uint8_t n = 61; n != 0; n--) {
        if (key_pending() != 0)
            return;
        /* The original passes VDELAY the A that KEY_PENDING left, the
         * empty queue's 0, which counts as 256. */
        vdelay(0);
    }
}

enum : uint8_t {
    KEY_LEFT = 0x08,
    KEY_DOWN = 0x0A,
    KEY_UP = 0x0B,
    KEY_RIGHT = 0x15,
};

uint8_t key_alias(uint8_t key)
{
    switch (key) {
    case '\r':
    case '[':
        return KEY_UP;
    case '/':
        return KEY_DOWN;
    case '\'':
        return KEY_RIGHT;
    case ';':
    case 0x7F:
        return KEY_LEFT;
    default:
        return key;
    }
}

uint8_t get_command(uint8_t key)
{
    key = key_alias(key);
    for (int8_t i = 25; i >= 0; i--) {
        if (CMD_KEYS[i] == key) {
            if (i <= CMD_WEST && dir_str_ptr != nullptr)
                str_nth(dir_str_ptr, (uint8_t)i);
            else
                str_nth(STR_COMMANDS, (uint8_t)i);
            return (uint8_t)i;
        }
    }
    msg_print("Huh?");
    beep_huh();
    return CMD_NONE;
}

/* ---- The cost of a turn ------------------------------------------------------ */

/* BCD bytes order as their values do, so the subtraction borrows when
 * food_frac < food_cost, and the addition carries when the sum comes
 * out below the count it was added to. */
void tick(uint8_t food_cost, uint8_t moves)
{
    if (player.food_frac < food_cost && player.food != 0)
        player.food--;
    player.food_frac = __c6502_bcd_sub(player.food_frac, food_cost);
    uint8_t old = player.move_cnt[0];
    player.move_cnt[0] = __c6502_bcd_add(old, moves);
    if (player.move_cnt[0] < old)
        move_cnt_inc();
}

void tick_snd(uint8_t food_cost, uint8_t moves)
{
    sfx_queue(SFX_THUD);
    tick(food_cost, moves);
}

void move_cnt_inc(void)
{
    for (uint8_t i = 1; i < 10; i++) {
        player.move_cnt[i] = __c6502_bcd_add(player.move_cnt[i], (uint8_t)1);
        if (player.move_cnt[i] != 0)
            return;
    }
}
