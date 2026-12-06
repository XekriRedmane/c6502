/*
    twn_main.c -- TWN's entry, its command loop, walking, the commands
    that do little in a town, and drawing and reading the map.

    Translates from TWN: OVERLAY_ENTRY, MAP_PROMPT, TWN_LOOP, KEY_IDLE,
    TWN_DISPATCH, TWN_DEATH, CMD_TBL, CMD_MOVE, CMD_PASS, CMD_CAST,
    CMD_GET, CMD_QUIT, CMD_READY, CMD_UNLOCK, CMD_ZTATS, CMD_INFORM,
    MAP_DRAW, FONT_SWAP, NPC_DRAW, PLOT_GLYPH, CELL_PROBE, NPC_AT,
    STR_NPCS, STR_GENDER_M, STR_GENDER_F, MAP_ROW_LO, MAP_ROW_HI, and
    NPC_GLYPH.

    The loop reads a command, runs it, and gives the townspeople their
    turn. While it waits for a key, it gives them a turn and charges
    the player a pass after every 128 polls of the keyboard that bring
    no key, so the town goes on without the player.

    Departures from the original:

    - TWN_DISPATCH calls the command's handler through a JSR whose
      operand it patches from CMD_TBL. Here it's a switch on the
      command.
    - CMD_MOVE has four entries that load a different step into X and
      Y. Here the step is cmd_move()'s parameters.
    - CMD_GET and CMD_UNLOCK are the same three instructions, and here
      both commands call cmd_get().
    - The copy of the map record moves three whole pages, 768 bytes, so
      the 4 bytes after the record land at $B6FC-$B6FF, where nothing
      reads them. Here the copy is the 764-byte record.
    - NPC_AT finds a row of the map through MAP_ROW_LO and MAP_ROW_HI,
      which hold the offset of each row. Here it indexes the map's
      rows, so the two tables have no counterpart.
    - NPC_AT returns the slot of the person it found in HIT_SLOT, and
      the code and whether the cell is open in A and the carry. Here
      npc_at() writes all three to a struct cell.
    - MAP_PROMPT and TWN_LOOP are two entries of the subroutine that
      reads a command, and it branches back to each of them to loop.
      Here read_command() holds the two loops, one inside the other.
*/
#include "twn.h"

bool aggro;
uint8_t map_index;
bool idle_msg;
uint8_t pub_visits;

uint8_t STR_NPCS[37] =
    "Kin\xE7" /* 0: King */
    "Merchan\xF4" /* 1: Merchant */
    "Princes\xF3" /* 2: Princess */
    "Guar\xE4" /* 3: Guard */
    "Jeste\xF2" /* 4: Jester */
    "Wenc\xE8" /* 5: Wench, then a zero */
    ;

/* The name that replaces "Wench" when the player is female. */
static const uint8_t STR_GENDER_F[6] = "Leche\xF2";

/* The glyph drawn for each kind of townsperson. Only the six kinds of
 * STR_NPCS appear in TCMAPS's towns. */
static const uint8_t NPC_GLYPH[14] = {
    0x1E, 0x5F, 0x5F, 0x2F, 0x5C, 0x5F, 0x02, 0x07,
    0x08, 0x07, 0x03, 0x0C, 0x04, 0x0B,
};

/* The lowest code of a cell a person can stand on. */
constexpr uint8_t OPEN_CODE = 0x60;

/* The glyph at the start of a prompt line. */
constexpr uint8_t PROMPT_GLYPH = 0x0E;

/* ---- The map ------------------------------------------------------------ */

/* Exchanges FONT_BANK with MAPCHARS_BANK, so that the text routines
 * draw the town's tiles, or the font again. */
static void font_swap(void)
{
    for (uint8_t s = 0; s < 8; s++) {
        for (uint8_t g = 0; g < 128; g++) {
            uint8_t b = MAPCHARS_BANK[s][g];
            MAPCHARS_BANK[s][g] = FONT_BANK[s][g];
            FONT_BANK[s][g] = b;
        }
    }
}

/* Draws the player and each townsperson over the map, in the font's
 * glyphs. Leaves the message window selected. */
