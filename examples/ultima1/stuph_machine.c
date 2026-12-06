/*
    stuph_machine.c -- the library's machine layer: the calibrated
    delays, flipping and copying the hi-res pages, the sound switches,
    the loader that caches files on /RAM, finding the machine and its
    mouse card, the sound effects, and waiting for the vertical blank.

    Translates from STUPH: VDELAY, DELAY_SLOW, DELAY_256, VIEW_CLEAR,
    PAGE_FLIP, SOUND_SET, ACCEL_NUDGE, FILE_LOAD, FILE_LOAD_AT,
    LOAD_AUX_FLAG, RAM_PATH, RAM_NAME, PAGE_COPY, GS_SPEED, HAS_VBL,
    VBL_TICK, MOUSE_CN, MOUSE_N0, INT_PARM, INT_NUM, INT_HANDLER,
    INT_SRV, FW_BYTE, LIB_INIT, MOUSE_HOOK, MOUSE_SETMODE, MOUSE_CALL,
    LIB_SHUTDOWN, SPEED_RESTORE, SFX_TBL, SFX_PLAY, SFX_RAW, SFX_DRAIN,
    SFX_QUEUE, SFX_TICK, SFX_BLAT, SFX_SIREN, SFX_BUZZ, SFX_FADE,
    SFX_TONE, SFX_NOISE, SFX_RUMBLE, SFX_THUD, and FRAME_SYNC.

    A mouse card isn't read as a mouse. Its firmware's mode 8 raises an
    interrupt at each vertical blank and nothing else, and frame_sync()
    waits for the count that the interrupt handler decrements.

    Departures from the original:

    - C has no way to mask interrupts or to save and restore the flags,
      and a call through a function pointer can't pass arguments in A,
      X, and Y, which the mouse firmware's entry points take.
      CODE_STUBS holds the original's instructions for these as bytes,
      at a fixed address that resident.ld gives it ($1583, where the
      vector table was), and the functions declared with that address
      call them. TODO: c6502 has no intrinsic for SEI, CLI, or PHP/PLP,
      and no call through a pointer with register arguments. With them
      the stubs go away.
    - ProDOS takes the interrupt handler's address in INT_PARM, and the
      handler has to return with the carry clear. c6502 can't take the
      address of a function that returns its result in the carry, so
      resident.ld places int_handler at INT_HANDLER_ADDR, and INT_PARM
      holds that number.
    - INT_HANDLER starts with CLD. The compiled code never sets the
      decimal flag, so int_handler doesn't clear it.
    - MOUSE_HOOK returns through the firmware's SETMOUSE, and LIB_INIT
      stops looking at the other slots when the firmware returns with
      the zero flag clear. lib_init() stops at the first mouse card it
      hooks, which assumes that SETMOUSE returns that way. This isn't
      verified against the firmware's listing.
    - FILE_LOAD and FILE_LOAD_AT differ in LOAD_AUX_FLAG, which is the
      parameter at_aux of load_cached(), and FILE_LOAD_AT patches its
      address into the inline arguments of its call, which is the
      parameter addr.
    - SFX_PLAY dispatches through SFX_TBL with an RTS, and here it's a
      switch. The effects start with the caller's X, which SFX_FADE
      uses as the length of its first period. sfx_fade() starts that
      period from its count, $FB.
    - SFX_THUD and SFX_RUMBLE patch the operand of a BIT, which reads
      DRIVE_OFF for SFX_RUMBLE and KBD for SFX_THUD. Reading KBD does
      nothing, so noise() reads DRIVE_OFF only when nudge is set.
    - The delay loops count the same passes as the original's, but
      their cycles per pass are the compiler's.
*/
#include "stuph.h"

/* ---- The code stubs ---------------------------------------------------- */

