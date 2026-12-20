/*
    gen_main.c -- GEN's entry, the title menu, continuing a saved game,
    character generation, saving the character, and the text helpers
    that the formatter shares.

    Translates from GEN: OVERLAY_ENTRY, TITLE_REDRAW, MENU_KEYLOOP,
    LAUNCH_GAME (with DECRYPT_SRC, DECRYPT_PTR, COPY_SRC, and COPY_DST),
    CHARGEN (with CLEAR_SRC and CLEAR_DST), ATTR_INPUT, PICK_RACE,
    PICK_SEX, PICK_CLASS, PICK_NAME, NAME_KEYLOOP, SAVE_PROMPT,
    SAVE_PLAYER, FMT_OFFER, RETRY_SAVE, EDITOR_DRAW, POINT_POOL,
    CURSOR_IDX, NAME_LEN, STR_SEX, PLR_TEMPLATE, PROMPT_LINE,
    FMT_PRESS_SPACE, CLEAR_FROM20, WINFULL_HOME, CLEAR_LINES,
    BORDER_DRAW, and HOME_CURSOR.

    A new character starts from PLR_TEMPLATE, which sets every byte of
    the player block from cont through obj_count, so each attribute
    starts at 10. The player spends a pool of 30 points on the six
    attributes, at most 25 each, and the race and the class then add
    their bonuses with no ceiling. Saving returns to the title menu,
    and "continue" then loads what was saved and starts the outdoors.

    Departures from the original:

    - The original's routines fall into one another and jump back to
      TITLE_REDRAW, CHARGEN, and SAVE_PROMPT, with nothing on the stack.
      Here each step is a function, and title_redraw(), chargen(), and
      save_prompt() reset the stack at their entry, which the original
      doesn't, so that a call of one from inside another step drops the
      calls it's made from, as the original's jump does.
    - The entry is gen_entry(), in the section .entry, which ultima1.ld
      places at $8956, where engine.h declares overlay_entry().
    - LAUNCH_GAME's and CHARGEN's copy loops patch the operands of
      their LDA and STA instructions. Here LAUNCH_GAME's first loop is a
      struct assignment, and the others index arrays.
    - EDITOR_DRAW counts the attributes in the engine's HILITE_IDX,
      which here is a local. The original leaves HILITE_IDX at 6.
    - NAME_LEN is a local of pick_name(). POINT_POOL is two bytes, of
      which the original uses only the first, and here it's one byte.
    - SAVE_SIG, the bytes $CA $01, is left out (sizes.txt), since the
      code compares the save's length with immediate operands.
    - MSG_AT, MSG_PRINT, PROMPT_LINE, and STR_NTH_CAP take their text
      or table from the bytes after the JSR, and here they take
      arguments.
    - The slot and drive prompts (gen_format.c) and FMT_PRESS_SPACE call
      MLIB_BUZZ, which GEN calls MLIB_ONLINE. GEN sets MLIB_QUIET to
      $FF at its entry, so the buzz never sounds.
*/
#include <stddef.h>

#include "gen.h"

/* The font's border glyphs that frame a popup's title (engine.h), which
 * here mark the attribute under the cursor on each side. */
constexpr uint8_t GLYPH_MARK_LEFT = 0x0E;
constexpr uint8_t GLYPH_MARK_RIGHT = 0x18;

/* The points left to spend on the attributes. */
static uint8_t point_pool;
/* The attribute under the editor's cursor, STAT_STR through STAT_INT,
 * or 0 once the attributes are fixed, which hides the cursor and the
 * points left. */
static uint8_t cursor_idx;

/* A name table of "male" and "female", by player.sex. */
static const uint8_t STR_SEX[10] = {
    0x6D, 0x61, 0x6C, 0xE5, 0x66, 0x65, 0x6D, 0x61, 0x6C, 0xE5,
};

/* A new character's player block from cont through obj_count: sound
 * and effects on, at column 39 and row 33 of continent 0, a dagger
 * readied and leather armour worn, 150 hits, each attribute 10, 100
 * copper pence, race 1 and class 1, 200 food, 1000 fuel and shield, and
 * no objects. */
static const uint8_t PLR_TEMPLATE[136] = {
    0x00, 0x00, 0xFF, 0xFF, 0x27, 0x21, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x01, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x01, 0x02, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0xFF, 0xFF, 0xFF, 0xFF, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x96, 0x00, 0x0A, 0x00, 0x0A, 0x00, 0x0A, 0x00, 0x0A,
    0x00, 0x0A, 0x00, 0x0A, 0x00, 0x64, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x95, 0xC8, 0x00,
    0x00, 0x00, 0xE8, 0x03, 0xE8, 0x03, 0x00, 0xFF, 0xEF, 0xBE, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};
