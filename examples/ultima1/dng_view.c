/*
    dng_view.c -- the dungeon's first-person view: the status line, the
    walk down the passage, and the wireframe primitives that draw each
    cell of it from the perspective table.

    Translates from DNG: DNG_DRAW, DNG_MARCH, DNG_GEOM, DRAW_COFFIN,
    DRAW_LADDER_SHAFT, DRAW_FIELD, DRAW_LADDER_DN, DRAW_LADDER_UP,
    DRAW_OPEN_L, DRAW_OPEN_R, AHEAD_FEAT, DRAW_WALL_L, DRAW_WALL_R,
    DRAW_AHEAD_WALL, DRAW_AHEAD_OPEN, DRAW_DOOR_L, DRAW_DOOR_R, WORK_X,
    WORK_Y, VIEW_DEPTH, MON_SLOT, VIEW_CELL, VIEW_L, VIEW_R,
    VIEW_L_PREV, VIEW_R_PREV, VIEW_BLOCKED, and BOX_XFL through BOX_YF.

    The view is drawn one depth at a time, from the player's own cell
    (depth 0) forward, until a wall, a door, or a monster that can't be
    seen through ends it. At each depth, what's drawn across the
    passage depends on the cell ahead, and whether the passage has a
    wall or an opening on each side depends on the cells to its left
    and right. Every
    line is drawn with line_to(), from coordinates that DNG_GEOM gives
    for the depth (dng.h), so the passage narrows toward the vanishing
    point. A primitive's chained lines start where the line before ended.

    A gelatinous cube, a mimic, and an invisible seeker are the kinds
    that can be seen through. The coffin and the chest are hidden only
    by the other kinds and by a mimic, while a doorway and a ladder's
    shaft are hidden only by the other kinds.

    Departures from the original:

    - MON_SLOT holds both the monster nibble of the cell ahead and the
      slot that MON_TURNS, LEVEL_INIT, MON_KILLED, and OPEN_CMD work
      on. Here the first is view_mon, and the others are locals.
    - The BOX_xxx corners of the coffin are locals of draw_coffin().
    - DNG_DRAW tests the depth before drawing a side door, and both
      branches make the same call, so here there's one call.
*/
#include "dng.h"

const uint8_t DNG_GEOM[194] = {
    /* +0x00 */ 0x00, 0x40, 0x60, 0x70, 0x78, 0x7C, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F,
    /* +0x0B */ 0xFF, 0xBF, 0x9F, 0x8F, 0x87, 0x83, 0x81, 0x80, 0x80, 0x80, 0x80,
    /* +0x16 */ 0x00, 0x20, 0x30, 0x38, 0x3C, 0x3E, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F,
    /* +0x21 */ 0x7F, 0x5F, 0x4F, 0x47, 0x43, 0x41, 0x40, 0x40, 0x40, 0x40, 0x40,
    /* +0x2C */ 0x10, 0x48, 0x64, 0x72, 0x79, 0x7C, 0x7F, 0x7F, 0x7F, 0x7F,
    /* +0x36 */ 0x30, 0x58, 0x6C, 0x76, 0x7B, 0x7C, 0x7F, 0x7F, 0x7F, 0x7F,
    /* +0x40 */ 0xEF, 0xB7, 0x9B, 0x8D, 0x86, 0x83, 0x80, 0x80, 0x80, 0x80,
    /* +0x4A */ 0xCF, 0xA7, 0x93, 0x89, 0x84, 0x83, 0x80, 0x80, 0x80, 0x80,
    /* +0x54 */ 0x77, 0x5B, 0x4D, 0x46, 0x42, 0x40, 0x40, 0x40, 0x40, 0x40,
    /* +0x5E */ 0x67, 0x53, 0x49, 0x44, 0x42, 0x40, 0x40, 0x40, 0x40, 0x40,
    /* +0x68 */ 0x2A, 0x35, 0x3B, 0x3D, 0x3E, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F,
    /* +0x72 */ 0x38, 0x5C, 0x6E, 0x7A, 0x7D, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F,
    /* +0x7C */ 0xC7, 0xA3, 0x91, 0x85, 0x82, 0x81, 0x80, 0x80, 0x80, 0x80,
    /* +0x86 */ 0x10, 0x08, 0x04, 0x02, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00,
    /* +0x90 */ 0x6F, 0x57, 0x4B, 0x45, 0x42, 0x40, 0x40, 0x40, 0x40, 0x40,
    /* +0x9A */ 0x4C, 0x66, 0x73, 0x79, 0x7C, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F,
    /* +0xA4 */ 0x58, 0x6C, 0x76, 0x7A, 0x7D, 0x7E, 0x7F, 0x7F, 0x7F, 0x7F,
    /* +0xAE */ 0xB0, 0x98, 0x8C, 0x86, 0x83, 0x82, 0x81, 0x80, 0x80, 0x80,
    /* +0xB8 */ 0xA8, 0x94, 0x8A, 0x85, 0x82, 0x81, 0x80, 0x80, 0x80, 0x80,
};

