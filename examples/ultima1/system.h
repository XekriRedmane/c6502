/*
    system.h -- what U1.SYSTEM's units share, and the resident file
    library that U1.SYSTEM installs at $B700 and every later program
    calls for its disk access.

    The library's routines in the original take their arguments from
    the bytes after the JSR (a zero-terminated pathname, or a pointer
    to one, and addresses and lengths as words) and return with the
    carry set and an error code in A on failure. Here each routine takes
    C arguments, and each one that can fail returns the error code,
    which is 0 when the call succeeded. The original has two entries for
    each routine that takes a pathname, one followed by the text and one
    (the _P entry) followed by a pointer to it. In C a pathname is
    always passed by pointer, so each pair is one function, and the
    names below are the base entries' names. The vectors at $B700-$B73B aren't translated,
    because callers call the routines by name (PORTING.md).

    The library's routines are linked into U1.SYSTEM, which copies them
    to $B700, and they stay there while the game runs. A program linked
    later that calls them has to reach them at the addresses that
    U1.SYSTEM's link gave them, with the zero-page parameter bytes that
    link gave them.
*/
#ifndef ULTIMA1_SYSTEM_H
#define ULTIMA1_SYSTEM_H

#include <stdint.h>

#include "apple2.h"

/* ---- The Monitor's zero page, and memory at fixed addresses -------------- */

/* The column of the text cursor. */
extern uint8_t MON_CH [[c6502::address(0x24)]];
/* MON_MOVE's arguments, the addresses of the first and the last byte to
 * copy and of the destination. */
extern uint8_t *MON_A1 [[c6502::address(0x3C)]];
extern uint8_t *MON_A2 [[c6502::address(0x3E)]];
extern uint8_t *MON_A4 [[c6502::address(0x42)]];
/* The bottom of the 6502's stack page. With SET_ALTZP selected, this
 * is the auxiliary bank's stack page. */
extern volatile uint8_t STACK_PAGE [[c6502::address(0x0100)]][2];
/* The pathname ProDOS ran U1.SYSTEM from, a length byte followed by the
 * text. */
extern uint8_t SYS_PATH [[c6502::address(0x0280)]][64];
/* U1.SYSTEM copies the startup file's pathname here, a length byte
 * followed by the text, before it runs the startup file. */
extern uint8_t SAVED_PATH [[c6502::address(0x02C0)]][64];
/* The warm-reset vector, the address the Apple II goes to when Reset
 * is pressed. U1.SYSTEM and the library stop the machine by jumping to
 * the address it holds. */
extern void *RESET_VEC [[c6502::address(0x03F2)]];
/* The library's 1K ProDOS file buffer, which is also the buffer of its
 * block reads and writes. */
extern uint8_t MLIB_IOBUF [[c6502::address(0xBB00)]][1024];

/* ---- ProDOS MLI calls -------------------------------------------------- */

enum : uint8_t {
    MLI_READ_BLOCK = 0x80,
    MLI_WRITE_BLOCK = 0x81,
    MLI_CREATE = 0xC0,
    MLI_DESTROY = 0xC1,
    MLI_SET_FILE_INFO = 0xC3,
    MLI_GET_FILE_INFO = 0xC4,
    MLI_SET_PREFIX = 0xC6,
    MLI_GET_PREFIX = 0xC7,
    MLI_OPEN = 0xC8,
    MLI_READ = 0xCA,
    MLI_WRITE = 0xCB,
    MLI_CLOSE = 0xCC,
    MLI_SET_EOF = 0xD0,
    MLI_GET_EOF = 0xD1,
};

/* A pathname as the MLI takes it, a length byte followed by the text. */
struct prodos_path {
    uint8_t length;
    char text[65];
};

/* The parameter block of the MLI's READ and WRITE. */
struct rw_parms {
    uint8_t param_count;
    uint8_t ref_num;
    void *data_buffer;
    uint16_t request_count;
    uint16_t trans_count;    /* set by the MLI */
};

/* ---- The library's error codes -------------------------------------------- */

/* The library's routines return the game's own error numbers. mli_call
 * translates the MLI's errors into them (MLI_ERR_TBL and APP_ERR_TBL
 * in system_mlib.c), and the library's checks of a file's type,
 * access, and length return them directly. mlib_read_block and
 * mlib_write_block return the MLI's error unchanged. */
