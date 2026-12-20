/*
    engine.h -- the resident engine MI.U1: the game's state, its string
    tables, and the routines the seven overlays call, and what the
    engine's own units share.

    MI.U1 stays in memory from $7000 for the whole session, under the
    overlay region that starts at $8956. It holds the player block (the
    save file, whose path is PATH_PLAYER), the packed name tables, the text printer, the
    number printer, the command reader, the cost of a turn, the stats
    panel, the popups (Ready, Inventory), death, and GAME_LOAD, which
    loads an overlay and jumps to it. Including this header includes
    stuph.h too.

    Text. The printers take the original's bytes. A message is a
    zero-terminated string of 7-bit ASCII, in which '|' ($7C) starts a
    new line, '~' ($7E) starts a new line at column 1, '}' ($7D) starts
    a new line at column 1 unless the cursor is already at column 0 or 1
    (then it only moves to column 1), and $7F adds the byte after it to
    the cursor's column (a tab, written "\x7F\x05" in C). Bytes below
    $20 draw the font's border glyphs, such as $0E and $18 around a
    popup's title and $1B, the marker of a readied item. A name table is
    a run of names with no separators, the last character of each with
    bit 7 set, and str_nth() prints the name at an index.

    These symbols of the overlays' EQU sections have no C counterpart.

    - MSG_GETC, MSG_PTR (MSG_PTR_HI), STR_GETC, and STR_PTR read the
      arguments in the bytes after a JSR. TWN's and CAS's DROP_PICK use
      them to read their own inline arguments, which in C are ordinary
      parameters.
    - RTS_HOOK and STALE_DISPATCH ($841D, an RTS of the engine) are the
      operands that the overlays' patched JSRs hold on the disk, and
      TM's STALE_BLITVEC ($1111) is another such operand. In C a
      dispatch is a switch.
    - TM's EQUs PUTCH_NL_COL1 = $807F and STATS_HITS = $838C point into
      the middle of instructions, and TM never uses either.
    - SPA's READY_TRANSPORT = $7EDF is a byte of MOVE_CNT, and SPA uses
      it only in a comment. The transport index is player.ready_transport.

    The other overlay names map as follows. PLR_SAVE is the player
    block, player, and each PLR_xxx field below is player.xxx. TM's
    POPUP_REDRAW ($87F7) is popup_redraw(). SPA's HGR_ROW_LO = $1210 and
    HGR_ROW_HI = $12D0 are HGR_ROW_LO + 16 and HGR_ROW_HI + 16 of
    stuph.h, and its HGR_ROW_BIT and PRESHIFT_TBL are XCOL_TBL and
    XMASK_TBL. MLIB_SET_PREFIX = $B733 in TWN, CAS, and SPA is the file
    library's parse, mlib_parse_path(). GEN's GAME_VARS ($6000) is
    MAP_BASE of stuph.h.
*/
#ifndef ULTIMA1_ENGINE_H
#define ULTIMA1_ENGINE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "stuph.h"

/* ---- The overlay -------------------------------------------------------- */

/* The entry of whichever overlay is loaded. Every overlay loads at
 * $8956 and starts there. game_load() jumps to it, and so does the
 * engine's own entry at $7000. */
[[noreturn, c6502::address(0x8956)]] void overlay_entry(void);

/* The routines that set the zero-page variables of STUPH and MI.U1, and
 * those of each overlay, to their initial values, which the original's
 * get when their files load. The linker writes one for each OVERLAY
 * member of ultima1.ld (docs/linker_scripts.md, "Overlays"), and each is
 * called first where its member starts: __init_game() by the startup
 * code, and an overlay's by its entry. */
void __init_game(void);
void __init_out(void);
void __init_twn(void);
void __init_cas(void);
void __init_dng(void);
void __init_spa(void);
void __init_gen(void);
void __init_tm(void);

/* ---- The player block, saved at PATH_PLAYER ----------------------------- */

