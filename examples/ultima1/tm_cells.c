/*
    tm_cells.c -- the grid of cells, the drawing of the player, Mondain,
    and the gem in their cells, and the distance between two cells.

    Translates from TM: SCENE_REDRAW, CELL_PLACE, CELL_CLEAR,
    DRAW_MONDAIN, ERASE_MONDAIN, DRAW_GEM, DRAW_OBJ3, PROJECT_CELL,
    PROJECT_XY, PROJ_TBL, CELL_DISTANCE, CELL_DELTA_Y, CELL_DELTA_X,
    CELL_LOOKUP, CRAFT_REDRAW, REND_BSS, COORD_SUB, CELL_STATE, and
    CELL_COL.

    An actor that stands in a cell is drawn there by one frame of
    plot_vertex2() and then turned on, so that every later pass of the
    renderer animates it. Erasing it turns it off and draws ACTOR_BLANK
    over its cell.

    Departures from the original:

    - CELL_COL holds each row's offset in CELL_STATE, 21 times the row.
      Here CELL_STATE is cell_state[row][col].
    - PROJ_TBL holds the low bytes of the cells' pixel columns, then
      their high bytes, then the rows' scanlines. Here the columns are
      the 16-bit PROJ_X.
    - CRAFT_REDRAW saves the actors' flags in REND_BSS, 20 bytes in the
      overlay, and walks the grid with the destination's cell, which it
      leaves at column 0 and row 0. Here the copy and the walk are
      locals, and the destination is left alone. Nothing reads the
      destination before setting it.
    - COORD_SUB takes its two cells in $04-$05 and $08-$09, squares by
      adding in a loop, and returns the root in ZP_C3, with the
      remainder's low byte in ZP_C4, which nothing reads. Here it takes
      parameters, squares with C's *, and returns the root.
    - SCENE_REDRAW goes back to its test of player.cur_mon for each
      cell it finds taken. Here it tests once, since nothing in between
      changes it.
*/
#include "tm.h"

uint8_t cell_state[GRID_ROWS][GRID_COLS] = {
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 2, 2, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 2, 0, 0, 0, 0, 0, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 0, 0, 0, 0, 0, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 2, 2, 2, 2, 2, 0, 2, 0, 0, 0, 0, 0, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 2, 0, 2, 2, 2, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
};

uint8_t mondain_x, mondain_y;
uint8_t gem_x, gem_y;
uint8_t dst_x, dst_y;
uint8_t mondain_actor;
uint8_t gem_actor;

/* The pixel column of each column of cells and the scanline of each
 * row. Column 0 and row 0, the hull, are never drawn. */
static const uint16_t PROJ_X[20] = {
    0, 7, 21, 35, 49, 63, 77, 91, 105, 119,
    133, 147, 161, 175, 189, 203, 217, 231, 245, 259,
};
static const uint8_t PROJ_Y[10] = {
    0, 8, 24, 40, 56, 72, 88, 104, 120, 136,
};

void scene_redraw(void)
{
    if (player.cur_mon == MONDAIN_IDLE)
        return;
    do {
        dst_x = rnd_mod(19) + 1;
        dst_y = rnd_mod(9) + 1;
    } while (cell_lookup() != CELL_EMPTY);
    project_xy(ACTOR_SPARK, dst_x, dst_y);
    plot_vertex2(ACTOR_SPARK, 0, 0);
}

void cell_place(void)
{
    project_xy(ACTOR_PLAYER, ZP_PLR_X, ZP_PLR_Y);
    plot_vertex2(ACTOR_PLAYER, 0, 1);
    place_shape(ACTOR_PLAYER, true);
    cell_state[ZP_PLR_Y][ZP_PLR_X] = CELL_PLAYER;
}

void cell_clear(void)
{
    place_shape(ACTOR_PLAYER, false);
    project_cell(ZP_PLR_X, ZP_PLR_Y);
    cell_state[ZP_PLR_Y][ZP_PLR_X] = CELL_EMPTY;
}

void draw_mondain(void)
{
    project_xy(mondain_actor, mondain_x, mondain_y);
    plot_vertex2(mondain_actor, 0, 1);
    place_shape(mondain_actor, true);
    cell_state[mondain_y][mondain_x] = CELL_MONDAIN;
}

void erase_mondain(void)
{
    place_shape(mondain_actor, false);
    project_cell(mondain_x, mondain_y);
    cell_state[mondain_y][mondain_x] = CELL_EMPTY;
}

void draw_gem(void)
{
    project_xy(gem_actor, gem_x, gem_y);
    plot_vertex2(gem_actor, 0, 1);
    place_shape(gem_actor, true);
    cell_state[gem_y][gem_x] = CELL_GEM;
}

void draw_obj3(void)
{
    place_shape(gem_actor, false);
    project_cell(gem_x, gem_y);
    cell_state[gem_y][gem_x] = CELL_EMPTY;
}

void project_cell(uint8_t col, uint8_t row)
{
    project_xy(ACTOR_BLANK, col, row);
    plot_vertex2(ACTOR_BLANK, 0, 1);
}

void project_xy(uint8_t actor, uint8_t col, uint8_t row)
{
    plot_vertex(actor, PROJ_X[col], PROJ_Y[row]);
}

uint8_t cell_distance(void)
{
    return coord_sub(ZP_PLR_X, ZP_PLR_Y, mondain_x, mondain_y);
}

uint8_t cell_delta_y(int8_t d)
{
    dst_y = mondain_y + d;
    dst_x = mondain_x;
    return cell_lookup();
}

uint8_t cell_delta_x(int8_t d)
{
    dst_x = mondain_x + d;
    dst_y = mondain_y;
    return cell_lookup();
}

uint8_t cell_lookup(void)
{
    return cell_state[dst_y][dst_x];
}

void craft_redraw(void)
{
    view_clear();
    /* Draw the fields with ACTOR_FIELD alone on. */
    bool saved[ACTOR_COUNT];
    for (uint8_t a = 0; a < ACTOR_COUNT; a++) {
        saved[a] = actor_on[a];
        actor_on[a] = false;
    }
    place_shape(ACTOR_FIELD, true);
    for (uint8_t col = GRID_COLS - 2; col != 0; col--) {
        for (uint8_t row = GRID_ROWS - 2; row != 0; row--) {
            if (cell_state[row][col] == CELL_FIELD) {
                project_xy(ACTOR_FIELD, col, row);
                anim_frame();
            }
        }
    }
    for (uint8_t a = 0; a < ACTOR_COUNT; a++)
        actor_on[a] = saved[a];
    place_shape(ACTOR_FIELD, false);
}

uint8_t coord_sub(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2)
{
    uint8_t dx = x1 >= x2 ? x1 - x2 : x2 - x1;
    uint8_t dy = y1 >= y2 ? y1 - y2 : y2 - y1;
    uint16_t sum = (uint16_t)dx * dx;
    uint16_t dy2 = (uint16_t)dy * dy;
    if (dy2 > 0xFFFF - sum)
        return 0xFF;
    sum += dy2;
    /* The square root, found by taking away the odd numbers 1, 3, 5,
     * and so on, whose first n add up to n * n. */
    uint8_t root = 0;
    for (uint16_t odd = 1; sum >= odd; odd += 2) {
        sum -= odd;
        root++;
    }
    return root;
}