/* The cell being drawn, depth cells ahead of the player. */
static uint8_t work_x;
static uint8_t work_y;
static uint8_t view_depth;
/* The cell ahead's monster slot (0 for none) and feature, and the
 * features to its left and right at this depth and the last. */
static uint8_t view_mon;
static uint8_t view_cell;
static uint8_t view_l;
static uint8_t view_r;
static uint8_t view_l_prev;
static uint8_t view_r_prev;
/* Set when the cell ahead ends the walk down the passage. */
static bool view_blocked;

/* Returns whether a cell with feature f is drawn as a wall, as a wall,
 * a secret door, and a door are. */
static bool shows_wall(uint8_t f)
{
    return f == FEAT_WALL || f == FEAT_SECRET || f == FEAT_DOOR;
}

/* Draws a line from (x1, y1) to (x2, y2), leaving the pen at the
 * end. */
static void line(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)
{
    ZP_PX = x1;
    ZP_PY = y1;
    line_to(x2, y2);
}

/* Returns the feature one cell beyond the cell being drawn. */
static uint8_t ahead_feat(void)
{
    return DNG_MAP[work_y + dng_dy][work_x + dng_dx] & 0x0F;
}

/* Draws a coffin, a box on the floor of the cell ahead, unless a
 * monster other than a gelatinous cube or an invisible seeker stands
 * on it. */
static void draw_coffin(void)
{
    if (view_mon != 0) {
        uint8_t kind = view_mon + mon_base;
        if (kind != MON_CUBE && kind != MON_SEEKER)
            return;
    }
    const uint8_t *g = DNG_GEOM + view_depth;
    uint8_t yn = g[GEOM_NEAR_Y];
    uint8_t yf = g[GEOM_WALL_YB + 1];
    uint8_t yb = (yf + yn) / 2;
    uint8_t yc = (yb + yn) / 2;
    uint8_t ya = (yb + yf) / 2;
    uint8_t xfl = g[GEOM_BOX_XFL];
    uint8_t xfr = g[GEOM_BOX_XFR];
    uint8_t xnl = g[GEOM_BOX_XNL];
    uint8_t xnr = g[GEOM_BOX_XNR];
    line(xfl, ya, xnl, yf);
    line_to(xfr, ya);
    line_to(xfr, yc);
    line_to(xnr, yn);
    line_to(xnl, yn);
    line_to(xfl, yc);
    line_to(xfl, ya);
    line_to(xnl, yb);
    line_to(xnr, yb);
    line_to(xnr, yn);
    line(xnl, yn, xnl, yb);
    line(xnr, yb, xfr, ya);
}

/* Draws a ladder's shaft in the cell ahead, unless a monster that
 * can't be seen through stands there. Seen from the side (facing east
 * or west), it's one upright in the middle. Seen from in front, it's
 * two uprights and four rungs. */
