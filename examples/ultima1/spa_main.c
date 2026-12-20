/*
    spa_main.c -- SPA's entry and main loop, the physics step, the
    star, collisions, docking at a base and changing craft, and landing.

    Translates from SPA: OVERLAY_ENTRY, LIFTOFF_COUNT, SPA_LOOP,
    DISPATCH_PATCH, PHYSICS, PHYSICS_MOVE, STAR_HAZARD, COLLIDE,
    BASE_RADIUS, BASE_AXIS, DOCK, STOW_SHIP, CHOOSE_SHIP, BOARD_SHIP,
    SHIP_FUEL, SHIP_SHIELD, LAND, DISPATCH_TBL and the handlers after
    it, the Noise and Ztats handlers in the bytes after SCAN_CELLGLYPH,
    DIR_STR_FLIGHT, HEAD_NEW, HEAD_CUR, IN_DOCK, CELL_LO, CELL_HI,
    ENEMY_INIT_LO, ENEMY_INIT_HI, ACTOR_SHAPE, ACTOR_HEAD, ACTOR_X,
    BASE_X, ACTOR_Y, BASE_Y, CELL_NW through CELL_ENEMY, RND_MOD,
    SHIP_X, SHIP_Y, REL_X, REL_Y, DRAW_FLAG, ROT_STEP, and ROT_TIMER.

    Unlike the other overlays, SPA runs in real time. Each pass of the
    main loop waits a moment for a key, runs the command it names, and
    then moves the craft by its velocity, unless the command went
    straight back to the top of the loop. Most handlers end by jumping
    to the physics step, the turns to the part of it after the check
    for a docked craft, and a few to the loop itself. Here each handler
    returns the step it goes on to (enum spa_step), and spa_entry()
    runs the steps from a switch on that state.

    Departures from the original:

    - The main loop dispatches by writing the handler's address from
      DISPATCH_TBL into the operand of a JMP, DISP_OP. Here that's a
      switch on the command, and the state that spa_entry() switches
      on stands for the JMPs that the handlers end with.
    - DISPATCH_TBL points the Noise and Ztats commands at code in the
      last 22 bytes of SCAN_CELLGLYPH, which the reverse-engineered
      listing gives as data. They're the cases CMD_NOISE and CMD_ZTATS
      of spa_loop().
    - The entry decodes each sector it fills with CELL_DECODE, only to
      get the sector's index in the grid. Here the grid is indexed by
      row and column, and the decodes are left out, since
      place_actors() decodes the craft's sector afterward.
    - CELL_DECODE stores the sector's two bytes in CELL_LO and CELL_HI,
      which nothing reads, so they aren't kept.
    - RND_MOD holds RND_RANGE's result, which is its return value
      here. SHIP_X and SHIP_Y hold the craft's new position for a
      moment of the physics step, and they're locals of
      physics_move().
    - The original clears the grid's 242 bytes as one run, with a loop
      that indexes them from BSS_TOP, the byte before the grid. Here
      one loop over 121 bytes clears both arrays, because they're
      separate objects in C, and a run of 242 bytes from ENEMY_GRID_LO
      would write past its end.
*/
#include "spa.h"

uint8_t rng_state[2];
uint8_t ship_x;
uint8_t ship_y;
uint8_t ret_x;
uint8_t ret_y;
uint8_t ret_cnt;

uint8_t head_new = 3;
uint8_t head_cur = 3;
uint8_t in_dock = 0;
uint8_t actor_shape[ACTOR_COUNT];
uint8_t actor_head[ACTOR_COUNT];
uint8_t actor_x[ACTOR_COUNT];
uint8_t actor_y[ACTOR_COUNT];
uint8_t cell[8];
int8_t rel_x = 0;
int8_t rel_y = 0;
int8_t draw_flag = 0;
uint8_t rot_step = 0;
uint8_t rot_timer = 0;

const uint8_t DIR_STR_FLIGHT[37] =
    "Thrus\xF4"
    "Retr\xEF"
    "Clockwis\xE5"
    "Counter-Clockwis\xE5";

/* The sector contents the entry picks from at random, low and high
 * bytes of the grid (see ENEMY_GRID_LO). */
static const uint8_t ENEMY_INIT_LO[10] = {
    0x51, 0x00, 0x11, 0x00, 0x00, 0x01, 0x01, 0x00, 0x00, 0x00,
};
static const uint8_t ENEMY_INIT_HI[10] = {
    0x00, 0x00, 0x45, 0x00, 0x00, 0x00, 0x00, 0xC0, 0x00, 0x80,
};

