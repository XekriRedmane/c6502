/*
    system_mlib.c -- the resident file library, which U1.SYSTEM copies
    to $B700 and which the game calls for every disk access.

    The library wraps the ProDOS MLI. It loads, runs, and saves BIN
    files, deletes files, sets the prefix, and reads and writes raw
    blocks. Every MLI call goes through mli_call, which picks the
    call's parameter block from PARM_TBL and translates a failure into
    the game's own error number through MLI_ERR_TBL and APP_ERR_TBL.
    Each routine that the game calls ends in epilogue, which records
    the error code in mlib_err and, on a failure, buzzes twice and
    closes every file.

    U1.SYSTEM, main.nw chapter "Startup: U1.SYSTEM", sections "The file
    library: interface" through "The file library: pathname buffer and
    parameter blocks": MLIB_MLI through MLIB_UNIT.

    Departures from the original:

    - The vectors MLIB_MLI through MLIB_BUZZ aren't translated, since
      callers call the routines by name. mli_call is MLI_CALL, and each
      mlib_ function is the DO_ routine of its vector, so mlib_bload is
      DO_BLOAD.
    - Each routine takes its arguments as C parameters, where the
      original reads them from the bytes after the caller's JSR, and
      returns the error code, where the original returns it in A with
      the carry set on a failure. The two entries of a routine that
      takes a pathname, one followed by the text and the _P one
      followed by a pointer to it, are one function that takes a
      pointer. So SAVE_ARGS, GET_INLINE, GET_INDIRECT, GET_INLINE_WORD,
      GET_ARG_ADDR, GET_ARG_LEN, and GET_ARG_BLOCKNUM have no
      counterpart, and nor have MLIB_FN, which records which entry was
      called, and MLIB_XREG and MLIB_YREG, which keep the caller's X
      and Y.
    - The function code MLIB_FNUM, the address MLIB_ADDR, and the
      length MLIB_LEN are open_xfer's parameters. The block number of
      mlib_read_block and mlib_write_block is passed by value, where
      the original takes a pointer to it.
    - MLI_CALL writes the call number and the parameter block's low
      byte into its own JSR MLI, and every parameter block is in page
      $BA, so PARM_LO_TBL holds only low bytes. Here mli_call passes
      the call and the block to prodos_mli (prodos_mli.asm), and
      PARM_TBL holds the blocks' addresses. The original indexes
      PARM_LO_TBL with the call number's low five bits, and a call
      number whose low bits are 20 or more reads the error tables that
      follow it. Every call the game makes is in the table.
    - DO_READ_BLOCK and DO_WRITE_BLOCK write the call number into a
      JSR MLI of their own. block_io passes it to prodos_mli.
    - The 17 zero bytes after APP_ERR_TBL, which put MLIB_PATH at
      $BA79, aren't translated.
    - MLIB_PATH's length byte and text are struct prodos_path, and
      the parameter blocks are structs, so that they're laid out as the
      MLI reads them. The 3-byte EOF is an unsigned _BitInt(24).
    - DO_BUZZ saves the flags, masks interrupts while it clicks the
      speaker, and restores them, which C can't do, so mlib_buzz
      leaves the interrupts alone. Its count, .count, is a local.
    - DO_BRUN (through CALL_LOADED) and DO_QUIT jump through an
      address. Here each calls mlib_jump_to, which writes the address
      into the JMP instruction mlib_jmp at $B700 and calls it, because
      c6502 can't link a call through a function pointer (mlib.h).
      mlib_jmp is where the original's vector MLIB_MLI was.
*/
#include "system.h"

/* The library's function codes, which select where open_xfer finds the
 * address and whether it reads or writes. */
enum : uint8_t {
    FN_BRUN = 1,
    FN_BLOAD = 2,
    FN_BLOAD_AT = 3,
    FN_BSAVE = 4,
};

/* The access bits of a file's info, which check_open tests. */
enum : uint8_t {
    ACCESS_READ = 0x01,
    ACCESS_WRITE = 0x02,
};

constexpr uint8_t FILE_TYPE_BIN = 0x06;
constexpr uint8_t STORAGE_SEEDLING = 0x01;
/* The access a created file gets, which allows destroy, rename, write,
 * and read. */
constexpr uint8_t ACCESS_UNLOCKED = 0xC3;

/* The parameter blocks, as the MLI reads them. */
struct create_parms {
    uint8_t param_count;
    struct prodos_path *pathname;
    uint8_t access;
    uint8_t file_type;
    uint16_t aux_type;
    uint8_t storage_type;
    uint16_t create_date;
    uint16_t create_time;
};

