/*
    gen_format.c -- the player disk formatter's front end, which picks
    the slot and drive and checks the disk, and the volume directory
    writer, which makes the formatted disk an empty ProDOS volume
    named U1.PLAYER.

    Translates from GEN: FORMAT_ENTRY, FORMAT_RESTART, SLOT_KEYLOOP,
    DRIVE_KEYLOOP, VOL_CHECK, NO_DISKII, TEST_ONLINE, NON_PRODOS,
    CONFIRM_FMT, DO_FORMAT, WRITE_VOLDIR, RDBLK_PARAM, FMT_UNIT,
    FORMAT_VOLUME, FV_SAVED_A2, FV_DIRBLK, FV_WR1, FV_WR2,
    FV_WRITE_DIR (with FV_DEV_ADDR, FV_READ_DIR, and FV_FINISH, which
    are labels inside it), FV_BMPTR, FV_ALLOC_BITMAP, FV_BITMAP_IO,
    FV_DISPATCH, FV_DEVENTRY, FV_DRVMASK, FV_TRACK, FV_VECTOR,
    FV_WRITE_BLOCK, FV_WR3, FV_WRCNT, FV_INIT_FIELDS, FV_SET_ENTRY,
    FV_NEXT_BLOCK, FV_REMAIN, FV_FILL_BITMAP, FV_SET_BITS, FV_FILL_FF,
    FV_PARTIAL, FV_ZERO_BLK, FV_FF_BLK, FV_FILL_PAGE, FV_MASK,
    BOOT_IMAGE, and RW_BSS.

    The front end accepts only a Disk II, which it recognizes by the
    bytes of its slot's ROM. After rwts_format() (gen_rwts.c) has
    written the tracks, format_volume() writes the volume the way
    ProDOS's Filer formats one, with the boot loaders in blocks 0 and 1,
    the volume directory in blocks 2 to 5, and the volume bitmap from
    block 6, in which a set bit marks a free block.

    Departures from the original:

    - NO_DISKII, CONFIRM_FMT, DO_FORMAT, and WRITE_VOLDIR jump back to
      FORMAT_RESTART when the disk isn't formatted. Here each returns
      false, and format_entry() loops.

    - DO_FORMAT saves zero page $D0-$DD in ZP_SAVE before RWTS_FORMAT,
      which keeps its scratch there, and puts them back after it. The
      C formatter keeps its scratch in its own variables, so nothing is
      saved, and ZP_SAVE is left out (sizes.txt). FORMAT_VOLUME keeps
      the buffer's address in $02-$03, saving their old contents in
      FV_SAVED_A2, and the C keeps it in fv_buf.
    - The original's MLI calls take their call number and parameter
      block from the bytes after the JSR MLI, which the disassembly in
      main.nw shows as instructions in FORMAT_VOLUME, FV_WRITE_DIR,
      and FV_WRITE_BLOCK. Here each calls prodos_mli().
    - FV_DISPATCH jumps through the device driver's address in
      FV_VECTOR. c6502 can't link a call through a function pointer,
      so fv_bitmap_io() writes the address into the file library's
      mlib_jmp (mlib.h) and calls it at $B700.
    - FV_WRCNT is the block number in FV_WR3, which FV_WRITE_BLOCK
      increments before each write, and it's fv_wr3.block_num here.
    - The MLI returns its error in A and the carry set. Here each MLI
      and driver call's error is a return value, 0 for success.
    - The front end's prompts take their text from the bytes after the
      JSR, and here they take arguments, as in gen_main.c.
    - When a WRITE_BLOCK of a full bitmap block fails, FV_FILL_BITMAP
      pulls a second byte from the stack, though it has already pulled
      the count of used blocks that it pushed. That second byte belongs
      to FV_FILL_BITMAP's return address, so its RTS returns to a wrong
      address. Here fv_fill_bitmap() returns the error.
    - BOOT_IMAGE is 1,010 bytes, and FV_WR2 writes the 512 bytes from
      BOOT_IMAGE + 512 as block 1, which takes in the first 14 of the
      16 zero bytes of RW_BSS after it. Here BOOT_IMAGE is the 1,024
      bytes that the two blocks write. Nothing else reads RW_BSS.
*/
#include "gen.h"

/* A ProDOS device driver's command block, at $42-$47 in zero page,
 * from which the driver reads its call. PD_COMMAND is a pointer, since
 * the linker refuses an object at $42 beside system.h's MON_A4, which
 * names the same bytes. */
