/*
    spa.h -- what the units of SPA, the space overlay, share.

    SPA is loaded at $8956 when the player lifts off in a space craft.
    It flies the craft through a 7 x 7 grid of sectors, each a screen
    of the nav view holding a sun, planets, a base, berthed craft, and
    enemies, which the front view shows as targets to shoot. The units
    are spa_main.c (the entry, the main loop, moving and docking),
    spa_flight.c (the flight commands, the sector scan, and the front
    view with its starfield), spa_combat.c (firing, the hyperjump, the
    enemy's turn, and leaving the front view), and spa_draw.c (the
    sector grid, the random numbers, the actors, the shape blitter,
    and the stats panel).

    Terminology. The nav view is the overhead map of the current
    sector, on which the craft and the actors are drawn with the shape
    blitter in XOR. Its coordinates are pixel columns $0E-$F4 and rows
    $00-$7F of plot()'s viewport, and the craft wraps around at the
    edges. The front view is the view ahead of the craft, a starfield
    streaming out of the reticle with the enemy drawn as a target. An
    actor is one of the ten things the nav view tracks, in the slots
    below. A sector is a cell of the 7 x 7 grid, columns and rows 2-8
    of ENEMY_GRID_LO and ENEMY_GRID_HI, and the craft is in the sector
    at column ZP_PLR_X and row ZP_PLR_Y (stuph.h), which SPA uses for
    that in place of a map position.

    In space the player block's fuel and shield are the craft's, and
    player.ready_transport is the craft flown, 6 (shuttle), 7
    (phantom), or 8 (star cruiser).

    The original keeps the craft's position in ZP_VX and ZP_VY, despite
    their names, and the velocity in REL_X and REL_Y. Here they're
    ship_x, ship_y, rel_x, and rel_y.
*/
#ifndef ULTIMA1_SPA_H
#define ULTIMA1_SPA_H

#include <stdbool.h>
#include <stdint.h>

#include "engine.h"

/* ---- Memory outside the overlay's file ------------------------------- */

/* Hi-res page 2, which SPA never shows. cmd_hyper() keeps the stars
 * there while it plays the jump. */
extern uint8_t HGR2 [[c6502::address(0x4000)]][84];

/* The sector grid. Each sector is a pair of bytes, one in each array,
 * indexed [row][column] for rows and columns 2-8, and each byte holds
 * four 2-bit counts, lowest bits first, which cell_decode() unpacks
 * into cell[]. The low byte counts the sun, the planets, the base, and
 * berthed shuttles. The high byte counts berthed phantoms, berthed star
 * cruisers, a count that nothing reads, and enemies. The entry clears
 * both arrays. They lie just past the overlay's file. */
extern uint8_t ENEMY_GRID_LO [[c6502::address(0xB020)]][11][11];
extern uint8_t ENEMY_GRID_HI [[c6502::address(0xB099)]][11][11];
/* The shape blitter's buffer: the shape last drawn in seven copies,
 * each shifted one pixel further right than the one before, each
 * SHAPE_HGT bytes long. */
extern uint8_t SHAPE_BUF [[c6502::address(0xB112)]][7 * 80];

/* ---- The original's zero page that SPA keeps across calls --------------- */

/*
    The original keeps these in zero page, as ZP_RNG ($4E), ZP_VX and
    ZP_VY ($6E), and ZP_RET_X, ZP_RET_Y, and ZP_RET_CNT ($BA). No other
    program reads them, so they're ordinary variables, defined in
    spa_main.c. Reserving $4E or $6E would also leave the runtime no
    room for its 32-byte HARGS block below $80, which the link
    requires.
*/
/* The state of SPA's own random number generator (rng_step()), which
 * the entry seeds from the saved space position and place_actors()
 * from the sector, so that a sector's layout is the same on each visit. */
extern uint8_t rng_state[2];
/* The craft's column and row on the nav view. */
extern uint8_t ship_x;
extern uint8_t ship_y;
/* The reticle's column and row in the front view, the point the stars
 * stream out of. */
extern uint8_t ret_x;
extern uint8_t ret_y;
/* The frames left in a stage of cmd_hyper(). pan_reset() sets it to
 * $80 as well (see cmd_hyper()). */
extern uint8_t ret_cnt;

/* ---- Constants --------------------------------------------------------- */

/* What a command handler of the nav view goes on to: back to the top
 * of the main loop, a step of the physics (which does nothing while
 * docked), or a step of the physics that moves the craft even while
 * docked. The original jumps to SPA_LOOP, PHYSICS, or PHYSICS_MOVE. */
enum spa_step : uint8_t {
    STEP_LOOP,
    STEP_PHYSICS,
    STEP_MOVE,
};