/* DESTROY, SET_PREFIX, and GET_PREFIX take only a pathname. */
struct path_parms {
    uint8_t param_count;
    struct prodos_path *pathname;
};

struct rename_parms {
    uint8_t param_count;
    struct prodos_path *pathname;
    void *new_pathname;
};

/* GET_FILE_INFO fills all of it. SET_FILE_INFO reads the fields through
 * mod_time, and reads the bytes of storage_type and blocks_used as
 * three null bytes. */
struct file_info_parms {
    uint8_t param_count;
    struct prodos_path *pathname;
    uint8_t access;
    uint8_t file_type;
    uint16_t aux_type;
    uint8_t storage_type;
    uint16_t blocks_used;
    uint16_t mod_date;
    uint16_t mod_time;
    uint16_t create_date;
    uint16_t create_time;
};

/* The block of SET_EOF and GET_EOF. mli_call's table, like the
 * original's, also gives it to ON_LINE, SET_MARK, GET_MARK, SET_BUF, and
 * GET_BUF, though no routine of the library makes those calls. */
struct eof_parms {
    uint8_t param_count;
    uint8_t ref_num;
    unsigned _BitInt(24) eof;
};

struct open_parms {
    uint8_t param_count;
    struct prodos_path *pathname;
    void *io_buffer;
    uint8_t ref_num;    /* set by the MLI */
};

struct newline_parms {
    uint8_t param_count;
    uint8_t ref_num;
    uint8_t enable_mask;
    uint8_t newline_char;
};

struct close_parms {
    uint8_t param_count;
    uint8_t ref_num;    /* 0 closes every file */
};

struct block_parms {
    uint8_t param_count;
    uint8_t unit_num;
    void *data_buffer;
    uint16_t block_num;
};

/* TODO: compiler bug. c6502 doesn't parse static_assert, and it
 * reports sizeof of a complete struct at file scope as a sizeof of an
 * incomplete type, so these checks of the blocks' sizes are comments
 * until it does:
 *
 *   static_assert(sizeof(struct prodos_path) == 66);
 *   static_assert(sizeof(struct create_parms) == 12);
 *   static_assert(sizeof(struct rename_parms) == 5);
 *   static_assert(sizeof(struct file_info_parms) == 18);
 *   static_assert(sizeof(struct eof_parms) == 5);
 *   static_assert(sizeof(struct open_parms) == 6);
 *   static_assert(sizeof(struct rw_parms) == 8);
 *   static_assert(sizeof(struct block_parms) == 6);
 */

uint8_t mlib_quiet;
uint8_t mlib_err;
uint8_t mlib_lastcmd;
uint8_t mlib_mlierr;

struct prodos_path mlib_path;

static struct create_parms parm_create = {
    .param_count = 7, .pathname = &mlib_path, .access = ACCESS_UNLOCKED,
};
static struct path_parms parm_pathonly = { .param_count = 1, .pathname = &mlib_path };
/* No routine of the library renames a file. The new name is the
 * parsed input buffer at $0200. */
static struct rename_parms parm_rename = {
    .param_count = 2, .pathname = &mlib_path, .new_pathname = (void *)0x0200,
};
static struct file_info_parms parm_info = { .pathname = &mlib_path };
static struct eof_parms parm_eof = { .param_count = 2 };
static struct open_parms parm_open = {
    .param_count = 3, .pathname = &mlib_path, .io_buffer = MLIB_IOBUF,
};
/* No routine of the library sets a newline mode. */
static struct newline_parms parm_newline = {
    .param_count = 3, .enable_mask = 0x7F, .newline_char = 0x0D,
};
struct rw_parms parm_rw = { .param_count = 4 };
static struct close_parms parm_close = { .param_count = 1 };
/* sys_install sets unit_num to the unit ProDOS last used. */
static struct block_parms parm_block = { .param_count = 3, .data_buffer = MLIB_IOBUF };

/* Each MLI call's parameter block, by the low five bits of the call
 * number, from CREATE ($C0) to GET_BUF ($D3). */
static void *const PARM_TBL[20] = {
    &parm_create, &parm_pathonly, &parm_rename, &parm_info, &parm_info,
    &parm_eof, &parm_pathonly, &parm_pathonly, &parm_open, &parm_newline,
    &parm_rw, &parm_rw, &parm_close, &parm_close, &parm_eof, &parm_eof,
    &parm_eof, &parm_eof, &parm_eof, &parm_eof,
};