/* Docking takes the right velocity, BASE_AXIS by heading, at the right
 * place, the base's position plus BASE_RADIUS along the axis of
 * motion. For heading 0, that's moving up at 1 from 18 rows below the
 * base. */
static const int8_t BASE_RADIUS[4] = { 18, -20, -18, 18 };
static const int8_t BASE_AXIS[4] = { -1, 2, 1, -2 };

/* The fuel and shield a craft has when boarded at a base, by kind. */
static const uint16_t SHIP_FUEL[3] = { 1000, 2500, 5000 };
static const uint16_t SHIP_SHIELD[3] = { 1000, 5000, 1000 };

/* The arrow keys, as key_alias() (engine.h) returns them. */
enum : uint8_t {
    KEY_LEFT = 0x08,
    KEY_DOWN = 0x0A,
    KEY_UP = 0x0B,
    KEY_RIGHT = 0x15,
};

/* The grid's bits for one berthed craft of kind kind (0-2), the low
 * byte's bit 6 and the high byte's bits 0 and 2. */
static uint16_t craft_bit(uint8_t kind)
{
    return (uint16_t)0x0040 << (2 * kind);
}

/* Lands on the planet the craft touched. Only a shuttle survives it,
 * and the landing leaves for the outdoors. */
[[noreturn]] static void land(void)
{
    if (player.ready_transport != 6) {
        msg_print("Only space shuttles are heat~shielded for landings!");
        respawn();
    }
    msg_print("Thou hast landed safely! ");
    exit_to_out();
}

void collide(void)
{
    if (MON_CH >= 2)
        putch_nl_col1();
    msg_print("Crunch!");
    sfx_play(SFX_TICK);
    sfx_play(SFX_TICK);
    rel_x = -rel_x;
    rel_y = -rel_y;
    uint16_t damage = (player.shield >> 2) + 5;
    bool drained = player.shield < damage;
    player.shield = drained ? 0 : player.shield - damage;
    win_stats_draw();
    if (drained) {
        msg_print("~Thy shield is drained!");
        respawn();
    }
}

/* Runs after the craft touched something on the nav view. Takes the
 * first actor within 21 pixels of the craft, from slot 8 down, and
 * melts the craft on the sun, lands it on a planet, or crashes it into
 * the base or a berthed craft. With no actor that near, it plays a
 * tone. */
static void star_hazard(void)
{
    actor_x[ACTOR_SHIP] = ship_x;
    actor_y[ACTOR_SHIP] = ship_y;
    int8_t near = 8;
    while (actor_dist(ACTOR_SHIP, (uint8_t)near) >= 21) {
        if (--near < 0) {
            sfx_play(SFX_FADE);
            return;
        }
    }
    if (near == ACTOR_SUN) {
        msg_print("Thy ship melts near the star!");
        respawn();
    }
    if (near >= ACTOR_BASE)
        collide();
    else
        land();
}

/* Boards the craft in berth slot. Its kind becomes the craft flown,
 * its place and heading the craft's, and the base refills its fuel
 * and shield to the kind's full measure. */
static void board_ship(uint8_t slot)
{
    uint8_t kind = 0;
    for (uint8_t k = 0; k < 3; k++) {
        if (CRAFT_TYPE[k] == actor_shape[slot])
            kind = k;
    }
    player.ready_transport = kind + 6;
    ship_x = actor_x[slot];
    ship_y = actor_y[slot];
    head_cur = head_new = actor_head[slot];
    actor_shape[slot] = 0;
    actor_head[slot] = 0;
    actor_x[slot] = 0xFF;
    actor_y[slot] = 0xFF;
    uint16_t bit = craft_bit(kind);
    cell_decode(ZP_PLR_X, ZP_PLR_Y);
    ENEMY_GRID_LO[ZP_PLR_Y][ZP_PLR_X] &= (uint8_t)~bit;
    ENEMY_GRID_HI[ZP_PLR_Y][ZP_PLR_X] &= (uint8_t)(~bit >> 8);
    cell_decode(ZP_PLR_X, ZP_PLR_Y);
    player.fuel = SHIP_FUEL[kind];
    player.shield = SHIP_SHIELD[kind];
    win_stats_draw();
}

/* Asks which berth to take a craft from, by arrow key, until the key
 * names a berth with a craft in it, then boards that craft. */
