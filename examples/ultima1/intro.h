/*
    intro.h -- what the units of U1.INTRO, the title sequence, share.
    That is the screen and the artwork they draw from, the actors'
    state, and the mailbox byte at $03CE.

    U1.INTRO runs before the resident library (STUPH) and the engine
    (MI.U1) are loaded, so it includes only apple2.h and mlib.h, the
    file library that U1.SYSTEM installs, whose mlib_brun() runs
    MAKE.INDATA and MI.U1.
*/
#ifndef ULTIMA1_INTRO_H
#define ULTIMA1_INTRO_H

#include <stdint.h>

#include "apple2.h"
#include "mlib.h"

/* ---- Memory and calls outside the program --------------------------------- */

/* INTRO_COLD clears this mailbox byte, each pass of the show adds one to
 * it, K sets it to 4, ctrl-@ sets it to 16, and GATE_GLINT clears it when
 * the bird's sequence ends. In the finale, the banner moves while it
 * holds 4, 8, or 12, and the bird flies while it holds 16. */
extern uint8_t INTRO_FLAG [[c6502::address(0x03CE)]];

/* The two bytes of the additive generator that paces the horse and
 * twinkles the star. INTRO_COLD seeds them with $C7, $55. */
extern uint8_t ZP_RAND [[c6502::zeropage(0x4E)]][2];

/* ---- The screen ----------------------------------------------------------- */

/* Hi-res page 1, where the show is drawn, and page 2, which holds the
 * logo screen that MAKE.INDATA leaves there. */
extern uint8_t HGR1 [[c6502::address(0x2000)]][0x2000];
extern uint8_t HGR2 [[c6502::address(0x4000)]][0x2000];
/* A clean copy of page 1, taken at the start of each pass. Most actors
 * combine their art with this copy and store the result on page 1, so
 * that each frame erases the one before it. */
extern uint8_t HGR_SAVE [[c6502::address(0x9000)]][0x2000];

/* HGR_SAVE holds each byte of page 1 this far above it. */
constexpr uint16_t SAVE_OFFSET = 0x7000;

/* The address of the first byte of each line of page 1. */
extern uint8_t *const HGR_LINE[192];

/* The screen bytes that the score animates, the original's PENNANT_UP
 * ($3732), PENNANT_DN ($3B32), and STAR_BYTE ($2F88). The pennant is
 * columns $0A-$0B of line $75 and the same columns of the line below,
 * and swapping the two lines' bytes flutters it. The star is column 8
 * of line $3B. */
constexpr uint8_t PENNANT_LINE = 0x75;
constexpr uint8_t PENNANT_COL = 0x0A;
constexpr uint8_t STAR_LINE = 0x3B;
constexpr uint8_t STAR_COL = 8;

/* ---- The artwork ---------------------------------------------------------- */

/*
    INTRO_COLD runs MAKE.INDATA, which copies the artwork to
    $6000-$822E. The original gives only each block's address, so each
    block's shape here comes from the routine that draws it, and each
    row is the bytes of consecutive columns.
*/

/* The five caption panels, 43 lines of 31 columns each, which SET_STEP
 * paints at columns 9-39 of lines $28-$52. Panel 3 is never painted,
 * since the show skips step 3. */
extern const uint8_t ART_BASE [[c6502::address(0x6000)]][5][43][31];
/* Six patches of the castle, each 18 lines of 6 columns, which
 * STRIP_DRAW reads as one stream. */
extern const uint8_t ART_CASTLE [[c6502::address(0x7A09)]][6 * 18 * 6];
/* The gate panels, 16 lines of 5 columns each, which SPARKLE draws at
 * columns 4-8 of lines $38-$47, panel A and then panel B. */
extern const uint8_t ART_PANEL_B [[c6502::address(0x7C91)]][16][5];
extern const uint8_t ART_PANEL_A [[c6502::address(0x7CE1)]][16][5];
/* The seven frames of the horse, 14 lines of 2 columns, drawn at
 * columns 7-8 of lines $95-$A2. */
extern const uint8_t ART_STRIPS [[c6502::address(0x7D31)]][7][14][2];
/* The sword's pixels and mask, a row of 3 columns for each of the $72
 * lines of a pass of SKY_WIPE. */
extern const uint8_t ART_WIPE_PIX [[c6502::address(0x7DF5)]][0x72][3];
extern const uint8_t ART_WIPE_MASK [[c6502::address(0x7F60)]][0x72][3];
/* The curtain panel, 11 lines of 3 columns that CURTAIN_DROP paints
 * into HGR_SAVE at columns $1F-$21 of lines $6B-$75, and the hand, up
 * to 30 lines of 3 columns that CURTAIN_DROP draws over the saved
 * picture from the curtain's bottom line down to line $88. */
