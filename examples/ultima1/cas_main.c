/*
    cas_main.c -- the castle overlay's entry, its command loop, walking
    and the Princess's rescue, and the routines that draw and read the
    map.

    Translates from CAS: OVERLAY_ENTRY, MAP_PROMPT, CAS_LOOP,
    CAS_GETCMD, KEY_IDLE, CAS_DISPATCH, CAS_DEATH, CMD_TBL, CMD_MOVE,
    PRINCESS_RESCUE, MOVE_STEP, CMD_PASS, CMD_INFORM, MAP_DRAW,
    FONT_SWAP, PLOT_GLYPH, CELL_PROBE, CELL_AT, ADD_CAP, STR_PRINCESS,
    MAP_ROW_LO, MAP_ROW_HI, and NPC_GLYPH.

    The entry loads the castle's map and the glyphs that draw it, and
    the loop then reads a command, carries it out, and gives the people
    their turn, until the player dies or walks out. While no key comes,
    the people take their turns anyway, each turn costing the player a
    little food.

    Departures from the original:

    - CAS_DISPATCH patches the operand of a JSR with the handler's
      address from CMD_TBL, and here the dispatch is a switch. The four
      movement entries, which have no labels of their own, are
      cmd_move()'s arguments.
    - OVERLAY_ENTRY copies the record through the patched operands
      MAP_SRC and MAP_DST, and MAP_DRAW reads the map through the
      patched operand DRAW_SRC. Here they're a struct assignment and a
      pointer.
    - CELL_AT finds a cell's row through MAP_ROW_LO and MAP_ROW_HI,
      each row's offset in the map, and reads it through the patched
      operand PROBE_OP. Here the map is a two-dimensional array, which
      needs neither table.
    - CELL_AT returns the carry of the person's kind plus $30 for a
      cell where a person stands, which is clear for every kind that
      the castles hold (0-5), and cell_at() returns the cell closed.
      CELL_PROBE returns the map's byte for an open cell, which is what
      cell_at() returns for one.
    - The entry is cas_entry(), in the section .entry, which cas.ld
      places at $8956, because engine.h declares overlay_entry() at
      that address for the engine's calls.
*/
#include "cas.h"

uint8_t castle_idx;
uint8_t king_reject;
uint8_t key_kind;
uint8_t store_permit;
uint8_t idle_msg;
uint8_t hit_slot;

/* The eight Princesses, by castle_idx, each padded with spaces in front
 * to center it in the line that greets her. */
static const uint8_t STR_PRINCESS[69] =
    " Cassandr\xE1"
    "   Marsh\xE1"
    "   Donn\xE1"
    "  Meliss\xE1"
    "    Bet\xE8"
    "    Lor\xE9"
    "   Juli\xE1"
    "   Diann\xE5";

/* The glyph of each kind of person. */
static const uint8_t NPC_GLYPH[6] = {
    0x1E, 0x5F, 0x5F, 0x2F, 0x5C, 0x5F,
};

/* ---- Entering, and the command loop ------------------------------------- */

static void cmd_move(int8_t dx, int8_t dy);
static void cmd_pass(void);

/* Carries out command cmd, a CMD_xxx index. The commands that mean
 * nothing in a castle answer with a question mark. */
static void dispatch(uint8_t cmd)
{
    switch (cmd) {
    case CMD_NORTH: cmd_move(0, -1); break;
    case CMD_SOUTH: cmd_move(0, 1); break;
    case CMD_EAST: cmd_move(1, 0); break;
    case CMD_WEST: cmd_move(-1, 0); break;
    case CMD_PASS: cmd_pass(); break;
    case CMD_ACCEL: sound_toggle(); break;
    case CMD_ATTACK: cmd_attack(); break;
    case CMD_CAST: cmd_cast(); break;
    case CMD_DROP: cmd_drop(); break;
    case CMD_GET: cmd_get(); break;
    case CMD_INFORM: cmd_inform(); break;
    case CMD_NOISE: sfx_toggle(); break;
    case CMD_QUIT: cmd_quit(); break;
    case CMD_READY: cmd_ready(); break;
    case CMD_STEAL: cmd_steal(); break;
    case CMD_TRANSACT: cmd_transact(); break;
    case CMD_UNLOCK: cmd_unlock(); break;
    case CMD_ZTATS: cmd_ztats(); break;
    default: query_mark(); break;
    }
}

