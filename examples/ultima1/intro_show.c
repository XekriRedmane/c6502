/*
    intro_show.c -- U1.INTRO's cold start, the show script that runs one
    pass of the title sequence after another, the frame loop that calls
    the actors, the keyboard, the score that flashes the castle's
    windows, the caption panels, and the dissolve back to the logo
    screen.

    A pass saves page 1 to HGR_SAVE, runs a lead-in of $25 frames, adds
    one to INTRO_FLAG, and runs steps 0, 1, 2, and 4 of the show, each a
    caption panel and a number of frames. Then it dissolves the logo
    screen on page 2 into page 1, puts the saved picture back on page 1
    behind page 2, and waits about five seconds for a key. Any key but
    ESC runs MI.U1, and ESC pauses until the next key.

    U1.INTRO, u1intro.asm: INTRO_ENTRY, INTRO_COLD, INTRO_REPLAY,
    HGR_LINE_LO, HGR_LINE_HI, STEP_IMG_PTRS, FLASH_POS, the V_ variables,
    KEY_CHECK, KEY_LAUNCH, PENNANT_SWAP, SCORE_BEAT, ANIM_STEP,
    ANIM_RUN, SET_STEP, FRAME_DELAY, DELAY_A, NULL_HOOK, and DISSOLVE.

    Departures from the original:

    - intro_cold is at $0800, where the file library's BRUN enters the
      program, and INTRO_ENTRY's JMP to it isn't needed.
      INTRO_REPLAY_VEC, a JMP to INTRO_REPLAY at $0803 and an RTS at
      $0806, isn't kept, since nothing jumps to either.
    - HGR_LINE_LO and HGR_LINE_HI are HGR_LINE, a table of pointers.
      The line's byte in HGR_SAVE is SAVE_OFFSET above it, where the
      original adds $70 to the high byte.
    - PENNANT_UP, PENNANT_DN, and STAR_BYTE are bytes of page 1, which
      the C reaches as lines and columns through HGR_LINE, since c6502
      rejects an object at an address inside HGR1.
    - set_step finds the caption panels as ART_BASE's rows, $535 bytes
      apart, and doesn't read STEP_IMG_PTRS.
    - SCORE_BEAT reads its rhythm track from ZP_STREAM, which points
      into page $09 of the original and steps only its low byte, so the
      track is the 256 bytes of that page. They are the end of
      HGR_LINE_HI, the tables from STEP_IMG_PTRS to STRIP_SEQ, the V_
      variables, and the first 26 bytes of STRIP_DRAW's code.
      INTRO_TABLES is that page as loaded, and the actors read their
      tables from it, as the original's do. score_pos is ZP_STREAM's
      low byte. The V_ variables are the struct anim_state, whose
      fields are in the original's order, and score_beat reads the 19
      bytes at $D3-$E5 from it, so that the beats there follow the
      actors' state as the original's do. INTRO_TABLES keeps zeros in
      their place.
    - SPARKLE calls ANIM_RUN for one frame when the castle sweep ends,
      after it has written an RTS over its own first byte, and ANIM_RUN
      calls SPARKLE. c6502 rejects recursion, so sparkle calls
      anim_run_without_sparkle, the same frame loop without SPARKLE in
      its list, which is what the original's nested ANIM_RUN runs.
    - The delay loops of FRAME_DELAY, DELAY_A, and the key click count
      the same passes as the original's, but the time a pass takes is
      whatever this compiler's code takes. The original's DELAY_A with
      a count of 0 borrows on its first subtraction and runs one pass
      fewer in each of its first two inner loops, and the C runs the
      full 256.
    - After KEY_LAUNCH returns from an ESC pause in the attract wait,
      the original's next DELAY_A starts from the key code that ended
      the pause, which KEY_LAUNCH leaves in A, and every later one from
      0. The C passes 0 every time.
*/
#include <stddef.h>

#include "intro.h"

/* The keys that KEY_CHECK handles, as KBD reads them, with bit 7 set. */
constexpr uint8_t KEY_K = 0xCB;
constexpr uint8_t KEY_CTRL_AT = 0x80;
constexpr uint8_t KEY_ESC = 0x9B;