/* Indexes of player.stats, in the order of STR_STATS. */
enum : uint8_t {
    STAT_HITS,
    STAT_STR,
    STAT_AGI,
    STAT_STA,
    STAT_CHA,
    STAT_WIS,
    STAT_INT,
};

/*
    The game's state that a mode change keeps, laid out as the 458 bytes
    of the save file at PATH_PLAYER. Saving is one write of the whole
    struct, and GEN's "continue" loads the file and copies it over the
    struct. The object records at its end are the outdoor world's
    monsters and parked transports (OUT). Numbers are binary, low byte
    first, except move_cnt and food_frac, which are BCD.

    Offset  Bytes  Field
      0      2     length = 458, which GEN checks on loading
      2      6     cont, cont_bits, sound, sfx, out_x, out_y
      8      4     owned_gems
     12      4     ready_spell, ready_weapon, ready_armour, ready_transport
     16     44     owned_armour, owned_weapons, owned_spells, owned_transport
     60      8     quest_flags
     68      7     court_cells, tm_reveal, vessels, sex
     75     14     name
     89     14     stats (hits, then the six attributes)
    103      6     coin, race, class
    109     11     move_cnt, food_frac
    120      8     food, exp, fuel, shield
    128      7     place, lastmark, space_x, space_y, unknown_7ef1,
                   cur_mon, tgt_rec
    135      2     gem_hp
    137    321     obj_count, obj_x, obj_yc, obj_tile, obj_under
*/
struct player_block {
    uint16_t length;            /* PLR_SAVE: $01CA, the block's size */
    uint8_t cont;               /* PLR_CONT: the continent, 0-3 */
    uint8_t cont_bits;          /* PLR_CONT_BITS: cont << 6, the tag in obj_yc */
    uint8_t sound;              /* PLR_SOUND: sound_on as saved */
    uint8_t sfx;                /* PLR_SFX: sfx_on as saved */
    uint8_t out_x;              /* PLR_OUT_X: the outdoor column, 0-63 */
    uint8_t out_y;              /* PLR_OUT_Y: the outdoor row, 0-63 */
    uint8_t owned_gems[4];      /* OWNED_GEMS: red, green, blue, white */
    uint8_t ready_spell;        /* READY_SPELL: index into STR_SPELLS, 0 = none */
    uint8_t ready_weapon;       /* READY_WEAPON: index into STR_WEAPONS, 0 = hands */
    uint8_t ready_armour;       /* READY_ARMOUR: index into STR_ARMOUR, 0 = skin */
    uint8_t ready_transport;    /* READY_TRANSPORT: index into STR_TRANSPORT */
    uint8_t owned_armour[6];    /* OWNED_ARMOUR: how many of each */
    uint8_t owned_weapons[16];  /* OWNED_WEAPONS */
    uint8_t owned_spells[11];   /* OWNED_SPELLS */
    uint8_t owned_transport[11]; /* OWNED_TRANSPORT: how many of each, 1-10 recounted by OUT */
    uint8_t quest_flags[8];     /* QUEST_FLAGS: 0 not given, 1 active, $FF done */
    /* COURT_CELLS: the cells north, west, east, and south of the town
     * or castle entered last. On entering, OUT stores each cell's
     * terrain (0-2), or $FF where no craft can park. TWN writes a sold
     * transport's map cell code (its index + 8) into a free cell. When
     * OUT next expands the map, it parks those craft and sets all four
     * to $FF. */
    uint8_t court_cells[4];
    /* TM_REVEAL: when nonzero, OUT parks a time machine in the
     * northwest the next time it expands the map, and then sets
     * TM_REVEAL to 0. */
    uint8_t tm_reveal;
    uint8_t vessels;            /* PLR_VESSELS: enemy craft destroyed */
    uint8_t sex;                /* PLR_SEX: 0 male, else female */
    char name[14];              /* PLR_NAME: zero-terminated */
    uint16_t stats[7];          /* PLR_HITS, PLR_STR ... PLR_INT, by STAT_xxx */
    uint16_t coin;              /* PLR_COIN: in copper pence, 10 to a silver piece, 100 to a gold crown */
    /* PLR_RACE and PLR_CLASS are words in the original's block, and
     * every routine reads and writes only their low bytes, so each high
     * byte is padding that stays 0. */
    uint8_t race;               /* PLR_RACE: index into STR_RACES */
    uint8_t race_pad;
    uint8_t class;              /* PLR_CLASS: index into STR_CLASSES */
    uint8_t class_pad;
    uint8_t move_cnt[10];       /* MOVE_CNT: BCD, low byte first, byte 0 in hundredths of a move */
    uint8_t food_frac;          /* FOOD_FRAC: BCD hundredths of a food */
    uint16_t food;              /* PLR_FOOD */
    uint16_t exp;               /* PLR_EXP: below 10,000, the level is exp / 1000 + 1 */
    uint16_t fuel;              /* SPA's PLR_FUEL, TWN's SHUTTLE_GEMS: 1000 in the shipped block */
    uint16_t shield;            /* SPA's PLR_SHIELD: 1000 in the shipped block */
    uint8_t place;              /* PLR_PLACE: index into STR_PLACES */
    uint8_t lastmark;           /* PLR_LASTMARK: the last landmark visited */
    uint8_t space_x;            /* PLR_SPACE_X (SPA, GEN) */
    uint8_t space_y;            /* PLR_SPACE_Y (SPA, GEN) */
    uint8_t unknown_7ef1;       /* not identified; 0 in the shipped block */
    uint8_t cur_mon;            /* CUR_MON: the monster being fought */
    uint8_t tgt_rec;            /* TGT_REC: the object record attacked */
    uint16_t gem_hp;            /* TM's GEM_HP: the Gem of Immortality's hits */
    uint8_t obj_count;          /* OBJ_COUNT: live object records, at most 80 */
    uint8_t obj_x[80];          /* OBJ_X: world column */
    uint8_t obj_yc[80];         /* OBJ_YC: world row | cont << 6 */
    uint8_t obj_tile[80];       /* OBJ_TILE: the map cell code drawn */
    uint8_t obj_under[80];      /* OBJ_UNDER: the cell the object covers */
};
static_assert(sizeof(struct player_block) == 458);
static_assert(offsetof(struct player_block, owned_gems) == 8);
static_assert(offsetof(struct player_block, ready_spell) == 12);
static_assert(offsetof(struct player_block, owned_armour) == 16);
static_assert(offsetof(struct player_block, quest_flags) == 60);
static_assert(offsetof(struct player_block, court_cells) == 68);
static_assert(offsetof(struct player_block, name) == 75);
static_assert(offsetof(struct player_block, stats) == 89);
static_assert(offsetof(struct player_block, coin) == 103);
static_assert(offsetof(struct player_block, move_cnt) == 109);
static_assert(offsetof(struct player_block, food) == 120);
static_assert(offsetof(struct player_block, place) == 128);
static_assert(offsetof(struct player_block, gem_hp) == 135);
static_assert(offsetof(struct player_block, obj_count) == 137);
extern struct player_block player;

