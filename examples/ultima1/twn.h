/*
    twn.h -- the town overlay TWN: the live town map, the town's state,
    and what TWN's units share.

    TWN loads at $8956 when the player enters a town. It loads TCMAPS,
    the ten town and castle maps, at $4000 and MAPCHARS, the glyph bank
    of the town tiles, at $B000, and copies the map of the town being
    entered to TOWN_MAP at $B400, where it plays. The player walks the
    map, which is 38 cells wide and 18 high, and the townspeople take a
    step after each command. Most commands in a town are trades at the
    shops' counters.

    The map's cell codes are glyphs of MAPCHARS. A code from $60 up is
    a cell a person can stand on, and the codes below $60 are walls,
    counters, signs, and the like. The codes from $61 to $6D mark
    special floor: $61 is where a gift of pence pays back in hits, and
    $64 through $6C are the counters of the six kinds of shop.

    Including this header includes engine.h and stuph.h too.
*/
#ifndef ULTIMA1_TWN_H
#define ULTIMA1_TWN_H

#include "engine.h"

/* ---- The map ---------------------------------------------------------- */

/* The map's size in cells. Walking off its edge leaves the town. */
constexpr uint8_t TOWN_W = 38;
constexpr uint8_t TOWN_H = 18;

/* The number of townspeople a map can hold. */
constexpr uint8_t NPC_SLOTS = 16;

/* An empty slot's npc_type. */
constexpr uint8_t NPC_NONE = 0xFF;

/* The kinds of townspeople, the values of npc_type below $FF, which
 * index STR_NPCS and NPC_GLYPH. The king, the merchants, and the
 * princess never move. Until the player has been caught stealing or
 * has hit someone, the jester and the wench wander, and the jester
 * steals. After that, only the guards move, and they chase and fight
 * the player. */
enum : uint8_t {
    NPC_KING,
    NPC_MERCHANT,
    NPC_PRINCESS,
    NPC_GUARD,
    NPC_JESTER,
    NPC_WENCH,
};

/*
    One of TCMAPS's records, 764 bytes, and the live copy of one at
    TOWN_MAP. The townspeople are five arrays of 16, one per field, and
    a person's hit points are split into a low and a high byte.

    Offset  Bytes  Field
      0     684    cells, row-major, 38 to a row
    684      16    npc_type: NPC_KING ... NPC_WENCH, or NPC_NONE
    700      16    npc_x: column 0-37
    716      16    npc_y: row 0-17
    732      16    npc_hp_lo
    748      16    npc_hp_hi
*/
struct town_map {
    uint8_t cells[TOWN_H][TOWN_W];
    uint8_t npc_type[NPC_SLOTS];
    uint8_t npc_x[NPC_SLOTS];
    uint8_t npc_y[NPC_SLOTS];
    uint8_t npc_hp_lo[NPC_SLOTS];
    uint8_t npc_hp_hi[NPC_SLOTS];
};
static_assert(sizeof(struct town_map) == 764);

/* The map being played (TOWN_MAP and NPC_TYPE through NPC_HP in the
 * original). */
extern struct town_map TOWN_MAP [[c6502::address(0xB400)]];

/* The file TCMAPS, loaded at $4000. It starts with the addresses of
 * its ten records: the two castles' maps, then the eight towns'. */
extern struct town_map *TCMAPS_DIR [[c6502::address(0x4000)]][10];

/* The file MAPCHARS, loaded at $B000, a glyph bank laid out as
 * FONT_BANK is (stuph.h). font_swap() exchanges it with FONT_BANK. */
extern uint8_t MAPCHARS_BANK [[c6502::address(0xB000)]][8][128];

/* The glyphs drawn for the player, for a cleared cell, and for the
 * townspeople that move. The guard, the jester, and the wench are
 * NPC_GLYPH's entries for their kinds. */
enum : uint8_t {
    GLYPH_PLAYER = 0x7B,
    GLYPH_BLANK = 0x20,
    GLYPH_GUARD = 0x2F,
    GLYPH_JESTER = 0x5C,
    GLYPH_WENCH = 0x5F,
};

/* What npc_at() and cell_probe() find at a cell. open is true when
 * the cell can be walked onto, and then code is the cell's code. When
 * open is false, code is the code of a cell that's in the way, $60 for
 * a cell off the map, NPC_CODE + the kind of a person standing there
 * (whose slot is slot), or PLAYER_CODE where the player stands. */
struct cell {
    uint8_t code;
    uint8_t slot;
    bool open;
};
constexpr uint8_t NPC_CODE = 0x30;
constexpr uint8_t OFF_MAP_CODE = 0x60;
constexpr uint8_t PLAYER_CODE = 0x2F;

/* ---- The town's state ------------------------------------------------- */

/* True once the player has been caught stealing or has hit someone.
 * Then the shops won't trade and the guards attack. */
extern bool aggro;
/* The town's index, 0-7, among the eight towns of TCMAPS. It picks
 * the shops' names, and its lowest bit which wares they sell. */