uint8_t *const HGR_LINE[192] = {
    HGR1 + 0x0000, HGR1 + 0x0400, HGR1 + 0x0800, HGR1 + 0x0C00, HGR1 + 0x1000, HGR1 + 0x1400,
    HGR1 + 0x1800, HGR1 + 0x1C00, HGR1 + 0x0080, HGR1 + 0x0480, HGR1 + 0x0880, HGR1 + 0x0C80,
    HGR1 + 0x1080, HGR1 + 0x1480, HGR1 + 0x1880, HGR1 + 0x1C80, HGR1 + 0x0100, HGR1 + 0x0500,
    HGR1 + 0x0900, HGR1 + 0x0D00, HGR1 + 0x1100, HGR1 + 0x1500, HGR1 + 0x1900, HGR1 + 0x1D00,
    HGR1 + 0x0180, HGR1 + 0x0580, HGR1 + 0x0980, HGR1 + 0x0D80, HGR1 + 0x1180, HGR1 + 0x1580,
    HGR1 + 0x1980, HGR1 + 0x1D80, HGR1 + 0x0200, HGR1 + 0x0600, HGR1 + 0x0A00, HGR1 + 0x0E00,
    HGR1 + 0x1200, HGR1 + 0x1600, HGR1 + 0x1A00, HGR1 + 0x1E00, HGR1 + 0x0280, HGR1 + 0x0680,
    HGR1 + 0x0A80, HGR1 + 0x0E80, HGR1 + 0x1280, HGR1 + 0x1680, HGR1 + 0x1A80, HGR1 + 0x1E80,
    HGR1 + 0x0300, HGR1 + 0x0700, HGR1 + 0x0B00, HGR1 + 0x0F00, HGR1 + 0x1300, HGR1 + 0x1700,
    HGR1 + 0x1B00, HGR1 + 0x1F00, HGR1 + 0x0380, HGR1 + 0x0780, HGR1 + 0x0B80, HGR1 + 0x0F80,
    HGR1 + 0x1380, HGR1 + 0x1780, HGR1 + 0x1B80, HGR1 + 0x1F80, HGR1 + 0x0028, HGR1 + 0x0428,
    HGR1 + 0x0828, HGR1 + 0x0C28, HGR1 + 0x1028, HGR1 + 0x1428, HGR1 + 0x1828, HGR1 + 0x1C28,
    HGR1 + 0x00A8, HGR1 + 0x04A8, HGR1 + 0x08A8, HGR1 + 0x0CA8, HGR1 + 0x10A8, HGR1 + 0x14A8,
    HGR1 + 0x18A8, HGR1 + 0x1CA8, HGR1 + 0x0128, HGR1 + 0x0528, HGR1 + 0x0928, HGR1 + 0x0D28,
    HGR1 + 0x1128, HGR1 + 0x1528, HGR1 + 0x1928, HGR1 + 0x1D28, HGR1 + 0x01A8, HGR1 + 0x05A8,
    HGR1 + 0x09A8, HGR1 + 0x0DA8, HGR1 + 0x11A8, HGR1 + 0x15A8, HGR1 + 0x19A8, HGR1 + 0x1DA8,
    HGR1 + 0x0228, HGR1 + 0x0628, HGR1 + 0x0A28, HGR1 + 0x0E28, HGR1 + 0x1228, HGR1 + 0x1628,
    HGR1 + 0x1A28, HGR1 + 0x1E28, HGR1 + 0x02A8, HGR1 + 0x06A8, HGR1 + 0x0AA8, HGR1 + 0x0EA8,
    HGR1 + 0x12A8, HGR1 + 0x16A8, HGR1 + 0x1AA8, HGR1 + 0x1EA8, HGR1 + 0x0328, HGR1 + 0x0728,
    HGR1 + 0x0B28, HGR1 + 0x0F28, HGR1 + 0x1328, HGR1 + 0x1728, HGR1 + 0x1B28, HGR1 + 0x1F28,
    HGR1 + 0x03A8, HGR1 + 0x07A8, HGR1 + 0x0BA8, HGR1 + 0x0FA8, HGR1 + 0x13A8, HGR1 + 0x17A8,
    HGR1 + 0x1BA8, HGR1 + 0x1FA8, HGR1 + 0x0050, HGR1 + 0x0450, HGR1 + 0x0850, HGR1 + 0x0C50,
    HGR1 + 0x1050, HGR1 + 0x1450, HGR1 + 0x1850, HGR1 + 0x1C50, HGR1 + 0x00D0, HGR1 + 0x04D0,
    HGR1 + 0x08D0, HGR1 + 0x0CD0, HGR1 + 0x10D0, HGR1 + 0x14D0, HGR1 + 0x18D0, HGR1 + 0x1CD0,
    HGR1 + 0x0150, HGR1 + 0x0550, HGR1 + 0x0950, HGR1 + 0x0D50, HGR1 + 0x1150, HGR1 + 0x1550,
    HGR1 + 0x1950, HGR1 + 0x1D50, HGR1 + 0x01D0, HGR1 + 0x05D0, HGR1 + 0x09D0, HGR1 + 0x0DD0,
    HGR1 + 0x11D0, HGR1 + 0x15D0, HGR1 + 0x19D0, HGR1 + 0x1DD0, HGR1 + 0x0250, HGR1 + 0x0650,
    HGR1 + 0x0A50, HGR1 + 0x0E50, HGR1 + 0x1250, HGR1 + 0x1650, HGR1 + 0x1A50, HGR1 + 0x1E50,
    HGR1 + 0x02D0, HGR1 + 0x06D0, HGR1 + 0x0AD0, HGR1 + 0x0ED0, HGR1 + 0x12D0, HGR1 + 0x16D0,
    HGR1 + 0x1AD0, HGR1 + 0x1ED0, HGR1 + 0x0350, HGR1 + 0x0750, HGR1 + 0x0B50, HGR1 + 0x0F50,
    HGR1 + 0x1350, HGR1 + 0x1750, HGR1 + 0x1B50, HGR1 + 0x1F50, HGR1 + 0x03D0, HGR1 + 0x07D0,
    HGR1 + 0x0BD0, HGR1 + 0x0FD0, HGR1 + 0x13D0, HGR1 + 0x17D0, HGR1 + 0x1BD0, HGR1 + 0x1FD0,
};