static_assert(sizeof PLR_TEMPLATE ==
              offsetof(struct player_block, obj_x) - offsetof(struct player_block, cont));

/* ---- Text helpers ---------------------------------------------------- */

void prompt_line(const char *text [[c6502::inline_arg(text)]])
{
    MON_CH = 2;
    MON_CV = 20;
    clear_lines();
    msg_print(text);
}

void fmt_press_space(void)
{
    msg_at(2, 21, "Press Space to continue: ");
    mlib_buzz();
    key_wait();
    clear_from20();
}

void clear_from20(void)
{
    cursor_col1();
    MON_CV = 20;
    clear_lines();
}

void winfull_home(void)
{
    win_full();
    home_cursor();
    clear_lines();
}

void clear_lines(void)
{
    win_save();
    MON_WNDWDTH--;
    do {
        clr_eol();
        cursor_col1();
        MON_CV++;
    } while ((uint8_t)(MON_CV + 1) < MON_WNDBTM);
    win_restore();
}

void border_draw(void)
{
    char_out(0x10);
    char_repeat(0x04, 38);
    font_draw(0x12);
    do {
        MON_CV++;
        cr();
        font_draw(0x0A);
        MON_CH = 39;
        font_draw(0x08);
        key_poll();
    } while (MON_CV != 22);
    MON_CH = 0;
    MON_CV++;
    char_out(0x14);
    char_repeat(0x02, 38);
    font_draw(0x16);
    home_cursor();
}

void home_cursor(void)
{
    MON_CH = 1;
    MON_CV = 1;
}

/* ---- Continuing a saved game ------------------------------------------ */

/* GAME_VARS, where "continue" loads the save file, which is MAP_BASE
 * (stuph.h). */
static uint8_t *const GAME_VARS = &MAP_BASE[0][0];

/* Copies the save that "continue" loaded into the player block, copies
 * GAME_IMAGE over GAME_VARS, restores the sound settings, draws the
 * screen and the stats, and leaves for the outdoors. */
[[noreturn]] static void launch_game(void)
{
    player = *(const struct player_block *)GAME_VARS;
    for (uint16_t i = 0; i < sizeof GAME_IMAGE; i++) {
        GAME_VARS[i] = GAME_IMAGE[i];
    }
    /* GAME_VARS_FLAG, the byte after the image. */
    GAME_VARS[sizeof GAME_IMAGE] = 0;
    sound_set(player.sound);
    sfx_on = player.sfx;
    ZP_PAGE_XOR = 0x60;
    draw_screen();
    win_text();
    text_scroll();
    stats_draw();
    ZP_PAGE_TGL = 0x60;
    page_flip();
    page_copy();
    exit_to_out();
}

[[noreturn]] static void chargen(void);

/* Draws the title and its menu, and waits for a choice. "Generate new
 * character" starts chargen(). "Continue previous game" loads the save
 * into GAME_VARS and calls launch_game() when the save's length is
 * right, and otherwise asks for the player disk and waits for another
 * choice. */
[[noreturn]] static void title_redraw(void)
{
    __c6502_reset_stack();
    win_full();
    ZP_PAGE_TGL = 0;
    ZP_PAGE_XOR = 0;
    border_draw();
    clear_lines();
    msg_at(12, 6,
           "\x1B\x1B\x1B Ultima I \x1B\x1B\x1B||"
           "\x7F\x0E" "from darkest|"
           "\x7F\x0E" "dungeons, to|"
           "\x7F\x0D" "deepest space!|||"
           "\x7F\x07" "a) Generate new character|"
           "\x7F\x07" "b) Continue previous game||"
           "\x7F\x0DThy choice: ");
    page_flip();
    for (;;) {
        uint8_t key = key_wait();
        clear_lines();
        if (key == 'A') {
            chargen();
        }
        if (key != 'B') {
            continue;
        }
        font_draw('b');
        const struct player_block *saved = (const struct player_block *)GAME_VARS;
        if (mlib_bload_at(GAME_VARS, PATH_PLAYER) == 0 &&
            saved->length == sizeof(struct player_block)) {
            launch_game();
        }
        win_save();
        msg_at(2, 21, "Please put in the Player disk.");
        win_restore();
    }
}

/* ---- Character generation ----------------------------------------------- */

/* Draws the six attributes from row 5, each name and its value, with
 * the one under the cursor marked, and above them, when cursor_idx
 * isn't 0, the points left. */