extern const uint8_t ART_CURTAIN [[c6502::address(0x80CB)]][11][3];
extern const uint8_t ART_CURTAIN2 [[c6502::address(0x815B)]][30][3];
/* The bird's frames, each 5 lines of 4 columns, at the offsets that
 * BIRD_PTRS gives. */
extern const uint8_t ART_BIRD [[c6502::address(0x81CA)]][0x64];

/* ---- The actors' state ---------------------------------------------------- */

/* The last step of a pass, the finale, in which the sword, the curtain,
 * the bird, and the banner move. */
constexpr uint8_t STEP_FINALE = 4;

/*
    The V_ variables, in the original's order. SCORE_BEAT reads the
    bytes of page $09 of the original as its rhythm track, and these
    19 bytes are among them, so score_beat reads them out of this
    struct while they change.
*/
struct anim_state {
    uint8_t strip_x;        /* the castle patch's left column */
    uint8_t strip_line;     /* the castle patch's top line */
    uint8_t bird_col;       /* the bird's left column, which wraps */
    uint8_t bird_line;      /* the bird's top line */
    uint8_t spark_phase;    /* SPARKLE's frame count, 0-5 */
    uint8_t first_pass;     /* bit 7 set each pass until the castle sweep ends */
    uint8_t strip_idx;      /* the index into STRIP_SEQ */
    uint8_t div3;           /* STRIP_ON_BEAT's count of frames, 0-2 */
    uint8_t bird_phase;     /* the bird's wing frame, 0-1 */
    uint8_t wipe_line;      /* the sword's top line, $96 up to $17 */
    uint8_t step;           /* the show's step, 0-4 */
    uint8_t wipe_pause;     /* set to $10 by WIPE_STEP, read only as score */
    uint8_t curtain_line;   /* the curtain's bottom line, $6A-$88 */
    uint8_t glint_line;     /* the glint's line, $79-$82 */
    uint8_t flip;           /* $00 and $FF on alternate frames */
    uint8_t banner_col;     /* the banner's left column, which wraps */
    uint8_t banner_line;    /* the banner's top line */
    uint8_t banner_div3;    /* BANNER_SCROLL's count of calls, 0-2 */
    uint8_t frame_ctr;      /* the frames left in ANIM_RUN */
};
static_assert(sizeof(struct anim_state) == 19);

extern struct anim_state anim;

/*
    Page $09 of the original, from the end of HGR_LINE_HI to the first
    26 bytes of STRIP_DRAW's code. SCORE_BEAT reads the page's bytes as
    its rhythm track, and score_beat and the actors also read
    FLASH_POS, BIRD_PTRS, and STRIP_SEQ from it as tables, as the
    original does. The fields the C reads only as the track keep the
    original's bytes.
*/
struct intro_tables {
    uint8_t hgr_line_hi_end[0x87];
    /* The caption panels, ART_BASE's rows. */
    const void *step_img_ptrs[5];
    /* The screen spots the score flashes, a column and a line each. */
    uint8_t flash_pos[7][2];
    /* The horse's frames, ART_STRIPS's rows. */
    const void *strip_ptrs[7];
    /* The bird's frames in ART_BIRD. Only the first two are ever
     * drawn. */
    const uint8_t *bird_ptrs[5];
    /* The original's addresses of BANNER_ROWS0 and BANNER_ROWS1. */
    uint16_t banner_ptrs[2];
    /* The order of the horse's frames. $FF ends the list, and the next
     * frame is the first again. */
    uint8_t strip_seq[24];
    /* The V_ variables, which score_beat reads from anim, so these
     * zeros are never read. */
    uint8_t v_vars[sizeof(struct anim_state)];
    uint8_t strip_draw_code[26];
};
static_assert(sizeof(struct intro_tables) == 256);

extern const struct intro_tables INTRO_TABLES;

/* True while SPARKLE is in ANIM_RUN's list of actors, where the
 * original stores a JSR or an RTS over SPARKLE's first byte. */
extern bool sparkle_on;

/* ---- intro_show.c ------------------------------------------------------- */

void click(uint8_t passes);
void key_check(void);
void key_launch(uint8_t key);
void score_beat(void);
void anim_run(uint8_t frames);
void anim_run_without_sparkle(uint8_t frames);
void set_step(uint8_t step);

/* ---- intro_actors.c ----------------------------------------------------- */

void strip_src_reset(void);
void strip_cascade(void);
void sparkle(void);
void strip_on_beat(void);
void wipe_step(void);
void bird_fly(void);
void gate_glint(void);
void bird_reset(void);
void banner_gate(void);

/* Sets U1.INTRO's zero-page variables to their initial values, which
 * the original's get when its file loads. The linker writes it for the
 * OVERLAY member intro of ultima1.ld (docs/linker_scripts.md,
 * "Overlays"), and intro_cold() calls it first. */
void __init_intro(void);

#endif
