/*
    tm.h -- the TM overlay, the time machine and the final battle: what
    its units share.

    TM is the overlay that the engine loads when the player boards the
    time machine. It tells how the craft carries the player to Mondain,
    and then runs the fight, which takes place on a grid of 21 x 11
    cells drawn in the map viewport. Mondain is shielded by the Gem of
    Immortality, whose hits are player.gem_hp, 1000 at the start.
    Striking Mondain takes hits from the gem. He dies for good when a
    blow takes the gem's hits below zero after the player has destroyed
    the gem with Get, or when the player destroys the gem while he's
    struck down. Winning shows the NIF screen and waits for
    Control-Reset.

    Terminology. A cell is one square of the grid, cell_state[row][col],
    whose byte says what's there (CELL_EMPTY and the rest below). The
    player's cell is ZP_PLR_X and ZP_PLR_Y (stuph.h), Mondain's is
    mondain_x and mondain_y, and the gem's is gem_x and gem_y. An actor
    is one of the ten figures that the renderer draws, such as the
    player or Mondain (ACTOR_BLANK and the rest below). Each actor has a
    position in pixels, a list of frames, and a frame it's on. A frame
    is a sprite, which is one of 24 images and the number of passes the
    image stays up. A pass of the renderer, anim_frame(), draws the
    current frame of every actor that's on and moves each actor whose
    time is up to its next frame. The renderer draws on page 1, which
    game_load() leaves as both the shown page and the draw page
    (page1_lock()). Only the victory draws on page 2.

    A step on the grid is -1, 0, or 1 in each direction. The original
    stores one as $81, $00, or $01, a sign bit and a magnitude.

    The original keeps its scratch bytes in zero page and in $B626-$B62D.
    Here those are locals, except Mondain's, the gem's, and the
    destination's cells, which are variables of tm_cells.c.
*/
#ifndef ULTIMA1_TM_H
#define ULTIMA1_TM_H

#include <stdbool.h>
#include <stdint.h>

#include "engine.h"

/* ---- The grid ------------------------------------------------------------ */

/* TODO: compiler bug. c6502 rejects a constant of an enum with a fixed
 * underlying type as an array's size ("array size must be an integer
 * constant"), so the sizes of arrays here and in tm_render.c are
 * constexpr objects (reproducer C:/w/tm/enumsize2.c). */
constexpr uint8_t GRID_COLS = 21;
constexpr uint8_t GRID_ROWS = 11;
constexpr uint8_t ACTOR_COUNT = 10;

/* What a cell holds. Walking into anything but an empty cell or the
 * time machine burns the player. */
enum : uint8_t {
    CELL_EMPTY = 0,
    CELL_WALL = 1,      /* the craft's hull, around the grid's edge */
    CELL_FIELD = 2,     /* a force field, drawn by ACTOR_FIELD */
    CELL_CRAFT = 3,     /* the time machine, which blocks without burning */
    CELL_GEM = 7,
    CELL_MONDAIN = 8,
    CELL_PLAYER = 9,
};

/* The grid, initially the walls and the force fields of the chamber. */
extern uint8_t cell_state[GRID_ROWS][GRID_COLS];

/* The cells of Mondain, of the gem, and of the destination that
 * cell_lookup(), cell_delta_x(), and cell_delta_y() look at (TGT_X,
 * TGT_Y, GEM_X, GEM_Y, DST_X, and DST_Y). */
extern uint8_t mondain_x, mondain_y;
extern uint8_t gem_x, gem_y;
extern uint8_t dst_x, dst_y;

/* ---- The actors ---------------------------------------------------------- */

