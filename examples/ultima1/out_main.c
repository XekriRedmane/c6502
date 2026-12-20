/*
    out_main.c -- OUT's arrival, its turn loop and command dispatch,
    resurrection, leaving for another mode, crossing to another
    continent, and rebuilding the map.

    Translates from OUT: OUT_ENTRY, OUT_MAIN, RESURRECT, KEY_OR_IDLE,
    CMD_PASS, EXIT_TO, CMD_QUIT, CMD_READY, EDGE_CROSS, MAP_REFRESH,
    CENSUS, and CMD_TBL.

    Departures from the original:

    - OUT_MAIN resets the 6502 stack (LDX #$FF; TXS) on every lap, so
      that a command can leave with JMP OUT_MAIN from any depth. Here
      out_main() resets the stack only at its entry, and its laps are a
      loop. out_cmd_cast() calls out_main() where CMD_CAST jumps back to
      OUT_MAIN, which skips the world's turn.
    - OUT_MAIN dispatches a command through a JSR whose operand it
      copies from CMD_TBL. Here the dispatch is a switch, and CMD_TBL
      is its cases.
    - OUT_ENTRY and EXIT_TO copy the packed map a page at a time
      through the operands of an LDA and an STA that they increment.
      Here each copy is a loop over the bytes, and the 14 pages are two
      objects, the 13 of MAP_PACKED and OBJ_HP's (out.h).
    - OUT_ENTRY stores 0 only in the high byte of DIR_STR_PTR, which
      the engine tests, and here dir_str_ptr is set to nullptr.
    - RESURRECT increments and tests only the low bytes of the hits and
      the food, and here the whole numbers. Both are 0 when RESURRECT
      runs, since death() zeroes them, so the counts come out the same.
    - CMD_QUIT calls DISK_PROMPT_P after every save, and DISK_PROMPT_P
      returns at once when the save succeeded. Here disk_prompt() is
      called only after a failed save (engine.h).
    - PARK_CNT is a byte past the end of the overlay's file, and here
      it's park_cnt.
    - TGT_CELL_PTR isn't translated, because nothing in OUT calls it.
*/
#include "out.h"

static void resurrect(void);

/* Takes up the outdoors where the player left them, moves the packed
 * map out of the way and expands the current continent, and starts
 * the turn loop. A player who arrives with no hits has just died, and
 * is resurrected first. */
[[noreturn, c6502::section(".entry")]] void out_entry(void)
{
    __init_out();
    ZP_PLR_X = player.out_x;
    ZP_PLR_Y = player.out_y;
    /* Double-buffering is back on, drawing first on page 2. */
    ZP_PAGE_TGL = 0x60;
    ZP_PAGE_XOR = 0x60;
    page_copy();
    const uint8_t *map = &MAP_BASE[0][0];
    for (uint16_t i = 0; i < sizeof MAP_PACKED; i++)
        MAP_PACKED[i] = map[i];
    for (uint16_t i = 0; i < sizeof OBJ_HP; i++)
        OBJ_HP[i] = map[sizeof MAP_PACKED + i];
    dir_str_ptr = nullptr;
    if (OBJ_HP[0] == 0)
        mon_clear();
    map_refresh();
    if (player.stats[STAT_HITS] == 0)
        resurrect();
    out_main();
}

/* Saves the game to PATH_PLAYER, asking for the Player disk until the
 * save succeeds. */
static void cmd_quit(void)
{
    player.out_x = ZP_PLR_X;
    player.out_y = ZP_PLR_Y;
    win_save();
    while (mlib_bsave(&player, sizeof player, PATH_PLAYER) != 0)
        disk_prompt(DISK_PLAYER);
    msg_print("saved.");
    clr_eol();
}