uint8_t key_idle(void)
{
    for (uint8_t i = 128; i != 0; i--) {
        uint8_t key = key_get();
        if (key != 0)
            return key;
    }
    return 0;
}

/* Prints the prompt on a new row and waits for a command, giving the
 * people a turn and charging the player for it each time no key comes.
 * Prints the prompt again after a key that's no command, or after a
 * turn that printed a message. Returns the command, a CMD_xxx index. */
static uint8_t map_prompt(void)
{
    for (;;) {
        text_scroll();
        char_out(0x0E);
        for (;;) {
            stats_values();
            uint8_t key = key_idle();
            if (key != 0) {
                uint8_t cmd = get_command(key);
                if (cmd != CMD_NONE)
                    return cmd;
                break;
            }
            idle_msg = 0;
            cursor_col1();
            font_draw(' ');
            castle_tick();
            tick_snd(1, 0x10);
            sfx_drain();
            if (idle_msg != 0)
                break;
            MON_CV = 23;
            cursor_col1();
        }
    }
}

void cas_death(void)
{
    text_scroll();
    respawn();
}

[[noreturn, c6502::section(".entry")]] void cas_entry(void)
{
    ZP_PLR_Y = 9;
    ZP_PLR_X = 0;
    king_reject = 0;
    dir_str_ptr = nullptr;
    key_kind = 0;
    store_permit = 0;
    /* The castles are places 0 and 1 of each continent's 21, and they're
     * records 0 and 1 of TCMAPS. */
    uint8_t record = player.place % 21;
    castle_idx = record + 2 * player.cont;
    if ((castle_idx & 1) == 0)
        castle_idx = 6 - castle_idx;
    for (;;) {
        mlib_parse_path("TCMAPS");
        if (file_load_at((void *)TCMAPS_DIR) == 0)
            break;
        disk_prompt(DISK_ULTIMA);
    }
    for (;;) {
        mlib_parse_path("MAPCHARS");
        if (file_load_at(MAPCHARS_BANK) == 0)
            break;
        disk_prompt(DISK_ULTIMA);
    }
    /* TODO: compiler bug. The assignment CASTLE_MAP = *TCMAPS_DIR[record]
     * of the 768-byte struct stops the compiler with "offset 256 out of
     * range for 6502" under -O, so the copy is a loop over the bytes. */
    const uint8_t *src = (const uint8_t *)TCMAPS_DIR[record];
    uint8_t *dst = (uint8_t *)&CASTLE_MAP;
    for (uint16_t i = 0; i < sizeof CASTLE_MAP; i++)
        dst[i] = src[i];
    map_draw();
    for (;;) {
        if (player.stats[STAT_HITS] == 0 || player.food == 0)
            cas_death();
        dispatch(map_prompt());
        castle_tick();
    }
}

/* ---- Walking, and the Princess --------------------------------------------- */

/* Moves the player one cell by dx and dy, unless the cell is closed,
 * and charges the turn. */
static void move_step(int8_t dx, int8_t dy)
{
    uint8_t tx = ZP_PLR_X + dx;
    uint8_t ty = ZP_PLR_Y + dy;
    if (!cell_probe(tx, ty).open) {
        sfx_play(SFX_TICK);
        cursor_col1();
        msg_print("Blocked");
    } else {
        plot_glyph(ZP_PLR_X, ZP_PLR_Y, GLYPH_BLANK);
        ZP_PLR_X = tx;
        ZP_PLR_Y = ty;
        plot_glyph(tx, ty, GLYPH_PLAYER);
    }
    tick_snd(1, 0x10);
    sfx_drain();
    stats_values();
}

/* Greets the Princess, gives the player her reward, and, if the player
 * has destroyed 20 enemy craft and has 7,000 experience points, tells
 * of the time machine, which OUT then parks in the northwest. Then
 * leaves for the outdoors. */