enum : uint8_t {
    ACTOR_BLANK = 0,          /* a black cell, drawn to erase another actor */
    ACTOR_PLAYER = 1,
    ACTOR_MONDAIN = 2,        /* Mondain while the gem has 500 or more */
    ACTOR_GEM = 3,            /* the gem, before the player comes near */
    ACTOR_FIELD = 4,          /* a force field */
    ACTOR_CRAFT = 5,          /* the time machine */
    ACTOR_GEM_LIVE = 6,       /* the gem, once the player has come near */
    ACTOR_MONDAIN_HURT = 7,   /* Mondain once the gem has fallen below 500 */
    ACTOR_MONDAIN_DOWN = 8,   /* Mondain struck down */
    ACTOR_SPARK = 9,          /* the flash that SCENE_REDRAW shows at random */
    ALL_ACTORS = 0xFF,        /* place_shape()'s actor for every actor */
};

/* The actors that draw Mondain and the gem now (CRAFT_GFX+6 and +7). */
extern uint8_t mondain_actor;
extern uint8_t gem_actor;

/* ---- Mondain's state ---------------------------------------------------- */

/* The values of player.cur_mon while TM runs. */
enum : uint8_t {
    MONDAIN_IDLE = 0,       /* the fight hasn't started */
    MONDAIN_FIGHTING = 1,
    MONDAIN_FLEEING = 2,    /* the gem is below 500 */
    MONDAIN_DOWN = 0xFF,    /* the gem is at or below 0 */
};

/* Whether the player has destroyed the gem with Get (GEM_GONE). */
extern bool gem_gone;

/* ---- The screen ---------------------------------------------------------- */

/* The hi-res pages. */
extern uint8_t HGR1 [[c6502::address(0x2000)]][0x2000];
extern uint8_t HGR2 [[c6502::address(0x4000)]][0x2000];

/* Returns the address of scanline s on page 1.
 * TODO: compiler bug. c6502 rejects `static inline` with a syntax
 * error (reproducer C:/w/tm/inline.c), so this is an ordinary
 * function of tm_render.c. */
uint8_t *hgr1_row(uint8_t s);

/* ---- The arithmetic (tm_math.c) ------------------------------------------ */

/* TM's arithmetic routines, which nothing in TM calls. The one division
 * TM does, in tm_move(), is written with C's /. */
uint16_t mul8(uint8_t a, uint8_t b);
uint32_t mul16(uint16_t a, uint8_t b);
uint32_t mul16b(uint16_t a, uint16_t b);
/* Returns n / d, and stores n % d at *rem. A divisor of 0 gives a
 * quotient of $FFFF and a remainder of n. */
uint16_t div16(uint16_t n, uint16_t d, uint16_t *rem);
/* Returns the binary value of a BCD byte (bcd_dbl) or of a BCD word
 * (bin2bcd16), each nibble taken as a digit even when it's above 9. */
uint8_t bcd_dbl(uint8_t bcd);
uint16_t bin2bcd16(uint16_t bcd);
/* Returns value % 100 (bcd_from8) or value % 10000 (bcd_from16) in
 * BCD. */
uint8_t bcd_from8(uint8_t value);
uint16_t bcd_from16(uint16_t value);

/* ---- The command loop (tm_main.c) ---------------------------------------- */

/* Charges a turn of passing: a hundredth of a food and a tenth of a
 * move. */
void tm_pass(void);
/* Animates the scene for up to 35 times 15 passes and returns the key
 * the player typed, or 0 for none. */
uint8_t idle_poll(void);
/* Frames the text in a popup (popup_text) or prints it in the
 * viewport (popup_text_nf), inside a window shrunk by one. */
void popup_text(const char *text);
void popup_text_nf(const char *text);

/* ---- Attacking and winning (tm_attack.c) ---------------------------------- */

/* The Attack command. */
void tm_attack(void);
/* Takes dmg_amt's low byte from the gem and changes Mondain's state
 * when the gem crosses 500 or 0. The gem's falling below zero after
 * the player has destroyed it with Get wins the game. */
void hit_resolve(void);
/* Shows that the player won and waits for Control-Reset. */
[[noreturn]] void tm_victory(void);

