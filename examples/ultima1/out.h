/*
    out.h -- what the units of OUT, the outdoors overlay, share.

    OUT loads at $8956 over the other overlays and runs the world map:
    the player walks one of four 64 x 64 continents, monsters spawn and
    hunt, and every other mode is entered from here.

    Terminology. A map cell is one byte of MAP_BASE, twice the cell's
    code. Codes 0-7 are terrain (0 water, 1 grass, 2 forest, 3
    mountains, 4 castle, 5 landmark, 6 town, 7 dungeon entrance),
    codes 8-15 are parked transports (8 + the transport's index, and 15
    a time machine), and codes 16-44 (cell bytes $20-$58) are monsters,
    whose index into STR_MONSTERS is the cell byte / 4 - 2. Everything
    on top of the terrain is an object record, entry i of the five
    arrays player.obj_x, obj_yc, obj_tile, and obj_under and OBJ_HP. A
    record's obj_yc holds its continent in bits 6-7, as player.cont_bits
    does, so records of all four continents coexist, and only the live
    continent's are painted on the map. The player's position runs from
    -10 to 73 on each axis, as a signed byte, because each continent
    sits in a 10-cell ocean margin, and a cell off the map reads as
    water.
*/
#ifndef ULTIMA1_OUT_H
#define ULTIMA1_OUT_H

#include <stdbool.h>
#include <stdint.h>

#include "engine.h"

/* The four continents, run-length coded, as /U1.VARS loaded them at
 * MAP_BASE. OUT moves the 14 pages from MAP_BASE to $A900 on entry,
 * so that MAP_BASE can hold the live continent, and moves them back
 * when it leaves. The first four words are each continent's offset
 * from MAP_PACKED. The continents fill 13 pages, and the 14th is
 * OBJ_HP's. */
extern uint8_t MAP_PACKED [[c6502::address(0xA900)]][13 * 256];

/* The hit points of each object record, in the first 80 bytes. The
 * page is the 14th that OUT moves with the packed map, so the hit
 * points wait at $6D00 while another mode runs, and the save file
 * doesn't hold them. OBJ_HP[0] is also the flag that the world has
 * been set up. It's 0 after a fresh boot, and mon_clear() sets it to
 * $FF. */
extern uint8_t OBJ_HP [[c6502::address(0xB600)]][256];

/* mon_find()'s result when no monster is at the cell. */
constexpr uint8_t NO_REC = 0xFF;

/* A cell of the map, a column and a row. */
struct cell {
    uint8_t x;
    uint8_t y;
};

/* The hit points of each monster tier 0-10, 10 * tier. The kill pays
 * half of it as experience, and Fire draws its damage from it. */
extern const uint8_t TIER_HP[11];

/* The number of transports in the world, ridden or parked, as census()
 * last counted them and cell_probe() has since added to. */
extern uint8_t park_cnt;

/* ---- out_main.c ------------------------------------------------------- */

/* Starts a lap of the turn loop with the stack empty, which drops the
 * command that calls it and the world's turn after the command. */
[[noreturn]] void out_main(void);
/* Polls the keyboard up to 128 times with key_get_anim(), and returns
 * the first key, or 0 when the turn passed with none. */
uint8_t key_or_idle(void);
/* Saves the player's position, moves the packed map back to MAP_BASE,
 * and loads the overlay at offset loc of loc_name. */
[[noreturn]] void exit_to(uint8_t loc);
/* Steps onto the neighboring continent when the player has passed the
 * ocean margin, entering it from the opposite margin. */
void edge_cross(void);
/* Expands continent player.cont into MAP_BASE and puts the objects on
 * it. They are the continent's records, the craft owed from the last
 * town (player.court_cells), and a time machine when player.tm_reveal
 * is set and the world holds fewer than seven. */
void map_refresh(void);
/* Recounts player.owned_transport[1-10] and park_cnt from the ridden
 * transport and the parked craft. */
void census(void);

/* ---- out_combat.c ----------------------------------------------------- */

void out_cmd_attack(void);
/* Restarts the turn loop with out_main(), which skips the world's turn,
 * after an aim at nothing, a failed cast, or a miss. */
void out_cmd_cast(void);
void out_cmd_fire(void);
/* Removes the record player.tgt_rec when it's a live monster, and
 * returns whether it did. */
bool tgt_remove(void);

/* ---- out_places.c ----------------------------------------------------- */

void cmd_board(void);
void cmd_enter(void);
void cmd_xit(void);
/* Runs the Inform command, which names the ground under the player or
 * the place there, and returns the cell code it named. For a place,
 * player.place is set to the place's index, or to $FF when no place is
 * listed at the player's cell. */
uint8_t out_cmd_inform(void);
/* Prints the name of the ridden transport. */
void transport_name(void);
/* Sets player_tile to the ridden transport's cell byte. A transport of
 * 11 or more is first reset to 0, on foot, and one of 7-10 is set to
 * 10, the time machine. */
void player_tile_set(void);

/* ---- out_world.c ------------------------------------------------------ */

/* Runs the four movement commands. Steps the player by (dx, dy) when
 * the terrain and the transport allow the step. */
void cmd_move(int8_t dx, int8_t dy);
/* Returns a random cell of land that holds neither mountains nor an
 * object, or the last cell drawn when 256 draws find none. */
struct cell find_land(void);
/* Removes every monster record, sets player.cur_mon to 0, and marks
 * the world set up in OBJ_HP[0]. */
void mon_clear(void);
/* The world's turn. Maybe spawns a monster, then lets each monster
 * act, the last record first. */
void turn_pass(void);
/* Returns whether cell byte tile is a monster's. */
bool is_monster(uint8_t tile);
/* Returns the map cell under record rec. */
uint8_t *obj_cell(uint8_t rec);
/* Adds a record of cell code code at (x, y) of the live continent and
 * paints it on the map. Returns false when the cell is off the map or
 * the 80 records are in use. */
bool obj_spawn(uint8_t code, uint8_t x, uint8_t y);
/* Calls obj_spawn() when code is a parked transport's, 8-15. */
void obj_place_t(uint8_t code, uint8_t x, uint8_t y);
/* Removes the record at the player's cell, if there's one. */
void obj_find_remove(void);
/* Removes record rec, putting its terrain back when it's on the live
 * continent, and moves the records above it down one. */
void obj_remove(uint8_t rec);
/* Returns the cell code at (x, y), or 0 (water) off the map. */
uint8_t cell_type(uint8_t x, uint8_t y);
/* Returns the cell code under the player. */
uint8_t cell_here(void);

#endif