static void draw_ladder_shaft(void)
{
    if (view_mon != 0) {
        uint8_t kind = view_mon + mon_base;
        if (kind != MON_CUBE && kind != MON_MIMIC && kind != MON_SEEKER)
            return;
    }
    const uint8_t *g = DNG_GEOM + view_depth;
    uint8_t top = g[GEOM_NEAR_Y];
    uint8_t bottom = 0x7F - top;
    if (dng_dy == 0) {
        line(0x7F, top, 0x7F, bottom);
        return;
    }
    line(g[GEOM_SHAFT_XL], top, g[GEOM_SHAFT_XL], bottom);
    line(g[GEOM_SHAFT_XR], top, g[GEOM_SHAFT_XR], bottom);
    uint8_t gap = g[GEOM_GAP];
    uint8_t y = g[GEOM_WALL_YT] + gap / 4;
    for (uint8_t n = 4; n != 0; n--) {
        y += gap / 2 + gap;
        line(g[GEOM_SHAFT_XL], y, g[GEOM_SHAFT_XR], y);
    }
}

/* Draws a force field in the cell ahead, three orange bars across it. */
static void draw_field(void)
{
    color_set(5);
    const uint8_t *g = DNG_GEOM + view_depth;
    uint8_t gap = g[GEOM_GAP];
    uint8_t y = g[GEOM_DOOR_YT] - gap / 4;
    for (uint8_t n = 3; n != 0; n--) {
        y += gap;
        line(g[GEOM_DOOR_XL], y, g[GEOM_DOOR_XR], y);
    }
    color_set(7);
}

/* Draws the hole in the floor that a ladder down or a revealed
 * trapdoor goes through. */
static void draw_ladder_dn(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_HOLE_XL], g[GEOM_NEAR_Y], g[GEOM_HOLE_XL_FAR], g[GEOM_FAR_Y]);
    line_to(g[GEOM_HOLE_XR_FAR], g[GEOM_FAR_Y]);
    line_to(g[GEOM_HOLE_XR], g[GEOM_NEAR_Y]);
    line_to(g[GEOM_HOLE_XL], g[GEOM_NEAR_Y]);
}

/* Draws the hole in the ceiling that a ladder up goes through, which
 * is the floor's hole upside down, with each row y drawn at 127 - y. */
static void draw_ladder_up(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_HOLE_XL], 0x7F - g[GEOM_NEAR_Y], g[GEOM_HOLE_XL_FAR], 0x7F - g[GEOM_FAR_Y]);
    line_to(g[GEOM_HOLE_XR_FAR], 0x7F - g[GEOM_FAR_Y]);
    line_to(g[GEOM_HOLE_XR], 0x7F - g[GEOM_NEAR_Y]);
    line_to(g[GEOM_HOLE_XL], 0x7F - g[GEOM_NEAR_Y]);
}

/* Draws an opening in the left wall: the near corner (except at depth
 * 0), the ceiling's and floor's edges across the opening, and the far
 * corner, unless the cell straight ahead of this one is drawn as a
 * wall. */
static void draw_open_l(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    if (view_depth != 0)
        line(g[GEOM_WALL_XL], g[GEOM_WALL_YT], g[GEOM_WALL_XL], g[GEOM_WALL_YB]);
    line(g[GEOM_WALL_XL], g[GEOM_WALL_YT + 1], g[GEOM_WALL_XL + 1], g[GEOM_WALL_YT + 1]);
    if (!shows_wall(ahead_feat()))
        line_to(g[GEOM_WALL_XL + 1], g[GEOM_WALL_YB + 1]);
    line(g[GEOM_WALL_XL + 1], g[GEOM_WALL_YB + 1], g[GEOM_WALL_XL], g[GEOM_WALL_YB + 1]);
}

/* Draws an opening in the right wall, as draw_open_l() does on the
 * left. */
static void draw_open_r(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    if (view_depth != 0)
        line(g[GEOM_WALL_XR], g[GEOM_WALL_YT], g[GEOM_WALL_XR], g[GEOM_WALL_YB]);
    line(g[GEOM_WALL_XR], g[GEOM_WALL_YT + 1], g[GEOM_WALL_XR + 1], g[GEOM_WALL_YT + 1]);
    if (!shows_wall(ahead_feat()))
        line_to(g[GEOM_WALL_XR + 1], g[GEOM_WALL_YB + 1]);
    line(g[GEOM_WALL_XR + 1], g[GEOM_WALL_YB + 1], g[GEOM_WALL_XR], g[GEOM_WALL_YB + 1]);
}

