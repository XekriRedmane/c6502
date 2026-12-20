/*
    dng.h -- the dungeon overlay DNG: what its units share.

    DNG is the first-person dungeon, ten levels under every dungeon
    entrance of the world map. Each level is an 11 x 11 grid of cells,
    DNG_MAP, which dng_gen() rebuilds from the dungeon's place, its
    outdoor position, the continent, and the level whenever the player
    arrives on a level, so no dungeon is stored. The view is a wireframe
    drawn from a table of perspective coordinates, DNG_GEOM, and the
    monsters are vector shapes scaled down with distance.

    A cell is one byte. The low four bits are the feature (FEAT_xxx),
    and the high four bits are the slot (1-5) of the monster standing on
    the cell, or 0. A level has five kinds of monster, one per slot,
    and at most one monster of each kind is on the map, so the slot
    also names the monster. Its name is STR_MONSTERS entry slot +
    mon_base. Walls, secret doors, every feature from $A up, and
    monsters block walking.

    The player's cell is (dng_x, dng_y), a column and a row 0-10, and
    the facing vector (dng_dx, dng_dy) is one of (0, 1) south, (0, -1)
    north, (1, 0) east, and (-1, 0) west. Every coordinate the overlay
    reads a cell at stays within 0-10, because the border of every
    level is wall and nothing walks or looks past a wall.
*/
#ifndef ULTIMA1_DNG_H
#define ULTIMA1_DNG_H

#include <stdbool.h>
#include <stdint.h>

#include "engine.h"

/* ---- Cells -------------------------------------------------------------- */

/* The features, the low four bits of a cell. */
enum : uint8_t {
    FEAT_OPEN = 0x00,
    FEAT_WALL = 0x01,
    FEAT_TRAPDOOR = 0x02,   /* hidden, until Inform reveals it */
    FEAT_SECRET = 0x03,     /* a secret door, drawn as wall until Inform finds it */
    FEAT_DOOR = 0x04,
    FEAT_CHEST = 0x05,
    FEAT_COFFIN = 0x06,
    FEAT_LADDER_DN = 0x07,
    FEAT_LADDER_UP = 0x08,
    FEAT_HOLE = 0x09,       /* a revealed trapdoor, which K-limb goes down */
    FEAT_FIELD = 0x0C,      /* a force field */
};

/* The current level, DNG_MAP[row][column]. It sits just past the end
 * of the overlay's file, where the original keeps it, so that it adds
 * nothing to the file. */
extern uint8_t DNG_MAP [[c6502::address(0xB099)]][11][11];

/* The STR_MONSTERS indexes of the kinds that the overlay treats
 * specially. A thief steals weapons, a gelatinous cube dissolves
 * armour, a gremlin halves the food, and a mind whipper attacks the
 * intelligence. A mimic is drawn and named as a chest, and an
 * invisible seeker is neither named nor drawn. */
enum : uint8_t {
    MON_THIEF = 23,
    MON_CUBE = 30,
    MON_MIMIC = 32,
    MON_GREMLIN = 37,
    MON_SEEKER = 41,
    MON_WHIPPER = 42,
};

/* ---- State (dng_main.c) --------------------------------------------------- */

/* The player's cell and facing (see above), and the level, 1-10. */
extern uint8_t dng_x;
extern uint8_t dng_y;
extern int8_t dng_dx;
extern int8_t dng_dy;
extern uint8_t dng_level;

/* The STR_MONSTERS index of slot 0 on this level, so that slot s is
 * monster s + mon_base. level_init() sets it. */
extern uint8_t mon_base;
/* By slot 1-5, whether the kind is off the map (1) or on it (0), its
 * cell, and its hit points. Entry 0 is unused. */
extern uint8_t mon_free[6];
extern uint8_t mon_x[6];
extern uint8_t mon_y[6];
extern uint16_t mon_hp[6];

/* The experience won from kills since entering the dungeon. Climbing
 * out of level 1 pays twice this experience as hit points. */
extern uint16_t winnings;

/* Returns the cell one step ahead of the player. */
uint8_t *cell_ahead(void);
/* Tidies the screen and leaves through respawn(), the engine's death
 * and return to the outdoors. */
[[noreturn]] void dng_death(void);
/* Goes down one level, announcing it, and generates the new level
 * with dng_gen(). */
void go_down(void);

/* The weapons that the dungeon treats specially, by index into
 * STR_WEAPONS. */
enum : uint8_t {
    WPN_AXE = 3,
    WPN_ROPE = 4,       /* rope & spikes, which save the player from a trapdoor */
    WPN_AMULET = 8,
    WPN_WAND = 9,
    WPN_STAFF = 10,
    WPN_TRIANGLE = 11,
};