static void dispatch(uint8_t cmd)
{
    switch (cmd) {
    case CMD_NORTH:
        cmd_move(0, -1);
        break;
    case CMD_SOUTH:
        cmd_move(0, 1);
        break;
    case CMD_EAST:
        cmd_move(1, 0);
        break;
    case CMD_WEST:
        cmd_move(-1, 0);
        break;
    case CMD_PASS:
        /* 0.05 food and 0.50 moves, the price of an idle turn. */
        tick(0x05, 0x50, false);
        break;
    case CMD_ACCEL:
        sound_toggle();
        break;
    case CMD_ATTACK:
        out_cmd_attack();
        break;
    case CMD_BOARD:
        cmd_board();
        break;
    case CMD_CAST:
        out_cmd_cast();
        break;
    case CMD_ENTER:
        cmd_enter();
        break;
    case CMD_FIRE:
        out_cmd_fire();
        break;
    case CMD_INFORM:
        out_cmd_inform();
        break;
    case CMD_NOISE:
        sfx_toggle();
        break;
    case CMD_QUIT:
        cmd_quit();
        break;
    case CMD_READY:
        ready_cmd(key_or_idle());
        break;
    case CMD_XIT:
        cmd_xit();
        break;
    case CMD_ZTATS:
        inventory();
        break;
    default:
        /* Drop, Get, HyperJump, K-limb, Open, Steal, Transact,
         * Unlock, and View mean nothing outdoors. */
        query_mark();
        break;
    }
}

/* The turn loop, which a command restarts by calling out_main(). Each
 * lap prints the prompt and waits for a key. A key runs its command,
 * and a turn that passes with none costs the idle price. Either way the
 * world then takes its turn. A player with no hits or no food dies and
 * is resurrected. */
[[noreturn]] void out_main(void)
{
    __c6502_reset_stack();
    for (;;) {
        msg_print("|\x0E");
        player_tile_set();
        for (;;) {
            stats_values();
            if (player.stats[STAT_HITS] == 0 || player.food == 0) {
                death();
                resurrect();
                break;
            }
            uint8_t key = key_or_idle();
            if (key == 0) {
                tick(0x05, 0x50, true);
                turn_pass();
                /* A quiet turn leaves the prompt where it is. */
                if (MON_CH < 2)
                    continue;
                break;
            }
            struct command c = get_command(key);
            /* "Huh?" still costs a turn. */
            if (!c.none)
                dispatch(c.cmd);
            turn_pass();
            break;
        }
    }
}

/* Draws one step of resurrection's count. */
static void resurrect_beat(void)
{
    stats_values();
    vdelay(0x68);
    frame_sync();
}

/* Brings the player back on a random patch of land, at the price of
 * the ridden transport, every weapon but bare hands, and the readied
 * items, and counts the hits and the food up to 99 on the screen. */
static void resurrect(void)
{
    /* Lets the death knell ring. */
    for (uint8_t i = 0; i < 11; i++)
        vdelay(0);
    struct cell at = find_land();
    ZP_PLR_X = at.x;
    ZP_PLR_Y = at.y;
    mon_clear();
    uint8_t t = player.ready_transport;
    if (t != 0) {
        player.ready_transport = 0;
        if (player.owned_transport[t] != 0)
            player.owned_transport[t]--;
    }
    for (uint8_t w = 1; w < 16; w++)
        player.owned_weapons[w] = 0;
    player.ready_armour = 0;
    player.ready_weapon = 0;
    player.ready_spell = 0;
    msg_print("~Attempting resurrection!");
    do {
        player.stats[STAT_HITS]++;
        resurrect_beat();
    } while (player.stats[STAT_HITS] < 99);
    do {
        player.food++;
        resurrect_beat();
    } while (player.food < 99);
    kbd_clear();
    sfx_queue(SFX_SIREN);
}

uint8_t key_or_idle(void)
{
    for (uint8_t n = 128; n != 0; n--) {
        uint8_t key = key_get_anim();
        if (key != 0)
            return key;
    }
    return 0;
}

void exit_to(uint8_t loc)
{
    player.out_x = ZP_PLR_X;
    player.out_y = ZP_PLR_Y;
    uint8_t *map = &MAP_BASE[0][0];
    for (uint16_t i = 0; i < sizeof MAP_PACKED; i++)
        map[i] = MAP_PACKED[i];
    for (uint16_t i = 0; i < sizeof OBJ_HP; i++)
        map[sizeof MAP_PACKED + i] = OBJ_HP[i];
    game_load(loc);
}