/* ---- Other state --------------------------------------------------------- */

/* The offsets of the overlays' names in loc_name, which game_load()
 * takes. */
enum : uint8_t {
    LOC_GEN = 0,
    LOC_OUT = 4,
    LOC_DNG = 8,
    LOC_TWN = 12,
    LOC_CAS = 16,
    LOC_SPA = 20,
    LOC_TM = 24,
};
/* "GEN", "OUT", "DNG", "TWN", "CAS", "SPA", and "TM", each
 * zero-terminated, at the offsets above. game_load() copies the name
 * of each overlay it loads, except GEN, to offset 0, so once any other
 * overlay has loaded, offset 0 holds the name of the current mode and
 * no longer holds "GEN". */
extern char loc_name[27];

/* The pathname of the save file. The original's bytes are "/U1.PLAYER"
 * with no terminator, followed by "/U1.VARS" and a zero, so the path
 * the file library reads is "/U1.PLAYER/U1.VARS": the file U1.VARS on
 * the volume U1.PLAYER. */
extern const char PATH_PLAYER[19];

/* The last damage dealt or taken. OUT uses the low byte, TM all 16
 * bits. */
extern uint16_t dmg_amt;

/* A name table of the overlay's four movement names, which
 * get_command() echoes in place of "North", "South", "East", and
 * "West", or nullptr to echo those. */