static void editor_draw(void)
{
    num_pad = 0;
    MON_CH = 5;
    MON_CV = 3;
    if (cursor_idx != 0) {
        msg_print("Points left to distribute: ");
        print_num8(point_pool);
    }
    MON_WNDWDTH--;
    clr_eol();
    MON_WNDWDTH++;
    putch_nl_col1();
    for (uint8_t stat = STAT_STR; stat <= STAT_INT; stat++) {
        MON_CV++;
        MON_CH = 10;
        char_out(stat == cursor_idx ? GLYPH_MARK_LEFT : ' ');
        str_nth_cap(STR_STATS, stat);
        num_pad = '.';
        do {
            char_out('.');
        } while (MON_CH < 26);
        print_num8((uint8_t)player.stats[stat]);
        char_out(stat == cursor_idx ? GLYPH_MARK_RIGHT : ' ');
    }
}

/* Runs the attribute editor. Left arrow lowers the attribute under the
 * cursor, down to 10, and returns its point to the pool, and right
 * arrow spends a point to raise it, up to 25. Down arrow and '/' move
 * the cursor down, and up arrow and Return move it up, each wrapping
 * around. Space ends the editor once the pool is empty, and Escape goes
 * back to the title menu. */
static void attr_input(void)
{
    for (;;) {
        editor_draw();
        /* A column outside the window, so that key_wait() draws no
         * cursor. */
        MON_CH = 99;
        uint8_t key = key_wait();
        uint16_t *stat = &player.stats[cursor_idx];
        switch (key) {
        case 0x1B:
            title_redraw();
        case 0x08:
            if (*stat != 10) {
                (*stat)--;
                point_pool++;
            }
            break;
        case 0x15:
            if (point_pool != 0 && *stat < 25) {
                (*stat)++;
                point_pool--;
            }
            break;
        case '/':
        case 0x0A:
            if (++cursor_idx > STAT_INT) {
                cursor_idx = STAT_STR;
            }
            break;
        case '\r':
        case 0x0B:
            if (--cursor_idx == 0) {
                cursor_idx = STAT_INT;
            }
            break;
        case ' ':
            if (point_pool == 0) {
                return;
            }
            beep_huh();
            break;
        }
    }
}

/* Waits for a key from 'A' up to but not including last, and returns
 * it. */
static uint8_t pick_key(uint8_t last)
{
    for (;;) {
        uint8_t key = key_wait();
        if (key >= 'A' && key < last) {
            return key;
        }
    }
}

/* Asks for the race, prints it, and adds its bonus: 5 intelligence
 * for a human, 5 agility for an elf, 5 strength for a dwarf, and 10
 * wisdom less 5 strength for a bobbit.
 *
 * An attribute stays from 10 to 99 while a character is made, so the
 * original adds and subtracts the bonuses in the low byte alone. The
 * unreachable() before each bonus states that range, which lets the
 * compiler do the same. */
static void pick_race(void)
{
    cursor_idx = 0;
    editor_draw();
    clear_lines();
    msg_at(11, 18, "a) Human|\x7F\x0B" "b) Elf|\x7F\x0B" "c) Dwarf|\x7F\x0B" "d) Bobbit");
    msg_at(2, 16, "Select thy race: ");
    player.race = pick_key('E') - '@';
    msg_at(13, 12, "Race  ");
    str_nth_cap(STR_RACES, player.race);
    clear_lines();
    switch (player.race) {
    case 1:
        if (player.stats[STAT_INT] > 99)
            unreachable();
        player.stats[STAT_INT] += 5;
        break;
    case 2:
        if (player.stats[STAT_AGI] > 99)
            unreachable();
        player.stats[STAT_AGI] += 5;
        break;
    case 3:
        if (player.stats[STAT_STR] > 99)
            unreachable();
        player.stats[STAT_STR] += 5;
        break;
    default:
        if (player.stats[STAT_WIS] > 99)
            unreachable();
        player.stats[STAT_WIS] += 10;
        if (player.stats[STAT_STR] < 10 || player.stats[STAT_STR] > 99)
            unreachable();
        player.stats[STAT_STR] -= 5;
        break;
    }
}

/* Asks for the sex and prints it. */
static void pick_sex(void)
{
    editor_draw();
    msg_at(11, 18, "a) Male|\x7F\x0B" "b) Female");
    msg_at(2, 16, "Select thy sex: ");
    player.sex = pick_key('C') - 'A';
    msg_at(14, 13, "Sex  ");
    str_nth_cap(STR_SEX, player.sex);
}

/* Asks for the class, prints it, and adds its bonus: 10 strength and
 * 10 agility for a fighter, 10 wisdom for a cleric, 10 intelligence
 * for a wizard, and 10 agility for a thief. As in pick_race(), each
 * attribute is under 100. */