static void npc_draw(void)
{
    win_view();
    MON_CH = ZP_PLR_X;
    MON_CV = ZP_PLR_Y + 1;
    char_out(GLYPH_PLAYER);
    for (int8_t slot = NPC_SLOTS - 1; slot >= 0; slot--) {
        MON_CH = TOWN_MAP.npc_x[slot];
        MON_CV = TOWN_MAP.npc_y[slot] + 1;
        uint8_t type = TOWN_MAP.npc_type[slot];
        if (type < 0x80)
            char_out(NPC_GLYPH[type]);
    }
    win_text();
}

void map_draw(void)
{
    win_view();
    font_swap();
    for (uint8_t row = 0; row < TOWN_H; row++) {
        cr();
        for (uint8_t col = 0; col < TOWN_W; col++)
            char_out(TOWN_MAP.cells[row][col]);
        MON_CV++;
    }
    font_swap();
    npc_draw();
}

void plot_glyph(uint8_t col, uint8_t row, uint8_t glyph)
{
    win_view();
    MON_CH = col;
    MON_CV = row + 1;
    char_out(glyph);
    win_text();
}

void npc_at(uint8_t col, uint8_t row, struct cell *c)
{
    c->open = false;
    if (col >= TOWN_W || row >= TOWN_H) {
        c->code = OFF_MAP_CODE;
        return;
    }
    c->code = TOWN_MAP.cells[row][col];
    if (c->code < OPEN_CODE)
        return;
    /* An empty slot's column is $FF, so no empty slot matches. */
    for (int8_t slot = NPC_SLOTS - 1; slot >= 0; slot--) {
        if (TOWN_MAP.npc_x[slot] == col && TOWN_MAP.npc_y[slot] == row) {
            c->code = TOWN_MAP.npc_type[slot] + NPC_CODE;
            c->slot = (uint8_t)slot;
            return;
        }
    }
    c->open = true;
}

void cell_probe(uint8_t col, uint8_t row, struct cell *c)
{
    npc_at(col, row, c);
    if (c->open && col == ZP_PLR_X && row == ZP_PLR_Y) {
        c->code = PLAYER_CODE;
        c->open = false;
    }
}

/* ---- The commands -------------------------------------------------------- */

void cmd_pass(void)
{
    tick_snd(0x01, 0x10);
    while (sfx_drain()) {
    }
}

/* Steps the player by (dx, dy), each 0, 1, or $FF for -1. A step off
 * the map leaves the town, and a step into anything else in the way
 * says "Blocked". The step, or the try, costs a turn. */
static void cmd_move(uint8_t dx, uint8_t dy)
{
    uint8_t col = ZP_PLR_X + dx;
    uint8_t row = ZP_PLR_Y + dy;
    struct cell c;
    cell_probe(col, row, &c);
    if (c.open) {
        plot_glyph(ZP_PLR_X, ZP_PLR_Y, GLYPH_BLANK);
        ZP_PLR_X = col;
        ZP_PLR_Y = row;
        plot_glyph(col, row, GLYPH_PLAYER);
    } else {
        if (col >= TOWN_W || row >= TOWN_H)
            exit_to_out();
        sfx_play(SFX_TICK);
        cursor_col1();
        msg_print("Blocked");
    }
    cmd_pass();
}

/* The Cast command. No spell works in a town. */
static void cmd_cast(void)
{
    msg_print("-- Hmmmm... no effect?");
    sfx_play(SFX_TONE);
}

/* The Get and Unlock commands. A town has nothing to get or unlock. */
static void cmd_get(void)
{
    msg_print(" what");
    query_mark();
}

/* The Quit command, which refuses, since the game is saved only
 * outdoors. */
static void cmd_quit(void)
{
    MON_CH = 18;
    msg_print(" is~only allowed outdoors!");
    beep_huh();
}

/* The Ready command. Readies a spell, a weapon, or an armour, after S,
 * W, or A, and redraws the map over the picker. */
static void cmd_ready(void)
{
    uint8_t key = key_idle();
    if (key != 'S' && key != 'W' && key != 'A')
        return;
    ready_cmd(key);
    map_draw();
}

/* The Ztats command. Shows the inventory and redraws the map over it. */
static void cmd_ztats(void)
{
    inventory();
    map_draw();
}

/* The Inform command, which names the town. */
static void cmd_inform(void)
{
    msg_at(0, 23, "~the city of ");
    str_nth(STR_PLACES, player.place);
}

/* ---- The command loop ------------------------------------------------------ */

