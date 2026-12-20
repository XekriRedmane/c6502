/*
    system_launcher.c -- U1.SYSTEM's launcher, which ProDOS runs at
    $2000. It shows the title banner, installs the file library at
    $B700, sets the ProDOS prefix to the directory U1.SYSTEM was run
    from, and runs the startup file, U1.INTRO.

    The file starts with the header of a ProDOS system program that
    takes a startup file. The header is a JMP, the bytes $EE $EE, the
    length of the startup pathname's buffer, and the buffer, which
    holds U1.INTRO's name. A program selector may write another
    pathname there before running the launcher. The page-one helpers,
    print_inline, go_reset, and launch_intro, run at $0100, at the
    bottom of the stack page, so that they're still there after the
    startup file loads over the launcher.

    U1.SYSTEM, main.nw chapter "Startup: U1.SYSTEM", sections "The
    system file header" through "Page-one helpers": SYS_ENTRY through
    LAUNCH_INTRO.

    Departures from the original:

    - The page-one helpers are in the section .text.page1, and the
      file library is system_mlib.c. ultima1.ld runs both where the
      original's copies run and loads them in the file after the
      launcher, as the original's file
      holds them, and sys_init and sys_install copy them with MON_MOVE
      from the addresses the linker gives (__page1_load and
      __mlib_load) as the original copies them from PAGE1_SRC and
      MLIB_SRC.
    - LAUNCH_INTRO runs in page one. launch_intro doesn't fit there
      with the other helpers, so it's in the section .text.page1.over,
      which ultima1.ld places in the region over, where the program
      can't run.
    - SYS_INIT masks interrupts (SEI) and stores the interpreter's
      version bytes before it resets the 6502 stack. sys_init masks
      them and stores the bytes after, since __c6502_reset_stack() has
      to be the first statement of its function.
    - SYS_INIT, SYS_BANNER, SYS_INSTALL, and SYS_STARTUP fall into each
      other. sys_init calls the other three in turn.
    - The startup pathname's buffer and the byte after it are
      sys_header.startup_path. The byte after the buffer is the first
      byte of PREFIX_BUF, which the original never uses except as the
      zero after a 63-character pathname. The rest of PREFIX_BUF is
      prefix, which holds the zero-terminated prefix where the original
      builds it at PREFIX_BUF+1.
    - GO_RESET jumps through RESET_VEC, and go_reset calls the library's
      mlib_jump_to, because c6502 can't link a call through a function
      pointer (mlib.h).
*/
#include "system.h"

/* The ProDOS system file header, after the JMP at $2000. ultima1.ld
 * places the section .sys_header at $2003. */
struct sys_header {
    uint8_t signature[2];      /* $EE $EE: the program takes a startup file */
    uint8_t buffer_length;     /* 64, the length byte and 63 characters */
    uint8_t startup_length;
    /* 63 characters, and room for the zero after a 63-character
     * pathname. */
    char startup_path[64];
};
static_assert(sizeof(struct sys_header) == 68);

struct sys_header sys_header [[c6502::section(".sys_header")]] = {
    .signature = { 0xEE, 0xEE },
    .buffer_length = 64,
    .startup_length = 8,
    .startup_path = "U1.INTRO",
};

static char prefix[65];

/* The bounds of the page-one helpers and of the file library in the
 * file, and where each runs, from ultima1.ld. */
extern uint8_t __page1_load[], __page1_load_end[], __page1_start[];
extern uint8_t __mlib_load[], __mlib_load_end[], __mlib_start[];

/* ---- The page-one helpers ------------------------------------------------ */

/* Prints the text that follows the JSR, setting bit 7 of each
 * character. A II+ can't show lowercase, so on a machine older than the
 * IIe lowercase letters are printed as uppercase. The helpers that read
 * a string after the JSR aren't in memory when launch_intro runs, so
 * print_inline pulls its return address and returns past the NUL
 * itself, as PRINT_INLINE does. */
[[c6502::section(".text.page1")]] void print_inline(
    const char *text [[c6502::inline_arg(text, self_contained)]])
{
    for (; *text != 0; ++text) {
        uint8_t c = *text | 0x80;
        if (ROM_MACHID != 0x06 && c >= 0xE0) {
            c &= 0xDF;
        }
        MON_COUT(c);
    }
}

/* Stops the machine by jumping to the warm-reset vector. */
[[noreturn, c6502::section(".text.page1")]] void go_reset(void)
{
    mlib_jump_to(RESET_VEC);
}

/* Runs the startup file. If it can't be loaded, or it returns, shows
 * the library's error code and stops the machine. */
