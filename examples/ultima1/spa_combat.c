/*
    spa_combat.c -- SPA's front-view commands (firing and the kill
    count, the hyperjump, leaving the front view, and Ztats), the
    viewport wipe, and the enemy's turn.

    Translates from SPA: CMD_FIRE, EXPLODE, RETICLE_RESET,
    RETICLE_STROKE, DRAW_CROSSHAIR, MSG_NOFUEL, BEEP_BAD, CMD_HYPER,
    HYPER_SPEED, CMD_VIEW, VIEW_BLOCKED, CMD_ZTATS, VIEW_WIPE, ENEMY_AI,
    ALIEN_FIRES, DRAW_SHOT, ENEMY_PROJECT, AI_FIXED, MUL8_FIXED, and
    DIV16.

    The enemy is drawn in the front view at (ai_ret_x, ai_ret_y),
    larger as ai_aggro grows, and it moves away from the reticle each
    frame. A shot hits when the reticle is inside the enemy's shape.
    Each kill takes an enemy out of the sector and counts in
    player.vessels, which CAS checks for the 20 kills of a Space Ace
    before the rescued princess tells of the time machine.

    Departures from the original:

    - MUL8_FIXED and DIV16 multiply and divide by shifting and adding.
      Here cmd_view() multiplies and divides with * and /. DIV16's
      divisor is 16 bits, of which the high byte, SPEED_SUB, is always
      0.
    - CMD_VIEW leaves the front view by dropping the front view's
      return address from the stack (PLA; PLA) and jumping to the main
      loop. Here cmd_view() returns true, and front_view() returns.
    - ENEMY_AI adds the carry that RND leaves to the enemy's new
      column and row. In C, rnd() returns no carry, so none is added.
      The carry is the one out of RND's last addition, so leaving it
      out moves the enemy's new place by a pixel at most.
    - CMD_HYPER copies 43 bytes of each star array to page 2 and back,
      one more than each holds. The 43rd of STAR_X is STAR_Y's first,
      and the 43rd of STAR_Y is the first byte of CELL_DECODE, each
      written back unchanged. Here 42 of each are copied.
    - HYPER_SPEED is a local.
*/
#include "spa.h"

bool ai_fixed = false;

void msg_nofuel(void)
{
    msg_print("~Not enough fuel!");
}

void beep_bad(void)
{
    cursor_to_text();
    font_draw('?');
    kbd_clear();
}

/* Draws the line from the bottom edge of the viewport at column x to
 * the reticle, in the color set last. */
static void draw_crosshair(uint8_t x)
{
    ZP_PX = x;
    ZP_PY = 0x7F;
    line_to(ret_x, ret_y);
}

/* Draws the two lines of a shot from the bottom corners to the reticle
 * in color, and redraws the reticle. */
static void reticle_stroke(uint8_t color)
{
    color_set(color);
    draw_crosshair(0x20);
    draw_crosshair(0xE0);
    reticle_plot();
}

/* Erases the lines of the player's shot. */
static void reticle_reset(void)
{
    reticle_stroke(HCOLOR_BLACK);
}

/* Draws the enemy in the way mode says (BLIT_xx), in the shape its
 * approach picks. */
static void enemy_project(uint8_t mode)
{
    blit_shape_at((ai_aggro >> 5) + 1, ai_ret_x, ai_ret_y, mode);
}

/* Puts a new enemy far off, at the start of its approach. */
static void enemy_reset(void)
{
    ai_aggro = 2;
    ai_ret_x = 0x90;
    ai_ret_y = 0x90;
}

/* Draws a line from (x, y) to the enemy in color. */
static void draw_shot(uint8_t color, uint8_t x, uint8_t y)
{
    ZP_PX = x;
    ZP_PY = y;
    color_set(color);
    line_to(ai_ret_x, ai_ret_y);
}

/*
    Flashes the enemy 8 times, takes it out of the sector, and awards
    100 experience, up to 9999, and a kill, up to 255. The twentieth
    kill earns the rank of Space Ace in a popup, and each kill after it
    says so again.
*/
static void explode(void)
{
    do {
        enemy_project(BLIT_DRAW);
        frame_sync();
        enemy_project(BLIT_ERASE);
        frame_sync();
    } while (++draw_flag < 0);
    enemy_reset();
    msg_print("~Hit!!!");
    cell_decode(ZP_PLR_X, ZP_PLR_Y);
    if (cell[CELL_ENEMY] == 0) {
        reticle_reset();
        return;
    }
    cell[CELL_ENEMY]--;
    ENEMY_GRID_HI[ZP_PLR_Y][ZP_PLR_X] -= 0x40;
    player.exp += 100;
    if (player.exp >= 10000)
        player.exp = 9999;
    if (player.vessels != 0xFF)
        player.vessels++;
    if (player.vessels > 20) {
        msg_print("~Thou art still a Space Ace!");
    } else if (player.vessels == 20) {
        popup_frame();
        MON_CV = 7;
        MON_CH = 6;
        msg_print("Thou hast achieved~~");
        MON_CH = 9;
        msg_print("the rank of~~");
        MON_CH = 10;
        msg_print("Space Ace!");
        pause_abortable();
        win_restore();
        view_wipe();
    }
    reticle_reset();
}

