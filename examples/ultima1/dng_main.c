/*
    dng_main.c -- the dungeon overlay's entry, its turn loop and command
    dispatch, turning and walking, K-limb, Inform, the commands that
    only print or pass on to the engine, and the overlay's state.

    Translates from DNG: DNG_ENTRY, DNG_PROMPT, KEY_SHORT, DNG_MAIN,
    DNG_VEC, DNG_CMDS, TURN_BACK, TURN_RIGHT, TURN_LEFT, MOVE_FWD,
    PASS_CMD, KLIMB_CMD, GO_DOWN, QUIT_CMD, READY_DNG, ZTATS_CMD,
    DNG_DEATH, INFORM_CMD, CELL_READ, CELL_FEAT, CELL_WRITE, NEGATE,
    AHEAD_XY, DNG_X, DNG_Y, DNG_DX, DNG_DY, DNG_LEVEL, MON_BASE,
    MON_FREE, MON_X, MON_Y, MON_HP, MON_HP_HI, WINNINGS, and DIR_STRS.

    The player arrives at (1, 1) of level 1, facing south, every time,
    since nothing saves a position in the dungeon. Each turn draws the
    view, calls dng_death() when the hits or the food reach 0, and waits
    for a command. While no key comes, the monsters move and a turn's food and
    time are charged.

    Departures from the original:

    - DNG_MAIN dispatches through DNG_VEC, the operand of a JSR that it
      patches with an address from DNG_CMDS. Here it's a switch on the
      command's index, and DNG_CMDS is its case labels.
    - CELL_READ, CELL_FEAT, and CELL_WRITE address DNG_MAP as column +
      11 * row, adding 11 in a loop, and here they're indexes of the
      two-dimensional DNG_MAP. NEGATE is C's unary minus, and AHEAD_XY,
      which returns the cell ahead's column and row, is cell_ahead(),
      which returns a pointer to the cell.
    - KEY_SHORT reports a timeout in the Z flag, and GET_COMMAND
      reports "Huh?" in the carry. Here they're return values.
    - WINNINGS is 0 in the overlay's file, and nothing in the original
      zeroes it, since every entry loads the overlay afresh. Here
      dng_entry() zeroes it as well, although winnings has no
      initializer and dng.ld keeps .bss in the overlay's image, so its
      bytes are already 0 in the file.
    - MON_HP and MON_HP_HI, the low and high bytes of the monsters' hit
      points, are one array of uint16_t, mon_hp.
*/
#include "dng.h"

uint8_t dng_x;
uint8_t dng_y;
int8_t dng_dx;
int8_t dng_dy;
uint8_t dng_level;
uint8_t mon_base;
uint8_t mon_free[6];
uint8_t mon_x[6];
uint8_t mon_y[6];
uint16_t mon_hp[6];
uint16_t winnings;

/* The names that get_command() echoes for the four arrows. */
static const uint8_t DIR_STRS[37] =
    "Forwar\xE4" /* 0: Forward */
    "Turn aroun\xE4" /* 1: Turn around */
    "Turn righ\xF4" /* 2: Turn right */
    "Turn lef\xF4" /* 3: Turn left */
    ;

uint8_t *cell_ahead(void)
{
    return &DNG_MAP[dng_y + dng_dy][dng_x + dng_dx];
}

[[noreturn]] void dng_death(void)
{
    win_save();
    draw_borders();
    win_restore();
    page_copy();
    respawn();
}

/* Returns the first key typed within 128 polls of the keyboard, or 0
 * when none is. */
static uint8_t key_short(void)
{
    for (uint8_t n = 128; n != 0; n--) {
        uint8_t key = key_get();
        if (key != 0)
            return key;
    }
    return 0;
}

/* Prints the prompt and waits for a command, returning its index
 * (CMD_xxx). Each time 128 polls of the keyboard pass without a key, the
 * monsters move and a turn is charged, a hundredth of a food and a
 * tenth of a move. The prompt is printed again after a monster's
 * attack, and after a key that's no command. */
static uint8_t dng_prompt(void)
{
    for (;;) {
        msg_at(0, 23, "|\x0E");
        uint8_t key;
        for (;;) {
            stats_values();
            key = key_short();
            if (key != 0)
                break;
            fight_flag = false;
            cursor_col1();
            char_out(' ');
            mon_turns();
            tick_snd(0x01, 0x10);
            sfx_drain();
            if (fight_flag)
                break;
            MON_CV = 23;
            cursor_col1();
        }
        if (key != 0) {
            uint8_t cmd = get_command(key);
            if (cmd != CMD_NONE)
                return cmd;
        }
    }
}

/* Turns around. */
static void turn_back(void)
{
    dng_dx = -dng_dx;
    dng_dy = -dng_dy;
}

/* Turns a quarter turn clockwise. South turns to west, and east to
 * south. */
static void turn_right(void)
{
    if (dng_dx != 0) {
        dng_dy = dng_dx;
        dng_dx = 0;
    } else {
        dng_dx = -dng_dy;
        dng_dy = 0;
    }
}

/* Turns a quarter turn anticlockwise. */
static void turn_left(void)
{
    if (dng_dx != 0) {
        dng_dy = -dng_dx;
        dng_dx = 0;
    } else {
        dng_dx = dng_dy;
        dng_dy = 0;
    }
}

void go_down(void)
{
    dng_level++;
    msg_print(" down to level ");
    num_pad = 0;
    print_num8(dng_level);
    dng_gen();
}

/* Walks one cell forward, unless a wall, a secret door, a force field,
 * or a monster is there. A hidden trapdoor costs a set of rope and
 * spikes or, without one, 2 * level hits and a fall to the level
 * below. */