extern uint8_t map_index;
/* Set when someone spoke during town_tick(), so that the idle loop
 * starts a new prompt line. */
extern bool idle_msg;
/* The number of drinks bought in this visit. */
extern uint8_t pub_visits;

/* The kinds' names (see NPC_KING), a name table. The last name is
 * "Wench", and twn_entry() writes "Lecher" over it when the player is
 * female. */
extern uint8_t STR_NPCS[37];

/* ---- twn_main.c --------------------------------------------------------- */

/* Polls the keyboard with key_get() up to 128 times and returns the
 * first key, or 0 when none came. */
uint8_t key_idle(void);
/* Scrolls the text window and leaves for the outdoors as dead, with
 * respawn(). */
[[noreturn]] void twn_death(void);
/* Charges the turn of a step or a pass and plays its sound. */
void cmd_pass(void);
/* Draws the whole map, then the player and the townspeople, and
 * leaves the message window selected. */
void map_draw(void);
/* Draws glyph glyph at column col and row row of the map, and leaves
 * the message window selected. */
void plot_glyph(uint8_t col, uint8_t row, uint8_t glyph);
/* Writes what's at column col and row row of the map to *c (see struct
 * cell). cell_probe() also finds the player in the way.
 * TODO: compiler bug. Each should return the struct. A function that
 * returns a struct, and every function that calls it, gets the
 * soft-stack calling convention, whose stack pointer no overlay's
 * startup sets (C:/w/twn/struct_ret.c). */
void npc_at(uint8_t col, uint8_t row, struct cell *c);
void cell_probe(uint8_t col, uint8_t row, struct cell *c);

/* ---- twn_combat.c ------------------------------------------------------- */

void cmd_attack(void);
/* Gives every townsperson a turn. */
void town_tick(void);
/* Returns the distance from the person in slot slot to the player,
 * rounded down, or $FF when it's too large or either is off the map. */
uint8_t npc_dist(uint8_t slot);

/* ---- twn_drop.c ------------------------------------------------------------ */

void cmd_drop(void);
void cmd_steal(void);
/* Reads a number of up to four digits, echoing it, and returns it.
 * Return ends it early, and backspace or Delete takes back a digit. */
uint16_t num_input(void);
/* Each limits its value to 9,999. */
void cap_food(void);
void cap_coin(void);

/* ---- twn_shops.c ----------------------------------------------------------- */

void cmd_transact(void);
/* Prints an item's line of a shop's list at the cursor, "c) Mace - 9",
 * and starts a new line at column 1. */
void print_ware(uint8_t item, const uint8_t *names, uint16_t price);
/* Ends a trade: prints the name of item item of the name table names
 * at column col of the bottom row of the message window, and empties
 * the keyboard with flush_keys(). */
void shop_echo(uint8_t col, const uint8_t *names, uint8_t item);
/* Each ends a trade that bought or sold nothing. shop_nothing() prints
 * "nothing" at column col of the bottom row of the message window,
 * and shop_refuse() first says that the player can't afford it. */
void shop_nothing(uint8_t col);
void shop_refuse(void);
/* Waits for a key with the cursor at column 15 of the bottom row of
 * the message window and returns it. */
uint8_t shop_getkey(void);
/* Returns true when the player's coin covers price. */
bool shop_can_afford(uint16_t price);
/* Takes price from the player's coin and says "Sold!". */
void shop_debit(uint16_t price);
/* Each clears the popup's message rows and prints its message. */
void shop_sold(void);
void shop_done(void);
void shop_toopoor(void);
/* Each returns the price of item item. price_by_wis() and
 * price_by_int() scale the item's index by the player's wisdom or
 * intelligence, and price_weapon() and price_transport() scale its
 * ITEM_COST. */
uint16_t price_by_wis(uint8_t item);
uint16_t price_by_int(uint8_t item);
uint16_t price_weapon(uint8_t item);
uint16_t price_transport(uint8_t item);
/* The square of each index 0-15, the base cost of item i. */
extern const uint8_t ITEM_COST[16];
/* Clears rows 7-14, the popup's message rows, and puts the cursor on
 * row 10. */
void clear_msgs(void);
/* Empties the keyboard, waits up to 24 vdelay(0)s for a key, and
 * empties the keyboard again. */
void flush_keys(void);
/* Returns true when the whole moves of move_cnt, bytes 1-4 read as
 * one binary number, are n or more. */
bool moves_at_least(uint16_t n);

/* ---- The shops' handlers ---------------------------------------------------- */

/* twn_buy.c */
void buy_armour(void);
void buy_food(void);
void buy_weapon(void);
void buy_spell(void);
/* twn_sell.c */
void sell_armour(void);
void sell_food(void);
void sell_weapon(void);
void sell_spell(void);
void sell_pub(void);
void sell_transport(void);
/* twn_pub.c */
void buy_pub(void);
void buy_transport(void);

#endif