struct driver_command {
    uint8_t command;    /* 0 = STATUS */
    uint8_t unit;       /* DSSS0000 */
    void *buffer;
    uint16_t block;
};
static struct driver_command *const PD_COMMAND = (struct driver_command *)0x42;

/* Any access releases the $C800-$CFFF space of the card whose ROM had
 * it, so that a driver in a card's ROM can take it. */
extern volatile uint8_t CLRROM [[c6502::address(0xCFFF)]];

/* What a ProDOS device driver returns. The driver returns its error in
 * A with the carry set, and a STATUS call returns the device's size in
 * blocks in X (low byte) and Y. value holds A in its low byte and X in
 * its high byte. */
struct driver_result {
    unsigned int value;
    bool failed;
};
/*
    Calls the address in mlib_jmp.target, the JMP at $B700, as
    mlib_jmp_run() does, and returns the called routine's A, X, and
    carry.

    TODO: c6502 can't declare a routine that returns a value in Y, so
    the high byte of a STATUS call's size, which the driver returns in
    Y, is lost, and fv_bitmap_io() keeps only the size's low byte. The formatter reaches the STATUS call only
    for a device that isn't a Disk II, which the front end refuses.
*/
[[c6502::zp_abi, c6502::return_bool_in_carry, c6502::address(0xB700)]]
struct driver_result mlib_jmp_driver(void);

/* The slot and drive the front end asks for, 1-7 and 1-2. */
static uint8_t fmt_slot;
static uint8_t fmt_drive;

/* The READ_BLOCK that reads block 2 of the chosen unit, the volume
 * directory's key block, into MLIB_IOBUF. Its unit, FMT_UNIT in the
 * original, is the unit the formatter formats. */
static struct block_parms rdblk_param = { 3, 0, MLIB_IOBUF, 2 };

/* The boot blocks of a ProDOS volume, which the formatter writes as
 * blocks 0 and 1. Block 0 is ProDOS's boot loader, and block 1 is the
 * Apple III's SOS boot loader. */
