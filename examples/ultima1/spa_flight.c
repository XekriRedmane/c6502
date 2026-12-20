/*
    spa_flight.c -- SPA's flight commands, the sector scan, and the
    front view: its command loop, the reticle, the pan commands, and
    the starfield.

    Translates from SPA: CMD_THRUST, THRUST_DX, THRUST_DY, CLAMP_VEL,
    CMD_RETRO, RETRO_DX, RETRO_DY, CMD_CLOCKWISE, CMD_COUNTER,
    CMD_HYPER_BLOCKED, CMD_SCAN, SECTOR_SCAN, SCAN_GLYPH, SCAN_COL,
    SCAN_ROW, SCAN_CELLGLYPH, SCALE_TBL and the front view's code after
    it, DIR_STR_SPEED, DRAW_MODE, AI_AGGRO, AI_RET_X, AI_RET_Y, SPEED,
    SPEED_SUB, STAR_IDX, CUR_RET_X, CUR_RET_Y, PAN_DX, PAN_DY, RNG_SAVE,
    SFX_SAVE, RETICLE_DRAW, RETICLE_PLOT, RNG_TO_PIXEL, RNG_STEP_PIX,
    IDLE_TICK, IDLE_POLL, SCAN_TIMEOUT, STARFIELD_PAN, SCAN_CENTER,
    PAN_RESET, PAN_WEST, PAN_EAST, PAN_NORTH, PAN_SOUTH, INFORM_TBL,
    INFORM_CODE, STAR_X, and STAR_Y.

    The front view is a loop of its own inside the main loop's View
    command. While it waits for a key, it pans the reticle and streams
    the stars out from it, and the enemy takes its turns. The keys 1-8
    set the speed, and the other commands run through a table of their
    own. The craft doesn't move on the nav view until the View command
    closes the front view.

    Departures from the original:

    - The front view dispatches by writing the handler's address from
      INFORM_TBL into the operand of a JSR, INFORM_JSR. Here that's a
      switch. The Inform and Ready handlers it points at are in the
      bytes after HYPER_SPEED (spa_combat.c's range in sizes.txt), and
      here they're cases of the switch.
    - The front view finds its speed with LDA ROT_TIMER,X, where X is
      the larger of the velocity's two sizes, so that it reads
      SCALE_TBL[X - 1]. X is never 0 there, since a stopped craft
      thrusts first. The ninth byte of SCALE_TBL, which holds the
      speed the front view opened at, is speed_at_view.
    - DRAW_MODE is the blitter's mode, set by each of its callers just
      before the call, and here it's blit_shape_at()'s parameter.
    - SPEED_SUB is the high byte of DIV16's divisor, which nothing
      writes, so cmd_view() divides by speed alone.
    - STAR_IDX, SFX_SAVE, SCAN_TIMEOUT, SCAN_GLYPH, SCAN_COL, and
      SCAN_ROW are locals.
    - The four pan commands differ only in the direction they set, and
      here they're one function with the direction as parameters.
    - RNG_STEP_PIX returns a pixel offset in A and leaves a carry that
      its first caller adds in. Here the two are a struct, which
      [[c6502::return_bool_in_carry]] returns in A and the carry flag.
    - Only the first four bytes of SCAN_CELLGLYPH are glyphs. The rest
      are the main loop's Noise and Ztats handlers (spa_main.c).
*/
#include "spa.h"

uint8_t speed = 0x80;
uint8_t speed_at_view;
uint8_t ai_aggro = 2;
uint8_t ai_ret_x = 0x80;
uint8_t ai_ret_y = 0x40;
int8_t pan_dx = 0;
int8_t pan_dy = 0;
uint8_t rng_save[2];
uint8_t star_x[42];
uint8_t star_y[42];

/* Where reticle_draw() drew the reticle last. */
static uint8_t cur_ret_x = 0x80;
static uint8_t cur_ret_y = 0x40;

const int8_t THRUST_DX[4] = { 0, 2, 0, -2 };
const int8_t THRUST_DY[4] = { -1, 0, 1, 0 };
/* The velocity each retro adds, by heading. */
static const int8_t RETRO_DX[4] = { 0, -2, 0, 2 };
static const int8_t RETRO_DY[4] = { 1, 0, -1, 0 };

/* The glyphs of the sector scan for an empty sector, a sun, a base,
 * and enemies. */
static const uint8_t SCAN_CELLGLYPH[4] = { 0x3C, 0x2A, 0x5D, 0x5B };

