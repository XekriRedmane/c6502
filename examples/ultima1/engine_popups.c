/*
    engine_popups.c -- the stats panel, the engine's short replies, the
    popup frame, the Ready command and its item picker, the Ztats
    screen, and the sound toggles.

    Translates from MI.U1: WIN_SAVE_BUF, SAVE_PAGE_TGL, HILITE_IDX,
    STATS_DRAW, PRINT_STAT16, STATS_VALUES, STATS_JOIN, WIN_RESTORE,
    WIN_SAVE, PRINT_SPELL, CURSOR_TO_TEXT, NO_EFFECT_MSG, BEEP_CMD,
    QUERY_MARK, BEEP_HUH, SFX_PLAY_FLUSH, KBD_CLEAR, POPUP_FRAME,
    POPUP_BORDER, POPUP_BORDER_A, PAGE_SWAP, READY_CMD, READY_KEYS,
    READY_VEC, READY_S, READY_W, READY_A, READY_CLASSES, MENU_PICK,
    MENU_NAME, MENU_TBL, MENU_CNT, INVENTORY, POPUP_CLOSE, COL_ADVANCE,
    ITEMWIN_SET, ITEM_LINE_A, ITEM_LINE, POPUP_END, PRESS_SPACE,
    PRINT_NAME, SOUND_TOGGLE, and SFX_TOGGLE.

    A popup draws on the shown page. It saves ZP_PAGE_TGL in
    save_page_tgl and sets it to 0, so that every draw goes to the draw
    page alone, and popup_end() flips that page onto the screen, copies
    it to the other page, and puts ZP_PAGE_TGL back.

    The Ztats screen lists the stats and the items as item lines in
    columns 18 wide, "Name......value", the value right-aligned with
    dots for its leading zeros and the name written over the first
    dots. When a column fills, the next starts to its right, and when a
    third column has no room, the screen waits with "more" and starts
    again.

    Departures from the original:

    - READY_CMD dispatches through READY_VEC with an RTS to READY_S,
      READY_W, or READY_A, which differ only in the readied item they
      load and store and in the inline arguments of their MENU_PICK
      calls. Here the index into READY_KEYS picks the readied item and
      those arguments from the table READY_MENUS, and ready_cmd() makes
      the one call.
    - MENU_PICK takes its count, owned-item array, and name table from
      the bytes after its JSR, and writes the table into MENU_TBL, the
      inline argument of MENU_NAME's call of STR_NTH_CAP, and the count
      into MENU_CNT. Here they're parameters. It patches each item's
      letter into the text "a) ", and menu_pick() prints the letter with
      char_out().
    - ITEM_LINE and ITEM_LINE_A end by jumping to STR_NTH_CAP, which
      reads its table from the bytes after their caller's JSR. Here the
      table is a parameter of item_line(), and the item's index, which
      the original passes in ZP_ITEM, is one too.
    - The inventory's coin shows only BIN2BCD's two low bytes, so coin
      of 10,000 or more shows its thousands and hundreds as gold crowns,
      and experience of 10,000 or more shows the level from the
      thousands digit alone. Both are kept.
*/
#include "engine.h"

/* MON_WNDLFT through MON_CV as win_save() saved them, initially the
 * full screen. */
static uint8_t win_save_buf[6] = {
    0x00, 0x28, 0x00, 0x18, 0x00, 0x00,
};

uint8_t save_page_tgl;

/* The index of the readied item of the list being shown, which
 * item_line() marks, or 0 for none. */
static uint8_t hilite_idx;

/* ---- The stats panel --------------------------------------------------- */

/* Prints the panel's four numbers in its window, from column 36. */
static void stats_join(void)
{
    win_stats();
    num_pad = 0;
    MON_WNDLFT = 36;
    MON_WNDWDTH = 4;
    print_stat16(player.stats[STAT_HITS]);
    print_stat16(player.food);
    print_num16(player.exp);
    newline_alt();
    print_num16(player.coin);
    clr_eol();
    win_restore();
}