/* Fires, for 10 fuel. Stops the reticle, draws the shot, and blows up
 * the enemy when the reticle is inside its shape. */
void spa_cmd_fire(void)
{
    if (player.fuel < 10) {
        msg_nofuel();
        return;
    }
    fuel_burn(10);
    pan_dx = 0;
    pan_dy = 0;
    reticle_stroke(HCOLOR_ORANGE);
    sfx_play(SFX_FADE);
    if (cell[CELL_ENEMY] == 0) {
        reticle_reset();
        return;
    }
    uint8_t s = (ai_aggro >> 5) + 1;
    if ((uint8_t)(ai_ret_x - SHAPE_XOFF[s]) >= ret_x
        || (uint8_t)(ai_ret_x + SHAPE_XOFF[s]) < ret_x
        || (uint8_t)(ai_ret_y - SHAPE_YOFF[s]) >= ret_y
        || (uint8_t)(ai_ret_y + SHAPE_YOFF[s]) < ret_y) {
        reticle_reset();
        return;
    }
    sfx_play(SFX_RUMBLE);
    draw_flag = -8;
    explode();
}

/*
    HyperJump, for 100 fuel. The stars speed up to light speed, stream
    for two stages of 200 frames each, and slow back to the speed the
    jump started at. The second stage replays the first from the same
    stars and the same random numbers. The craft arrives in the next
    sector in the direction it's moving, wrapping around the grid, and
    the actors of that sector are placed.

    The original's bug is kept: with exactly 100 fuel, the tank is
    empty for the two stages, so each frame's starfield_pan() calls
    pan_reset(), which sets ret_cnt back to $80, and the stage never
    ends.
*/
void cmd_hyper(void)
{
    if (player.fuel < 100) {
        msg_nofuel();
        return;
    }
    uint8_t col = MON_CH;
    msg_print("...");
    uint8_t hyper_speed = speed;
    ai_fixed = true;
    pan_dx = 0;
    pan_dy = 0;
    do {
        starfield_pan();
    } while (--speed != 1);
    msg_print(" light speed!");
    fuel_burn(100);
    MON_CH = col;
    rng_save[0] = rng_state[0];
    rng_save[1] = rng_state[1];
    for (uint8_t i = 0; i < 42; i++) {
        HGR2[i] = star_x[i];
        HGR2[42 + i] = star_y[i];
    }
    rng_to_pixel();
    do {
        starfield_pan();
    } while (--ret_cnt != 0);
    for (uint8_t i = 0; i < 42; i++) {
        star_x[i] = HGR2[i];
        star_y[i] = HGR2[42 + i];
    }
    rng_to_pixel();
    speed++;
    do {
        starfield_pan();
    } while (--ret_cnt != 0);
    do {
        starfield_pan();
    } while (++speed != hyper_speed);
    msg_print(" complete.");
    clr_eol();
    ai_fixed = false;
    uint8_t x = ZP_PLR_X;
    uint8_t y = ZP_PLR_Y;
    if (rel_x > 0)
        x = x >= 8 ? 2 : x + 1;
    else if (rel_x < 0)
        x = x <= 2 ? 8 : x - 1;
    if (rel_y > 0)
        y = y >= 8 ? 2 : y + 1;
    else if (rel_y < 0)
        y = y <= 2 ? 8 : y - 1;
    ZP_PLR_X = x;
    ZP_PLR_Y = y;
    cell_decode(x, y);
    place_actors();
}

/* Refuses to leave the front view while enemies are left. */
static void view_blocked(void)
{
    beep_bad();
    msg_print("~Thou must eliminate all~enemy craft first.");
}