uint8_t CODE_STUBS [[c6502::section(".code_stubs")]][17] = {
    0x78, 0x60,             /* $1583 cpu_sei:      SEI; RTS */
    0x58, 0x60,             /* $1585 cpu_cli:      CLI; RTS */
    0x08, 0x78, 0x68, 0x60, /* $1587 cpu_mask_irq: PHP; SEI; PLA; RTS */
    0x48, 0x28, 0x60,       /* $158B cpu_restore:  PHA; PLP; RTS */
    0x6C, 0x2A, 0x00,       /* $158E mouse_fw_jump: JMP (ZP_FW_PTR) */
    0x4C, 0x00, 0xC4,       /* $1591 serve_mouse:  JMP $C400 (patched) */
};
[[c6502::zp_abi, c6502::address(0x1583)]] void cpu_sei(void);
[[c6502::zp_abi, c6502::address(0x1585)]] void cpu_cli(void);
/* Masks interrupts and returns the flags from before, which
 * cpu_restore() puts back. */
[[c6502::zp_abi, c6502::address(0x1587)]] uint8_t cpu_mask_irq(void);
[[c6502::zp_abi, c6502::address(0x158B)]] void cpu_restore(uint8_t flags [[c6502::in_a]]);
/* Jumps to the mouse firmware's entry at ZP_FW_PTR with the firmware's
 * registers: arg in A, $Cn in X, and $n0 in Y. */
[[c6502::zp_abi, c6502::address(0x158E)]]
void mouse_fw_jump(uint8_t arg [[c6502::in_a]], uint8_t cn [[c6502::in_x]], uint8_t n0 [[c6502::in_y]]);
/* Calls the firmware's SERVEMOUSE, whose address mouse_hook() writes
 * into the stub's operand. */
[[c6502::zp_abi, c6502::address(0x1591)]] void serve_mouse(void);
constexpr uint8_t SERVE_MOUSE_OPERAND = 15;

/* The firmware entry mouse_fw_jump() jumps through. */
extern uint16_t ZP_FW_PTR [[c6502::address(0x2A)]];

/* ---- Machine state ------------------------------------------------------- */

/* Bit 6 set when the machine isn't a IIgs. On a IIgs, bit 7 of CYAREG
 * as lib_init() found it. */
static uint8_t gs_speed = 0xFF;
/* $FF when RDVBL can be read. */
static uint8_t has_vbl;
/* Decremented by every vertical-blank interrupt. */
static volatile uint8_t vbl_tick;
/* The mouse card's firmware page, $Cn, and its slot times 16, $n0, or
 * 0 when there's no card. */
static uint8_t mouse_cn = 0xC0;
static uint8_t mouse_n0;

/* Where resident.ld places int_handler. */
constexpr uint16_t INT_HANDLER_ADDR = 0x1594;

/* The parameter block of the MLI's ALLOC_INTERRUPT and
 * DEALLOC_INTERRUPT. ALLOC_INTERRUPT returns the interrupt's number in
 * int_num, which DEALLOC_INTERRUPT takes. */
static struct {
    uint8_t param_count;
    uint8_t int_num;
    uint16_t handler;
} int_parm = {2, 0, INT_HANDLER_ADDR};

static bool is_iigs(void)
{
    return !(gs_speed & 0x40);
}

/* ---- Delays ---------------------------------------------------------------- */

void vdelay(uint8_t units)
{
    if (is_iigs()) {
        uint8_t speed = CYAREG & 0x9F;
        CYAREG = speed & 0x7F;
        delay_256(units);
        CYAREG = speed;
    } else {
        (void)DRIVE_OFF;
        delay_256(units);
    }
}

/* Slows an accelerator board, then waits as delay_256() does. */
static void delay_slow(uint8_t count)
{
    (void)DRIVE_OFF;
    delay_256(count);
}

void delay_256(uint8_t count)
{
    do {
        uint8_t n = count;
        [[c6502::keep]] for (; --n;) {
        }
    } while (--count);
}

/* ---- The hi-res pages ------------------------------------------------------- */

void view_clear(void)
{
    for (uint8_t y = 8; y < 0x98; y++) {
        uint8_t *row = (uint8_t *)(HGR_ROW_LO[y] | (HGR_ROW_HI[y] ^ ZP_PAGE_XOR) << 8);
        for (uint8_t x = 0x26; x != 0; x--)
            row[x] = 0x80;
    }
}