/* ---- The view (dng_view.c) and the shapes (dng_shape.c) ------------------- */

/*
    The perspective table, a pool of screen coordinates indexed by
    depth, the number of cells ahead of the player. Depth 0 is the
    player's own cell. The view is 256 x 128 pixels, as the pen of
    plot() and line_to() counts them (stuph.h), with the vanishing
    point at (127, 63). The GEOM_xxx constants below are offsets into
    the pool, and DNG_GEOM[GEOM_xxx + d] is the value at depth d. The
    original's code reads the four wall tables at d + 1 too, and reads
    the GEOM_DOOR_XL_FAR and GEOM_DOOR_XR_FAR tables at one and two
    past their starts, and each of those four offsets has a name of its
    own below. The names say what the code draws with each one.
*/
extern const uint8_t DNG_GEOM[194];
enum : uint8_t {
    GEOM_WALL_XL = 0x00,       /* the left wall's column, depths 0-10 */
    GEOM_WALL_XR = 0x0B,       /* the right wall's column */
    GEOM_WALL_YT = 0x16,       /* the ceiling's row */
    GEOM_WALL_YB = 0x21,       /* the floor's row */
    GEOM_DOOR_XL = 0x2C,       /* the near post's column of a door in the left wall */
    GEOM_DOOR_XL_FAR = 0x36,   /* the far post's column of that door */
    GEOM_HOLE_XL_FAR = 0x37,   /* the far left corner's column of a hole */
    GEOM_SHAFT_XL = 0x38,      /* a ladder's left upright */
    GEOM_DOOR_XR = 0x40,       /* the near post's column of a door in the right wall */
    GEOM_DOOR_XR_FAR = 0x4A,   /* the far post's column of that door */
    GEOM_HOLE_XR_FAR = 0x4B,   /* a hole's far right corner's column */
    GEOM_SHAFT_XR = 0x4C,      /* a ladder's right upright */
    GEOM_NEAR_Y = 0x54,        /* the foot of a door's near post, a hole's near edge */
    GEOM_FAR_Y = 0x5E,         /* the foot of a door's far post, a hole's far edge */
    GEOM_DOOR_YT = 0x68,       /* the top of a door's far post */
    GEOM_HOLE_XL = 0x72,       /* a hole's near left corner's column */
    GEOM_HOLE_XR = 0x7C,       /* a hole's near right corner's column */
    GEOM_GAP = 0x86,           /* the spacing of a force field's bars and a ladder's rungs */
    GEOM_SHAPE_Y = 0x90,       /* a shape's baseline */
    GEOM_BOX_XFL = 0x9A,       /* a coffin's four corners' columns, far left, */
    GEOM_BOX_XNL = 0xA4,       /*   near left, */
    GEOM_BOX_XFR = 0xAE,       /*   far right, */
    GEOM_BOX_XNR = 0xB8,       /*   and near right */
};

/* Draws the view from the player's cell and shows it with
 * page_flip(). */
void dng_draw(void);
/* Draws shape (0-24) at half size halvings times over, centered on
 * column 128, with its row 0 on the baseline DNG_GEOM[GEOM_SHAPE_Y +
 * halvings], or a baseline of its own for shapes 9, 11, and 14.
 * Shape s is monster s + 21, and shape 11 is the chest too. */
void dng_shape_draw(uint8_t shape, uint8_t halvings);

/* ---- The level (dng_gen.c) and its monsters (dng_monsters.c) -------------- */

/* The square of each level 0-11, the scale of the monsters' hit points
 * and damage and of treasure. */
extern const uint8_t LEVEL_SQ[12];

/* Generates level dng_level of the dungeon at player.place into
 * DNG_MAP and stocks it with monsters through level_init(). */
void dng_gen(void);
/* Sets mon_base for the level, takes every kind off the map, and puts
 * three of them on it. */
void level_init(void);
/* Puts a random kind that's off the map on a random empty cell other
 * than the player's, with 10 + slot * rnd(level^2) hit points. */
void mon_spawn(void);
/* Returns a random free kind, 1-5. Like the original, it loops forever
 * when no kind is free, so its callers call it only when one is. */
uint8_t mon_pick_free(void);
/* Returns a random interior coordinate, 1-9. */
uint8_t rnd_cell(void);
/* Gives each monster on the map its turn. A monster beside the player,
 * north, south, east, or west, attacks, and any other monster less
 * than four cells away steps toward the player. */
void mon_turns(void);
/* Set when a monster attacks, so that the prompt is printed again
 * below the attack's messages. */
extern bool fight_flag;

/* ---- Commands (dng_combat.c) ------------------------------------------------ */

void attack_cmd(void);
void cast_cmd(void);
void open_cmd(void);
void unlock_cmd(void);

#endif