static const uint8_t BOOT_IMAGE[1024] = {
    0x01, 0x38, 0xB0, 0x03, 0x4C, 0x32, 0xA1, 0x86, 0x43, 0xC9, 0x03, 0x08,
    0x8A, 0x29, 0x70, 0x4A, 0x4A, 0x4A, 0x4A, 0x09, 0xC0, 0x85, 0x49, 0xA0,
    0xFF, 0x84, 0x48, 0x28, 0xC8, 0xB1, 0x48, 0xD0, 0x3A, 0xB0, 0x0E, 0xA9,
    0x03, 0x8D, 0x00, 0x08, 0xE6, 0x3D, 0xA5, 0x49, 0x48, 0xA9, 0x5B, 0x48,
    0x60, 0x85, 0x40, 0x85, 0x48, 0xA0, 0x63, 0xB1, 0x48, 0x99, 0x94, 0x09,
    0xC8, 0xC0, 0xEB, 0xD0, 0xF6, 0xA2, 0x06, 0xBC, 0x1D, 0x09, 0xBD, 0x24,
    0x09, 0x99, 0xF2, 0x09, 0xBD, 0x2B, 0x09, 0x9D, 0x7F, 0x0A, 0xCA, 0x10,
    0xEE, 0xA9, 0x09, 0x85, 0x49, 0xA9, 0x86, 0xA0, 0x00, 0xC9, 0xF9, 0xB0,
    0x2F, 0x85, 0x48, 0x84, 0x60, 0x84, 0x4A, 0x84, 0x4C, 0x84, 0x4E, 0x84,
    0x47, 0xC8, 0x84, 0x42, 0xC8, 0x84, 0x46, 0xA9, 0x0C, 0x85, 0x61, 0x85,
    0x4B, 0x20, 0x12, 0x09, 0xB0, 0x68, 0xE6, 0x61, 0xE6, 0x61, 0xE6, 0x46,
    0xA5, 0x46, 0xC9, 0x06, 0x90, 0xEF, 0xAD, 0x00, 0x0C, 0x0D, 0x01, 0x0C,
    0xD0, 0x6D, 0xA9, 0x04, 0xD0, 0x02, 0xA5, 0x4A, 0x18, 0x6D, 0x23, 0x0C,
    0xA8, 0x90, 0x0D, 0xE6, 0x4B, 0xA5, 0x4B, 0x4A, 0xB0, 0x06, 0xC9, 0x0A,
    0xF0, 0x55, 0xA0, 0x04, 0x84, 0x4A, 0xAD, 0x02, 0x09, 0x29, 0x0F, 0xA8,
    0xB1, 0x4A, 0xD9, 0x02, 0x09, 0xD0, 0xDB, 0x88, 0x10, 0xF6, 0x29, 0xF0,
    0xC9, 0x20, 0xD0, 0x3B, 0xA0, 0x10, 0xB1, 0x4A, 0xC9, 0xFF, 0xD0, 0x33,
    0xC8, 0xB1, 0x4A, 0x85, 0x46, 0xC8, 0xB1, 0x4A, 0x85, 0x47, 0xA9, 0x00,
    0x85, 0x4A, 0xA0, 0x1E, 0x84, 0x4B, 0x84, 0x61, 0xC8, 0x84, 0x4D, 0x20,
    0x12, 0x09, 0xB0, 0x17, 0xE6, 0x61, 0xE6, 0x61, 0xA4, 0x4E, 0xE6, 0x4E,
    0xB1, 0x4A, 0x85, 0x46, 0xB1, 0x4C, 0x85, 0x47, 0x11, 0x4A, 0xD0, 0xE7,
    0x4C, 0x00, 0x20, 0x4C, 0x3F, 0x09, 0x26, 0x50, 0x52, 0x4F, 0x44, 0x4F,
    0x53, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0x20, 0xA5, 0x60,
    0x85, 0x44, 0xA5, 0x61, 0x85, 0x45, 0x6C, 0x48, 0x00, 0x08, 0x1E, 0x24,
    0x3F, 0x45, 0x47, 0x76, 0xF4, 0xD7, 0xD1, 0xB6, 0x4B, 0xB4, 0xAC, 0xA6,
    0x2B, 0x18, 0x60, 0x4C, 0xBC, 0x09, 0xA9, 0x9F, 0x48, 0xA9, 0xFF, 0x48,
    0xA9, 0x01, 0xA2, 0x00, 0x4C, 0x79, 0xF4, 0x20, 0x58, 0xFC, 0xA0, 0x1C,
    0xB9, 0x50, 0x09, 0x99, 0xAE, 0x05, 0x88, 0x10, 0xF7, 0x4C, 0x4D, 0x09,
    0xAA, 0xAA, 0xAA, 0xA0, 0xD5, 0xCE, 0xC1, 0xC2, 0xCC, 0xC5, 0xA0, 0xD4,
    0xCF, 0xA0, 0xCC, 0xCF, 0xC1, 0xC4, 0xA0, 0xD0, 0xD2, 0xCF, 0xC4, 0xCF,
    0xD3, 0xA0, 0xAA, 0xAA, 0xAA, 0xA5, 0x53, 0x29, 0x03, 0x2A, 0x05, 0x2B,
    0xAA, 0xBD, 0x80, 0xC0, 0xA9, 0x2C, 0xA2, 0x11, 0xCA, 0xD0, 0xFD, 0xE9,
    0x01, 0xD0, 0xF7, 0xA6, 0x2B, 0x60, 0xA5, 0x46, 0x29, 0x07, 0xC9, 0x04,
    0x29, 0x03, 0x08, 0x0A, 0x28, 0x2A, 0x85, 0x3D, 0xA5, 0x47, 0x4A, 0xA5,
    0x46, 0x6A, 0x4A, 0x4A, 0x85, 0x41, 0x0A, 0x85, 0x51, 0xA5, 0x45, 0x85,
    0x27, 0xA6, 0x2B, 0xBD, 0x89, 0xC0, 0x20, 0xBC, 0x09, 0xE6, 0x27, 0xE6,
    0x3D, 0xE6, 0x3D, 0xB0, 0x03, 0x20, 0xBC, 0x09, 0xBC, 0x88, 0xC0, 0x60,
    0xA5, 0x40, 0x0A, 0x85, 0x53, 0xA9, 0x00, 0x85, 0x54, 0xA5, 0x53, 0x85,
    0x50, 0x38, 0xE5, 0x51, 0xF0, 0x14, 0xB0, 0x04, 0xE6, 0x53, 0x90, 0x02,
    0xC6, 0x53, 0x38, 0x20, 0x6D, 0x09, 0xA5, 0x50, 0x18, 0x20, 0x6F, 0x09,
    0xD0, 0xE3, 0xA0, 0x7F, 0x84, 0x52, 0x08, 0x28, 0x38, 0xC6, 0x52, 0xF0,
    0xCE, 0x18, 0x08, 0x88, 0xF0, 0xF5, 0xBD, 0x8C, 0xC0, 0x10, 0xFB, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x4C, 0x6E, 0xA0, 0x53,
    0x4F, 0x53, 0x20, 0x42, 0x4F, 0x4F, 0x54, 0x20, 0x20, 0x31, 0x2E, 0x31,
    0x20, 0x0A, 0x53, 0x4F, 0x53, 0x2E, 0x4B, 0x45, 0x52, 0x4E, 0x45, 0x4C,
    0x20, 0x20, 0x20, 0x20, 0x20, 0x53, 0x4F, 0x53, 0x20, 0x4B, 0x52, 0x4E,
    0x4C, 0x49, 0x2F, 0x4F, 0x20, 0x45, 0x52, 0x52, 0x4F, 0x52, 0x08, 0x00,
    0x46, 0x49, 0x4C, 0x45, 0x20, 0x27, 0x53, 0x4F, 0x53, 0x2E, 0x4B, 0x45,
    0x52, 0x4E, 0x45, 0x4C, 0x27, 0x20, 0x4E, 0x4F, 0x54, 0x20, 0x46, 0x4F,
    0x55, 0x4E, 0x44, 0x25, 0x00, 0x49, 0x4E, 0x56, 0x41, 0x4C, 0x49, 0x44,
    0x20, 0x4B, 0x45, 0x52, 0x4E, 0x45, 0x4C, 0x20, 0x46, 0x49, 0x4C, 0x45,
    0x3A, 0x00, 0x00, 0x0C, 0x00, 0x1E, 0x0E, 0x1E, 0x04, 0xA4, 0x78, 0xD8,
    0xA9, 0x77, 0x8D, 0xDF, 0xFF, 0xA2, 0xFB, 0x9A, 0x2C, 0x10, 0xC0, 0xA9,
    0x40, 0x8D, 0xCA, 0xFF, 0xA9, 0x07, 0x8D, 0xEF, 0xFF, 0xA2, 0x00, 0xCE,
    0xEF, 0xFF, 0x8E, 0x00, 0x20, 0xAD, 0x00, 0x20, 0xD0, 0xF5, 0xA9, 0x01,
    0x85, 0xE0, 0xA9, 0x00, 0x85, 0xE1, 0xA9, 0x00, 0x85, 0x85, 0xA9, 0xA2,
    0x85, 0x86, 0x20, 0xBE, 0xA1, 0xE6, 0xE0, 0xA9, 0x00, 0x85, 0xE6, 0xE6,
    0x86, 0xE6, 0x86, 0xE6, 0xE6, 0x20, 0xBE, 0xA1, 0xA0, 0x02, 0xB1, 0x85,
    0x85, 0xE0, 0xC8, 0xB1, 0x85, 0x85, 0xE1, 0xD0, 0xEA, 0xA5, 0xE0, 0xD0,
    0xE6, 0xAD, 0x6C, 0xA0, 0x85, 0xE2, 0xAD, 0x6D, 0xA0, 0x85, 0xE3, 0x18,
    0xA5, 0xE3, 0x69, 0x02, 0x85, 0xE5, 0x38, 0xA5, 0xE2, 0xED, 0x23, 0xA4,
    0x85, 0xE4, 0xA5, 0xE5, 0xE9, 0x00, 0x85, 0xE5, 0xA0, 0x00, 0xB1, 0xE2,
    0x29, 0x0F, 0xCD, 0x11, 0xA0, 0xD0, 0x21, 0xA8, 0xB1, 0xE2, 0xD9, 0x11,
    0xA0, 0xD0, 0x19, 0x88, 0xD0, 0xF6, 0xA0, 0x00, 0xB1, 0xE2, 0x29, 0xF0,
    0xC9, 0x20, 0xF0, 0x3E, 0xC9, 0xF0, 0xF0, 0x08, 0xAE, 0x64, 0xA0, 0xA0,
    0x13, 0x4C, 0xD4, 0xA1, 0x18, 0xA5, 0xE2, 0x6D, 0x23, 0xA4, 0x85, 0xE2,
    0xA5, 0xE3, 0x69, 0x00, 0x85, 0xE3, 0xA5, 0xE4, 0xC5, 0xE2, 0xA5, 0xE5,
    0xE5, 0xE3, 0xB0, 0xBC, 0x18, 0xA5, 0xE4, 0x6D, 0x23, 0xA4, 0x85, 0xE2,
    0xA5, 0xE5, 0x69, 0x00, 0x85, 0xE3, 0xC6, 0xE6, 0xD0, 0x95, 0xAE, 0x4F,
    0xA0, 0xA0, 0x1B, 0x4C, 0xD4, 0xA1, 0xA0, 0x11, 0xB1, 0xE2, 0x85, 0xE0,
    0xC8, 0xB1, 0xE2, 0x85, 0xE1, 0xAD, 0x66, 0xA0, 0x85, 0x85, 0xAD, 0x67,
    0xA0, 0x85, 0x86, 0x20, 0xBE, 0xA1, 0xAD, 0x68, 0xA0, 0x85, 0x85, 0xAD,
    0x69, 0xA0, 0x85, 0x86, 0xAD, 0x00, 0x0C, 0x85, 0xE0, 0xAD, 0x00, 0x0D,
    0x85, 0xE1, 0x20, 0xBE, 0xA1, 0xA2, 0x07, 0xBD, 0x00, 0x1E, 0xDD, 0x21,
    0xA0, 0xF0, 0x08, 0xAE, 0x64, 0xA0, 0xA0, 0x13, 0x4C, 0xD4, 0xA1, 0xCA,
    0x10, 0xED, 0xA9, 0x00, 0x85, 0xE7, 0xE6, 0xE7, 0xE6, 0x86, 0xE6, 0x86,
    0xA6, 0xE7, 0xBD, 0x00, 0x0C, 0x85, 0xE0, 0xBD, 0x00, 0x0D, 0x85, 0xE1,
    0xA5, 0xE0, 0xD0, 0x04, 0xA5, 0xE1, 0xF0, 0x06, 0x20, 0xBE, 0xA1, 0x4C,
    0x8A, 0xA1, 0x18, 0xAD, 0x6A, 0xA0, 0x6D, 0x08, 0x1E, 0x85, 0xE8, 0xAD,
    0x6B, 0xA0, 0x6D, 0x09, 0x1E, 0x85, 0xE9, 0x6C, 0xE8, 0x00, 0xA9, 0x01,
    0x85, 0x87, 0xA5, 0xE0, 0xA6, 0xE1, 0x20, 0x79, 0xF4, 0xB0, 0x01, 0x60,
    0xAE, 0x32, 0xA0, 0xA0, 0x09, 0x4C, 0xD4, 0xA1, 0x84, 0xE7, 0x38, 0xA9,
    0x28, 0xE5, 0xE7, 0x4A, 0x18, 0x65, 0xE7, 0xA8, 0xBD, 0x29, 0xA0, 0x99,
    0xA7, 0x05, 0xCA, 0x88, 0xC6, 0xE7, 0xD0, 0xF4, 0xAD, 0x40, 0xC0, 0x4C,
    0xEF, 0xA1, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
};