/* The speed of each of the speed keys 1-8 (see speed). */
static const uint8_t SCALE_TBL[8] = {
    0x80, 0x70, 0x60, 0x50, 0x40, 0x30, 0x20, 0x10,
};

/* The front view's names for the four movement commands. */
static const uint8_t DIR_STR_SPEED[18] =
    "Clim\xE2"
    "Div\xE5"
    "Righ\xF4"
    "Lef\xF4";

int8_t clamp_vel(int8_t v)
{
    if (v > 8)
        return 8;
    if (v < -8)
        return -8;
    return v;
}

/* Adds the heading's thrust to the velocity. */
static void add_thrust(void)
{
    rel_x = clamp_vel(rel_x + THRUST_DX[head_cur]);
    rel_y = clamp_vel(rel_y + THRUST_DY[head_cur]);
}

/* Thrust. A docked craft crashes into the base. Lights the flame for
 * 8 more steps. */
enum spa_step cmd_thrust(void)
{
    if (in_dock != 0) {
        sfx_play(SFX_THUD);
        collide();
        return STEP_LOOP;
    }
    add_thrust();
    sfx_play(SFX_THUD);
    rot_timer = (rot_timer + 8) & 0x7F;
    fuel_burn(5);
    msg_print("|\x0E");
    return STEP_PHYSICS;
}

/* Retro, which also puts out the flame and undocks the craft. */
enum spa_step cmd_retro(void)
{
    rel_x = clamp_vel(rel_x + RETRO_DX[head_cur]);
    rel_y = clamp_vel(rel_y + RETRO_DY[head_cur]);
    sfx_play(SFX_THUD);
    rot_timer = 0;
    in_dock = 0;
    fuel_burn(5);
    msg_print("|\x0E");
    return STEP_PHYSICS;
}

/* Turns the craft a quarter turn to heading head, burning 2 fuel. A
 * docked craft crashes into the base. */
static enum spa_step turn(uint8_t head)
{
    if (in_dock != 0) {
        collide();
        return STEP_LOOP;
    }
    head_new = head;
    rot_timer = 0;
    fuel_burn(2);
    msg_print("|\x0E");
    return STEP_MOVE;
}

enum spa_step cmd_clockwise(void)
{
    return turn((head_cur + 1) & 3);
}

enum spa_step cmd_counter(void)
{
    return turn(head_cur == 0 ? 3 : head_cur - 1);
}

enum spa_step cmd_hyper_blocked(void)
{
    query_mark();
    msg_print("~HyperJump can only be~used in front view mode.|\x0E");
    return STEP_PHYSICS;
}

void sector_scan(void)
{
    popup_frame();
    msg_print("Sector Scan:|");
    color_set(HCOLOR_WHITE);
    ZP_PX = 0x5F;
    ZP_PY = 0x23;
    line_to(0x9A, 0x23);
    line_to(0x9A, 0x64);
    line_to(0x5E, 0x64);
    line_to(0x5E, 0x23);
    uint8_t ship_glyph = 0;
    uint8_t ship_col = 0;
    uint8_t ship_row = 0;
    for (uint8_t cy = 2; cy < 9; cy++) {
        putch_nl_col1();
        MON_CH = 12;
        for (uint8_t cx = 2; cx < 9; cx++) {
            cell_decode(cx, cy);
            uint8_t kind = 3;
            if (cell[CELL_ENEMY] == 0) {
                kind = 2;
                if (cell[CELL_SW] == 0) {
                    kind = 1;
                    if (cell[CELL_NW] == 0)
                        kind = 0;
                }
            }
            uint8_t glyph = SCAN_CELLGLYPH[kind];
            if (cx == ZP_PLR_X && cy == ZP_PLR_Y) {
                ship_glyph = glyph;
                ship_col = MON_CH;
                ship_row = MON_CV;
            }
            char_out(glyph);
        }
    }
    MON_CV = ship_row;
    for (;;) {
        MON_CH = ship_col;
        vdelay(0xFF);
        if (key_pending() != 0)
            break;
        char_out(' ');
        MON_CH = ship_col;
        vdelay(0xFF);
        if (key_pending() != 0)
            break;
        char_out(ship_glyph);
    }
    win_restore();
    view_wipe();
    key_wait();
    cell_decode(ZP_PLR_X, ZP_PLR_Y);
}

enum spa_step cmd_scan(void)
{
    sector_scan();
    draw_all_actors();
    return STEP_LOOP;
}

/* Draws the reticle, a column of five dots with a dot two pixels to
 * each side of its middle, centered on (x, y) in color. */