void page_flip(void)
{
    frame_sync();
    if (ZP_PAGE_XOR == 0)
        (void)TXTPAGE1;
    else
        (void)TXTPAGE2;
    ZP_PAGE_XOR ^= ZP_PAGE_TGL;
    (void)TXTCLR;
    while (sfx_drain()) {
    }
}

void page_copy(void)
{
    uint8_t *dst = (uint8_t *)((0x20 ^ ZP_PAGE_XOR) << 8);
    const uint8_t *src = (const uint8_t *)((0x20 ^ ZP_PAGE_XOR ^ ZP_PAGE_TGL) << 8);
    for (uint16_t i = 0; i < 0x2000; i++)
        dst[i] = src[i];
}

/* ---- The sound switches ------------------------------------------------------- */

uint8_t sound_set(uint8_t on)
{
    uint8_t flag = on != 0 ? 0xFF : 0x00;
    sound_on = flag;
    if (is_iigs()) {
        uint8_t speed = CYAREG & 0x1F;
        CYAREG = on != 0 ? speed | 0x80 : speed;
    }
    return flag;
}

void accel_nudge(void)
{
    if (!(sound_on & 0x80))
        (void)DRIVE_OFF;
}

/* ---- Loading through the /RAM cache -------------------------------------------- */

/* "/RAM/" and the bare name after it, a zero-terminated path. The name
 * has room for 15 characters and the zero, as the original's 16 bytes
 * do. */
static char ram_path[5 + 16] = "/RAM/";

/* Loads the file named in mlib_path at its own address (at_aux) or at
 * addr, as file_load() and file_load_at() describe. */
static uint8_t load_cached(bool at_aux, void *addr)
{
    char *ram_name = ram_path + 5;
    uint8_t len = mlib_path.length;
    ram_name[len] = 0;
    for (uint8_t i = 0; i < len; i++)
        ram_name[i] = mlib_path.text[i];

    uint8_t quiet = mlib_quiet;
    mlib_quiet = 0xFF;
    bool big = (GP_MACHID & 0x30) == 0x30;
    uint8_t err = 0;
    if (!big || mlib_bload(ram_path) != 0) {
        err = at_aux ? mlib_bload(ram_name) : mlib_bload_at(addr, ram_name);
        if (err == 0 && big) {
            err = mlib_bsave(parm_rw.data_buffer, parm_rw.trans_count, ram_path);
            if (err == MLIB_ERR_VOLUME_FULL) {
                mlib_destroy(ram_path);
                err = 0;
            }
        }
    }
    mlib_quiet = quiet;
    return err;
}

uint8_t file_load(void)
{
    return load_cached(true, nullptr);
}

uint8_t file_load_at(void *addr)
{
    return load_cached(false, addr);
}

/* ---- The interrupt handler and the machine's setup ------------------------------- */

/* Acknowledges the mouse card's interrupt and counts it. Returns false,
 * the carry clear, which tells ProDOS the interrupt was handled. */
[[c6502::section(".int_handler"), c6502::return_bool_in_carry]] bool int_handler(void)
{
    serve_mouse();
    vbl_tick--;
    return false;
}

/* Returns the byte at offset in the mouse card's firmware page. */
static uint8_t fw_byte(uint8_t offset)
{
    return ((const volatile uint8_t *)(mouse_cn << 8))[offset];
}

/* Calls the mouse firmware's routine whose address's low byte is at
 * offset of its page, with arg in A, and interrupts masked. */
static void mouse_call(uint8_t offset, uint8_t arg)
{
    cpu_sei();
    ZP_FW_PTR = fw_byte(offset) | mouse_cn << 8;
    mouse_fw_jump(arg, mouse_cn, mouse_n0);
}

/* Sets the mouse card's mode with its firmware's SETMOUSE. */
static void mouse_setmode(uint8_t mode)
{
    mouse_call(0x12, mode);
}