/* The WRITE_BLOCKs of the boot blocks (FV_WR1, FV_WR2) and of the
 * directory and the bitmap (FV_WR3), whose block_num is the block
 * written last. */
static struct block_parms fv_wr1 = { 3, 0, (void *)BOOT_IMAGE, 0 };
static struct block_parms fv_wr2 = { 3, 0, (void *)(BOOT_IMAGE + 512), 1 };
static struct block_parms fv_wr3 = { 3, 0, nullptr, 0 };

/* The buffer that format_volume() builds each block in. */
static uint8_t *fv_buf;
/* The unit's DSSS bits, the high four bits of its unit number. */
static uint8_t fv_drvmask;
/* The low four bits of the unit's entry in GP_DEVLST, which are 0 for
 * a Disk II. */
static uint8_t fv_dirblk;
/* The volume's size in blocks, which fv_next_block() turns into the
 * whole bytes of the bitmap. */
static uint16_t fv_bmptr;
/* The bits of the bitmap past its whole bytes. */
static uint8_t fv_remain;

/* ---- The volume directory writer -------------------------------------- */

/* Fills the page at p with value. */
static void fv_fill_page(uint8_t *p, uint8_t value)
{
    uint8_t i = 0;
    do {
        p[i] = value;
    } while (++i != 0);
}