void stats_draw(void)
{
    win_save();
    win_stats();
    msg_print("Hits |Food |Exp. |Coin ");
    stats_join();
}

void print_stat16(uint16_t value)
{
    if (value < 100)
        ZP_INVERSE = 0x7F;
    print_num16(value);
    newline_alt();
    ZP_INVERSE = 0;
}

void stats_values(void)
{
    win_save();
    stats_join();
}

void win_restore(void)
{
    MON_WNDLFT = win_save_buf[0];
    MON_WNDWDTH = win_save_buf[1];
    MON_WNDTOP = win_save_buf[2];
    MON_WNDBTM = win_save_buf[3];
    MON_CH = win_save_buf[4];
    MON_CV = win_save_buf[5];
}

void win_save(void)
{
    win_save_buf[0] = MON_WNDLFT;
    win_save_buf[1] = MON_WNDWDTH;
    win_save_buf[2] = MON_WNDTOP;
    win_save_buf[3] = MON_WNDBTM;
    win_save_buf[4] = MON_CH;
    win_save_buf[5] = MON_CV;
}

/* ---- Replies ---------------------------------------------------------------- */

void print_spell(void)
{
    str_nth(STR_SPELLS, player.ready_spell);
}

void cursor_to_text(void)
{
    /* The last scanline of the cursor's row, which every glyph's
     * bottom touches. */
    uint8_t s = MON_CV * 8 + 7;
    const uint8_t *row = (const uint8_t *)(((HGR_ROW_LO[s] | HGR_ROW_HI[s] << 8) + MON_WNDLFT) ^ ZP_PAGE_XOR << 8);
    uint8_t x = MON_CH;
    if (x == 0)
        return;
    do {
        x--;
        if (row[x] & 0x7F)
            return;
    } while (--MON_CH != 0);
}

void no_effect_msg(void)
{
    msg_print("}Hmmmm... no effect?");
    beep_cmd();
}

void beep_cmd(void)
{
    sfx_play_flush(SFX_TONE);
}

void query_mark(void)
{
    cursor_to_text();
    font_draw('?');
    beep_huh();
}

void beep_huh(void)
{
    sfx_play_flush(SFX_BLAT);
}

void sfx_play_flush(uint8_t effect)
{
    sfx_play(effect);
    kbd_clear();
}

void kbd_clear(void)
{
    (void)KBDSTRB;
    ZP_SFX_CNT = 0;
    ZP_KEY_CNT = 0;
}

/* ---- The popup frame ------------------------------------------------------- */

void popup_frame(void)
{
    win_save();
    MON_WNDTOP = 4;
    MON_WNDLFT = 4;
    MON_WNDBTM = 16;
    MON_WNDWDTH = 32;
    clr_window();
    putch_nl_col1();
    popup_border();
}

void popup_border(void)
{
    popup_border_a(6);
}

/* Draws the rectangle from pixel (18, 18) to (235, 109) in color, on
 * the shown page. */
void popup_border_a(uint8_t color)
{
    color_set(color);
    page_swap();
    ZP_PX = 18;
    ZP_PY = 18;
    line_to(235, 18);
    line_to(ZP_PX, 109);
    line_to(18, ZP_PY);
    line_to(ZP_PX, 18);
    page_swap();
}

void page_swap(void)
{
    ZP_PAGE_XOR ^= ZP_PAGE_TGL;
}

/* ---- Ready ----------------------------------------------------------------- */

const uint8_t READY_CLASSES[27] =
    "nothin\xE7" /* 0: nothing */
    "spell\xBA" /* 1: spell: */
    "weapon\xBA" /* 2: weapon: */
    "armour\xBA" /* 3: armour: */
    ;

/* The keys that pick a class, whose position plus one is the class's
 * index into READY_CLASSES. */
static const uint8_t READY_KEYS[3] = { 'S', 'W', 'A' };

/* The arguments of a class's menu_pick() call, and the readied item
 * that ready_cmd() replaces with the call's result. */
