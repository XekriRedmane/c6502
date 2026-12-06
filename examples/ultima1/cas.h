/*
    cas.h -- the castle overlay CAS: the live map of the castle and its
    people, the state the castle's units share, and the routines they
    call in each other.

    CAS loads at $8956 when the player steps onto one of the eight
    castles. It loads TCMAPS, the town and castle maps, at $4000 and
    MAPCHARS, the glyph bank that draws them, at $B000, and copies the
    castle's record into the live map at $B400. The player walks the
    map, talks to the King, who hands out quests and gems, takes things
    from the storerooms, fights the guards, and rescues the Princess.
    Stepping west off column 0 leaves for the outdoors.

    Terminology. A cell is one byte of the map, a glyph of MAPCHARS. A
    cell code is what cell_at() returns for a cell, which is the map's
    byte unless one of the castle's people stands there. Map bytes from
    $60 up are floor that the player and the people can walk on, and the
    bytes below $60 are walls and furniture. A person is one of the 16
    slots of the people table that follows the map. Each castle holds the
    King in slot 0, the Princess in slot 1, guards, and the jester.
*/
#ifndef ULTIMA1_CAS_H
#define ULTIMA1_CAS_H

#include <stdbool.h>
#include <stdint.h>

#include "engine.h"

/* ---- The map ------------------------------------------------------------ */

/* TODO: compiler bug. c6502 rejects an enumeration constant of an enum
 * with a fixed underlying type as an array's size ("array size must be
 * an integer constant"), so these sizes are in a plain enum where the
 * port's other constants are uint8_t. */
enum {
    MAP_COLS = 38,
    MAP_ROWS = 18,
    NPC_SLOTS = 16,
};

/*
    The castle as a TCMAPS record holds it, a 764-byte record, followed
    by the 4 bytes that come after it in TCMAPS, since the overlay copies
    three whole pages. A person's hit points are split into a low and a
    high byte, and an empty slot holds $FF in npc_type, npc_x, and
    npc_y.

    Offset  Bytes  Field
      0     684    cells, row-major
    684      16    npc_type
    700      16    npc_x
    716      16    npc_y
    732      16    npc_hp_lo
    748      16    npc_hp_hi
    764       4    the next record's first bytes
*/
struct castle_map {
    uint8_t cells[MAP_ROWS][MAP_COLS];
    uint8_t npc_type[NPC_SLOTS];  /* an NPC_xxx kind, or $FF for none */
    uint8_t npc_x[NPC_SLOTS];     /* column, 0-37 */
    uint8_t npc_y[NPC_SLOTS];     /* row, 0-17 */
    uint8_t npc_hp_lo[NPC_SLOTS];
    uint8_t npc_hp_hi[NPC_SLOTS];
    uint8_t tail[4];
};
static_assert(sizeof(struct castle_map) == 768);

/* The live map, which the overlay fills from TCMAPS on entry. */
extern struct castle_map CASTLE_MAP [[c6502::address(0xB400)]];

/* The TCMAPS file, loaded at $4000, opens with a pointer to each of
 * its ten records. Records 0 and 1 are the castles, and 2-9 the towns. */
extern const struct castle_map *const TCMAPS_DIR [[c6502::address(0x4000)]][10];

/* The MAPCHARS glyph bank, laid out as FONT_BANK is (stuph.h).
 * map_draw() exchanges the two banks to draw the map and exchanges them
 * back afterward. */
extern uint8_t MAPCHARS_BANK [[c6502::address(0xB000)]][8][128];

/* The kinds of person, which index STR_NPCS and NPC_GLYPH. The
 * castles hold no merchant and no wench, which are the towns'. */
enum : uint8_t {
    NPC_KING,
    NPC_MERCHANT,
    NPC_PRINCESS,
    NPC_GUARD,
    NPC_JESTER,
    NPC_WENCH,
    NPC_NONE = 0xFF,
};