/* The MLI errors that have a game error of their own, and the game
 * error for each. APP_ERR_TBL's last entry is the game error for any
 * other MLI error. */
static const uint8_t MLI_ERR_TBL[19] = {
    0x28, 0x2B, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47,
    0x48, 0x49, 0x4B, 0x4C, 0x4D, 0x4E, 0x50, 0x53, 0x56,
};
static const uint8_t APP_ERR_TBL[20] = {
    0x03, 0x04, 0x10, 0x0C, 0x0C, 0x12, 0x06, 0x06, 0x07, 0x13,
    0x09, 0x11, 0x0D, 0x05, 0x02, 0x0A, 0x14, 0x0B, 0x0C, 0x08,
};

uint8_t mli_call(uint8_t call)
{
    uint8_t err = prodos_mli(call, PARM_TBL[call & 0x1F]);
    if (err == 0) {
        return 0;
    }
    mlib_mlierr = err;
    mlib_lastcmd = call;
    for (uint8_t i = 0; i < sizeof MLI_ERR_TBL; ++i) {
        if (MLI_ERR_TBL[i] == err) {
            return APP_ERR_TBL[i];
        }
    }
    return APP_ERR_TBL[sizeof MLI_ERR_TBL];
}

/* Closes the file that parm_close names. */
static uint8_t mli_close(void)
{
    return mli_call(MLI_CLOSE);
}

/* Closes every open file. */
static uint8_t close_all(void)
{
    parm_close.ref_num = 0;
    return mli_close();
}

void mlib_buzz(void)
{
    if (mlib_quiet & 0x80) {
        return;
    }
    for (uint8_t count = 0x20; count != 0; --count) {
        MON_WAIT(0x02);
        SPKR = 0;
        MON_WAIT(0x24);
        SPKR = 0;
    }
}

/* Records err as the result of the call, and on a failure buzzes twice
 * and closes every file. Returns err. */
static uint8_t epilogue(uint8_t err)
{
    mlib_err = err;
    if (err != 0) {
        mlib_buzz();
        mlib_buzz();
        close_all();
    }
    return err;
}

/* Copies path into mlib_path. A path of more than 65 characters runs
 * past the end of mlib_path, as it does in the original, which writes
 * over PARM_CREATE. */
static void get_pathname(const char *path)
{
    uint8_t n = 0;
    while (path[n] != 0) {
        mlib_path.text[n] = path[n];
        ++n;
    }
    mlib_path.length = n;
}

/* Gets the info of the file at mlib_path into parm_info. */
static uint8_t mli_get_info(void)
{
    parm_info.param_count = 10;
    return mli_call(MLI_GET_FILE_INFO);
}

/* Sets the info of the file at mlib_path from parm_info, with no
 * modification date, so that ProDOS records the current one. */
static uint8_t mli_set_info(void)
{
    parm_info.mod_date = 0;
    parm_info.mod_time = 0;
    parm_info.param_count = 7;
    return mli_call(MLI_SET_FILE_INFO);
}

/* Opens the file at mlib_path, which parm_info describes, if its type
 * is file_type and its access allows access, and gives its reference
 * number to parm_rw, parm_close, and parm_eof. */
static uint8_t check_open(uint8_t file_type, uint8_t access)
{
    if (file_type != parm_info.file_type) {
        return MLIB_ERR_WRONG_TYPE;
    }
    if ((access & parm_info.access) == 0) {
        return MLIB_ERR_ACCESS;
    }
    uint8_t err = mli_call(MLI_OPEN);
    if (err != 0) {
        return err;
    }
    parm_rw.ref_num = parm_open.ref_num;
    parm_close.ref_num = parm_open.ref_num;
    parm_eof.ref_num = parm_open.ref_num;
    return 0;
}

/* Opens the BIN file at mlib_path, which parm_info describes, and reads
 * it, or for FN_BSAVE writes it. A load goes to addr for FN_BLOAD_AT
 * and to the file's aux type otherwise, and reads the whole file. A
 * save writes len bytes from addr and then records addr as the aux
 * type and the bytes written as the EOF. Closes the file unless a
 * step fails. */
