/*
    intro_actors.c -- the actors of U1.INTRO's title sequence, which the
    frame loop calls once a frame. Each actor's own state determines
    whether it draws anything.

    SPARKLE reveals the castle one 6-by-18 patch a frame, sweeping down
    and to the left, and draws the gate's two panels when it's done.
    STRIP_ON_BEAT steps the horse at a random pace. In the finale
    (step 4), WIPE_STEP raises the sword a line a frame and then lowers
    the hand that holds it, BIRD_FLY flaps a bird across the sky while
    GATE_GLINT glimmers at the gate, and BANNER_GATE waves a banner
    across the picture and holds the step open until it has crossed.

    U1.INTRO, u1intro.asm: STRIP_PTRS, BIRD_PTRS, BANNER_PTRS,
    STRIP_SEQ, STRIP_DRAW, STRIP_SRC_RESET, STRIP_CASCADE, SPARKLE,
    STRIP_ON_BEAT, SKY_WIPE, WIPE_STEP, CURTAIN_DROP, BIRD_FLY,
    GATE_GLINT, FLAG_CLEAR, BIRD_RESET, BANNER_ROWS0, BANNER_ROWS1,
    BANNER_SCROLL, and BANNER_GATE.

    Departures from the original:

    - The original switches SPARKLE on and off by storing a JSR or an
      RTS over its first byte, and ANIM_STEP compares that byte with
      the RTS. Here sparkle_on is true while SPARKLE is on, and
      anim_run calls sparkle only then.
    - The stream pointers and the loop limits that the original stores
      into its own instructions are variables. STRIP_DRAW's stream
      pointer, which carries from one call to the next, is strip_src.
    - STRIP_PTRS isn't kept, since the horse's frames are ART_STRIPS's
      rows, $1C bytes apart. BANNER_PTRS isn't kept either, since
      BANNER_ROWS0 and BANNER_ROWS1 are the two frames of BANNER_ROWS.
    - SPARKLE draws the two gate panels with two copies of one loop,
      which here is draw_gate_panel, and calls anim_run_without_sparkle
      where the original calls ANIM_RUN (intro_show.c).
    - The click of GATE_GLINT's walk back up is click(248), which
      counts the 248 passes of the original's loop. The original reads
      the speaker with LDA there and with BIT elsewhere, and both are
      one read.
*/
#include "intro.h"

/* The order of the horse's frames. $FF ends the list, and the next
 * frame is the first again. */
static const uint8_t STRIP_SEQ[24] = {
    0x00, 0x01, 0x00, 0x01, 0x02, 0x01, 0x00, 0x01,
    0x02, 0x03, 0x04, 0x03, 0x04, 0x03, 0x02, 0x01,
    0x00, 0x05, 0x06, 0x05, 0x06, 0x05, 0x06, 0xFF,
};

/* The bird's frames in ART_BIRD. Only the first two are ever drawn. */
static const uint8_t *const BIRD_PTRS[5] = {
    ART_BIRD + 0x00, ART_BIRD + 0x50, ART_BIRD + 0x28, ART_BIRD + 0x3C, ART_BIRD + 0x50,
};

/* The banner's two frames, 13 lines of 3 columns, which BANNER_SCROLL
 * draws on alternate frames. */
static const uint8_t BANNER_ROWS[2][13][3] = {
    {
        {0x00, 0x30, 0x03},
        {0x00, 0x60, 0x03},
        {0x00, 0x80, 0x03},
        {0x80, 0x80, 0x03},
        {0x80, 0x30, 0x03},
        {0x80, 0x30, 0x03},
        {0x80, 0x78, 0x0D},
        {0x00, 0x38, 0x1E},
        {0x80, 0x38, 0x0B},
        {0x80, 0x2E, 0x03},
        {0x00, 0x7D, 0x07},
        {0x00, 0x0A, 0x05},
        {0x00, 0x49, 0x04},
    },
    {
        {0x80, 0x00, 0x0C},
        {0x00, 0x80, 0x0F},
        {0x00, 0x40, 0x0D},
        {0x00, 0x80, 0x0C},
        {0x00, 0x40, 0x0D},
        {0x00, 0x40, 0x0D},
        {0x00, 0x60, 0x37},
        {0x00, 0x60, 0x79},
        {0x00, 0x60, 0x2D},
        {0x00, 0x38, 0x0D},
        {0x00, 0x74, 0x1F},
        {0x00, 0x48, 0x24},
        {0x00, 0x28, 0x14},
    },
};

bool sparkle_on;

/* The next byte of the castle's art that strip_draw reads. */
static const uint8_t *strip_src;

/* Draws one 6-by-18 patch of the castle with its top left corner at
 * column anim.strip_x of line anim.strip_line, from strip_src. A
 * column past the right edge isn't stored, but its byte is still read,
 * so that the stream keeps its place. */
