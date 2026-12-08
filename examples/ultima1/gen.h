/*
    gen.h -- the overlay GEN: character generation and the player disk
    formatter, and what its units share.

    GEN loads at $8956 for the new-game slot of game_load(). Its title
    menu either continues the saved game, loading the player block from
    PATH_PLAYER and starting the outdoors, or generates a character and
    saves it. When the save finds no player disk, GEN offers to format
    one. The formatter is the only code in the game that drives the
    Disk II controller itself (gen_rwts.c) and the only code that calls
    the ProDOS MLI and a ProDOS device driver directly (gen_format.c).

    gen_main.c holds the entry, the questionnaire, and the text helpers
    the formatter shares; gen_format.c the formatter's front end and the
    volume directory writer; gen_rwts.c the low-level formatter; and
    gen_image.c the initial game-state image.
*/
#ifndef ULTIMA1_GEN_H
#define ULTIMA1_GEN_H

#include <stdbool.h>
#include <stdint.h>

#include "engine.h"

/* ---- Memory that GEN reaches and apple2.h doesn't declare ------------- */

/* The ProDOS global page's device driver vectors, a word for each slot
 * and drive. Unit number u (DSSS0000 in binary) has its vector at
 * index u >> 4, and index 0 holds the vector that ProDOS gives a slot
 * and drive with no device. */
extern uint16_t GP_DEVADR [[c6502::address(0xBF10)]][16];
/* The ProDOS kernel's version and the oldest version it's compatible
 * with, which a volume directory records. */
extern uint8_t GP_KBAKVER [[c6502::address(0xBFFE)]];
extern uint8_t GP_KVERSION [[c6502::address(0xBFFF)]];

/* ---- ProDOS ------------------------------------------------------------- */

/* The MLI's GET_TIME, which takes no parameter block and updates
 * GP_DATE from a clock card. */
constexpr uint8_t MLI_GET_TIME = 0x82;

/* The MLI's errors that GEN tests. */
enum : uint8_t {
    PRODOS_ERR_IO = 0x27,
    PRODOS_ERR_NO_DEVICE = 0x28,
    PRODOS_ERR_WRITE_PROTECTED = 0x2B,
};

/* The parameter block of the MLI's READ_BLOCK and WRITE_BLOCK. */
struct block_parms {
    uint8_t param_count;    /* 3 */
    uint8_t unit_num;       /* DSSS0000 */
    void *data_buffer;      /* 512 bytes */
    uint16_t block_num;
};
static_assert(sizeof(struct block_parms) == 6);

/* ---- Shared by GEN's units ---------------------------------------------- */

/* GEN's initial game-state image, 13 pages, which LAUNCH_GAME copies
 * to GAME_VARS. The formatter takes the volume name from it, a length
 * byte at IMG_PLAYER + 3 followed by "U1.PLAYER". */
extern const uint8_t GAME_IMAGE[13 * 256];
constexpr uint16_t IMG_PLAYER = 0xCC6;

/* Moves the cursor to column 2 of row 20, clears from there with
 * clear_lines(), and prints text with msg_print() (engine.h), to which
 * it passes the text that follows its JSR. */
void prompt_line(const char *text [[c6502::inline_arg(text)]]);
/* Prints "Press Space to continue: " on row 21, waits for any key, and
 * clears from row 20 with clear_from20(). */
void fmt_press_space(void);
/* Moves the cursor to column 1 of row 20 and clears from there with
 * clear_lines(). */
void clear_from20(void);
/* Makes the window full-screen, homes the cursor with home_cursor(),
 * and clears with clear_lines(). */
void winfull_home(void);
/* Clears from the cursor to the end of its row, and each row after it
 * from column 1, up to the window's second-last row, leaving the
 * window's rightmost column alone. Leaves the window and the cursor
 * as they were. */
void clear_lines(void);
/* Draws the frame around the screen and homes the cursor with
 * home_cursor(). */
void border_draw(void);
/* Moves the cursor to column 1 of row 1. */
void home_cursor(void);

/* Asks for the slot and drive of a new player disk and formats the
 * disk, asking the player to confirm first when the disk already
 * reads. Returns when the disk is formatted or the player presses
 * Escape at the drive's prompt. */
void format_entry(void);
/* Formats the disk in unit unit (DSSS0000) as an empty ProDOS volume
 * named U1.PLAYER. Writes the boot blocks, then the volume directory
 * and the bitmap, building each of their blocks in the 512-byte buffer
 * buf. Returns 0, PRODOS_ERR_NO_DEVICE when no entry of GP_DEVLST has
 * the unit's slot and drive, or the MLI's or the device driver's
 * error. A unit whose GP_DEVLST entry has $F in its low four bits is
 * left as it is, and the result is 0. */
uint8_t format_volume(uint8_t unit, uint8_t *buf);
/* Writes the 35 tracks of 16 sectors of an empty disk in the Disk II
 * of unit unit, checking each track as it goes. Returns 0,
 * PRODOS_ERR_IO when a track can't be written and read back,
 * PRODOS_ERR_WRITE_PROTECTED when the disk is write-protected, $33
 * when the drive spins too slowly, or $34 when it spins too fast. */
uint8_t rwts_format(uint8_t unit);

#endif