struct ready_menu {
    uint8_t count;
    const uint8_t *owned;
    const uint8_t *names;
    uint8_t *slot;
};

/* The menus of READY_S, READY_W, and READY_A, in READY_KEYS's order. */
static const struct ready_menu READY_MENUS[3] = {
    { 10, player.owned_spells, STR_SPELLS, &player.ready_spell },
    { 15, player.owned_weapons, STR_WEAPONS, &player.ready_weapon },
    { 5, player.owned_armour, STR_ARMOUR, &player.ready_armour },
};

void ready_cmd(uint8_t key)
{
    MON_CH = 7;
    uint8_t which = 3;
    while (which != 0 && READY_KEYS[which - 1] != key)
        which--;
    str_nth(READY_CLASSES, which);
    clr_eol();
    MON_CH++;
    if (which != 0) {
        const struct ready_menu *menu = &READY_MENUS[which - 1];
        uint8_t *slot = menu->slot;
        *slot = menu_pick(*slot, menu->count, menu->owned, menu->names);
    }
}

uint8_t menu_pick(uint8_t current, uint8_t count, const uint8_t *owned, const uint8_t *names)
{
    win_save();
    win_view();
    save_page_tgl = ZP_PAGE_TGL;
    ZP_PAGE_TGL = 0;
    msg_at(14, 0, "\x0E Ready \x18");
    clr_window();

    /* Center the list in the viewport's 20 rows. */
    uint8_t rows = 1;
    for (uint8_t i = count; i != 0; i--) {
        if (owned[i] != 0)
            rows++;
    }
    MON_CV = (uint8_t)(20 - rows) >> 1;

    /* Item 0, then each owned item, lettered by its index. */
    uint8_t i = 0;
    for (;;) {
        MON_CH = 13;
        char_out('a' + i);
        msg_print(") ");
        str_nth_cap(names, i);
        MON_CV++;
        do {
            if (i >= count)
                goto pick;
            i++;
        } while (owned[i] == 0);
    }

pick:
    win_restore();
    ZP_PAGE_TGL = save_page_tgl;
    page_flip();
    uint8_t key = key_wait();
    popup_close();
    uint8_t item = key - 'A';
    if (item != 0 && ((item & 0x80) || item > count || owned[item] == 0))
        item = current;
    str_nth_cap(names, item);
    return item;
}

/* ---- The Ztats screen ------------------------------------------------------ */

static const uint8_t VESSELS_TEXT[13] =
    "Enemy vessel\xF3" /* 0: Enemy vessels */
    ;

/* Sets the window to the item area, columns 2-37 of rows 5-18, and
 * clears it. */
static void itemwin_set(void)
{
    MON_WNDTOP = 5;
    MON_WNDLFT = 2;
    MON_WNDWDTH = 36;
    MON_WNDBTM = 19;
    clr_window();
}

/* Moves the cursor to the start of the next item line: the next row,
 * the top of the next column 18 wide, or, when that column wouldn't
 * fit, a new page after "more". */
static void col_advance(void)
{
    MON_CH = 0;
    uint8_t row = MON_CV + 1;
    if (row >= 18) {
        row = MON_WNDTOP;
        MON_WNDWDTH = 18;
        /* The original's ADC adds the carry that its CPY #$12 left
         * set, so the next column starts 19 to the right. */
        uint8_t left = MON_WNDLFT + 19;
        if (left >= 38) {
            msg_at(13, 18, "more");
            popup_end();
            ZP_PAGE_TGL = 0;
            MON_CH++;
            win_save();
            itemwin_set();
            return;
        }
        MON_WNDLFT = left;
    }
    MON_CV = row;
}

/* Prints the line of the item numbered item: its name from names, dots, and value, with
 * the readied marker when item is hilite_idx. */
static void item_line(uint8_t item, uint16_t value, const uint8_t *names)
{
    col_advance();
    MON_CH = 3;
    num_pad = '.';
    char_repeat('.', 9);
    print_num16(value);
    cr();
    if (hilite_idx != 0 && item == hilite_idx)
        char_out(0x1B);
    str_nth_cap(names, item);
}