extern const uint8_t *dir_str_ptr;

/* The keys of the commands, in the order of STR_COMMANDS and the CMD_xxx
 * indexes: up, down, right, and left arrow, space, ctrl-A, then
 * "ABCDEFGHIKNOQRSTUVXZ". */
extern const uint8_t CMD_KEYS[26];
enum : uint8_t {
    CMD_NORTH, CMD_SOUTH, CMD_EAST, CMD_WEST, CMD_PASS, CMD_ACCEL,
    CMD_ATTACK, CMD_BOARD, CMD_CAST, CMD_DROP, CMD_ENTER, CMD_FIRE,
    CMD_GET, CMD_HYPERJUMP, CMD_INFORM, CMD_KLIMB, CMD_NOISE, CMD_OPEN,
    CMD_QUIT, CMD_READY, CMD_STEAL, CMD_TRANSACT, CMD_UNLOCK, CMD_VIEW,
    CMD_XIT, CMD_ZTATS,
};

/* The pad character print_num16() and print_num8() print in place of
 * each leading zero, or 0 to print nothing there. stats_values() sets
 * it to 0 and the inventory's item lines to '.'. */
extern uint8_t num_pad;

/* The reset vector that ProDOS had when the engine started. quit()
 * puts it back in RESET_VEC and leaves through it, and TM's victory
 * does the same. */
extern uint16_t quit_vec;

/* The soft-reset vector and its check byte, which must be the vector's
 * high byte XOR $A5 for a reset to use it. */
extern uint16_t RESET_VEC [[c6502::address(0x03F2)]];
extern uint8_t PWREDUP [[c6502::address(0x03F4)]];

/* ---- The name tables ------------------------------------------------------ */

/* Each is a name table (see Text above), indexed as the comment says. */
extern const uint8_t STR_RACES[25];         /* 5 races, by player.race */
extern const uint8_t STR_WEAPONS[112];      /* 16 weapons, 0 = hands */
extern const uint8_t STR_WEAPONS_S[86];     /* the same, short forms */
extern const uint8_t STR_STATS[70];         /* "Hit points", the 6 attributes, "Gold", "Race", "Type" */
extern const uint8_t STR_SPELLS[76];        /* 11 spells, 0 = Prayer */
extern const uint8_t STR_ARMOUR[61];        /* 6 armours, 0 = skin */
extern const uint8_t STR_CLASSES[31];       /* 5 classes, by player.class */
extern const uint8_t STR_TRANSPORT[79];     /* 11 transports, 0 = foot */
extern const uint8_t STR_COMMANDS[188];     /* 26 commands, by CMD_xxx */
extern const uint8_t STR_GEMS[33];          /* 4 gems */
extern const uint8_t STR_MONSTERS[347];     /* 46 monsters, 0-5 a space */
extern const uint8_t STR_CONTINENTS[62];    /* 4 continents */
extern const uint8_t STR_PLACES[1205];      /* the 84 places */
/* "nothing", "spell:", "weapon:", "armour:", which ready_cmd() echoes. */
extern const uint8_t READY_CLASSES[27];

/* The difficulty tier, 0-10, of each of the 46 monsters of
 * STR_MONSTERS. */
extern const uint8_t MON_TIER[46];
/* The world row of each of the 84 places of STR_PLACES, ORed with the
 * continent << 6, and its world column. */
extern const uint8_t PLACE_Y[84];
extern const uint8_t PLACE_X[84];