const struct intro_tables INTRO_TABLES = {
    .hgr_line_hi_end = {
        0x27, 0x2B, 0x2F, 0x33, 0x37, 0x3B, 0x3F, 0x20, 0x24, 0x28, 0x2C, 0x30,
        0x34, 0x38, 0x3C, 0x20, 0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x21,
        0x25, 0x29, 0x2D, 0x31, 0x35, 0x39, 0x3D, 0x21, 0x25, 0x29, 0x2D, 0x31,
        0x35, 0x39, 0x3D, 0x22, 0x26, 0x2A, 0x2E, 0x32, 0x36, 0x3A, 0x3E, 0x22,
        0x26, 0x2A, 0x2E, 0x32, 0x36, 0x3A, 0x3E, 0x23, 0x27, 0x2B, 0x2F, 0x33,
        0x37, 0x3B, 0x3F, 0x23, 0x27, 0x2B, 0x2F, 0x33, 0x37, 0x3B, 0x3F, 0x20,
        0x24, 0x28, 0x2C, 0x30, 0x34, 0x38, 0x3C, 0x20, 0x24, 0x28, 0x2C, 0x30,
        0x34, 0x38, 0x3C, 0x21, 0x25, 0x29, 0x2D, 0x31, 0x35, 0x39, 0x3D, 0x21,
        0x25, 0x29, 0x2D, 0x31, 0x35, 0x39, 0x3D, 0x22, 0x26, 0x2A, 0x2E, 0x32,
        0x36, 0x3A, 0x3E, 0x22, 0x26, 0x2A, 0x2E, 0x32, 0x36, 0x3A, 0x3E, 0x23,
        0x27, 0x2B, 0x2F, 0x33, 0x37, 0x3B, 0x3F, 0x23, 0x27, 0x2B, 0x2F, 0x33,
        0x37, 0x3B, 0x3F,
    },
    .step_img_ptrs = {ART_BASE[0], ART_BASE[1], ART_BASE[2], ART_BASE[3], ART_BASE[4]},
    .flash_pos = {
        {0x05, 0x01},
        {0x07, 0x18},
        {0x0A, 0x09},
        {0x0E, 0x04},
        {0x17, 0x17},
        {0x1C, 0x10},
        {0x25, 0x08},
    },
    .strip_ptrs = {
        ART_STRIPS[0], ART_STRIPS[1], ART_STRIPS[2], ART_STRIPS[3],
        ART_STRIPS[4], ART_STRIPS[5], ART_STRIPS[6],
    },
    .bird_ptrs = {
        ART_BIRD + 0x00, ART_BIRD + 0x50, ART_BIRD + 0x28, ART_BIRD + 0x3C, ART_BIRD + 0x50,
    },
    .banner_ptrs = {0x107E, 0x1057},
    .strip_seq = {
        0x00, 0x01, 0x00, 0x01, 0x02, 0x01, 0x00, 0x01,
        0x02, 0x03, 0x04, 0x03, 0x04, 0x03, 0x02, 0x01,
        0x00, 0x05, 0x06, 0x05, 0x06, 0x05, 0x06, 0xFF,
    },
    .strip_draw_code = {
        0xAD, 0xD3, 0x09, 0x18, 0x69, 0x06, 0x8D, 0x23, 0x0A, 0xAD, 0xD4, 0x09,
        0xAA, 0x18, 0x69, 0x12, 0x8D, 0x28, 0x0A, 0xBD, 0x07, 0x08, 0x85, 0x26,
        0x85, 0x06,
    },
};

