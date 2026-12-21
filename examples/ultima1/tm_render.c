/*
    tm_render.c -- TM's renderer, which animates the figures on the
    grid, and its sprites, images, and actors.

    Translates from TM: SCENE_CLEAR, PLACE_SHAPE, SETUP_SHAPE,
    SHAPE_TBL2, SHAPE_NEXT, COPY_SCENE_ROW, SHAPE_STEP, PLOT_VERTEX,
    PLOT_VERTEX2, ANIM_FRAME, ANIM_SETUP, BLIT_VEC, BLIT_LINE, and
    CRAFT_GFX.

    tm.h describes actors, frames, sprites, and passes. A sprite names an
    image, an offset from the actor's position, a way of drawing, and how
    many passes it stays up for after the pass that shows it first. The
    renderer adds the shift of the sprite's pixel column within its
    screen byte, 0 to 6, to the sprite's image number, so a sprite drawn
    at any column would take seven images in a row. An image is a width
    in screen bytes, a height in scanlines, and the bytes, row by row.
    It's copied to the screen (BLIT_COPY), or XORed onto it (BLIT_XOR),
    or it's a shape that shape_step() decodes (BLIT_SHAPE). Every sprite
    of TM's has an offset of 0 and is copied, and every cell's pixel
    column is a multiple of 7, so the shifts, offsets, XOR, and shapes
    are never used, and TM has one image for each sprite.

    Departures from the original:

    - The original's renderer is driven by a table of nineteen offsets
      in CRAFT_GFX, from which SETUP_SHAPE and SHAPE_NEXT make pointers
      in zero page ($D2-$FB) to each table of the sprites and the actors.
      SHAPE_NEXT saves the zero page there in $B600, and COPY_SCENE_ROW
      puts it back afterward. Here the tables are arrays, so the
      offsets, the pointers, and the saved copy aren't needed.
    - The original keeps each 16-bit value of the actors and sprites
      (the pixel columns, the times, and the addresses of the frame
      lists and the images) as a table of low bytes and a table of high
      bytes. Here each is one table of 16-bit values, and each actor's
      frame list and each image is an index into one array of all of
      them.
    - ANIM_FRAME sets up the zero-page pointers, calls ANIM_SETUP, and
      restores them, and CRAFT_REDRAW and PLOT_VERTEX2 call ANIM_SETUP
      directly. Here both are anim_frame(). ANIM_SETUP keeps the actor it's drawing in CRAFT_GFX+2 and its
      sprite in CRAFT_GFX+4, and PLOT_VERTEX2 keeps its count in
      CRAFT_GFX+0, which here are locals.
    - ANIM_SETUP dispatches to the way of drawing through a JMP whose
      operand it copies from BLIT_VEC. Here the dispatch is a switch.
    - A sprite whose image is $FF is drawn with the image of the last
      sprite drawn. Here such a sprite draws nothing. Every sprite of
      TM's has an image.
    - SHAPE_STEP uses the zero-page bytes $BE-$C0 for its first stream,
      and $BF-$C0 hold the address of the drawing actor's frame list, so
      the actor's next frame would come from the wrong address. Here the frame list is unaffected.
    - SHAPE_STEP patches the compare and the branch that tell a byte
      from a run, the opcode and operand of the instruction that applies
      the shape's color mask, and the instruction that keeps the two
      streams in step at the end of a column. Here those are locals.
*/
#include "tm.h"

enum : uint8_t {
    SPRITE_COUNT = 24,
    NO_IMAGE = 0xFF,
};

/* The ways of drawing a sprite (BLIT_VEC). */
enum : uint8_t {
    BLIT_COPY,
    BLIT_SHAPE,
    BLIT_XOR,
};

/* ---- The sprites --------------------------------------------------------- */

/* The first of each sprite's seven images, or NO_IMAGE. */
static const uint8_t SPRITE_IMAGE[SPRITE_COUNT] = {
    0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0A, 0x0B,
    0x0C, 0x0D, 0x0E, 0x0F, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,
};
/* The low byte of each sprite's offset in pixels from its actor's
 * column. */