/* Fills the 512-byte buffer with zeros (fv_zero_blk) or $FF
 * (fv_ff_blk). */
static void fv_zero_blk(void)
{
    fv_fill_page(fv_buf, 0x00);
    fv_fill_page(fv_buf + 256, 0x00);
}

static void fv_ff_blk(void)
{
    fv_fill_page(fv_buf, 0xFF);
    fv_fill_page(fv_buf + 256, 0xFF);
}

/* Writes the buffer as the block after the one fv_wr3 wrote last. */
static uint8_t fv_write_block(void)
{
    fv_wr3.block_num++;
    return prodos_mli(MLI_WRITE_BLOCK, &fv_wr3);
}

/* Calls the unit's driver for STATUS, and on success stores the
 * device's size in *blocks. */
static uint8_t fv_bitmap_io(uint16_t *blocks)
{
    PD_COMMAND->command = 0;
    PD_COMMAND->block = 0;
    mlib_jmp.target = (void *)(uintptr_t)GP_DEVADR[fv_drvmask >> 4];
    PD_COMMAND->unit = fv_wr1.unit_num;
    CLRROM = fv_wr1.unit_num;
    struct driver_result r = mlib_jmp_driver();
    if (r.failed) {
        return (uint8_t)r.value;
    }
    *blocks = r.value >> 8;
    return 0;
}