static void choose_ship(void)
{
    for (;;) {
        msg_print("~Choose thy ship: ");
        uint8_t key;
        while ((key = key_get()) == 0) {
        }
        /* Each berth prints its own message, whose text follows the JSR
         * of its call of msg_print(). */
        switch (key_alias(key)) {
        case KEY_UP:
            if (actor_shape[ACTOR_BERTH + 2] == 0)
                break;
            msg_print("~Thou art in the top ship.");
            board_ship(ACTOR_BERTH + 2);
            return;
        case KEY_DOWN:
            if (actor_shape[ACTOR_BERTH + 0] == 0)
                break;
            msg_print("~Thou art in the bottom ship.");
            board_ship(ACTOR_BERTH + 0);
            return;
        case KEY_RIGHT:
            if (actor_shape[ACTOR_BERTH + 3] == 0)
                break;
            msg_print("~Thou art in the right ship.");
            board_ship(ACTOR_BERTH + 3);
            return;
        case KEY_LEFT:
            if (actor_shape[ACTOR_BERTH + 1] == 0)
                break;
            msg_print("~Thou art in the left ship.");
            board_ship(ACTOR_BERTH + 1);
            return;
        default:
            query_mark();
            continue;
        }
        msg_print("~That port is not available.");
    }
}

/* Leaves the craft in the berth on the side of the base it docked at,
 * charges the 500p fee, and has the player choose a craft to fly on. */
static void stow_ship(void)
{
    uint8_t slot = head_cur + ACTOR_BERTH;
    actor_x[slot] = ship_x;
    actor_y[slot] = ship_y;
    actor_head[slot] = head_cur;
    player.coin -= 500;
    uint8_t kind = player.ready_transport - 6;
    actor_shape[slot] = CRAFT_TYPE[kind];
    uint16_t bit = craft_bit(kind);
    cell_decode(ZP_PLR_X, ZP_PLR_Y);
    ENEMY_GRID_LO[ZP_PLR_Y][ZP_PLR_X] |= (uint8_t)bit;
    ENEMY_GRID_HI[ZP_PLR_Y][ZP_PLR_X] |= (uint8_t)(bit >> 8);
    cell_decode(ZP_PLR_X, ZP_PLR_Y);
    choose_ship();
}

/* Docks at the base, which stops the craft and redraws it without its
 * flame. A player who can pay the 500p fee and wears a space suit
 * (armour 4 or 5) changes craft, and one with no suit dies when the
 * doors open. */
static void dock(void)
{
    msg_print("Docked! Welcome to Base!");
    rel_x = 0;
    rel_y = 0;
    in_dock = 1;
    draw_flag--;
    draw_ship_nav();
    draw_flag++;
    rot_timer = 0;
    rot_step = 0;
    draw_ship_nav();
    if (player.coin < 500) {
        msg_print("~Sorry, but thou canst not~refuel thy ship without~the 500p Docking Fee. ");
        key_wait();
        return;
    }
    if (player.ready_armour != 5 && player.ready_armour != 4) {
        msg_print("~The spacedoors open, exposing~thee to a complete vacuum!");
        respawn();
    }
    stow_ship();
}

/* Moves the craft by its velocity, wrapping it around the nav view,
 * turns it to head_new, and counts down its flame. Then docks when the
 * craft moves onto a berth of the base the way BASE_AXIS and
 * BASE_RADIUS say, and otherwise runs star_hazard() when the craft
 * touched something. */
static enum spa_step physics_move(void)
{
    uint8_t x = ship_x + (uint8_t)rel_x;
    uint8_t y = (ship_y + (uint8_t)rel_y) & 0x7F;
    if (x < 0x0E)
        x = 0xF4;
    else if (x >= 0xF5)
        x = 0x0E;
    draw_flag--;
    draw_ship_nav();
    ship_x = x;
    ship_y = y;
    head_cur = head_new;
    rot_step = 0;
    if (rot_timer != 0) {
        rot_timer--;
        rot_step = 4;
    }
    draw_flag++;
    uint8_t hit = draw_ship_nav();
    uint8_t h = head_cur;
    if (rel_x == 0) {
        if (rel_y == BASE_AXIS[h] && ship_x == actor_x[ACTOR_BASE]
            && (uint8_t)(actor_y[ACTOR_BASE] + BASE_RADIUS[h]) == ship_y) {
            dock();
            return STEP_LOOP;
        }
    } else if (rel_y == 0 && rel_x == BASE_AXIS[h] && ship_y == actor_y[ACTOR_BASE]
               && (uint8_t)(actor_x[ACTOR_BASE] + BASE_RADIUS[h]) == ship_x) {
        dock();
        return STEP_LOOP;
    }
    if (hit != 0)
        star_hazard();
    return STEP_LOOP;
}

/* The physics step, which leaves a docked craft where it is. */
static enum spa_step physics(void)
{
    if (in_dock != 0)
        return STEP_LOOP;
    return physics_move();
}