/*
    Closes the front view, unless enemies are left in the sector, and
    returns true when it did. Redraws the nav view, and scales the
    velocity by the speed the front view opened at over the speed it
    closes at, so that speeding up in the front view speeds up the
    craft. Each part of the velocity keeps only the low byte of the
    scaled size, and an odd column velocity is rounded away from 0, to
    the even velocities that thrust gives.
*/
bool cmd_view(void)
{
    if (cell[CELL_ENEMY] != 0) {
        view_blocked();
        return false;
    }
    view_wipe();
    draw_all_actors();
    dir_str_ptr = DIR_STR_FLIGHT;
    uint8_t ax = rel_x < 0 ? -rel_x : rel_x;
    uint8_t ay = rel_y < 0 ? -rel_y : rel_y;
    uint16_t vx = (uint16_t)(ax * speed_at_view) / speed;
    uint16_t vy = (uint16_t)(ay * speed_at_view) / speed;
    if (rel_x < 0)
        vx = -vx;
    if (rel_y < 0)
        vy = -vy;
    int8_t x = clamp_vel((int8_t)vx);
    if (x >= 0)
        x++;
    rel_x = (int8_t)(x & ~1);
    rel_y = clamp_vel((int8_t)vy);
    rot_timer = 0;
    return true;
}

void spa_cmd_ztats(void)
{
    inventory();
    view_wipe();
}

/* Draws the wipe's glyph at column col of the cursor's row. */
static void wipe_glyph(uint8_t col)
{
    MON_CH = col;
    font_draw(0x1F);
}

void view_wipe(void)
{
    win_save();
    win_view();
    for (int8_t col = 37; col >= 0; col--)
        wipe_glyph((uint8_t)col);
    while (MON_CV + 1 < MON_WNDBTM) {
        MON_CV++;
        wipe_glyph(0);
        wipe_glyph(37);
    }
    for (uint8_t col = 36; col != 0; col--)
        wipe_glyph(col);
    win_shrink();
    clr_window();
    win_restore();
}

/*
    The enemy fires. One shot in four hits, which costs 321 shield and
    respawns the player when the shield is drained. A miss is drawn
    from a random point on the viewport's edge.
*/
static void alien_fires(void)
{
    msg_print("Alien fires!|\x0E");
    if (rnd() < 0x40) {
        draw_shot(HCOLOR_ORANGE, 0x80, 0x7F);
        sfx_play(SFX_FADE);
        sfx_play(SFX_RUMBLE);
        msg_print("You've been hit!");
        draw_shot(HCOLOR_BLACK, 0x80, 0x7F);
        enemy_project(BLIT_DRAW);
        bool drained = player.shield < 0x141;
        player.shield = drained ? 0 : player.shield - 0x141;
        win_stats_draw();
        if (drained) {
            msg_print("~Thy shield is drained!");
            respawn();
        }
        msg_print("|\x0E");
        return;
    }
    uint8_t x;
    uint8_t y;
    uint8_t r = rnd();
    if (r & 1) {
        y = 0;
        x = rnd_range(0xFB) + 2;
    } else {
        y = r & 0x7F;
        x = (rnd() & 1) ? 2 : 0xFD;
    }
    draw_shot(HCOLOR_ORANGE, x, y);
    sfx_play(SFX_FADE);
    draw_shot(HCOLOR_BLACK, x, y);
}

/*
    The enemy's turn. With no enemy in the sector, the next one starts
    far off. Otherwise the enemy moves a pixel away from the reticle on
    each axis. When it runs off the viewport, or its approach wraps
    around, a new enemy appears at random, or, during a jump, starts
    far off undrawn. Unless a jump is playing, the enemy then fires
    with a chance that grows with its approach.
*/
void enemy_ai(void)
{
    if (cell[CELL_ENEMY] == 0) {
        enemy_reset();
        return;
    }
    enemy_project(BLIT_ERASE);
    ai_aggro += 2;
    bool lost = ai_aggro == 0;
    if (!lost) {
        if (ai_ret_x >= ret_x)
            lost = ++ai_ret_x == 0;
        else
            lost = ai_ret_x-- == 0;
    }
    if (!lost) {
        if (ai_ret_y >= ret_y)
            ai_ret_y++;
        else
            ai_ret_y--;
        lost = (ai_ret_y & 0x80) != 0;
    }
    if (lost) {
        if (ai_fixed) {
            enemy_reset();
            return;
        }
        ai_ret_x = (rnd() & 0x7F) + 0x40;
        ai_ret_y = (rnd() & 0x3F) + 0x20;
        ai_aggro = 2;
    }
    enemy_project(BLIT_DRAW);
    if (!ai_fixed && rnd() < ai_aggro && rnd() < 4)
        alien_fires();
}