static void pick_class(void)
{
    clear_lines();
    msg_at(11, 18, "a) Fighter|\x7F\x0B" "b) Cleric|\x7F\x0B" "c) Wizard|\x7F\x0B" "d) Thief");
    msg_at(2, 16, "Select thy class: ");
    player.class = pick_key('E') - '@';
    msg_at(12, 14, "Class  ");
    str_nth_cap(STR_CLASSES, player.class);
    switch (player.class) {
    case 1:
        if (player.stats[STAT_STR] > 99)
            unreachable();
        player.stats[STAT_STR] += 10;
        if (player.stats[STAT_AGI] > 99)
            unreachable();
        player.stats[STAT_AGI] += 10;
        break;
    case 2:
        if (player.stats[STAT_WIS] > 99)
            unreachable();
        player.stats[STAT_WIS] += 10;
        break;
    case 3:
        if (player.stats[STAT_INT] > 99)
            unreachable();
        player.stats[STAT_INT] += 10;
        break;
    default:
        if (player.stats[STAT_AGI] > 99)
            unreachable();
        player.stats[STAT_AGI] += 10;
        break;
    }
}

/* Picks a random position in space, then reads the name, up to 13
 * characters, and prints it on row 3. The first character must be a
 * letter. A later letter is lowercase unless it follows a space.
 * Backspace and Delete step back over a character. */
static void pick_name(void)
{
    editor_draw();
    player.space_x = rnd();
    player.space_y = rnd();
    msg_at(2, 16, "Enter thy name: ");
    clear_lines();
    uint8_t len = 0;
    for (;;) {
        uint8_t key = key_wait();
        if (key == '\r') {
            if (len == 0) {
                continue;
            }
            MON_CV--;
            clear_lines();
            MON_CH = 11;
            MON_CV = 3;
            print_name();
            return;
        }
        if (key == 0x08 || key == 0x7F) {
            if (len == 0) {
                continue;
            }
            len--;
            player.name[len] = 0;
            MON_CH--;
            continue;
        }
        bool letter = key >= 'A' && key <= 'Z';
        if (len == 0) {
            if (!letter) {
                continue;
            }
        } else {
            if (len >= 13 || key < ' ') {
                continue;
            }
            if (letter && player.name[len - 1] != ' ') {
                key |= 0x20;
            }
        }
        player.name[len] = key;
        len++;
        char_out(key);
    }
}

/* Saves the player block to PATH_PLAYER, and returns true when it's
 * saved. When the disk is write-protected, says so and returns false.
 * On any other error, offers to format a new player disk, and returns
 * false when the player declines, or formats the disk with
 * format_entry() and tries again. */
static bool save_player(void)
{
    for (;;) {
        uint8_t err = mlib_bsave(&player, sizeof player, PATH_PLAYER);
        if (err == 0) {
            return true;
        }
        if (err == MLIB_ERR_WRITE_PROTECTED || err == MLIB_ERR_ACCESS) {
            prompt_line("The disk is write protected.");
            fmt_press_space();
            return false;
        }
        prompt_line("No player disk found.~ Format a new player disk? (Y-N) ");
        uint8_t key;
        do {
            key = key_wait();
        } while (key != 'Y' && key != 'N');
        if (key == 'N') {
            return false;
        }
        format_entry();
        winfull_home();
    }
}

/* Asks whether to save the character, and saves it with save_player()
 * on 'Y'. 'N' generates the character again, and once the character is
 * saved, the title menu comes back. */
[[noreturn]] static void save_prompt(void)
{
    __c6502_reset_stack();
    for (;;) {
        prompt_line("~ Save this character? (Y-N) ");
        clear_lines();
        uint8_t key = key_wait();
        font_draw(key);
        if (key == 'N') {
            chargen();
        }
        if (key == 'Y' && save_player()) {
            title_redraw();
        }
    }
}

/* Generates a character: resets the player block from PLR_TEMPLATE,
 * runs the attribute editor, asks for the race, sex, class, and name,
 * and offers to save. */
[[noreturn]] static void chargen(void)
{
    __c6502_reset_stack();
    win_full();
    border_draw();
    msg_at(8, 0, "\x0E Character Generation \x18~");
    clear_lines();
    uint8_t *block = &player.cont;
    for (uint8_t i = 0; i < sizeof PLR_TEMPLATE; i++) {
        block[i] = PLR_TEMPLATE[i];
    }
    editor_draw();
    point_pool = 30;
    cursor_idx = STAT_STR;
    msg_at(1, 15,
           " Move cursor with up and down arrows~"
           " (or return and slash keys), increase~"
           " and decrease attributes with left~"
           " and right arrows.  Press space bar~"
           " when finished, or escape key to~"
           " return to main menu.");
    attr_input();
    pick_race();
    pick_sex();
    pick_class();
    pick_name();
    save_prompt();
}

[[noreturn, c6502::section(".entry")]] void gen_entry(void)
{
    __init_gen();
    mlib_quiet = 0xFF;
    title_redraw();
}