/* The offset in INTRO_TABLES of the V_ variables, and of STEP_IMG_PTRS,
 * where each pass starts the track. */
constexpr uint8_t SCORE_VARS = offsetof(struct intro_tables, v_vars);
constexpr uint8_t SCORE_START = offsetof(struct intro_tables, step_img_ptrs);

struct anim_state anim;

/* The low byte of ZP_STREAM, the score's position in INTRO_TABLES. */
static uint8_t score_pos;

[[noreturn]] static void intro_replay(void);

/* Builds the artwork by running MAKE.INDATA, trying again until it
 * loads, seeds ZP_RAND, and runs the show. */
[[noreturn, c6502::section(".entry")]] void intro_cold(void) {
    __init_intro();
    INTRO_FLAG = 0;
    while (mlib_brun("MAKE.INDATA") != 0) {
    }
    ZP_RAND[0] = 0xC7;
    ZP_RAND[1] = 0x55;
    intro_replay();
}

/* Toggles the speaker twice, counting passes down to zero between the
 * toggles, a count of 0 meaning 256. */
void click(uint8_t passes) {
    (void)SPKR;
    [[c6502::keep]] for (uint8_t i = passes; --i;) {
    }
    (void)SPKR;
}

/* Handles a key, if one is waiting, with a click. K sets INTRO_FLAG to
 * 4 and ctrl-@ sets it to 16, and each clicks the speaker once more.
 * Any other key goes to key_launch. */
void key_check(void) {
    uint8_t key = KBD;
    if (!(key & 0x80))
        return;
    (void)KBDSTRB;
    click(0);
    if (key == KEY_K) {
        INTRO_FLAG = 4;
        (void)SPKR;
        return;
    }
    if (key == KEY_CTRL_AT) {
        INTRO_FLAG = 0x10;
        (void)SPKR;
        return;
    }
    key_launch(key);
}

/* Waits for the next key when key is ESC. For any other key, shows
 * page 2 and runs MI.U1, which doesn't return unless the load fails. */