/* ---- Text --------------------------------------------------------------- */

/* Prints c at the cursor and moves the cursor right. c is a glyph;
 * the layout codes aren't interpreted. */
[[c6502::preserves_x]] void char_out(uint8_t c);
/* Prints c & $7F, interpreting '|', '~', and '}' (see Text). $7F
 * prints nothing. */
[[c6502::preserves_x]] void putch(uint8_t c);
/* Prints the low four bits of d as a hex digit. */
void print_digit(uint8_t d);
/* Prints a as two hex digits. */
void print_hex(uint8_t a);
/* Does what '}' does. Moves the cursor to column 1, first starting a
 * new line unless MON_CH is below 2. */
void putch_nl_cond(void);
/* Does what '~' does. Starts a new line and moves the cursor to column
 * 1. */
void putch_nl_col1(void);
/* Moves the cursor to column 1 of its row. */
void cursor_col1(void);
/* Clears to the end of the row, then starts a new line. */
void newline_alt(void);
/* Starts a new line at column 0, scrolling the window with
 * text_scroll() when the cursor passes its bottom row. */
[[c6502::preserves_x, c6502::preserves_y]] void newline(void);
/* Moves the cursor to column 0 of its row. */
void cr(void);
/* Shrinks the window by one column or row on each side and puts the
 * cursor at its new top left. */
void win_shrink(void);
/* Prints name n of the name table table. str_nth_cap() makes the
 * name's first character uppercase when it's a lowercase letter, and
 * str_first() prints name 0. */
void str_nth(const uint8_t *table, uint8_t n);
void str_nth_cap(const uint8_t *table, uint8_t n);
void str_first(const uint8_t *table);
/* Prints the message text (see Text). msg_at() first moves the cursor
 * to column col of the window and screen row row. As in the original,
 * each call's text is a string literal that follows its JSR, and
 * msg_at() passes its text on to msg_print() with a JMP. */
void msg_print(const char *text [[c6502::inline_arg(text, self_contained)]]);
void msg_at(uint8_t col, uint8_t row, const char *text [[c6502::inline_arg(text)]]);
/* Prints c count times with char_out(), count = 0 counting as 256. */
void char_repeat(uint8_t c, uint8_t count);
/* Clears the screen and draws the game's frame (draw_screen), or draws
 * the frame alone (draw_borders): the viewport's border, the divider
 * under it, and the divider between the message area and the stats
 * panel. Both leave the window full-screen. */
void draw_screen(void);
void draw_borders(void);

/* ---- Numbers --------------------------------------------------------------- */

/* Returns value in BCD, two digits a byte, low digits in the low byte.
 * The original's BIN2BCD leaves these bytes in ZP_BCD..ZP_BCD+2. */
uint32_t bin2bcd(uint16_t value);
/* Prints value in decimal as 5 digits (print_num16) or 3 digits
 * (print_num8), printing num_pad in place of each leading zero, or
 * nothing there when num_pad is 0. The last digit always prints. */
void print_num16(uint16_t value);
void print_num8(uint8_t value);
/* Returns a / 10. */
uint8_t div10(uint8_t a);
/* Returns a random number from 0 to limit - 1. A limit of 0 never
 * returns. */
uint8_t rnd_mod(uint8_t limit);

/* ---- Keys and commands ---------------------------------------------------- */

/* Polls the keyboard and returns the number of keys in the type-ahead
 * queue. */
uint8_t key_pending(void);
/* Empties both queues with kbd_clear(), then calls vdelay(0) up to 61
 * times, returning as soon as a key is in the type-ahead queue. */
void pause_abortable(void);
/* Returns the arrow key that key stands for on a keyboard without up
 * and down arrows: Return and '[' are up ($0B), '/' is down ($0A), '\''
 * is right ($15), and ';' and Delete are left ($08). Any other key
 * comes back unchanged. */