uint8_t key_idle(void)
{
    for (uint8_t tries = 128; tries != 0; tries--) {
        uint8_t key = key_get();
        if (key != 0)
            return key;
    }
    return 0;
}

void twn_death(void)
{
    text_scroll();
    respawn();
}

/* Starts a prompt line and reads keys until one is a command, which it
 * returns. While no key comes, it gives the townspeople their turn and
 * charges a pass, and when one of them spoke, it starts a new prompt
 * line. */
static uint8_t read_command(void)
{
    for (;;) {
        text_scroll();
        char_out(PROMPT_GLYPH);
        for (;;) {
            stats_values();
            uint8_t key = key_idle();
            if (key != 0) {
                uint8_t cmd = get_command(key);
                if (cmd != CMD_NONE)
                    return cmd;
                break;
            }
            idle_msg = false;
            cursor_col1();
            char_out(' ');
            town_tick();
            cmd_pass();
            if (idle_msg)
                break;
            MON_CV = 23;
            cursor_col1();
        }
    }
}

/* Runs the town. Checks for death, reads a command and runs it, and
 * gives the townspeople their turn. */
[[noreturn]] static void twn_dispatch(void)
{
    for (;;) {
        if (player.stats[STAT_HITS] == 0 || player.food == 0)
            twn_death();
        switch (read_command()) {
        case CMD_NORTH:
            cmd_move(0, 0xFF);
            break;
        case CMD_SOUTH:
            cmd_move(0, 1);
            break;
        case CMD_EAST:
            cmd_move(1, 0);
            break;
        case CMD_WEST:
            cmd_move(0xFF, 0);
            break;
        case CMD_PASS:
            cmd_pass();
            break;
        case CMD_ACCEL:
            sound_toggle();
            break;
        case CMD_ATTACK:
            cmd_attack();
            break;
        case CMD_CAST:
            cmd_cast();
            break;
        case CMD_DROP:
            cmd_drop();
            break;
        case CMD_GET:
        case CMD_UNLOCK:
            cmd_get();
            break;
        case CMD_INFORM:
            cmd_inform();
            break;
        case CMD_NOISE:
            sfx_toggle();
            break;
        case CMD_QUIT:
            cmd_quit();
            break;
        case CMD_READY:
            cmd_ready();
            break;
        case CMD_STEAL:
            cmd_steal();
            break;
        case CMD_TRANSACT:
            cmd_transact();
            break;
        case CMD_ZTATS:
            cmd_ztats();
            break;
        default:
            query_mark();
            break;
        }
        town_tick();
    }
}

/* Loads the file at path at addr, asking for the Ultima disk until the
 * load works. */
static void load_at(const char *path, void *addr)
{
    for (;;) {
        mlib_parse_path(path);
        if (file_load_at(addr) == 0)
            return;
        disk_prompt(DISK_ULTIMA);
    }
}

/* Enters the town. Puts the player at the bottom middle of the map,
 * names the wench by the player's sex, loads the maps and the town's
 * tiles, copies the town's map to TOWN_MAP, draws it, and runs the
 * town. */
[[noreturn, c6502::section(".entry")]] void twn_entry(void)
{
    ZP_PLR_Y = 17;
    ZP_PLR_X = 19;
    if (player.sex != 0) {
        for (uint8_t i = 0; i < 6; i++)
            STR_NPCS[31 + i] = STR_GENDER_F[i];
    }
    aggro = false;
    dir_str_ptr = nullptr;
    pub_visits = 0;
    /* Each continent has 21 places, and its towns are places 13-20. */
    map_index = player.place % 21 - 13;
    load_at("TCMAPS", TCMAPS_DIR);
    load_at("MAPCHARS", MAPCHARS_BANK);
    /* TODO: compiler bug. `TOWN_MAP = *TCMAPS_DIR[2 + map_index];`
     * copies through a 764-byte temporary on the soft stack, and -O
     * fails with "ValueError: offset 256 out of range for 6502"
     * (C:/w/twn/bug_struct_copy.c). */
    const uint8_t *src = (const uint8_t *)TCMAPS_DIR[2 + map_index];
    uint8_t *dst = (uint8_t *)&TOWN_MAP;
    for (uint16_t i = 0; i < sizeof TOWN_MAP; i++)
        dst[i] = src[i];
    map_draw();
    twn_dispatch();
}