static void reticle_box(uint8_t x, uint8_t y, uint8_t color)
{
    ZP_PX = x;
    ZP_PY = y - 2;
    color_set(color);
    plot();
    for (uint8_t i = 0; i < 4; i++) {
        ZP_PY++;
        plot();
    }
    ZP_PY -= 2;
    ZP_PX -= 2;
    plot();
    ZP_PX += 4;
    plot();
}

void reticle_plot(void)
{
    cur_ret_x = ret_x;
    cur_ret_y = ret_y;
    reticle_box(ret_x, ret_y, HCOLOR_WHITE);
}

void reticle_draw(void)
{
    if (cur_ret_x != ret_x || cur_ret_y != ret_y)
        reticle_box(cur_ret_x, cur_ret_y, HCOLOR_BLACK);
    reticle_plot();
}

void rng_to_pixel(void)
{
    rng_state[0] = rng_save[0];
    rng_state[1] = rng_save[1];
    ret_cnt = 200;
}

/* A random pixel offset and the carry that RNG_STEP_PIX leaves with
 * it. */
struct pixel_jitter {
    uint8_t offset;
    bool carry;
};

/* Returns a random offset from SPA's generator. The offset is the
 * generator's byte when that byte is even, with no carry, and
 * otherwise -33 to 31, with a carry when it's not negative. */
[[c6502::return_bool_in_carry]] static struct pixel_jitter rng_step_pix(void)
{
    uint8_t r = rng_step();
    if ((r & 1) == 0)
        return (struct pixel_jitter){ r, 0 };
    int8_t v = (int8_t)((r >> 2) - 0x20 - ((r & 2) == 0));
    return (struct pixel_jitter){ (uint8_t)v, v >= 0 };
}

/* Flashes the cursor and draws a frame of the starfield. Returns the
 * key typed, or 0 when there's none. */
static uint8_t idle_tick(void)
{
    cursor_flash();
    starfield_pan();
    if (key_pending() != 0)
        return key_wait();
    return 0;
}

/* Draws up to 50 frames of the starfield, waiting for a key. Returns
 * the key, or 0 when none came. */
static uint8_t idle_poll(void)
{
    for (uint8_t n = 50; n != 0; n--) {
        uint8_t key = idle_tick();
        if (key != 0)
            return key;
    }
    return 0;
}

/*
    A star moves away from the reticle by an eighth of its distance
    across and a sixteenth of its distance down, plus a pixel. A star
    that would leave the viewport is put back at a random offset from
    the reticle (rng_step_pix()), with a click of the speaker. The
    stars are blue. Each star's last place is erased unless speed is 1,
    so that the stars leave trails at the height of a jump. While speed
    is 3 or more, the speaker clicks after each star but star 0. When
    the fuel runs out, the reticle is centered.
*/
void starfield_pan(void)
{
    uint8_t x = ret_x + (uint8_t)pan_dx;
    if (x >= 0xF7) {
        x = 0xF7;
        pan_dx = 0;
    } else if (x < 0x09) {
        x = 0x09;
        pan_dx = 0;
    }
    ret_x = x;
    uint8_t y = ret_y + (uint8_t)pan_dy;
    if (y >= 0x78) {
        y = 0x78;
        pan_dy = 0;
    } else if (y < 0x09) {
        y = 0x09;
        pan_dy = 0;
    }
    ret_y = y;
    reticle_draw();
    key_poll();
    for (int8_t i = 41; i >= 0; i--) {
        uint8_t px = star_x[i];
        uint8_t py = star_y[i];
        ZP_PX = px;
        ZP_PY = py;
        uint8_t tx;
        uint8_t ty = 0;
        bool gone;
        if (px >= ret_x) {
            uint16_t sum = ((uint8_t)(px - ret_x) >> 3) + px + 1;
            gone = sum > 0xFF;
            tx = (uint8_t)sum;
        } else {
            uint8_t step = (uint8_t)(ret_x - px) >> 3;
            gone = px <= step;
            tx = px - step - 1;
        }
        if (!gone) {
            if ((int8_t)(py - ret_y) >= 0)
                ty = (uint8_t)((uint8_t)(py - ret_y) >> 4) + py + 1;
            else
                ty = py - ((uint8_t)(ret_y - py) >> 4) - 1;
            gone = (ty & 0x80) != 0;
        }
        if (gone) {
            if (sfx_on != 0)
                (void)SPKR;
            struct pixel_jitter j = rng_step_pix();
            tx = ret_x + j.offset + j.carry;
            j = rng_step_pix();
            ty = ret_y + (uint8_t)((j.offset >> 1) | (j.offset & 0x80)) + (j.offset & 1);
            if (sfx_on != 0 && speed <= 0x80 && ret_x == 0x80 && ret_y == 0x40)
                (void)SPKR;
        }
        if (speed != 1) {
            color_set(HCOLOR_BLACK);
            plot();
            color_set(HCOLOR_BLUE);
        }
        ZP_PX = star_x[i] = tx;
        ZP_PY = star_y[i] = ty;
        plot();
        if (i != 0 && sfx_on != 0 && speed >= 3)
            (void)SPKR;
    }
    enemy_ai();
    reticle_plot();
    (void)TXTCLR;
    if (speed != 0)
        vdelay(speed);
    if (player.fuel == 0)
        pan_reset();
}