uint8_t key_alias(uint8_t key);
/* What get_command() returns: the command's index, CMD_NORTH through
 * CMD_ZTATS, and whether the key was no command, which comes back in
 * the carry as GET_COMMAND's does. */
struct command {
    uint8_t cmd;
    bool none;
};
/* Passes key through key_alias(), looks the result up in CMD_KEYS, and
 * echoes the command's name, taken from dir_str_ptr for the four
 * movement commands when dir_str_ptr isn't nullptr. For a key that's
 * no command, it prints "Huh?", calls beep_huh(), and sets none. */
[[c6502::return_bool_in_carry]] struct command get_command(uint8_t key);

/* ---- The cost of a turn ------------------------------------------------------ */

/* Charges a turn. Subtracts food_cost, in BCD hundredths of a food,
 * from food_frac, and adds moves, in BCD hundredths of a move, to
 * move_cnt. player.food falls by one when food_frac borrows, unless
 * player.food is already 0. When thump is set, tick() first queues
 * SFX_THUD, the step's thump. */
void tick(uint8_t food_cost, uint8_t moves, bool thump [[c6502::in_carry]]);
/* Adds one whole move to move_cnt, by adding 1 to move_cnt[1] and
 * carrying into the bytes above it. */
void move_cnt_inc(void);

/* ---- The stats panel and the window ---------------------------------------- */

/* Draws the stats panel, its labels and its numbers (stats_draw), or
 * its four numbers alone (stats_values). Hits and food below 100 print
 * in inverse video. Both set num_pad to 0, and both save the window
 * with win_save() and restore it, which replaces the saved copy. */
void stats_draw(void);
void stats_values(void);
/* Prints value with print_num16(), in inverse video when it's below
 * 100, then clears to the end of the row and starts a new line. */
void print_stat16(uint16_t value);
/* win_save() saves the text window and cursor (MON_WNDLFT through
 * MON_CV), and win_restore() puts them back. Every popup draws between
 * the two. There's one saved copy, so a save replaces the last. */
void win_save(void);
void win_restore(void);

/* ---- Replies ---------------------------------------------------------------- */

/* Prints the readied spell's name. */
void print_spell(void);
/* Moves the cursor left to just past the last character drawn on its
 * row of the draw page. */
void cursor_to_text(void);
/* Each ends with kbd_clear(). no_effect_msg() prints the message
 * "}Hmmmm... no effect?" (see Text) and calls beep_cmd(), which plays
 * SFX_TONE. query_mark() prints a
 * '?' just past the last character on the row and plays SFX_BLAT,
 * which is all beep_huh() does. sfx_play_flush() plays effect. */
void no_effect_msg(void);
void beep_cmd(void);
void query_mark(void);
void beep_huh(void);
void sfx_play_flush(uint8_t effect);
/* Empties the type-ahead queue and the sound effect queue and clears
 * the keyboard strobe. */
void kbd_clear(void);

/* ---- Popups ------------------------------------------------------------------- */

/* Opens the standard popup: saves the window, sets it to columns 4-35
 * of rows 4-15, clears it, moves the cursor to column 1 of the next
 * row, and draws the blue frame around it on the shown page. */
void popup_frame(void);
/* Draws the popup's frame on the shown page, in blue (popup_border) or
 * in color (popup_border_a). */
void popup_border(void);
void popup_border_a(uint8_t color);
/* Exchanges the draw page and the shown page as drawing targets
 * (ZP_PAGE_XOR ^= ZP_PAGE_TGL), so that a call makes drawing go to the
 * shown page and a second call undoes it. */
void page_swap(void);
/* The Ready command. key, the letter typed after R, picks a spell (S),
 * a weapon (W), or an armour (A) with menu_pick(); any other key
 * readies nothing. */
void ready_cmd(uint8_t key);
/* Lists, in the viewport, item 0 and each item from 1 to count whose
 * entry in owned is nonzero, lettered by index ("a) Hands", "c) Mace")
 * and named from the name table names, so owned has count + 1
 * entries. Waits for a key and returns the item whose letter it is
 * when that item is 0 or owned, and current for any other key. Echoes
 * the returned item's name at the cursor. */