[[noreturn, c6502::section(".text.page1.over")]] void launch_intro(void)
{
    uint8_t err = mlib_brun(sys_header.startup_path);
    MON_TABV(15);
    MON_CH = 7;
    print_inline("<< Startup Error #$   >>");
    MON_CH = 26;
    MON_PRBYTE(err);
    MON_CROUT();
    go_reset();
}

/* ---- The launcher -------------------------------------------------------- */

/* Shows the title banner. */
static void sys_banner(void)
{
    MON_TABV(7);
    MON_CH = 16;
    print_inline("________");
    MON_TABV(9);
    MON_CH = 16;
    print_inline("Ultima I");
    MON_TABV(10);
    MON_CH = 16;
    print_inline("________");
    MON_TABV(13);
    MON_CH = 7;
    print_inline("The First Age of Darkness");
    MON_TABV(23);
    MON_CH = 1;
    print_inline("Copyright 1986 by Origin Systems, Inc.");
}

/* Copies the file library to $B700, marks pages $B7-$B9 used in the
 * system bitmap so that ProDOS allocates no buffer over the library,
 * and makes the unit ProDOS last used the library's unit. On a 128K
 * machine it also sets the first two bytes of the auxiliary bank's
 * stack page to $FF. */
static void sys_install(void)
{
    MON_A1 = __mlib_load;
    MON_A2 = __mlib_load_end - 1;
    MON_A4 = __mlib_start;
    MON_MOVE(0);
    /* Each byte of the bitmap holds eight pages, the lowest in bit 7. */
    GP_BITMAP[0xB8 / 8] |= 0xC0;    /* $B8 and $B9 */
    GP_BITMAP[0xB7 / 8] |= 0x01;    /* $B7 */
    if ((GP_MACHID & 0x30) == 0x30) {
        SET_ALTZP = 0xFF;
        STACK_PAGE[0] = 0xFF;
        STACK_PAGE[1] = 0xFF;
        SET_STDZP = 0xFF;
    }
    mlib_set_unit(GP_DEVNUM);
}

/* Sets the ProDOS prefix if none is set and the startup pathname is
 * relative, saves the startup pathname in SAVED_PATH, and runs the
 * startup file. With no startup pathname, it prints "Can't find a
 * startup file." and stops the machine. */
[[noreturn]] static void sys_startup(void)
{
    uint8_t len = sys_header.startup_length;
    if (len == 0) {
        MON_TABV(15);
        MON_CH = 6;
        print_inline("Can't find a startup file.\r");
        go_reset();
    }
    sys_header.startup_path[len] = 0;
    mli_call(MLI_GET_PREFIX);
    if (mlib_path.length == 0 && (sys_header.startup_path[0] & 0x7F) != '/') {
        /* The prefix is the pathname ProDOS ran U1.SYSTEM from, up to
         * and including its last slash. A SYS_PATH of length 0 makes the
         * search go on from SYS_PATH[255], as the original's does. */
        uint8_t i = SYS_PATH[0];
        while ((SYS_PATH[i] & 0x7F) != '/' && --i != 0) {
        }
        if (i >= 2) {
            prefix[i] = 0;
            for (; i != 0; --i) {
                prefix[i - 1] = SYS_PATH[i];
            }
            mlib_set_prefix(prefix);
        }
    }
    SAVED_PATH[0] = len;
    for (uint8_t i = 0; i < len; ++i) {
        SAVED_PATH[i + 1] = sys_header.startup_path[i];
    }
    launch_intro();
}

/* Records the interpreter's version in the ProDOS global page, turns
 * off the 80-column firmware, resets the input and output hooks and
 * text mode, clears the screen, and copies the page-one helpers to
 * $0100. Then shows the banner, installs the library, and runs the
 * startup file. It has external linkage so that -O doesn't inline it
 * into sys_entry, which has to be a JMP of three bytes for the system
 * file header to start at $2003. */
[[noreturn]] void sys_init(void)
{
    __c6502_reset_stack();
    __c6502_sei();
    GP_IVERSION = 0x00;
    GP_IBAKVER = 0x01;
    MON_COUT(0x15);    /* Ctrl-U turns the 80-column firmware off */
    MON_SETKBD();
    MON_SETVID();
    MON_SETTXT();
    MON_HOME();
    MON_A1 = __page1_load;
    MON_A2 = __page1_load_end - 1;
    MON_A4 = __page1_start;
    MON_MOVE(0);
    sys_banner();
    sys_install();
    sys_startup();
}

/* The entry point at $2000, which ultima1.ld places with the section
 * .sys_entry. The system file header follows it. */
[[c6502::section(".sys_entry")]] void sys_entry(void)
{
    sys_init();
}