static void move_fwd(void)
{
    uint8_t x = dng_x + dng_dx;
    uint8_t y = dng_y + dng_dy;
    uint8_t cell = DNG_MAP[y][x];
    if (cell == FEAT_WALL || cell == FEAT_SECRET || cell >= 0x0A) {
        msg_print(" - path blocked!");
        beep_huh();
        return;
    }
    dng_x = x;
    dng_y = y;
    if (cell != FEAT_TRAPDOOR)
        return;
    if (player.owned_weapons[WPN_ROPE] != 0) {
        player.owned_weapons[WPN_ROPE]--;
        msg_print("~Thy rope and spikes saved~thee from a trap!");
        return;
    }
    msg_print(" - a trap!");
    sfx_play(SFX_RUMBLE);
    uint8_t damage = dng_level * 2;
    uint16_t hits = player.stats[STAT_HITS];
    player.stats[STAT_HITS] = hits - damage;
    if (hits <= damage)
        dng_death();
    stats_values();
    go_down();
}

/* Lets a turn pass. */
static void pass_cmd(void)
{
    tick_snd(0x01, 0x10);
    sfx_drain();
}

/* Climbs the ladder or goes down the revealed trapdoor the player
 * stands on. A ladder has to be faced, north or south. Climbing out
 * of level 1 adds twice the experience won in the dungeon to the
 * hits, up to 9999, and goes back outdoors. */
static void klimb_cmd(void)
{
    uint8_t cell = DNG_MAP[dng_y][dng_x];
    if (cell == FEAT_LADDER_DN || cell == FEAT_LADDER_UP) {
        if (dng_dy == 0) {
            msg_print("~Thou must face the ladder!");
            beep_huh();
            return;
        }
    } else if (cell != FEAT_HOLE) {
        msg_print(" what");
        query_mark();
        return;
    }
    if (cell != FEAT_LADDER_UP) {
        go_down();
        return;
    }
    dng_level--;
    msg_print(" up to level ");
    num_pad = 0;
    print_num8(dng_level);
    if (dng_level != 0) {
        dng_gen();
        return;
    }
    winnings *= 2;
    uint16_t before = player.stats[STAT_HITS];
    uint16_t hits = before + winnings;
    if (hits >= 9999)
        hits = 9999;
    player.stats[STAT_HITS] = hits;
    uint16_t gain = hits - before;
    if (gain != 0) {
        msg_print("~Thou dost gain ");
        num_pad = 0;
        print_num16(gain);
        msg_print(" hit points");
    }
    stats_values();
    win_save();
    draw_borders();
    win_restore();
    page_copy();
    exit_to_out();
}

/* Refuses to quit and save underground. */
static void quit_cmd(void)
{
    MON_CH = 18;    /* just past the echoed "Quit & save" */
    msg_print(" is~only allowed outdoors!");
    beep_huh();
}

/* The Ready command: the next key picks a spell (S), a weapon (W), or
 * an armour (A), and any other key readies nothing. The frame is
 * redrawn first, since the picker's list covers the view. */
static void ready_dng(void)
{
    uint8_t key = key_short();
    if (key != 'S' && key != 'W' && key != 'A')
        return;
    win_save();
    draw_borders();
    win_restore();
    ready_cmd(key);
}

/* Shows the Ztats screen. */
static void ztats_cmd(void)
{
    win_save();
    draw_borders();
    win_restore();
    inventory();
}

/* Searches the cell ahead, which reveals a hidden trapdoor or a secret
 * door. */
static void inform_cmd(void)
{
    msg_print("~Thou dost find ");
    uint8_t *cell = cell_ahead();
    if (*cell == FEAT_TRAPDOOR) {
        msg_print("a trapdoor!");
        *cell = FEAT_HOLE;
    } else if (*cell == FEAT_SECRET) {
        msg_print("a secret door!");
        *cell = FEAT_DOOR;
    } else {
        msg_print("nothing.");
    }
}

/* The turn loop, which leaves only through a change of mode. */
[[noreturn]] static void dng_main(void)
{
    for (;;) {
        dng_draw();
        if (player.stats[STAT_HITS] == 0 || player.food == 0)
            dng_death();
        switch (dng_prompt()) {
        case CMD_NORTH: move_fwd(); break;
        case CMD_SOUTH: turn_back(); break;
        case CMD_EAST: turn_right(); break;
        case CMD_WEST: turn_left(); break;
        case CMD_PASS: pass_cmd(); break;
        case CMD_ACCEL: sound_toggle(); break;
        case CMD_ATTACK: attack_cmd(); break;
        case CMD_CAST: cast_cmd(); break;
        case CMD_INFORM: inform_cmd(); break;
        case CMD_KLIMB: klimb_cmd(); break;
        case CMD_NOISE: sfx_toggle(); break;
        case CMD_OPEN: open_cmd(); break;
        case CMD_QUIT: quit_cmd(); break;
        case CMD_READY: ready_dng(); break;
        case CMD_UNLOCK: unlock_cmd(); break;
        case CMD_ZTATS: ztats_cmd(); break;
        default: query_mark(); break;
        }
        mon_turns();
    }
}

/* The overlay's entry, which game_load() jumps to. Echoes the arrows
 * as the dungeon's movement names, puts the player at (1, 1) of level
 * 1 facing south, generates the level, and turns double-buffering on
 * for the view. */
[[noreturn, c6502::section(".entry")]] void dng_entry(void)
{
    dir_str_ptr = DIR_STRS;
    dng_x = 1;
    dng_y = 1;
    dng_dy = 1;
    dng_level = 1;
    dng_dx = 0;
    winnings = 0;
    dng_gen();
    ZP_PAGE_TGL = 0x60;
    ZP_PAGE_XOR = 0x60;
    page_copy();
    dng_main();
}