/* Draws the left wall's edges along the ceiling and the floor. */
static void draw_wall_l(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_WALL_XL], g[GEOM_WALL_YT], g[GEOM_WALL_XL + 1], g[GEOM_WALL_YT + 1]);
    line(g[GEOM_WALL_XL + 1], g[GEOM_WALL_YB + 1], g[GEOM_WALL_XL], g[GEOM_WALL_YB]);
}

/* Draws the right wall's edges along the ceiling and the floor. */
static void draw_wall_r(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_WALL_XR], g[GEOM_WALL_YT], g[GEOM_WALL_XR + 1], g[GEOM_WALL_YT + 1]);
    line(g[GEOM_WALL_XR + 1], g[GEOM_WALL_YB + 1], g[GEOM_WALL_XR], g[GEOM_WALL_YB]);
}

/* Draws the face of the wall, secret door, or door across the
 * passage: its top edge, and its bottom edge in three pieces, except
 * the last piece of a door at depth 0. Its sides are the corners where
 * the walls of the depth before end, so they're drawn on the sides
 * whose wall that depth drew. */
static void draw_ahead_wall(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_WALL_XL], g[GEOM_WALL_YT], g[GEOM_WALL_XR], g[GEOM_WALL_YT]);
    line(g[GEOM_WALL_XR], g[GEOM_WALL_YB], g[GEOM_WALL_XR + 1], g[GEOM_WALL_YB]);
    line(g[GEOM_WALL_XL], g[GEOM_WALL_YB], g[GEOM_WALL_XL + 1], g[GEOM_WALL_YB]);
    if (view_cell != FEAT_DOOR || view_depth != 0)
        line_to(g[GEOM_WALL_XR + 1], g[GEOM_WALL_YB]);
    if (shows_wall(view_l_prev))
        line(g[GEOM_WALL_XL], g[GEOM_WALL_YB], g[GEOM_WALL_XL], g[GEOM_WALL_YT]);
    if (shows_wall(view_r_prev))
        line(g[GEOM_WALL_XR], g[GEOM_WALL_YT], g[GEOM_WALL_XR], g[GEOM_WALL_YB]);
}

/* Draws the doorway in the face across the passage, unless a monster
 * that can't be seen through stands in it. */
static void draw_ahead_open(void)
{
    if (view_mon != 0) {
        uint8_t kind = view_mon + mon_base;
        if (kind != MON_CUBE && kind != MON_MIMIC && kind != MON_SEEKER)
            return;
    }
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_WALL_XL + 1], g[GEOM_WALL_YB], g[GEOM_WALL_XL + 1], g[GEOM_WALL_YT + 1]);
    line_to(g[GEOM_WALL_XR + 1], g[GEOM_WALL_YT + 1]);
    line_to(g[GEOM_WALL_XR + 1], g[GEOM_WALL_YB]);
}

/* Draws the frame of a door in the left wall. */
static void draw_door_l(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_DOOR_XL], g[GEOM_NEAR_Y], g[GEOM_DOOR_XL], g[GEOM_WALL_YT + 1]);
    line_to(g[GEOM_DOOR_XL_FAR], g[GEOM_DOOR_YT]);
    line_to(g[GEOM_DOOR_XL_FAR], g[GEOM_FAR_Y]);
}

/* Draws the frame of a door in the right wall. */
static void draw_door_r(void)
{
    const uint8_t *g = DNG_GEOM + view_depth;
    line(g[GEOM_DOOR_XR], g[GEOM_NEAR_Y], g[GEOM_DOOR_XR], g[GEOM_WALL_YT + 1]);
    line_to(g[GEOM_DOOR_XR_FAR], g[GEOM_DOOR_YT]);
    line_to(g[GEOM_DOOR_XR_FAR], g[GEOM_FAR_Y]);
}

/* Draws what stands in an open cell ahead, its side walls and
 * openings, and the hole of a ladder or a trapdoor. Names a coffin or
 * a chest in the message area. The chest gets view_depth halvings, one
 * more than a monster in the same cell, so it's drawn at half the size
 * of a mimic there. */