/* The cell codes and glyphs the castle's routines test or draw. */
enum : uint8_t {
    GLYPH_BLANK = 0x20,       /* draws over a person who moved away */
    CELL_PLAYER = 0x2F,       /* cell_probe()'s code for the player's cell */
    GLYPH_GUARD = 0x2F,
    CELL_NPC = 0x30,          /* cell_at() returns CELL_NPC + the person's kind */
    GLYPH_JESTER = 0x5C,
    GLYPH_WALKER = 0x5F,      /* the Princess, the merchant, and the wench */
    CELL_FLOOR = 0x60,        /* also cell_at()'s code off the map */
    CELL_ALTAR_STAT = 0x61,   /* pence dropped here raise an attribute */
    CELL_ALTAR_WEAPON = 0x62, /* pence dropped here give a weapon */
    CELL_ALTAR_FOOD = 0x63,   /* pence dropped here buy food */
    CELL_STORE_ARMOUR = 0x65,
    CELL_STORE_FOOD = 0x67,
    CELL_STORE_WEAPON = 0x69,
    CELL_DOOR_SILVER = 0x6A,  /* the door is in the row above */
    CELL_DOOR_GOLD = 0x6B,
    CELL_KING = 0x6C,         /* where the player stands to talk to the King */
    GLYPH_PLAYER = 0x7B,
};

/* What cell_at() and cell_probe() find at a cell. open is true when the
 * player or a person can step there. */
struct cell {
    uint8_t code;
    bool open;
};

/* ---- State the units share ---------------------------------------------- */

/* The castle, 0-7, which picks its quest flag, its Princess's name, and
 * the column of its quest's name. */
extern uint8_t castle_idx;
/* Nonzero once the player has struck at the King, landed a blow on
 * anyone, or been caught stealing. The King then refuses an audience,
 * and the Princess and the guards close in on the player. */
extern uint8_t king_reject;
/* The key the player has found: 0 none, 1 silver, 2 gold. */
extern uint8_t key_kind;
/* The items the player may still take from the storerooms with the
 * King's permission. */
extern uint8_t store_permit;
/* Set when a person's turn printed a message, so that the command loop
 * prints its prompt again. */
extern uint8_t idle_msg;
/* The slot of the person cell_at() found last. */
extern uint8_t hit_slot;

/* ---- cas_main.c --------------------------------------------------------- */

/* Leaves for the outdoors after the player's death. */
[[noreturn]] void cas_death(void);
/* Returns key_get()'s key, trying up to 128 times, or 0 if no key came. */
uint8_t key_idle(void);
/* The Inform command, which names the castle. */
void cmd_inform(void);
/* Draws the map in the viewport, then the player and each person over
 * it, and leaves the window on the message area. */
void map_draw(void);
/* Draws glyph g at column x and row y of the map. */
void plot_glyph(uint8_t x, uint8_t y, uint8_t g);
/* Returns the cell code at column x, row y, and records the person's
 * slot in hit_slot when one stands there. A cell off the map is
 * CELL_FLOOR and closed. */
struct cell cell_at(uint8_t x, uint8_t y);
/* Returns cell_at()'s cell, except that the player's own cell is
 * CELL_PLAYER and closed. */
struct cell cell_probe(uint8_t x, uint8_t y);
/* Returns value + 500, or 9,999 when that's more. */
uint16_t add_cap(uint16_t value);

/* ---- cas_combat.c ------------------------------------------------------- */

/* The Attack command. */
void cmd_attack(void);
/* The people's turn, after every command and whenever no key comes.
 * Once king_reject is set, the guards strike a player standing next to
 * them. */
void castle_tick(void);

/* ---- cas_items.c -------------------------------------------------------- */

void cmd_cast(void);
void cmd_drop(void);
void cmd_get(void);
void cmd_quit(void);
void cmd_ready(void);
void cmd_steal(void);
/* Reads a number of up to four digits and returns it. */
uint16_t num_input(void);

/* ---- cas_king.c --------------------------------------------------------- */

void cmd_transact(void);
void cmd_unlock(void);
void cmd_ztats(void);
/* Moves the window to the message area, scrolls it a row, and waits with
 * press_space(). */
void clear_msgs(void);

#endif