static uint8_t open_xfer(uint8_t access, uint8_t fn, void *addr, uint16_t len)
{
    uint8_t err = check_open(FILE_TYPE_BIN, access);
    if (err != 0) {
        return err;
    }
    parm_rw.data_buffer = fn >= FN_BLOAD_AT ? addr : (void *)parm_info.aux_type;
    if (fn != FN_BSAVE) {
        err = mli_call(MLI_GET_EOF);
        if (err != 0) {
            return err;
        }
        if (parm_eof.eof > 0xFFFF) {
            return MLIB_ERR_TOO_LONG;
        }
        len = (uint16_t)parm_eof.eof;
    }
    parm_rw.request_count = len;
    if (fn != FN_BSAVE) {
        err = mli_call(MLI_READ);
    } else {
        err = mli_call(MLI_WRITE);
        if (err != 0) {
            return err;
        }
        parm_info.aux_type = (uintptr_t)addr;
        err = mli_set_info();
        if (err != 0) {
            return err;
        }
        parm_eof.eof = parm_rw.trans_count;
        err = mli_call(MLI_SET_EOF);
    }
    if (err != 0) {
        return err;
    }
    return mli_close();
}

/* Loads the BIN file at path, at addr for FN_BLOAD_AT and at its aux
 * type otherwise. */
static uint8_t load_common(const char *path, uint8_t fn, void *addr)
{
    get_pathname(path);
    uint8_t err = mli_get_info();
    if (err == 0) {
        err = open_xfer(ACCESS_READ, fn, addr, 0);
    }
    return epilogue(err);
}

uint8_t mlib_bload(const char *path)
{
    return load_common(path, FN_BLOAD, nullptr);
}

uint8_t mlib_bload_at(void *addr, const char *path)
{
    return load_common(path, FN_BLOAD_AT, addr);
}

uint8_t mlib_bsave(const void *addr, uint16_t len, const char *path)
{
    get_pathname(path);
    uint8_t err = mli_get_info();
    if (err != 0) {
        /* The original creates the file whatever the error was. */
        parm_create.aux_type = (uintptr_t)addr;
        parm_create.file_type = FILE_TYPE_BIN;
        parm_create.access = ACCESS_UNLOCKED;
        parm_create.storage_type = STORAGE_SEEDLING;
        err = mli_call(MLI_CREATE);
        if (err == 0) {
            err = mli_get_info();
        }
    }
    if (err == 0) {
        err = open_xfer(ACCESS_WRITE, FN_BSAVE, (void *)addr, len);
    }
    return epilogue(err);
}

/* TODO: compiler bug. Each program's linker script places the section
 * .mlib_jmp at $B700, where mlib.h declares mlib_jmp_run, and mlib.h
 * says why. */
struct jmp_instruction mlib_jmp [[c6502::section(".mlib_jmp")]] = { .opcode = 0x4C };

void mlib_jump_to(void *target)
{
    mlib_jmp.target = target;
    mlib_jmp_run();
}

/* Calls the program that the last load read, at its load address. */
static void call_loaded(void)
{
    mlib_jump_to(parm_rw.data_buffer);
}

uint8_t mlib_brun(const char *path)
{
    get_pathname(path);
    uint8_t err = mli_get_info();
    if (err == 0) {
        err = open_xfer(ACCESS_READ, FN_BRUN, nullptr, 0);
    }
    if (err != 0) {
        return epilogue(err);
    }
    /* A program that returns comes back here, and mlib_err keeps the
     * code of the call before this one. */
    call_loaded();
    return 0;
}

uint8_t mlib_set_prefix(const char *path)
{
    get_pathname(path);
    uint8_t err = mli_call(MLI_SET_PREFIX);
    if (err == 0) {
        parm_block.unit_num = GP_DEVNUM;
    }
    return epilogue(err);
}

uint8_t mlib_destroy(const char *path)
{
    get_pathname(path);
    return epilogue(mli_call(MLI_DESTROY));
}

void mlib_quit(void)
{
    close_all();
    mlib_jump_to(RESET_VEC);
}

/* Reads or writes block block of parm_block's unit. The MLI's error
 * goes to epilogue untranslated. */
static uint8_t block_io(uint8_t call, uint16_t block)
{
    parm_block.block_num = block;
    return epilogue(prodos_mli(call, &parm_block));
}

uint8_t mlib_read_block(uint16_t block)
{
    return block_io(MLI_READ_BLOCK, block);
}

uint8_t mlib_write_block(uint16_t block)
{
    return block_io(MLI_WRITE_BLOCK, block);
}

void mlib_set_unit(uint8_t unit)
{
    parm_block.unit_num = unit;
}

uint8_t mlib_parse_path(const char *path)
{
    get_pathname(path);
    return epilogue(0);
}