/* Crossing east or west adds 1 to player.cont or subtracts 1, and
 * crossing south or north subtracts 2 or adds 2, and map_refresh()
 * keeps the result modulo 4. East of continent 1 is therefore
 * continent 2. Leaving east enters the next continent at column -10
 * and leaving west at column 72, but leaving south enters at row -5
 * and leaving north at row 67, as in the original. */
void edge_cross(void)
{
    int8_t x = (int8_t)ZP_PLR_X;
    int8_t y = (int8_t)ZP_PLR_Y;
    if (x >= 74) {
        player.cont++;
        ZP_PLR_X = (uint8_t)-10;
    } else if (x < -10) {
        player.cont--;
        ZP_PLR_X = 72;
    } else if (y >= 74) {
        player.cont -= 2;
        ZP_PLR_Y = (uint8_t)-5;
    } else if (y < -10) {
        player.cont += 2;
        ZP_PLR_Y = 67;
    } else {
        return;
    }
    mon_clear();
    map_refresh();
}

void map_refresh(void)
{
    uint8_t cont = player.cont & 3;
    player.cont = cont;
    /* Each byte of the stream is a run, count * 8 + terrain code, a
     * count of 0 meaning 256. A zero byte ends the continent. */
    const uint8_t *src = &MAP_PACKED[MAP_PACKED[2 * cont] | MAP_PACKED[2 * cont + 1] << 8];
    uint8_t *dst = &MAP_BASE[0][0];
    for (uint8_t run; (run = *src++) != 0;) {
        uint8_t n = run >> 3;
        uint8_t cell = (run & 7) << 1;
        do
            *dst++ = cell;
        while (--n != 0);
    }
    player.cont_bits = cont << 6;
    for (uint8_t i = player.obj_count; i != 0;) {
        i--;
        if ((player.obj_yc[i] & 0xC0) == player.cont_bits) {
            uint8_t *c = obj_cell(i);
            player.obj_under[i] = *c;
            *c = player.obj_tile[i];
        }
    }
    uint8_t x = ZP_PLR_X;
    uint8_t y = ZP_PLR_Y;
    obj_place_t(player.court_cells[0], x, y - 1);
    obj_place_t(player.court_cells[1], x - 1, y);
    obj_place_t(player.court_cells[2], x + 1, y);
    obj_place_t(player.court_cells[3], x, y + 1);
    for (uint8_t i = 0; i < 4; i++)
        player.court_cells[i] = 0xFF;
    census();
    if (player.tm_reveal != 0 && player.owned_transport[10] < 7) {
        /* Looks for forest near the continent's northwest corner, and
         * parks the time machine on the last cell tried when 256 tries
         * find none. */
        uint8_t tries = 0;
        do {
            y = (rnd() & 7) + 1;
            x = (rnd() & 7) + 1;
            if (cell_type(x, y) == 2)
                break;
        } while (--tries != 0);
        obj_spawn(0x0F, x, y);
    }
    player.tm_reveal = 0;
}

uint8_t park_cnt;

void census(void)
{
    for (uint8_t i = 1; i <= 10; i++)
        player.owned_transport[i] = 0;
    park_cnt = 0;
    uint8_t t = player.ready_transport;
    if (t != 0) {
        player.owned_transport[t]++;
        park_cnt++;
    }
    for (uint8_t i = player.obj_count; i != 0;) {
        i--;
        uint8_t tile = player.obj_tile[i];
        /* A parked craft's cell byte is $12-$1E, codes 9-15, and code
         * 15 counts as the time machine, 10. */
        if (tile >= 0x12 && tile < 0x20) {
            park_cnt++;
            uint8_t code = tile >> 1;
            player.owned_transport[code == 15 ? 10 : code - 8]++;
        }
    }
}