/* The actor slots. Slot 0 is the sun, 1-3 the planets, 4 the base, 5-8
 * the berths below, left of, above, and right of the base, and 9 the
 * craft itself, copied there so that actor_dist() can measure from it. */
enum : uint8_t {
    ACTOR_SUN = 0,
    ACTOR_BASE = 4,
    ACTOR_BERTH = 5,
    ACTOR_SHIP = 9,
};
/* TODO: compiler bug. c6502 rejects a constant of a fixed-type enum as
 * an array size ("array size must be an integer constant"), although
 * C23 6.6 makes it an integer constant expression, so the number of
 * slots is a constexpr of its own. */
constexpr uint8_t ACTOR_COUNT = 10;

/* The shapes of the nav view. Shapes 1-8 are the enemy, from far to
 * near, and 12-35 are the craft, as CRAFT_TYPE describes. */
enum : uint8_t {
    SHAPE_PLANET = 0x09,
    SHAPE_BASE = 0x0A,
    SHAPE_SUN = 0x0B,
};

/* The indexes of cell[], the counts of a sector. */
enum : uint8_t {
    CELL_NW = 0,     /* the sun, 0 or 1 */
    CELL_NE = 1,     /* the planets, 0-3 */
    CELL_SW = 2,     /* the base, 0 or 1 */
    CELL_CRAFT = 3,  /* 3-5: berthed craft of each kind; nothing reads 6 */
    CELL_ENEMY = 7,  /* the enemies, 0-3 */
};

/* How blit_shape_at() puts a shape on the screen: ORed in, cleared
 * out, or XORed in while noting which of its dots were already lit. */
enum : uint8_t {
    BLIT_DRAW = 0x00,
    BLIT_ERASE = 0x80,
    BLIT_XOR = 0x40,
};

/* The colors of color_set() (stuph.h) that SPA uses. */
enum : uint8_t {
    HCOLOR_BLACK = 4,
    HCOLOR_ORANGE = 5,
    HCOLOR_BLUE = 6,
    HCOLOR_WHITE = 7,
};

/* ---- State shared by the units ------------------------------------------ */

/* spa_main.c */

/* The heading, 0-3 for up, right, down, and left. The turn commands
 * set head_new, and the next physics step copies it to head_cur. */
extern uint8_t head_new;
extern uint8_t head_cur;
/* Nonzero while the craft is docked at the base. */
extern uint8_t in_dock;
/* Each actor's shape (0 for an empty slot), heading, column, and row.
 * An empty slot's column is $FF. */
extern uint8_t actor_shape[ACTOR_COUNT];
extern uint8_t actor_head[ACTOR_COUNT];
extern uint8_t actor_x[ACTOR_COUNT];
extern uint8_t actor_y[ACTOR_COUNT];
/* The counts of the sector cell_decode() last decoded, by CELL_xx. */
extern uint8_t cell[8];
/* The craft's velocity in pixels a step, each -8 to 8. */
extern int8_t rel_x;
extern int8_t rel_y;
/* While negative, blit_shape_at() waits for the vertical blank before
 * drawing, so that what it erases doesn't flicker. */
extern int8_t draw_flag;
/* 4 while the craft's flame shows, else 0, added to its shape. */
extern uint8_t rot_step;
/* The physics steps the flame has left to show. */
extern uint8_t rot_timer;
/* The flight commands' names, which get_command() echoes in the nav
 * view. */
extern const uint8_t DIR_STR_FLIGHT[37];

/* spa_flight.c */

/* The vdelay() units each frame of the starfield waits, from $80 at
 * speed 1 down to $10 at speed 8, and 1 at the height of a jump. */
extern uint8_t speed;
/* speed as the front view opened, which cmd_view() scales the velocity
 * by. The original keeps it in a ninth byte of SCALE_TBL. */
extern uint8_t speed_at_view;
/* The enemy's approach, which grows by 2 each frame of the front view.
 * Bits 5-7 pick its shape, 1-8, and the chance that it fires grows
 * with it. */
extern uint8_t ai_aggro;
/* The enemy's column and row in the front view. */
extern uint8_t ai_ret_x;
extern uint8_t ai_ret_y;
/* How far the reticle moves each frame, set by the pan commands. */
extern int8_t pan_dx;
extern int8_t pan_dy;
/* The state of SPA's random number generator when a jump reached light
 * speed, which rng_to_pixel() puts back. */
extern uint8_t rng_save[2];
/* The stars of the front view, columns and rows. */
extern uint8_t star_x[42];
extern uint8_t star_y[42];
/* The velocity each thrust adds, by heading. */
extern const int8_t THRUST_DX[4];
extern const int8_t THRUST_DY[4];

/* spa_combat.c */