[[noreturn]] static void princess_rescue(void)
{
    popup_frame();
    msg_print("~ Thou hast saved the Princess~");
    str_nth(STR_PRINCESS, castle_idx);
    msg_print(".  She giveth thee~  500 hit points, pence and~\x7F\x06"
              "experience points.~~");
    player.stats[STAT_HITS] = add_cap(player.stats[STAT_HITS]);
    player.coin = add_cap(player.coin);
    player.exp = add_cap(player.exp);
    if (player.vessels >= 20 && player.exp >= 7000) {
        msg_print("  She informs thee that thou~art now ready for time travel,~"
                  "   and that there is a time~ machine far to the northwest!");
        player.tm_reveal = 1;
    }
    clear_msgs();
    exit_to_out();
}

/* Moves the player one cell by dx and dy. A step west from column 0
 * leaves the castle, and rescues the Princess first when she's within
 * the five columns nearest the way out. */
static void cmd_move(int8_t dx, int8_t dy)
{
    if (ZP_PLR_X == 0 && dx == -1) {
        if (CASTLE_MAP.npc_x[1] < 5)
            princess_rescue();
        exit_to_out();
    }
    move_step(dx, dy);
}

/* The Pass command, which charges a turn. */
static void cmd_pass(void)
{
    tick_snd(1, 0x10);
    sfx_drain();
}

/* ---- The map --------------------------------------------------------------- */

void cmd_inform(void)
{
    text_scroll();
    str_nth(STR_PLACES, player.place);
}

/* Exchanges FONT_BANK and MAPCHARS_BANK. */
static void font_swap(void)
{
    for (uint8_t s = 0; s < 8; s++) {
        for (uint8_t g = 0; g < 128; g++) {
            uint8_t t = FONT_BANK[s][g];
            FONT_BANK[s][g] = MAPCHARS_BANK[s][g];
            MAPCHARS_BANK[s][g] = t;
        }
    }
}

void map_draw(void)
{
    win_view();
    font_swap();
    /* The window's first row is screen row 1, and map row r is drawn on
     * screen row r + 1. */
    const uint8_t *src = &CASTLE_MAP.cells[0][0];
    do {
        cr();
        do {
            char_out(*src++);
        } while (MON_CH != MAP_COLS);
        MON_CV++;
    } while (MON_CV != MAP_ROWS + 1);
    font_swap();
    win_view();
    MON_CH = ZP_PLR_X;
    MON_CV = ZP_PLR_Y + 1;
    char_out(GLYPH_PLAYER);
    for (int8_t i = NPC_SLOTS - 1; i >= 0; i--) {
        uint8_t kind = CASTLE_MAP.npc_type[i];
        if ((kind & 0x80) == 0) {
            MON_CH = CASTLE_MAP.npc_x[i];
            MON_CV = CASTLE_MAP.npc_y[i] + 1;
            char_out(NPC_GLYPH[kind]);
        }
    }
    win_text();
}

void plot_glyph(uint8_t x, uint8_t y, uint8_t g)
{
    win_view();
    MON_CH = x;
    MON_CV = y + 1;
    char_out(g);
    win_text();
}

struct cell cell_probe(uint8_t x, uint8_t y)
{
    struct cell c = cell_at(x, y);
    if (c.open && ZP_PLR_X == x && ZP_PLR_Y == y)
        return (struct cell){CELL_PLAYER, false};
    return c;
}

struct cell cell_at(uint8_t x, uint8_t y)
{
    if (x >= MAP_COLS || y >= MAP_ROWS)
        return (struct cell){CELL_FLOOR, false};
    uint8_t code = CASTLE_MAP.cells[y][x];
    if (code < CELL_FLOOR)
        return (struct cell){code, false};
    for (int8_t i = NPC_SLOTS - 1; i >= 0; i--) {
        if (CASTLE_MAP.npc_x[i] == x && CASTLE_MAP.npc_y[i] == y) {
            hit_slot = (uint8_t)i;
            return (struct cell){CELL_NPC + CASTLE_MAP.npc_type[i], false};
        }
    }
    return (struct cell){code, true};
}

uint16_t add_cap(uint16_t value)
{
    uint16_t sum = value + 500;
    return sum >= 9999 ? 9999 : sum;
}