/* Takes a ProDOS interrupt for the mouse card, points serve_mouse at
 * the firmware's SERVEMOUSE, and starts the card in mode 8, an
 * interrupt at each vertical blank. */
static void mouse_hook(void)
{
    if (mouse_n0 == 0)
        return;
    int_parm.param_count = 2;
    prodos_mli(0x40, &int_parm);
    uint8_t serve = fw_byte(0x13);
    CODE_STUBS[SERVE_MOUSE_OPERAND] = serve;
    CODE_STUBS[SERVE_MOUSE_OPERAND + 1] = mouse_cn;
    /* INITMOUSE, with SERVEMOUSE's low byte in A as the original leaves
     * it. */
    mouse_call(0x19, serve);
    mouse_setmode(8);
}

/* Puts a IIgs back at the speed lib_init() found. */
static void speed_restore(void)
{
    if (is_iigs())
        CYAREG = (CYAREG & 0x1F) | gs_speed;
}

void lib_init(void)
{
    cpu_sei();
    speed_restore();
    has_vbl = 0;
    ZP_INVERSE = 0;
    for (uint8_t cn = 0xC7; cn >= 0xC1; cn--) {
        const volatile uint8_t *fw = (const volatile uint8_t *)(cn << 8);
        if (fw[0x0C] == 0x20 && fw[0x11] == 0x00 && fw[0xFB] == 0xD6) {
            mouse_cn = cn;
            mouse_n0 = (uint8_t)(cn << 4);
            mouse_hook();
            break;
        }
    }
    uint8_t subid = ROM_SUBID;
    if (ROM_MACHID == 0x06 && subid >= 0xE0 && subid < 0xF0) {
        has_vbl = 0xFF;
        /* Only an $E0 ROM can be a IIgs's. */
        if (subid == 0xE0 && !MON_IDROUTINE()) {
            uint8_t speed = CYAREG;
            gs_speed = speed & 0x80;
            CYAREG = (speed & 0x9F) | 0x80;
        }
    }
    ZP_KEY_CNT = 0;
    ZP_SFX_CNT = 0;
    ZP_PAGE_XOR = 0;
    ZP_PAGE_TGL = 0;
    cpu_cli();
    (void)HIRES;
    (void)TXTPAGE2;
    (void)MIXCLR;
}

void lib_shutdown(void)
{
    (void)ROMIN;
    win_full();
    MON_HOME();
    MON_INIT();
    if (mouse_n0 != 0) {
        mouse_setmode(0);
        mouse_n0 = 0;
        int_parm.param_count = 1;
        prodos_mli(0x41, &int_parm);
    }
    speed_restore();
}

/* ---- Sound effects ----------------------------------------------------------- */

/* Clicks the speaker and slows an accelerator board. */
static void click(void)
{
    (void)SPKR;
    (void)DRIVE_OFF;
}

/* SFX_TICK and SFX_BLAT: count clicks, each after a delay_slow() of
 * period. */
static void sfx_clicks(uint8_t count, uint8_t period)
{
    do {
        delay_slow(period);
        (void)SPKR;
    } while (--count);
}

/* SFX_SIREN and SFX_BUZZ: two voices, one of period p1 and one of
 * period 1, sweep toward each other until the second reaches 27, and
 * back. Each step plays reps pairs of clicks. */
static void sfx_voices(uint8_t p1, uint8_t reps)
{
    uint8_t p2 = 1;
    do {
        uint8_t n = reps;
        do {
            uint8_t x = p1;
            [[c6502::keep]] for (; --x;) {
            }
            click();
            x = p2;
            [[c6502::keep]] for (; --x;) {
            }
            click();
        } while (--n);
        p1--;
        p2++;
    } while (p2 != 0x1B);
    do {
        uint8_t n = reps;
        do {
            uint8_t x = p1;
            [[c6502::keep]] for (; --x;) {
            }
            click();
            x = p2;
            [[c6502::keep]] for (; --x;) {
            }
            click();
        } while (--n);
        p1++;
        p2--;
    } while (p2 != 0);
}