/* Stores the volume's size in blocks in *blocks. A Disk II has 280. Any
 * other device gives its size in the word at $FC of its driver's page,
 * or, when that's 0, in its driver's reply to STATUS. */
static uint8_t fv_alloc_bitmap(uint16_t *blocks)
{
    if (fv_dirblk == 0) {
        *blocks = 280;
        return 0;
    }
    uint16_t driver = GP_DEVADR[fv_drvmask >> 4];
    const uint16_t *size = (const uint16_t *)((driver & 0xFF00) | 0xFC);
    if (*size != 0) {
        *blocks = *size;
        return 0;
    }
    return fv_bitmap_io(blocks);
}

/* Builds the volume directory's key block, the volume's header, and
 * writes it as block 2. The header names the volume U1.PLAYER, gives
 * the date from GET_TIME, and points at the bitmap in block 6 and the
 * next directory block, 3. */
static uint8_t fv_write_dir(void)
{
    prodos_mli(MLI_GET_TIME, nullptr);
    fv_zero_blk();
    fv_buf[2] = 3;
    uint8_t len = GAME_IMAGE[IMG_PLAYER + 3];
    fv_buf[4] = len | 0xF0;    /* storage type $F, a volume header */
    uint8_t i = 0;
    do {
        fv_buf[5 + i] = GAME_IMAGE[IMG_PLAYER + 4 + i] & 0x7F;
    } while (++i != len);
    for (i = 0; i < 4; i++) {
        fv_buf[0x1C + i] = GP_DATE[i];
    }
    fv_buf[0x20] = GP_KVERSION;
    fv_buf[0x21] = GP_KBAKVER;
    fv_buf[0x22] = 0xC3;    /* access: destroy, rename, write, read */
    fv_buf[0x23] = 0x27;    /* the length of an entry */
    fv_buf[0x24] = 0x0D;    /* entries per block */
    fv_buf[0x27] = 6;       /* the bitmap's block */
    uint16_t blocks;
    uint8_t err = fv_alloc_bitmap(&blocks);
    if (err != 0) {
        return err;
    }
    fv_buf[0x29] = (uint8_t)blocks;
    fv_buf[0x2A] = blocks >> 8;
    fv_bmptr = blocks;
    fv_wr3.block_num = 1;
    return fv_write_block();
}

/* Writes the buffer, with prev and next as its links to the previous
 * and the next directory block, as the next block. */
static uint8_t fv_set_entry(uint8_t prev, uint8_t next)
{
    fv_buf[0] = prev;
    fv_buf[2] = next;
    return fv_write_block();
}

/* Writes the empty directory blocks 3, 4, and 5. */
static uint8_t fv_init_fields(void)
{
    fv_zero_blk();
    uint8_t err = fv_set_entry(2, 4);
    if (err != 0) {
        return err;
    }
    err = fv_set_entry(3, 5);
    if (err != 0) {
        return err;
    }
    return fv_set_entry(4, 0);
}

/* Splits the volume's size in fv_bmptr into whole bytes of the bitmap,
 * left in fv_bmptr, and the bits past them, in fv_remain. */
static void fv_next_block(void)
{
    fv_remain = fv_bmptr & 7;
    fv_bmptr >>= 3;
}

/* Clears the first count bits of the buffer, marking the blocks they
 * stand for used, and sets the rest of the byte that the last one is
 * in. */
static void fv_set_bits(uint8_t count)
{
    uint8_t i = 0;
    while (count >= 8) {
        fv_buf[i++] = 0;
        count -= 8;
    }
    if (count != 0) {
        fv_buf[i] = 0xFF >> count;
    }
}