void pan_reset(void)
{
    ret_cnt = 0x80;
    ret_x = 0x80;
    ret_y = 0x40;
    pan_dx = 0;
    pan_dy = 0;
}

/* The Pass command of the front view, which centers the reticle. */
static void scan_center(void)
{
    cursor_col1();
    msg_print("Center");
    clr_eol();
    pan_reset();
}

/* The front view's movement commands, which start the reticle moving
 * by (dx, dy) pixels a frame, for 2 fuel. */
static void pan(int8_t dx, int8_t dy)
{
    if (player.fuel == 0) {
        msg_nofuel();
        return;
    }
    fuel_burn(2);
    pan_dx = dx;
    pan_dy = dy;
}

/*
    Opens the front view and runs its loop. A stopped craft thrusts
    first, since the front view's speed follows from the velocity.
    Speed keys cost fuel by how far they change the speed. Returns when
    the View command closes the front view.
*/
enum spa_step front_view(void)
{
    if (in_dock != 0) {
        query_mark();
        msg_print("~View can't be changed~whilst in space dock.|\x0E");
        return STEP_PHYSICS;
    }
    if (rel_x == 0 && rel_y == 0) {
        if (player.fuel == 0) {
            msg_nofuel();
            msg_print("|\x0E");
            return STEP_PHYSICS;
        }
        add_thrust();
        sfx_play(SFX_THUD);
        fuel_burn(5);
    }
    uint8_t ax = rel_x < 0 ? -rel_x : rel_x;
    uint8_t ay = rel_y < 0 ? -rel_y : rel_y;
    speed = SCALE_TBL[(ax >= ay ? ax : ay) - 1];
    speed_at_view = speed;
    win_save();
    view_wipe();
    win_restore();
    ai_aggro = 2;
    dir_str_ptr = DIR_STR_SPEED;
    pan_reset();
    for (;;) {
        msg_print("|\x0E");
        uint8_t key;
        while ((key = idle_poll()) == 0) {
        }
        spend_turn();
        uint8_t n = key - '1';
        if (key >= '1' && n < 8) {
            msg_print("Speed ");
            print_digit(n + 1);
            if (player.fuel == 0) {
                msg_nofuel();
                continue;
            }
            uint8_t s = SCALE_TBL[n];
            uint8_t change = s >= speed ? s - speed : speed - s;
            speed = s;
            fuel_burn(change >> 2);
            continue;
        }
        /* An unknown key gets get_command()'s "Huh?" without its sound. */
        uint8_t sfx_save = sfx_on;
        sfx_on = 0;
        struct command c = get_command(key);
        sfx_on = sfx_save;
        if (c.none)
            continue;
        switch (c.cmd) {
        case CMD_NORTH:
            pan(0, -4);
            break;
        case CMD_SOUTH:
            pan(0, 4);
            break;
        case CMD_EAST:
            pan(4, 0);
            break;
        case CMD_WEST:
            pan(-4, 0);
            break;
        case CMD_PASS:
            scan_center();
            break;
        case CMD_ACCEL:
            sound_toggle();
            break;
        case CMD_FIRE:
            spa_cmd_fire();
            break;
        case CMD_HYPERJUMP:
            cmd_hyper();
            break;
        case CMD_INFORM:
            sector_scan();
            break;
        case CMD_NOISE:
            sfx_toggle();
            break;
        case CMD_READY:
            ready_cmd(idle_poll());
            view_wipe();
            break;
        case CMD_VIEW:
            if (cmd_view())
                return STEP_LOOP;
            break;
        case CMD_ZTATS:
            spa_cmd_ztats();
            break;
        default:
            beep_bad();
            break;
        }
    }
}