/* SFX_FADE: 251 clicks whose period, counted up to 256, grows as the
 * count falls. */
static void sfx_fade(void)
{
    uint8_t count = 0xFB;
    do {
        uint8_t x = count;
        [[c6502::keep]] for (; ++x;) {
        }
        click();
    } while (--count);
}

/* SFX_TONE: 160 clicks, the period falling from 160 to 1. */
static void sfx_tone(void)
{
    uint8_t period = 0xA0;
    do {
        uint8_t x = period;
        [[c6502::keep]] for (; --x;) {
        }
        click();
    } while (--period);
}

/* SFX_NOISE: clicks with random periods whose floor falls from $E0 to
 * $40. */
static void sfx_noise(void)
{
    uint8_t floor = 0xE0;
    do {
        uint8_t x = rnd() | floor;
        [[c6502::keep]] for (; --x;) {
        }
        click();
    } while (--floor >= 0x40);
}

/* SFX_RUMBLE and SFX_THUD: count clicks with random periods, nudging an
 * accelerator only when nudge is set. */
static void sfx_hiss(uint8_t count, bool nudge)
{
    do {
        uint8_t x = rnd();
        [[c6502::keep]] for (; --x;) {
        }
        (void)SPKR;
        if (nudge)
            (void)DRIVE_OFF;
    } while (--count);
}

/* Plays effect with interrupts masked, so that the mouse card's
 * interrupt can't change its pitch. */
static void sfx_raw(uint8_t effect)
{
    uint8_t flags = cpu_mask_irq();
    switch (effect) {
    case SFX_THUD:
        sfx_hiss(0x08, false);
        break;
    case SFX_RUMBLE:
        sfx_hiss(0xFF, true);
        break;
    case SFX_NOISE:
        sfx_noise();
        break;
    case SFX_BUZZ:
        sfx_voices(0xE0, 0x06);
        break;
    case SFX_TONE:
        sfx_tone();
        break;
    case SFX_SIREN:
        sfx_voices(0x40, 0x40);
        break;
    case SFX_FADE:
        sfx_fade();
        break;
    case SFX_TICK:
        sfx_clicks(0x10, 0x30);
        break;
    case SFX_BLAT:
        sfx_clicks(0x32, 0x17);
        break;
    }
    cpu_restore(flags);
}

void sfx_play(uint8_t effect)
{
    if ((effect & 1) || effect > SFX_BLAT || sfx_on == 0)
        return;
    if (sound_on != 0 && is_iigs()) {
        uint8_t speed = CYAREG & 0x1F;
        CYAREG = speed;
        sfx_raw(effect);
        CYAREG = speed | 0x80;
    } else {
        sfx_raw(effect);
    }
}

bool sfx_drain(void)
{
    if (ZP_SFX_CNT == 0)
        return false;
    uint8_t effect = ZP_SFX_Q[0];
    for (uint8_t i = 1; i < 4; i++)
        ZP_SFX_Q[i - 1] = ZP_SFX_Q[i];
    sfx_play(effect);
    return --ZP_SFX_CNT != 0;
}

void sfx_queue(uint8_t effect)
{
    uint8_t tail = ZP_SFX_CNT;
    if (tail != 0) {
        if (ZP_SFX_Q[tail - 1] == SFX_THUD)
            tail--;
        if (tail >= 4) {
            sfx_drain();
            tail = ZP_SFX_CNT;
        }
    }
    ZP_SFX_Q[tail] = effect;
    ZP_SFX_CNT++;
}

/* ---- Frame synchronization ------------------------------------------------------ */

void frame_sync(void)
{
    key_poll();
    if (mouse_n0 != 0) {
        uint8_t tick = vbl_tick;
        do
            key_poll();
        while (tick == vbl_tick);
    } else if (has_vbl != 0) {
        while (!(RDVBL & 0x80)) {
        }
        while (RDVBL & 0x80) {
        }
    }
}