void key_launch(uint8_t key) {
    if (key == KEY_ESC) {
        while (!(KBD & 0x80)) {
        }
        (void)KBDSTRB;
        return;
    }
    (void)TXTPAGE2;
    mlib_brun("MI.U1");
}

static void pennant_swap(uint8_t action) {
    if (!(action & 1))
        return;
    uint8_t *up = HGR_LINE[PENNANT_LINE];
    uint8_t *down = HGR_LINE[PENNANT_LINE + 1];
    for (uint8_t col = PENNANT_COL; col < PENNANT_COL + 2; col++) {
        uint8_t b = up[col];
        up[col] = down[col];
        down[col] = b;
    }
}

/* Plays one beat of the score. Bits 2-4 of the next byte of the track
 * are the beat's action, and bit 0 of the action flutters the pennant.
 * Once the castle sweep has ended, each byte also turns the star off
 * and steps ZP_RAND, and turns the star on when the new low byte is
 * $E8 or more. An action of 7 takes the next byte, and actions 0-6
 * flip bit 7 of one FLASH_POS spot's byte on three lines, the spot's
 * line and the lines above and below it. */
void score_beat(void) {
    uint8_t action;
    do {
        uint8_t pos = score_pos++;
        uint8_t beat = pos >= SCORE_VARS && pos < SCORE_VARS + sizeof anim
                           ? ((const uint8_t *)&anim)[pos - SCORE_VARS]
                           : ((const uint8_t *)&INTRO_TABLES)[pos];
        action = beat >> 2 & 7;
        pennant_swap(action);
        if (!(anim.first_pass & 0x80)) {
            uint8_t *star = &HGR_LINE[STAR_LINE][STAR_COL];
            *star &= 0x0D;
            uint8_t sum = ZP_RAND[0] + ZP_RAND[1];
            ZP_RAND[1] = ZP_RAND[0];
            ZP_RAND[0] = sum;
            if (sum >= 0xE8)
                *star |= 0x02;
        }
    } while (action == 7);
    uint8_t col = INTRO_TABLES.flash_pos[action][0];
    uint8_t line = INTRO_TABLES.flash_pos[action][1] - 1;
    for (uint8_t i = 0; i < 3; i++, line++)
        HGR_LINE[line][col] ^= 0x80;
}

/* Waits (count^2 + count) / 2 passes of a loop, a count of 0 meaning
 * 256. */
static void delay_a(uint8_t count) {
    (void)DRIVE_OFF;
    uint8_t outer = count;
    do {
        [[c6502::keep]] for (uint8_t inner = outer; --inner;) {
        }
    } while (--outer);
}

/* Paces each frame. The original's delay takes about 93 ms on a 1 MHz
 * machine. */
static void frame_delay(void) {
    delay_a(0xC0);
}

/* The empty slot in the list of actors. */
static void null_hook(void) {
}

/* Calls the actors that follow SPARKLE in the frame's list, and flips
 * anim.flip. */
static void frame_rest(void) {
    null_hook();
    wipe_step();
    score_beat();
    strip_on_beat();
    bird_fly();
    gate_glint();
    banner_gate();
    anim.flip = ~anim.flip;
}

/* Runs frames frames of the show, a count of 0 meaning 256. Each frame
 * handles the keyboard, waits, and calls every actor. An actor can
 * change anim.frame_ctr to end the run early or make it longer. */
void anim_run(uint8_t frames) {
    anim.frame_ctr = frames;
    do {
        key_check();
        frame_delay();
        if (sparkle_on)
            sparkle();
        frame_rest();
    } while (--anim.frame_ctr != 0);
}

/* Runs frames frames as anim_run does, with SPARKLE left out of the
 * list, for sparkle itself to call. */
void anim_run_without_sparkle(uint8_t frames) {
    anim.frame_ctr = frames;
    do {
        key_check();
        frame_delay();
        frame_rest();
    } while (--anim.frame_ctr != 0);
}

/* Makes step the show's step and paints its caption panel, at columns
 * 9-39 of lines $28-$52, on page 1 and in HGR_SAVE. */