/* Sets the first count bytes at p to $FF, count = 0 counting as 256. */
static void fv_fill_ff(uint8_t *p, uint8_t count)
{
    do {
        p[--count] = 0xFF;
    } while (count != 0);
}

/* Returns the bitmap's last byte, whose first fv_remain bits are
 * set. */
static uint8_t fv_mask(void)
{
    return (uint8_t)(0xFF << (8 - fv_remain));
}

/* Sets byte i of the bitmap at p to fv_mask() when the bitmap has bits
 * past its whole bytes. */
static void fv_partial(uint8_t *p, uint8_t i)
{
    if (fv_remain != 0) {
        p[i] = fv_mask();
    }
}

/* Writes the volume bitmap from block 6, with a bit set for each free
 * block, and the bits of blocks 0 to 5 and of the bitmap's own blocks
 * clear. */
static uint8_t fv_fill_bitmap(void)
{
    fv_next_block();
    uint16_t bytes = fv_bmptr + (fv_remain != 0);
    uint8_t used = 6 + (bytes + 511) / 512;
    /* Each block of the bitmap covers 4,096 blocks, and all but the last
     * are full. */
    for (;;) {
        fv_zero_blk();
        if ((fv_bmptr >> 8) < 2) {
            break;
        }
        fv_bmptr -= 0x200;
        fv_ff_blk();
        fv_set_bits(used);
        uint8_t err = fv_write_block();
        if (err != 0) {
            return err;
        }
        used = 0;
    }
    fv_zero_blk();
    uint8_t *p = fv_buf;
    if ((fv_bmptr >> 8) != 0) {
        fv_fill_page(p, 0xFF);
        p += 256;
    }
    uint8_t whole = (uint8_t)fv_bmptr;
    if (whole != 0) {
        fv_fill_ff(p, whole);
    }
    fv_partial(p, whole);
    fv_set_bits(used);
    return fv_write_block();
}

uint8_t format_volume(uint8_t unit, uint8_t *buf)
{
    fv_wr1.unit_num = unit;
    fv_wr2.unit_num = unit;
    fv_wr3.unit_num = unit;
    fv_drvmask = unit & 0xF0;
    fv_buf = buf;
    fv_wr3.data_buffer = buf;
    uint8_t i = GP_DEVCNT;
    while ((GP_DEVLST[i] & 0xF0) != fv_drvmask) {
        if (i == 0) {
            return PRODOS_ERR_NO_DEVICE;
        }
        i--;
    }
    uint8_t id = GP_DEVLST[i] & 0x0F;
    if (id == 0x0F) {
        return 0;
    }
    fv_dirblk = id;
    uint8_t err = prodos_mli(MLI_WRITE_BLOCK, &fv_wr1);
    if (err != 0) {
        return err;
    }
    err = prodos_mli(MLI_WRITE_BLOCK, &fv_wr2);
    if (err != 0) {
        return err;
    }
    err = fv_write_dir();
    if (err != 0) {
        return err;
    }
    err = fv_init_fields();
    if (err != 0) {
        return err;
    }
    return fv_fill_bitmap();
}

/* ---- The front end -------------------------------------------------- */

/* Says that there's no Disk II in the chosen slot, and waits for a key.
 * Returns false, to start the front end over. */
static bool no_diskii(void)
{
    prompt_line("No Disk II connected.");
    fmt_press_space();
    return false;
}

/* Writes the volume on the formatted disk with format_volume(). Returns
 * true on success, and otherwise prints the error, waits for a key, and
 * returns false. */
static bool write_voldir(void)
{
    uint8_t err = format_volume(rdblk_param.unit_num, MLIB_IOBUF);
    MON_CH = 1;
    MON_CV = 15;
    clear_lines();
    if (err == 0) {
        return true;
    }
    prompt_line("Format failed.  MLI error #");
    print_hex(err);
    char_out('.');
    fmt_press_space();
    return false;
}

/* Formats the chosen disk with rwts_format() and, if that works, writes
 * the volume with write_voldir(). Returns true when both succeed, and
 * otherwise prints the error, waits for a key, and returns false. */
static bool do_format(void)
{
    uint8_t err = rwts_format(rdblk_param.unit_num);
    if (err == 0) {
        return write_voldir();
    }
    if (err == PRODOS_ERR_IO) {
        prompt_line("Unable to format disk.");
    } else if (err == PRODOS_ERR_WRITE_PROTECTED) {
        prompt_line("Disk is write protected.");
    } else {
        prompt_line("Disk drive speed error.");
    }
    fmt_press_space();
    return false;
}