static const uint8_t SPRITE_DX[SPRITE_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* Bit 7 makes the column offset go left, bit 6 makes the scanline
 * offset go up, and bits 0-5 are the column offset's high bits. */
static const uint8_t SPRITE_FLAGS[SPRITE_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* Each sprite's offset in scanlines from its actor's scanline. */
static const uint8_t SPRITE_DY[SPRITE_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* Each sprite's way of drawing, BLIT_COPY and the rest. */
static const uint8_t SPRITE_BLIT[SPRITE_COUNT] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
};
/* The passes each sprite stays up after the one that shows it first. */
static const uint16_t SPRITE_TIME[SPRITE_COUNT] = {
    0, 0, 20, 30, 0, 0, 0, 10, 10, 10, 10, 10,
    12, 12, 12, 12, 0, 10, 10, 10, 10, 10, 10, 10,
};

/* The images, each its width in screen bytes, its height in
 * scanlines, and its bytes, row by row, and the index of each in
 * IMAGES. */
static const uint16_t IMAGE_AT[24] = {
    0, 34, 66, 98, 130, 162, 196, 228, 260, 292, 324, 356,
    388, 422, 456, 490, 524, 556, 588, 620, 652, 684, 716, 748,
};
static const uint8_t IMAGES[780] = {
    /* 0: 2 x 16 */
    0x02, 0x10, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80,
    /* 1: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0xE0, 0x81, 0xE0, 0x81, 0xE0, 0xA1, 0x80, 0xA0, 0xFC, 0xA6, 0xFC, 0xAE,
    0xFC, 0xF2, 0xFC, 0xA2, 0xB8, 0x81, 0xD0, 0x81, 0xA0, 0x83, 0x98, 0x86, 0x98, 0x86, 0x9C, 0x8E,
    /* 2: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0xC0, 0x83, 0xC0, 0x83, 0xC1, 0x83, 0x81, 0x81, 0xF1, 0xCF, 0xFB, 0xBF,
    0xDD, 0xBB, 0xCD, 0xB3, 0xED, 0xB7, 0xE5, 0xA7, 0xF1, 0x8F, 0xF1, 0x8F, 0xF9, 0x9F, 0xF9, 0x9F,
    /* 3: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0xC1, 0x83, 0xC1, 0x83, 0xC1, 0x83, 0x83, 0x81, 0xFD, 0xCF, 0xFD, 0xBF,
    0xCD, 0xBB, 0xC5, 0xB3, 0xE1, 0xB7, 0xE1, 0xA7, 0xF1, 0x8F, 0xF1, 0x8F, 0xF8, 0x9F, 0xF8, 0x9F,
    /* 4: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xC0, 0x80, 0xE0, 0x81,
    0xF0, 0x83, 0xE0, 0x81, 0xC0, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    /* 5: 2 x 16 */
    0x02, 0x10, 0xD5, 0xA8, 0xD5, 0xA8, 0xD5, 0xA0, 0xD5, 0xA2, 0xD5, 0xA2, 0xD5, 0xA2, 0xD5, 0xA2,
    0xD5, 0x82, 0xD4, 0x80, 0x90, 0xA8, 0x81, 0xAA, 0x85, 0xAA, 0x95, 0xAA, 0x95, 0xAA, 0x95, 0xAA,
    0x95, 0xA8,
    /* 6: 2 x 15 */
    0x02, 0x0F, 0x80, 0x81, 0x80, 0x81, 0xE0, 0x87, 0xB0, 0x8C, 0xA8, 0x94, 0xA4, 0xA4, 0xA4, 0xA4,
    0xA2, 0xC4, 0xE2, 0xC7, 0xAE, 0xF4, 0xEC, 0xB7, 0xEC, 0xB7, 0xE8, 0x97, 0xB0, 0x8C, 0xE0, 0x87,
    /* 7: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xC0, 0x80,
    0xE0, 0x81, 0xC0, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    /* 8: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xC0, 0x80, 0x90, 0x82, 0x80, 0x80, 0xC8, 0x84,
    0xE0, 0x81, 0xC8, 0x84, 0x80, 0x80, 0x90, 0x82, 0xC0, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    /* 9: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0xC0, 0x80, 0x90, 0x82, 0x88, 0x86, 0x80, 0x80, 0xCC, 0x88,
    0xE0, 0x81, 0xC4, 0x8C, 0x80, 0x80, 0x98, 0x84, 0x90, 0x82, 0xC0, 0x80, 0x80, 0x80, 0x80, 0x80,
    /* 10: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0xA0, 0x81, 0x88, 0x84, 0xD4, 0x88, 0x90, 0x84, 0x82, 0x90, 0xC4, 0x8C,
    0xE0, 0x81, 0xC8, 0x88, 0x82, 0x90, 0x88, 0x86, 0xC4, 0x82, 0x88, 0x84, 0xA0, 0x81, 0x80, 0x80,
    /* 11: 2 x 15 */
    0x02, 0x0F, 0xA4, 0x89, 0xA8, 0x85, 0xC9, 0xA4, 0xD6, 0x9A, 0x98, 0x86, 0x83, 0xB0, 0xCC, 0x8C,
    0xE0, 0x81, 0xCC, 0x8C, 0x83, 0xB0, 0x98, 0x86, 0xD6, 0x9A, 0xC9, 0xA4, 0xA8, 0x85, 0xA4, 0x89,
    /* 12: 2 x 16 */
    0x02, 0x10, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x81, 0xC0, 0xA2, 0xA2,
    0xCE, 0xB9, 0x9C, 0x9C, 0xF8, 0x8F, 0xC8, 0x89, 0xA0, 0x82, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80,
    /* 13: 2 x 16 */
    0x02, 0x10, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xA0, 0x82,
    0xCC, 0x99, 0x9E, 0xBC, 0xE3, 0xE3, 0xC0, 0x81, 0xA0, 0x82, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80,
    /* 14: 2 x 16 */
    0x02, 0x10, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xA0, 0x82, 0xC8, 0x89,
    0x98, 0x8C, 0xFC, 0x9F, 0xDE, 0xBD, 0xA3, 0xE2, 0x81, 0xC0, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80,
    /* 15: 2 x 16 */
    0x02, 0x10, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xA0, 0x82, 0xCC, 0x99,
    0x9E, 0xBC, 0xE3, 0xE3, 0xC0, 0x81, 0xA0, 0x82, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80,
    /* 16: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x9C, 0x80, 0xFE, 0x87, 0xFF, 0xFF,
    /* 17: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0xC0, 0x80, 0x80, 0x80, 0xC0, 0x80, 0xD0, 0x82, 0x80, 0x80, 0x80, 0x80,
    /* 18: 2 x 15 */
    0x02, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x40, 0x00,
    0x40, 0x00, 0x44, 0x08, 0x10, 0x02, 0x50, 0x02, 0x44, 0x08, 0x50, 0x02, 0x00, 0x00, 0x00, 0x00,
    /* 19: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xC0, 0x80, 0xC1, 0xA0,
    0xC0, 0xA0, 0x84, 0x88, 0x90, 0x82, 0xD4, 0x8A, 0xC4, 0x88, 0xD0, 0x82, 0x80, 0x80, 0x80, 0x80,
    /* 20: 2 x 15 */
    0x02, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10, 0x02, 0x10, 0x02, 0x10, 0x02, 0x01, 0x20,
    0x44, 0x08, 0x44, 0x08, 0x50, 0x02, 0x11, 0x22, 0x05, 0x28, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    /* 21: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x90, 0x82, 0x90, 0x82, 0x80, 0x80, 0x81, 0xA0, 0xC1, 0xA0,
    0x84, 0x88, 0x84, 0x88, 0x80, 0x80, 0x81, 0xA0, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    /* 22: 2 x 15 */
    0x02, 0x0F, 0x00, 0x00, 0x00, 0x00, 0x10, 0x02, 0x00, 0x00, 0x01, 0x20, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x01, 0x20, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    /* 23: 2 x 15 */
    0x02, 0x0F, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
};

/* ---- The actors ---------------------------------------------------------- */

bool actor_on[ACTOR_COUNT];
/* The number of frames in each actor's list. */
static const uint8_t ACTOR_FRAMES[ACTOR_COUNT] = {1, 1, 10, 1, 1, 1, 8, 4, 1, 7};
/* The index of each actor's first frame in FRAME_SPRITES. */
static const uint8_t ACTOR_FIRST[ACTOR_COUNT] = {0, 1, 2, 12, 13, 14, 15, 23, 27, 28};
/* The sprite of each frame of each actor's list. */
static const uint8_t FRAME_SPRITES[35] = {
    0x00,                                                       /* blank */
    0x01,                                                       /* player */
    0x02, 0x02, 0x03, 0x02, 0x02, 0x02, 0x02, 0x03, 0x02, 0x03, /* Mondain */
    0x04,                                                       /* gem */
    0x05,                                                       /* field */
    0x06,                                                       /* craft */
    0x07, 0x08, 0x09, 0x0A, 0x0B, 0x0A, 0x09, 0x08,             /* live gem */
    0x0C, 0x0D, 0x0E, 0x0F,                                     /* Mondain hurt */
    0x10,                                                       /* Mondain down */
    0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17,                   /* spark */
};
/* Each actor's pixel column and scanline, its frame, and the passes
 * left before its next frame. */
static uint16_t actor_x[ACTOR_COUNT];
static uint8_t actor_y[ACTOR_COUNT];
static uint8_t actor_frame[ACTOR_COUNT] = {0};
static uint16_t actor_timer[ACTOR_COUNT] = {0};

/* The actor whose frames plot_vertex2() counts (CRAFT_GFX+1), and
 * whether it has moved to its next frame in this pass (CRAFT_GFX+5). */
static uint8_t tracked_actor;
static bool tracked_advanced;

/* The screen byte and the shift within it of each pixel column from 0
 * to 255, x / 7 and x % 7, which scene_clear() fills. */
extern uint8_t SCENE_BUF [[c6502::address(0xB400)]][256];
extern uint8_t SCENE_BUF2 [[c6502::address(0xB500)]][256];

void scene_clear(void)
{
    uint8_t x = 0;
    do {
        SCENE_BUF[x] = x / 7;
        SCENE_BUF2[x] = x % 7;
    } while (++x != 0);
}

void place_shape(uint8_t actor, bool on)
{
    if (actor != ALL_ACTORS) {
        actor_on[actor] = on;
        return;
    }
    for (uint8_t a = 0; a < ACTOR_COUNT; a++)
        actor_on[a] = on;
}

void plot_vertex(uint8_t actor, uint16_t x, uint8_t y)
{
    actor_x[actor] = x;
    actor_y[actor] = y;
}

void plot_vertex2(uint8_t actor, uint8_t frame, uint8_t count)
{
    tracked_actor = actor;
    if (frame != 0xFF)
        actor_frame[actor] = frame;
    uint8_t n = ACTOR_FRAMES[actor];
    if (count == 0xFF)
        n -= actor_frame[actor];
    else if (count != 0)
        n = count;
    actor_on[actor] = true;
    /* An n of 0 runs 256 changes, as the original's does. */
    do {
        do
            anim_frame();
        while (!tracked_advanced);
    } while (--n != 0);
    actor_on[actor] = false;
}

/* ---- Drawing ------------------------------------------------------------- */

/* One stream of a shape's bytes. A byte at or above a threshold is a
 * pixel byte by itself, and any other starts a run of one value, whose
 * count is the next byte (counted) or the byte itself. */
struct shape_stream {
    const uint8_t *next;
    uint8_t run;
    uint8_t value;
};

/* Returns the stream's next pixel byte. A run's count of 0 makes 256
 * bytes, as the original's does. */
static uint8_t stream_next(struct shape_stream *s, bool counted)
{
    if (s->run == 0) {
        uint8_t b = *s->next++;
        if (b >= (counted ? 0x01 : 0x80))
            return b;
        s->run = counted ? *s->next++ : b;
        s->value = *s->next++;
    }
    s->run--;
    return s->value;
}

/*
    Draws the shape at shape in the screen bytes from col to col plus
    its width less one, from scanline row down. A col with bit 7 set
    takes the column and row from bytes 6 and 7 of the shape. The
    shape's first stream starts after its 8-byte header, and the offset
    of its second stream counts from the start of the shape.

    Offset  Field
      0     height in scanlines, 0 counting as 256
      1     width in screen bytes
      2     bit 0 set: the streams alternate, a byte from each
      3     color mask: 0 for none, bit 7 set to OR it, else to AND it
      4     the second stream's offset, 16 bits
      6     the column and the row, for a col with bit 7 set

    The shape is drawn a column at a time, from the right, each column
    from the top down. Each pixel byte comes from the first stream,
    unless it's 0, when it comes from the second, or unless the streams
    alternate and it's the second's turn. A height that's odd puts the
    streams one more byte out of step after each column. A pixel byte
    of $80 is drawn as 0, and the color mask is applied to each before
    it's stored. A mask of 0 makes a byte of 1 or more a pixel byte and
    a byte of 0 followed by a count a run. Any other mask makes a byte
    of $80 or more a pixel byte and any other byte a run's count.
*/
static void shape_step(uint8_t col, uint8_t row, const uint8_t *shape)
{
    if (col & 0x80) {
        col = shape[6];
        row = shape[7];
    }
    uint8_t end_row = shape[0] + row;
    bool odd_height = shape[0] & 1;
    uint8_t x = shape[1] + col - 1;
    bool alternate = shape[2] & 1;
    uint8_t mask = shape[3];
    bool counted = mask == 0;
    bool and_mask = mask != 0 && !(mask & 0x80);
    struct shape_stream first = {shape + 8, 0, 0};
    struct shape_stream second = {shape + (shape[4] | shape[5] << 8), 0, 0};
    /* Bit 7 set picks the first stream for the next byte. */
    uint8_t pick = 0xFF;
    do {
        uint8_t y = row;
        do {
            uint8_t b;
            if (pick & 0x80) {
                if (alternate)
                    pick++;
                b = stream_next(&first, counted);
                if (b == 0) {
                    pick--;
                    b = stream_next(&second, counted);
                }
            } else {
                pick--;
                b = stream_next(&second, counted);
            }
            if (y < 192 && x < 40) {
                if (b == 0x80)
                    b = 0;
                hgr1_row(y)[x] = and_mask ? b & mask : b | mask;
            }
        } while (++y != end_row);
        if (odd_height)
            pick--;
        x--;
    } while (!(x & 0x80) && x >= col);
}

/* Draws the shape that image starts with at screen byte col and
 * scanline row. Nothing in TM calls it. */
void tm_shape_draw(uint8_t image, uint8_t col, uint8_t row)
{
    shape_step(col, row, IMAGES + IMAGE_AT[image]);
}

/* Copies (blit_copy) or XORs (blit_xor) the image at image, with bit 7
 * of each byte left out of the XOR, to screen byte col of scanline row
 * and below. Bytes past column 39 and scanline 191 are skipped. */
static void blit_copy(uint8_t col, uint8_t row, const uint8_t *image)
{
    uint8_t width = image[0];
    uint8_t height = image[1];
    const uint8_t *src = image + 2;
    do {
        if (row >= 192) {
            src += width;
        } else {
            uint8_t *line = hgr1_row(row);
            uint8_t x = col;
            for (uint8_t n = width; n != 0; n--, x++, src++)
                if (x < 40)
                    line[x] = *src;
        }
        row++;
    } while (--height != 0);
}

static void blit_xor(uint8_t col, uint8_t row, const uint8_t *image)
{
    uint8_t width = image[0];
    uint8_t height = image[1];
    const uint8_t *src = image + 2;
    do {
        if (row >= 192) {
            src += width;
        } else {
            uint8_t *line = hgr1_row(row);
            uint8_t x = col;
            for (uint8_t n = width; n != 0; n--, x++, src++)
                if (x < 40)
                    line[x] ^= *src & 0x7F;
        }
        row++;
    } while (--height != 0);
}

/* Draws actor's current frame. */
static void draw_actor(uint8_t actor)
{
    uint8_t sprite = FRAME_SPRITES[ACTOR_FIRST[actor] + actor_frame[actor]];
    uint8_t flags = SPRITE_FLAGS[sprite];
    uint16_t dx = (flags & 0x3F) << 8 | SPRITE_DX[sprite];
    uint16_t x = flags & 0x80 ? actor_x[actor] - dx : actor_x[actor] + dx;
    uint8_t y = flags & 0x40 ? actor_y[actor] - SPRITE_DY[sprite] : actor_y[actor] + SPRITE_DY[sprite];
    if (SPRITE_IMAGE[sprite] == NO_IMAGE)
        return;
    /* The original takes any column from 256 up as 256 + lo, and 256
     * is 7 * 36 + 4, so the byte and shift are those of lo + 4 with 36
     * more bytes. That's right for columns from 256 to 507, and past
     * them the original reads beyond SCENE_BUF, but no figure is drawn
     * past column 259. */
    uint8_t lo = x & 0xFF;
    uint8_t col, shift;
    if (x >> 8 != 0) {
        col = SCENE_BUF[lo + 4] + 36;
        shift = SCENE_BUF2[lo + 4];
    } else {
        col = SCENE_BUF[lo];
        shift = SCENE_BUF2[lo];
    }
    const uint8_t *image = IMAGES + IMAGE_AT[SPRITE_IMAGE[sprite] + shift];
    switch (SPRITE_BLIT[sprite]) {
    case BLIT_COPY:
        blit_copy(col, y, image);
        break;
    case BLIT_SHAPE:
        shape_step(col, y, image);
        break;
    case BLIT_XOR:
        blit_xor(col, y, image);
        break;
    }
}

/* Counts down actor's time, and when it's out, moves the actor to its
 * next frame, starting the frame's time. */
static void next_frame(uint8_t actor)
{
    if (actor_timer[actor] != 0) {
        actor_timer[actor]--;
        return;
    }
    uint8_t frame = actor_frame[actor] + 1;
    if (frame >= ACTOR_FRAMES[actor])
        frame = 0;
    actor_frame[actor] = frame;
    actor_timer[actor] = SPRITE_TIME[FRAME_SPRITES[ACTOR_FIRST[actor] + frame]];
    if (actor == tracked_actor)
        tracked_advanced = true;
}

void anim_frame(void)
{
    tracked_advanced = false;
    for (uint8_t a = 0; a < ACTOR_COUNT; a++) {
        if (actor_on[a]) {
            draw_actor(a);
            next_frame(a);
        }
    }
}