static void strip_draw(void) {
    uint8_t line = anim.strip_line;
    for (uint8_t i = 0; i < 18; i++, line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t k = 0; k < 6; k++) {
            uint8_t col = anim.strip_x + k;
            uint8_t b = *strip_src++;
            if (col < 40)
                screen[col] = (b | screen[col + SAVE_OFFSET]) & 0x7F;
        }
    }
}

/* Starts the castle's art over. */
void strip_src_reset(void) {
    strip_src = ART_CASTLE;
}

/* Sweeps patches of the castle down and to the left across the whole
 * picture, three at each place, until the column passes 0. Nothing
 * calls it, in the original or here. */
void strip_cascade(void) {
    for (;;) {
        strip_draw();
        strip_draw();
        strip_draw();
        anim.strip_line++;
        if ((int8_t)--anim.strip_x < 0)
            return;
        strip_draw();
        strip_draw();
        strip_draw();
        anim.strip_line++;
        anim.strip_x--;
        strip_src_reset();
    }
}

static void draw_gate_panel(const uint8_t panel[16][5]) {
    for (uint8_t line = 0x38; line < 0x48; line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t col = 4; col < 9; col++)
            screen[col] = panel[line - 0x38][col - 4];
    }
}

/*
    Draws one patch of the castle a frame. Every sixth frame it starts
    the art over, and every third frame it moves the patch down a line
    and left a column. When the patch moves left of column 6, the sweep
    ends, and sparkle takes itself off the list, paints caption panel 1,
    and draws the gate.
*/
void sparkle(void) {
    strip_draw();
    anim.spark_phase++;
    if (anim.spark_phase == 6) {
        strip_src_reset();
        anim.spark_phase = 0;
        anim.strip_line++;
        anim.strip_x--;
        return;
    }
    if (anim.spark_phase != 3)
        return;
    anim.strip_line++;
    anim.strip_x--;
    if (anim.strip_x >= 6)
        return;

    sparkle_on = false;
    for (uint8_t line = 0x31; line < 0x43; line++)
        for (uint8_t col = 7; col < 10; col++)
            HGR_LINE[line][col] = 0;
    set_step(1);
    draw_gate_panel(ART_PANEL_A);
    uint8_t frames_left = anim.frame_ctr;
    anim_run_without_sparkle(1);
    anim.frame_ctr = frames_left;
    draw_gate_panel(ART_PANEL_B);
    anim.first_pass >>= 1;
}

/*
    Steps the horse. Every third frame it steps ZP_RAND, and when bit 7
    of the new low byte is set, it draws the next frame from STRIP_SEQ
    at columns 7-8 of lines $95-$A2 and shows page 1 as full-screen
    hi-res graphics. The first frame it draws is what turns the picture
    on.
*/
void strip_on_beat(void) {
    if (++anim.div3 != 3)
        return;
    anim.div3 = 0;
    uint8_t sum = ZP_RAND[0] + ZP_RAND[1];
    ZP_RAND[0] = ZP_RAND[1];
    ZP_RAND[1] = sum;
    /* The original branches on the N flag that its LDX of the old high
     * byte sets, after its ADC, so it tests the new low byte and not
     * the sum. */
    if (!(ZP_RAND[0] & 0x80))
        return;
    uint8_t frame = STRIP_SEQ[anim.strip_idx];
    if (frame == 0xFF) {
        frame = 0;
        anim.strip_idx = 0;
    }
    for (uint8_t line = 0x95; line < 0xA3; line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t col = 7; col < 9; col++)
            screen[col] = ART_STRIPS[frame][line - 0x95][col - 7] | screen[col + SAVE_OFFSET];
    }
    anim.strip_idx++;
    (void)HIRES;
    (void)TXTPAGE1;
    (void)MIXCLR;
    (void)TXTCLR;
}

/* Draws the sword at columns $1F-$21 of the $72 lines from
 * anim.wipe_line down, wrapping past line 255. */
static void sky_wipe(void) {
    for (uint8_t i = 0; i < 0x72; i++) {
        uint8_t line = anim.wipe_line + i;
        if (line < 0x0E || line >= 0x89)
            continue;
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t k = 0; k < 3; k++) {
            uint8_t col = 0x1F + k;
            screen[col] = (screen[col + SAVE_OFFSET] & ART_WIPE_MASK[i][k]) | ART_WIPE_PIX[i][k];
        }
    }
}