/* Prints a line for each item from first to count - 1 that the player
 * owns, marking the readied one. */
static void item_lines(const uint8_t *owned, uint8_t first, uint8_t count, uint8_t readied, const uint8_t *names)
{
    hilite_idx = readied;
    for (uint8_t i = first; i < count; i++) {
        if (owned[i] != 0)
            item_line(i, owned[i], names);
    }
}

void inventory(void)
{
    view_clear();
    win_save();
    win_view();
    win_shrink();
    num_pad = 0;
    save_page_tgl = ZP_PAGE_TGL;
    ZP_PAGE_TGL = 0;
    msg_at(12, 0, "\x0E Inventory \x18||Player: ");
    print_name();
    msg_print("|A level ");
    print_num8((uint8_t)((bin2bcd(player.exp) >> 12) & 0x0F) + 1);
    MON_CH++;
    if (player.sex != 0)
        msg_print("fe");
    msg_print("male ");
    str_nth(STR_RACES, (uint8_t)player.race);
    MON_CH++;
    str_nth(STR_CLASSES, (uint8_t)player.class);
    itemwin_set();
    MON_CV--;

    hilite_idx = 0;
    for (uint8_t i = 0; i < 7; i++) {
        if (player.stats[i] != 0)
            item_line(i, player.stats[i], STR_STATS);
    }

    uint32_t coin = bin2bcd(player.coin);
    uint8_t pence = coin & 0x0F;
    if (pence != 0) {
        col_advance();
        msg_print("Copper pence....");
        print_digit(pence);
    }
    uint8_t silver = (coin >> 4) & 0x0F;
    if (silver != 0) {
        col_advance();
        msg_print("Silver pieces...");
        print_digit(silver);
    }
    uint8_t gold = (coin >> 8) & 0xFF;
    if (gold != 0) {
        col_advance();
        msg_print("Gold Crowns....");
        if (gold < 0x10) {
            char_out('.');
            print_digit(gold);
        } else {
            print_hex(gold);
        }
    }
    if (player.vessels != 0)
        item_line(0, player.vessels, VESSELS_TEXT);

    item_lines(player.owned_armour, 1, 6, player.ready_armour, STR_ARMOUR);
    item_lines(player.owned_transport, 1, 11, player.ready_transport, STR_TRANSPORT);
    item_lines(player.owned_gems, 0, 4, 0, STR_GEMS);
    item_lines(player.owned_weapons, 1, 16, player.ready_weapon, STR_WEAPONS);
    item_lines(player.owned_spells, 1, 11, player.ready_spell, STR_SPELLS);
    popup_end();
    popup_close();
}

void popup_close(void)
{
    draw_borders();
    win_restore();
}

/* ---- Ending a popup --------------------------------------------------------- */

void popup_end(void)
{
    ZP_PAGE_TGL = save_page_tgl;
    page_flip();
    page_copy();
    popup_redraw();
}

void popup_redraw(void)
{
    win_restore();
    press_space();
}

void press_space(void)
{
    msg_print("}Press Space to continue: ");
    kbd_clear();
    uint8_t key;
    do
        key = key_wait();
    while (key != '\r' && key != 0x1B && key != ' ');
    clr_row();
    MON_CH++;
    MON_CV--;
    kbd_clear();
    win_save();
}

/* ---- The player's name and the sound toggles --------------------------------- */

void print_name(void)
{
    for (uint8_t i = 0; player.name[i] != 0; i++)
        char_out((uint8_t)player.name[i]);
}

static void print_on_off(uint8_t flag)
{
    if (flag != 0)
        msg_print(" on");
    else
        msg_print(" off");
}

void sound_toggle(void)
{
    player.sound = sound_set(sound_on ^ 0xFF);
    print_on_off(player.sound);
}

void sfx_toggle(void)
{
    sfx_on ^= 0xFF;
    player.sfx = sfx_on;
    print_on_off(sfx_on);
}