static void draw_open_cell(void)
{
    if (view_cell == FEAT_COFFIN) {
        draw_coffin();
        win_text();
        msg_at(0, 23, "~Coffin");
    }
    if (view_cell == FEAT_FIELD)
        draw_field();
    if (shows_wall(view_l))
        draw_wall_l();
    if (shows_wall(view_r))
        draw_wall_r();
    if (view_l == FEAT_DOOR)
        draw_door_l();
    if (view_r == FEAT_DOOR)
        draw_door_r();
    if (!shows_wall(view_l))
        draw_open_l();
    if (!shows_wall(view_r))
        draw_open_r();
    if (view_cell == FEAT_LADDER_DN || view_cell == FEAT_HOLE)
        draw_ladder_dn();
    if (view_cell == FEAT_LADDER_UP)
        draw_ladder_up();
    if (view_cell == FEAT_LADDER_DN || view_cell == FEAT_LADDER_UP)
        draw_ladder_shaft();
    if (view_cell == FEAT_CHEST) {
        uint8_t kind = view_mon + mon_base;
        if (view_mon == 0 || kind == MON_CUBE || kind == MON_SEEKER) {
            win_text();
            msg_at(0, 23, "~Chest");
            dng_shape_draw(11, view_depth);
        }
    }
}

void dng_draw(void)
{
    view_clear();
    win_save();
    win_full();
    msg_at(14, 0, "\x0E Level ");
    num_pad = 0;
    print_num8(dng_level);
    char_out(' ');
    char_out(0x18);
    char_out(0x04);
    if (dng_dy > 0)
        msg_at(15, 19, "\x0E South \x18");
    else if (dng_dy < 0)
        msg_at(15, 19, "\x0E North \x18");
    else if (dng_dx < 0)
        msg_at(15, 19, "\x0E West \x18\x06");
    else
        msg_at(15, 19, "\x0E East \x18\x06");
    win_restore();

    view_depth = 0;
    view_blocked = false;
    uint8_t here = DNG_MAP[dng_y][dng_x];
    if ((here == FEAT_SECRET || here == FEAT_WALL || here == FEAT_DOOR)
        && *cell_ahead() == FEAT_WALL) {
        /* In a doorway facing a wall, the view is two lines across the
         * screen, on rows 127 and 0. */
        line(0, 0x7F, 0xFF, 0x7F);
        ZP_PY = 0;
        line_to(0, 0);
        page_flip();
        return;
    }

    for (;;) {
        view_l_prev = view_l;
        view_r_prev = view_r;
        color_set(7);
        work_x = dng_x + view_depth * dng_dx;
        work_y = dng_y + view_depth * dng_dy;
        uint8_t cell = DNG_MAP[work_y][work_x];
        view_mon = cell >> 4;
        view_cell = cell & 0x0F;
        view_l = DNG_MAP[work_y - dng_dx][work_x + dng_dy] & 0x0F;
        view_r = DNG_MAP[work_y + dng_dx][work_x - dng_dy] & 0x0F;

        if (shows_wall(view_cell)) {
            draw_ahead_wall();
            /* A secret door at depth 0 is the doorway the player
             * stands in, which the view looks through. */
            if (view_cell == FEAT_WALL || (view_cell == FEAT_SECRET && view_depth != 0)) {
                view_blocked = true;
            } else {
                draw_ahead_open();
                if (view_depth != 0)
                    view_blocked = true;
            }
        } else {
            draw_open_cell();
        }

        if (view_mon != 0) {
            uint8_t kind = view_mon + mon_base;
            win_text();
            msg_at(0, 23, "~");
            if (kind == MON_MIMIC)
                msg_print("Chest");
            else if (kind != MON_SEEKER)
                str_nth_cap(STR_MONSTERS, kind);
            if (kind != MON_SEEKER) {
                dng_shape_draw(kind - 21, view_depth - 1);
                if (kind != MON_CUBE && kind != MON_MIMIC)
                    view_blocked = true;
            }
        }
        if (view_blocked) {
            page_flip();
            return;
        }
        view_depth++;
    }
}