/*
    Lowers the curtain a line, until its bottom line reaches $88. The
    first call paints the curtain panel into HGR_SAVE, and the call that
    brings the curtain to line $88 draws no hand.
*/
static void curtain_drop(void) {
    if (anim.curtain_line == 0x88)
        return;
    if (anim.curtain_line == 0x6A) {
        for (uint8_t line = 0x6B; line < 0x76; line++) {
            uint8_t *saved = HGR_LINE[line] + SAVE_OFFSET;
            for (uint8_t col = 0x1F; col < 0x22; col++)
                saved[col] = ART_CURTAIN[line - 0x6B][col - 0x1F];
        }
    }
    anim.curtain_line++;
    for (uint8_t line = 0x6B; line <= anim.curtain_line; line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t col = 0x1F; col < 0x22; col++)
            screen[col] = screen[col + SAVE_OFFSET];
    }
    if (anim.curtain_line == 0x88)
        return;
    for (uint8_t line = anim.curtain_line; line <= 0x88; line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t col = 0x1F; col < 0x22; col++)
            screen[col] = ART_CURTAIN2[line - anim.curtain_line][col - 0x1F] | screen[col + SAVE_OFFSET];
    }
}

/* In the finale, raises the sword a line a frame until its top line
 * is $17, and then lowers the curtain a line a frame. */
void wipe_step(void) {
    if (anim.step != STEP_FINALE)
        return;
    if (anim.wipe_line == 0x17) {
        curtain_drop();
        return;
    }
    anim.wipe_line--;
    anim.wipe_pause = 0x10;
    sky_wipe();
}

/*
    In the finale, while INTRO_FLAG is 16, draws the bird every other
    frame, at column anim.bird_col of line anim.bird_line. The wings
    change on each draw, and the bird moves right a column on every
    second draw.
*/
void bird_fly(void) {
    if (anim.flip & 0x80)
        return;
    if (INTRO_FLAG != 0x10)
        return;
    if (anim.step != STEP_FINALE)
        return;
    const uint8_t *src = BIRD_PTRS[anim.bird_phase];
    uint8_t line = anim.bird_line;
    for (uint8_t i = 0; i < 5; i++, line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t k = 0; k < 4; k++) {
            uint8_t col = anim.bird_col + k;
            uint8_t b = *src++;
            if (col >= 2 && col < 8)
                screen[col] = b | screen[col + SAVE_OFFSET];
        }
    }
    if (++anim.bird_phase == 2) {
        anim.bird_phase = 0;
        anim.bird_col++;
    }
}

/* Ends the bird's sequence. */
static void flag_clear(void) {
    INTRO_FLAG = 0;
}

/*
    Glimmers at the gate, column 8 of lines $7A-$82, while the bird
    passes. While the bird's column is $FE or $FF, the glint walks up
    from line $82 to line $7A, a line a frame, flipping a pixel and
    clicking. While the bird is over columns 9-11, it walks back down,
    and when it's back at line $82 it clears INTRO_FLAG, which ends the
    bird's sequence.
*/
void gate_glint(void) {
    uint8_t col = anim.bird_col;
    if (col >= 9 && col < 0x0C) {
        if (anim.glint_line >= 0x82) {
            flag_clear();
            return;
        }
        anim.glint_line++;
        HGR_LINE[anim.glint_line][8] ^= 0x02;
        click(248);
        return;
    }
    if ((uint8_t)(col + 2) >= 2)
        return;
    if (anim.glint_line < 0x7A)
        return;
    HGR_LINE[anim.glint_line][8] ^= 0x02;
    click(0);
    anim.glint_line--;
}

/* Puts the bird at column $CE of line $7D, off the right edge, so that
 * it wraps around to the left edge after a while. */
void bird_reset(void) {
    anim.bird_col = 0xCE;
    anim.bird_line = 0x7D;
}

/*
    Draws the banner on every third call, alternating its two frames
    with anim.flip, at column anim.banner_col of line anim.banner_line.
    The banner passes behind the mast at columns 8-13. Each call that draws moves the banner right a column on frames where
    anim.flip is $FF.
*/
static void banner_scroll(void) {
    if (++anim.banner_div3 != 3)
        return;
    anim.banner_div3 = 0;
    const uint8_t (*rows)[3] = BANNER_ROWS[anim.flip != 0];
    uint8_t line = anim.banner_line;
    for (uint8_t i = 0; i < 13; i++, line++) {
        uint8_t *screen = HGR_LINE[line];
        for (uint8_t k = 0; k < 3; k++) {
            uint8_t col = anim.banner_col + k;
            if ((col >= 2 && col < 8) || (col >= 14 && col < 40))
                screen[col] = (rows[i][k] & 0x7F) | screen[col + SAVE_OFFSET];
        }
    }
    anim.banner_col -= anim.flip;
}

/* In the finale, ends the step once the banner reaches column $2C.
 * Before that, while INTRO_FLAG is 4, 8, or 12, it moves the banner
 * and adds a frame to the step, so that the step lasts until the
 * banner has crossed the picture. */
void banner_gate(void) {
    if (anim.step != STEP_FINALE)
        return;
    if (anim.banner_col == 0x2C) {
        anim.frame_ctr = 1;
        return;
    }
    if (INTRO_FLAG == 4 || INTRO_FLAG == 8 || INTRO_FLAG == 12) {
        banner_scroll();
        anim.frame_ctr++;
    }
}