enum : uint8_t {
    MLIB_OK = 0x00,
    MLIB_ERR_RANGE = 0x02,           /* position out of range */
    MLIB_ERR_NO_DEVICE = 0x03,
    MLIB_ERR_WRITE_PROTECTED = 0x04,
    MLIB_ERR_EOF = 0x05,
    MLIB_ERR_PATH_NOT_FOUND = 0x06,  /* path or volume not found */
    MLIB_ERR_FILE_NOT_FOUND = 0x07,
    MLIB_ERR_OTHER = 0x08,           /* any other MLI error */
    MLIB_ERR_VOLUME_FULL = 0x09,
    MLIB_ERR_ACCESS = 0x0A,          /* access denied, or a locked file */
    MLIB_ERR_PARAMETER = 0x0B,
    MLIB_ERR_TOO_MANY_FILES = 0x0C,  /* also a bad buffer address */
    MLIB_ERR_WRONG_TYPE = 0x0D,      /* not a BIN file, or bad storage type */
    MLIB_ERR_TOO_LONG = 0x0E,        /* a file of more than 64K */
    MLIB_ERR_BAD_PATHNAME = 0x10,
    MLIB_ERR_DIRECTORY_FULL = 0x11,
    MLIB_ERR_REF_NUM = 0x12,
    MLIB_ERR_DUPLICATE = 0x13,
    MLIB_ERR_FILE_OPEN = 0x14,
};

/* ---- The library's state ------------------------------------------------- */

/* Bit 7 set keeps the library from sounding the error buzz. */
extern uint8_t mlib_quiet;
/* The error code of the library's last call, 0 if it succeeded.
 * mli_call, mlib_set_unit, mlib_quit, mlib_buzz, and mlib_jump_to
 * leave it alone, and so does an mlib_brun whose load succeeds. */
extern uint8_t mlib_err;
/* The call number and the MLI's own error code of the last call
 * through mli_call that failed. A failed block read or write doesn't
 * set them. */
extern uint8_t mlib_lastcmd;
extern uint8_t mlib_mlierr;
/* The pathname of the library's last call that took one. Every
 * parameter block of mli_call that names a file points here, and
 * mli_call(MLI_GET_PREFIX) writes the current prefix here, with a
 * length of 0 when no prefix is set. */
extern struct prodos_path mlib_path;
/* The parameter block of the last READ or WRITE. After a load,
 * data_buffer is where the file went and trans_count is its length. */
extern struct rw_parms parm_rw;

/* ---- The library's routines -------------------------------------------- */

/* Calls the MLI with call number call and the library's parameter block
 * for that call, and returns the game's error code, 0 when the call
 * succeeded. The low five bits of call pick the block, so call has to
 * be one of the calls from CREATE ($C0) through GET_BUF ($D3). A
 * failure records call and the MLI's error in mlib_lastcmd and
 * mlib_mlierr. Programs call mli_call where the original calls
 * MLIB_MLI. */
uint8_t mli_call(uint8_t call);
/* Loads the BIN file at path at the address in its aux type. */
uint8_t mlib_bload(const char *path);
/* Loads the BIN file at path at addr. */
uint8_t mlib_bload_at(void *addr, const char *path);
/* Writes len bytes from addr to the BIN file at path, and records addr
 * as the file's aux type and the bytes written as its EOF. The file is
 * created first if its info can't be read, whatever the error. */
uint8_t mlib_bsave(const void *addr, uint16_t len, const char *path);
/* Loads the BIN file at path as mlib_bload does and calls it at its
 * load address. Returns only if the load fails or the program returns,
 * with 0 in the second case. */
uint8_t mlib_brun(const char *path);
/* Sets the ProDOS prefix to path, and on success makes the unit that
 * ProDOS last used the unit of mlib_read_block and mlib_write_block. */
uint8_t mlib_set_prefix(const char *path);
/* Closes every open file and jumps through RESET_VEC. */
void mlib_quit(void);
/* mlib_read_block reads block block of the library's unit into
 * MLIB_IOBUF, and mlib_write_block writes MLIB_IOBUF to it. The unit is
 * the one mlib_set_unit or mlib_set_prefix last set. Each returns the
 * MLI's error code. */
uint8_t mlib_read_block(uint16_t block);
uint8_t mlib_write_block(uint16_t block);
/* Sets the unit that mlib_read_block and mlib_write_block use. */
void mlib_set_unit(uint8_t unit);
/* Deletes the file at path. */
uint8_t mlib_destroy(const char *path);
/* Copies path into mlib_path, and returns 0. */
uint8_t mlib_parse_path(const char *path);
/* Sounds the error buzz, unless bit 7 of mlib_quiet is set. */
void mlib_buzz(void);

/*
    TODO: compiler bug. c6502's linker refuses a program that calls
    through a function pointer ("can't be linked under the private-pool
    model"), and a function that makes such a call, and every function
    that calls it, gets the soft-stack calling convention, whose stack
    pointer no startup code sets. The original jumps through an address
    in three places, GO_RESET and DO_QUIT through RESET_VEC and
    CALL_LOADED through the load address. Here each calls mlib_jump_to,
    which writes the address into mlib_jmp, a JMP instruction that
    u1system.ld places at $B700, and calls mlib_jmp_run, which is
    declared at $B700. The C should call through a pointer once the
    compiler can link it.
*/
struct jmp_instruction {
    uint8_t opcode;    /* JMP absolute, $4C */
    void *target;
};
extern struct jmp_instruction mlib_jmp;
[[c6502::zp_abi, c6502::address(0xB700)]] void mlib_jmp_run(void);
/* Jumps to target. Returns only if the code at target returns. */
void mlib_jump_to(void *target);

#endif