void set_step(uint8_t step) {
    anim.step = step;
    for (uint8_t line = 0x28; line < 0x53; line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t col = 9; col < 40; col++) {
            uint8_t b = ART_BASE[step][line - 0x28][col - 9];
            screen[col] = b;
            screen[col + SAVE_OFFSET] = b;
        }
    }
}

/* Runs step of the show. */
static void anim_step(uint8_t step) {
    set_step(step);
    uint8_t frames;
    if (anim.step == STEP_FINALE)
        frames = 0xFF;
    else if (!sparkle_on)
        frames = 0x45;
    else
        frames = 0x95;
    anim_run(frames);
}

/*
    Dissolves the logo screen on page 2 into page 1, a pixel at a time.
    A 16-bit shift register with its taps at $B400 steps through every
    value but 0, and each value names a pixel. Its low 13 bits are the
    byte's offset in the page and its top 3 bits choose the bit, 0 for
    bit 7 through 7 for bit 0. The value 0 never comes up, so the first
    byte of the page is copied whole at the end. The register steps
    65,536 times, so 65,535 values come up once and $CBFF, the value
    after $FFFF, twice.
*/
static void dissolve(void) {
    uint16_t lfsr = 0xFFFF;
    uint16_t count = 0;
    do {
        bool feedback = lfsr & 1;
        lfsr >>= 1;
        if (feedback)
            lfsr ^= 0xB400;
        uint16_t offset = lfsr & 0x1FFF;
        uint8_t mask = 0x80 >> (lfsr >> 13);
        HGR1[offset] = (HGR1[offset] & ~mask) | (HGR2[offset] & mask);
    } while (++count != 0);
    HGR1[0] = HGR2[0];
}

/* Runs one pass of the show after another, as the comment at the top
 * of the file describes, and runs MI.U1 when a key other than ESC
 * comes. */
[[noreturn]] static void intro_replay(void) {
    for (;;) {
        score_pos = SCORE_START;
        /* The original's SEC and ROR, which set bit 7 and keep the
         * other bits, shifted, in the byte that the score reads. */
        anim.first_pass = 0x80 | anim.first_pass >> 1;
        bird_reset();
        anim.banner_col = 0xE8;
        anim.banner_line = 0x73;
        anim.strip_idx = 0;
        anim.banner_div3 = 0;
        anim.step = 0;
        anim.wipe_pause = 0;
        anim.div3 = 2;
        anim.glint_line = 0x82;
        anim.curtain_line = 0x6A;
        for (uint16_t i = 0; i < sizeof HGR_SAVE; i++)
            HGR_SAVE[i] = HGR1[i];
        anim.strip_x = 0x2C;
        anim.strip_line = 0x0B;
        strip_src_reset();
        anim.spark_phase = 0;
        anim.flip = 0;
        sparkle_on = false;
        anim_run(0x25);
        INTRO_FLAG++;
        anim.bird_phase = 0;
        bird_reset();

        anim_step(0);
        if (anim.first_pass & 0x80)
            sparkle_on = true;
        anim_step(1);
        anim_step(2);
        anim.wipe_line = 0x96;
        anim_step(STEP_FINALE);
        dissolve();

        (void)TXTPAGE2;
        for (uint16_t i = 0; i < sizeof HGR_SAVE; i++)
            HGR1[i] = HGR_SAVE[i];
        for (uint8_t line = 0x28; line < 0x53; line++)
            for (uint8_t col = 9; col < 40; col++)
                HGR_LINE[line][col] = 0;
        for (uint8_t line = 0x6B; line < 0x76; line++)
            for (uint8_t col = 0x1F; col < 0x22; col++)
                HGR_LINE[line][col] = 0;

        /* An ESC pause doesn't count as one of the 32 delays. */
        uint8_t delays = 0x20;
        while (delays != 0) {
            if (KBD & 0x80) {
                uint8_t key = KBD;
                (void)KBDSTRB;
                key_launch(key);
            } else {
                delay_a(0);
                delays--;
            }
        }
    }
}