uint8_t menu_pick(uint8_t current, uint8_t count, const uint8_t *owned, const uint8_t *names);
/* Shows the Ztats screen, which lists the player, the stats, the coin,
 * and every owned item, with the readied ones marked, over as many
 * pages as the list takes. */
void inventory(void);
/* Ends a popup by redrawing the screen's frame with draw_borders() and
 * restoring the window with win_restore(). */
void popup_close(void);
/* Ends a popup drawn with ZP_PAGE_TGL at 0. Puts ZP_PAGE_TGL back from
 * save_page_tgl, shows the popup with page_flip(), copies it to the
 * new draw page with page_copy(), and calls popup_redraw(). */
void popup_end(void);
/* Restores the window and waits with press_space() (TM's
 * POPUP_REDRAW, the end of POPUP_END). */
void popup_redraw(void);
/* Prints the message "}Press Space to continue: " (see Text), waits
 * for space, Return, or Escape, clears the row, moves the cursor to
 * column 1 of the row above, empties both queues, and saves the window
 * with win_save(). */
void press_space(void);
/* Prints the player's name. */
void print_name(void);
/* Turns sound, or sound effects, on or off, saves the new setting in
 * the player block, and prints " on" or " off". */
void sound_toggle(void);
void sfx_toggle(void);

/* ---- Disks, death, and changing mode ------------------------------------------ */

/* The disks that disk_prompt() names. */
enum : uint8_t {
    DISK_ULTIMA,
    DISK_PLAYER,
};
/* Asks for the Ultima disk or the Player disk ("Put in the Ultima
 * Disk"), and waits with press_space(). The original returns at once
 * when called with the carry clear, so its callers call it after every
 * load and retry while it returns the carry set. In C the caller calls
 * it only when a load failed, as in
 * `while (file_load_at(p) != 0) disk_prompt(DISK_ULTIMA);`. */
void disk_prompt(uint8_t disk);
/* Ends double-buffering with the current picture on page 1, which is
 * then both the shown and the draw page (ZP_PAGE_XOR and ZP_PAGE_TGL
 * 0). */
void page1_lock(void);
/* Does what '}' does, prints "<name>, thou art dead.", zeroes
 * the coin, food, and hits, redraws the stats, clears the viewport,
 * draws the skull, queues SFX_RUMBLE twice, and shows the picture with
 * page_flip(), which plays the two. */
void death(void);
/* Calls death(), then game_load(LOC_OUT). */
[[noreturn]] void respawn(void);
/* Calls game_load(LOC_OUT), which leaves for the outdoors without
 * dying. */
[[noreturn]] void exit_to_out(void);
/* Loads the overlay whose name is at loc_name + offset (LOC_OUT and
 * the others) through file_load(), retrying through disk_prompt().
 * Then locks the display on page 1 with page1_lock(), redraws the
 * stats and the frame, restores the window with win_restore(), and
 * jumps to the overlay. An offset of 0 or past LOC_TM loads GEN, the
 * new game, with mlib_bload() and jumps to it, retrying without a
 * prompt and doing none of the rest. The original resets the 6502 stack
 * first. C can't, so each call leaves its caller's return addresses on
 * the stack, which wraps around within page 1. Nothing returns into
 * them. */
[[noreturn]] void game_load(uint8_t offset);
/* Leaves the game. Calls lib_shutdown(), puts quit_vec back in
 * RESET_VEC with its PWREDUP check byte, and jumps through RESET_VEC.
 * The startup code points RESET_VEC here, so Reset quits too. */
[[noreturn]] void quit(void);

/* ---- Shared by the engine's own units ------------------------------------------ */

/* ZP_PAGE_TGL as it was before a popup set it to 0, which sends the
 * popup's drawing to the draw page alone. popup_end() puts
 * ZP_PAGE_TGL back. */
extern uint8_t save_page_tgl;

#endif