/* Marks a command that does nothing in space with query_mark()'s '?'. */
static enum spa_step cmd_huh(void)
{
    query_mark();
    msg_print("|\x0E");
    return STEP_PHYSICS;
}

/* The top of the main loop. Waits a moment for a key and runs the
 * command it names. A flight command is refused when the tank is
 * empty. */
static enum spa_step spa_loop(void)
{
    if (MON_CH >= 2)
        msg_print("|\x0E");
    uint8_t key = key_get();
    if (key == 0)
        return STEP_PHYSICS;
    spend_turn();
    struct command c = get_command(key);
    if (c.none)
        return STEP_PHYSICS;
    uint8_t cmd = c.cmd;
    if (cmd <= CMD_WEST && player.fuel == 0) {
        msg_print("~No fuel!!~Wilt thou drift forever?!?");
        return STEP_PHYSICS;
    }
    switch (cmd) {
    case CMD_NORTH:
        return cmd_thrust();
    case CMD_SOUTH:
        return cmd_retro();
    case CMD_EAST:
        return cmd_clockwise();
    case CMD_WEST:
        return cmd_counter();
    case CMD_ACCEL:
        sound_toggle();
        return STEP_PHYSICS;
    case CMD_HYPERJUMP:
        return cmd_hyper_blocked();
    case CMD_INFORM:
        return cmd_scan();
    case CMD_NOISE:
        sfx_toggle();
        return STEP_PHYSICS;
    case CMD_VIEW:
        return front_view();
    case CMD_ZTATS:
        inventory();
        view_wipe();
        draw_all_actors();
        MON_CH = 2;
        return STEP_LOOP;
    default:
        return cmd_huh();
    }
}

/*
    Lifts off. Seeds SPA's random numbers from the saved space position,
    counts down from 10 (a key cuts the count short), draws the stats
    panel with its Shld and Fuel labels, scatters the stars, and fills
    the sector grid at random. Sector (3, 3) gets three enemies, and
    the starting sector (5, 5) gets a sun, a planet, the base, and a
    berthed phantom and star cruiser. Then places the actors and runs
    the main loop.
*/
[[noreturn, c6502::section(".entry")]] void spa_entry(void)
{
    __init_spa();
    rng_state[0] = player.space_x;
    rng_state[1] = player.space_y;
    dir_str_ptr = DIR_STR_FLIGHT;
    uint8_t *grid_lo = (uint8_t *)ENEMY_GRID_LO;
    uint8_t *grid_hi = (uint8_t *)ENEMY_GRID_HI;
    for (uint8_t i = 0; i < sizeof ENEMY_GRID_LO; i++) {
        grid_lo[i] = 0;
        grid_hi[i] = 0;
    }
    ZP_PAGE_XOR = 0;
    putch_nl_cond();
    num_pad = 0;
    for (uint8_t count = 10;;) {
        print_num8(count);
        if (--count == 0 || key_pending() != 0)
            break;
        msg_print("..");
        for (uint8_t i = 0; i < 6; i++)
            vdelay(0);
    }
    kbd_clear();
    view_wipe();
    win_save();
    win_stats();
    msg_print("Shld|Fuel");
    win_restore();
    win_stats_draw();
    for (int8_t i = 41; i >= 0; i--) {
        star_x[i] = rnd();
        star_y[i] = rnd() >> 1;
    }
    ZP_PLR_X = 5;
    ZP_PLR_Y = 5;
    for (uint8_t cy = 8; cy >= 2; cy--) {
        for (uint8_t cx = 8; cx >= 2; cx--) {
            uint8_t r = rnd_sector();
            ENEMY_GRID_LO[cy][cx] = ENEMY_INIT_LO[r];
            ENEMY_GRID_HI[cy][cx] = ENEMY_INIT_HI[r];
        }
    }
    ENEMY_GRID_LO[3][3] = 0x00;
    ENEMY_GRID_HI[3][3] = 0xC0;
    ENEMY_GRID_LO[ZP_PLR_Y][ZP_PLR_X] = 0x15;
    ENEMY_GRID_HI[ZP_PLR_Y][ZP_PLR_X] = 0x05;
    msg_print("~Thou hast lifted off!");
    place_actors();
    draw_all_actors();

    enum spa_step step = STEP_LOOP;
    for (;;) {
        switch (step) {
        case STEP_LOOP:
            step = spa_loop();
            break;
        case STEP_PHYSICS:
            step = physics();
            break;
        case STEP_MOVE:
            step = physics_move();
            break;
        }
    }
}