/* Checks that the chosen slot holds a Disk II, and reads the disk's
 * volume directory. A disk that reads is named, as a ProDOS volume or
 * as "Non-ProDOS disk", and formatted only when the player answers
 * 'Y'. A disk that doesn't read is formatted at once. Returns true when
 * the disk is formatted, and false to start the front end over. */
static bool vol_check(void)
{
    clear_from20();
    const uint8_t *rom = (const uint8_t *)((uint16_t)(0xC0 | fmt_slot) << 8);
    if (rom[0x01] != 0x20 || rom[0x03] != 0x00 || rom[0x05] != 0x03 ||
        rom[0xFF] != 0x00) {
        return no_diskii();
    }
    uint8_t slot_drive = fmt_slot + (fmt_drive == 2 ? 8 : 0);
    if (GP_DEVADR[slot_drive] == GP_DEVADR[0]) {
        return no_diskii();
    }
    rdblk_param.unit_num = (uint8_t)((fmt_drive - 1) << 7 | fmt_slot << 4);
    uint8_t err = prodos_mli(MLI_READ_BLOCK, &rdblk_param);
    if (err == PRODOS_ERR_NO_DEVICE) {
        return no_diskii();
    }
    if (err != 0) {
        return do_format();
    }
    mlib_buzz();
    prompt_line("Erase ");
    /* A volume header's name is 1 to 15 characters of 7-bit ASCII. */
    uint8_t len = MLIB_IOBUF[4] & 0x0F;
    uint8_t bits = 0;
    if (len != 0) {
        for (uint8_t i = 0; i < len; i++) {
            bits |= MLIB_IOBUF[5 + i];
        }
    }
    if (len == 0 || (bits & 0x80)) {
        msg_print("Non-ProDOS disk");
    } else {
        for (uint8_t i = 0; i < len; i++) {
            uint8_t c = MLIB_IOBUF[5 + i] & 0x7F;
            if (c >= '.') {
                char_out(c);
            }
        }
    }
    msg_print("? (Y-N) ");
    for (;;) {
        uint8_t key = key_wait();
        if (key == 'Y') {
            return do_format();
        }
        if (key == 'N') {
            return false;
        }
    }
}

void format_entry(void)
{
    fmt_drive = (GP_DEVNUM >> 7) + 1;
    fmt_slot = (GP_DEVNUM >> 4) & 7;
    for (;;) {
        winfull_home();
        prompt_line("Enter the Slot & Drive numbers~ for the new player disk.");
        msg_at(9, 9, "Slot: ( )");
        msg_at(8, 11, "Drive: ( )");
        MON_CH = 16;
        MON_CV = 9;
        print_digit(fmt_slot);
        MON_CH = 16;
        MON_CV = 11;
        print_digit(fmt_drive);
        /* The keys are read, and an accepted digit prints, two columns
         * right of the closing parenthesis, beside the default in the
         * parentheses. */
        MON_CH = 19;
        MON_CV = 9;
        for (;;) {
            uint8_t key = key_wait();
            if (key != '\r') {
                uint8_t digit = key - '0';
                if (digit == 0 || digit >= 8) {
                    /* The original branches on the Z flag that MLIB_BUZZ
                     * leaves, which BIT MLIB_QUIET sets from digit &
                     * MLIB_QUIET. GEN has set MLIB_QUIET to $FF, so the
                     * branch tests digit == 0, and any other key moves
                     * on to the drive with the slot unchanged. */
                    mlib_buzz();
                    if (digit == 0) {
                        continue;
                    }
                    break;
                }
                fmt_slot = digit;
            }
            MON_CH = 19;
            MON_CV = 9;
            print_digit(fmt_slot);
            break;
        }
        MON_CH = 19;
        MON_CV = 11;
        for (;;) {
            uint8_t key = key_wait();
            if (key == 0x1B) {
                return;
            }
            if (key != '\r') {
                uint8_t digit = key - '0';
                if (digit == 0 || digit >= 3) {
                    /* As for the slot. Any key but '0' goes on to check
                     * the disk with the drive unchanged. */
                    mlib_buzz();
                    if (digit == 0) {
                        continue;
                    }
                    break;
                }
                fmt_drive = digit;
            }
            MON_CH = 19;
            MON_CV = 11;
            print_digit(fmt_drive);
            break;
        }
        if (vol_check()) {
            return;
        }
    }
}