/* What pick_dir() found in the direction the player chose. */
enum : uint8_t {
    AIM_NONE,       /* no key came, which the commands take as a pass */
    AIM_MISS,       /* Mondain isn't in that direction */
    AIM_MONDAIN,    /* Mondain is in line with the player that way */
};
/* Waits for an arrow key, prints its direction, stores its index (0
 * north, 1 east, 2 south, 3 west) at *dir, and returns what's in that
 * direction. Returns AIM_NONE, with *dir unchanged, when no key comes
 * in idle_poll()'s time, and waits again after any key that isn't an
 * arrow. */
uint8_t pick_dir(uint8_t *dir);

/* ---- Spells, Get, and Inform (tm_spells.c) --------------------------------- */

void tm_cast(void);
void tm_get(void);
void tm_inform(void);

/* ---- Moving and Mondain (tm_mondain.c) ---------------------------------- */

/* Moves the player one step, dx and dy each -1, 0, or 1. */
void tm_move(int8_t dx, int8_t dy);
/* XORs the viewport, which inverts it, then waits for the next frame. */
void screen_flash(void);
/* The scene's turn, before each of the player's: Mondain's move, or
 * the gem's recovery while he's down, or a hint before the fight
 * starts. */
void scene_tick(void);
/* Returns 1 for a byte with bit 7 clear and nonzero, -1 for one with
 * bit 7 set, and 0 for 0. */
int8_t negate_sign(uint8_t value);

/* ---- Cells (tm_cells.c) -------------------------------------------------- */

/* Flashes ACTOR_SPARK on a random empty cell, once the fight has
 * started. */
void scene_redraw(void);
/* Draws the player at the player's cell and marks it (cell_place), or
 * erases it there (cell_clear). */
void cell_place(void);
void cell_clear(void);
/* draw_mondain() and erase_mondain() draw and erase Mondain at his
 * cell, and draw_gem() and draw_obj3() draw and erase the gem at its
 * cell. Each marks the cell in cell_state. */
void draw_mondain(void);
void erase_mondain(void);
void draw_gem(void);
void draw_obj3(void);
/* Erases the cell at col, row by drawing ACTOR_BLANK over it. */
void project_cell(uint8_t col, uint8_t row);
/* Puts actor at the pixel position of the cell at col, row. */
void project_xy(uint8_t actor, uint8_t col, uint8_t row);
/* Returns the distance from the player to Mondain, as coord_sub()
 * measures it. */
uint8_t cell_distance(void);
/* Each sets the destination to Mondain's cell moved by a step of d
 * along one axis and returns what the destination's cell holds. */
uint8_t cell_delta_x(int8_t d);
uint8_t cell_delta_y(int8_t d);
/* Returns what the destination's cell holds. */
uint8_t cell_lookup(void);
/* Clears the viewport and draws every force field of the grid. */
void craft_redraw(void);
/* Returns the distance between two cells, the whole part of
 * sqrt(dx * dx + dy * dy), or 255 when the sum of the squares
 * passes 65535. */
uint8_t coord_sub(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);

/* ---- The renderer (tm_render.c) ------------------------------------------ */

/* Whether each actor is on (CRAFT_GFX's flags at $A889). */
extern bool actor_on[ACTOR_COUNT];

/* Turns actor on or off, or every actor for ALL_ACTORS. An actor that's
 * on is drawn by every pass, and turning it off leaves its picture on
 * the screen. */
void place_shape(uint8_t actor, bool on);
/* Puts actor at pixel column x and scanline y. */
void plot_vertex(uint8_t actor, uint16_t x, uint8_t y);
/* Turns actor on, shows it from frame frame (0xFF keeps its frame)
 * through count frame changes (0 counts all its frames, 0xFF those
 * from its frame to its last), running passes all the while, and
 * turns it off. */
void plot_vertex2(uint8_t actor, uint8_t frame, uint8_t count);
/* Runs one pass of the renderer. */
void anim_frame(void);

#endif