/* True while a jump plays. The enemy doesn't fire then, and one that
 * runs off the viewport starts again far off, undrawn. */
extern bool ai_fixed;

/* spa_draw.c */

/* The first craft shape of each kind of craft, shuttle, phantom, and
 * star cruiser. A craft's shape is its kind's first shape, plus its
 * heading, plus rot_step. */
extern const uint8_t CRAFT_TYPE[3];
/* Each shape's offset from its center to its top left corner, which
 * is also half the size of the enemy's target. */
extern const uint8_t SHAPE_XOFF[36];
extern const uint8_t SHAPE_YOFF[36];

/* ---- Routines shared by the units ---------------------------------------- */

/* spa_main.c */

/* Bounces the craft off what it hit, with "Crunch!", and takes a
 * quarter of the shield plus 5 off it. Respawns when the shield is
 * drained. */
void collide(void);

/* spa_flight.c */

/* The flight commands of the nav view: Thrust, Retro, Clockwise, and
 * Counter-Clockwise. */
enum spa_step cmd_thrust(void);
enum spa_step cmd_retro(void);
enum spa_step cmd_clockwise(void);
enum spa_step cmd_counter(void);
/* Rejects HyperJump in the nav view. */
enum spa_step cmd_hyper_blocked(void);
/* Shows the sector scan, then redraws the nav view's actors. */
enum spa_step cmd_scan(void);
/* Shows the 7 x 7 grid of sectors in a popup, with the craft's sector
 * blinking, and waits for a key. */
void sector_scan(void);
/* Opens the front view and runs it until the View command closes it. */
enum spa_step front_view(void);
/* Limits v to -8 through 8. */
int8_t clamp_vel(int8_t v);
/* Draws the reticle at (ret_x, ret_y), erasing it from where it
 * was drawn last if it has moved (reticle_draw), or without erasing
 * (reticle_plot). */
void reticle_draw(void);
void reticle_plot(void);
/* Puts back the random number generator's state from rng_save and sets
 * ret_cnt to 200. */
void rng_to_pixel(void);
/* Moves the reticle, then streams each star out from it by a step and
 * redraws it, gives the enemy its turn, and waits speed units. */
void starfield_pan(void);
/* Centers the reticle and stops it. */
void pan_reset(void);

/* spa_combat.c */

/* The front view's commands: Fire, HyperJump, View (which returns true
 * when it closes the front view), and Ztats. */
void cmd_fire(void);
void cmd_hyper(void);
bool cmd_view(void);
void cmd_ztats(void);
/* Prints "Not enough fuel!". */
void msg_nofuel(void);
/* Marks an unknown key with a '?' and empties the queues. */
void beep_bad(void);
/* Clears the viewport and draws its inner border. */
void view_wipe(void);
/* Gives the enemy its turn in the front view: it moves away from the
 * reticle, and may fire. */
void enemy_ai(void);

/* spa_draw.c */

/* A position on the nav view. */
struct spa_pos {
    uint8_t x;
    uint8_t y;
};
/* Decodes the counts of the sector at column cx and row cy into
 * cell[]. */
void cell_decode(uint8_t cx, uint8_t cy);
/* Returns a random number from 0 to limit - 1 from SPA's generator.
 * limit must not be 0. */
uint8_t rnd_range(uint8_t limit);
/* Returns a random number from 0 to 9. */
uint8_t rnd_sector(void);
/* Advances SPA's generator and returns its next byte. */
uint8_t rng_step(void);
/* Returns the distance in pixels between actors a and b, rounded down,
 * or 255 when either slot is empty or when the distance is 256 or
 * more. */
uint8_t actor_dist(uint8_t a, uint8_t b);
/* Draws every actor and the craft on the nav view. */
void draw_all_actors(void);
/* XORs the craft onto the nav view and returns nonzero when it touched
 * lit dots. A second call erases it. */
uint8_t draw_ship_nav(void);
/* Draws shape shape centered on (x, y) of plot()'s viewport in the
 * way mode says (BLIT_xx). Returns the dots it found lit, in BLIT_XOR
 * mode, and 0 otherwise. */
uint8_t blit_shape_at(uint8_t shape, uint8_t x, uint8_t y, uint8_t mode);
/* Puts the actors of the craft's sector in their places and the craft
 * at a random place clear of them. */
void place_actors(void);
/* Burns units of fuel, emptying the tank at worst, and redraws the
 * stats panel. Emptying the tank puts out the flame. */
void fuel_burn(uint8_t units);
/* Draws the shield, fuel, experience, and coin in the stats panel. */
void win_stats_draw(void);
/* Charges a turn of 5 hundredths of a move and no food. */
void spend_turn(void);

#endif
