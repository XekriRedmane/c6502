/*
    dng_gen.c -- the dungeon's level generator.

    Translates from DNG: DNG_GEN, SEED_RND, EDGE_PICK, SEED_A, SEED_B,
    WALL_POS_A, WALL_POS_B, EDGE_FEATURE, LEVEL_SQ, and DNG_TEMPLATE.

    A level starts as DNG_TEMPLATE, a border of wall and a pillar at
    every cell whose column and row are both even. Every structural
    choice comes from seed_rnd(), a generator seeded from the dungeon's
    place, outdoor position, and continent and from the level, so a
    level comes out the same each time the player arrives on it. Only
    whether a container is a chest or a coffin comes from rnd(), and so
    do the monsters (level_init()). The passes, in order, are these.

    1. Each cell between two pillars, with one coordinate odd and the
       other even, gets an opening, a secret door, or a door, 6, 6, and
       8 times in 20.
    2. 2 * level + 1 times, a random one of the 16 cells listed in
       WALL_POS_A and WALL_POS_B gets a wall, or a force field 96 times
       in 256. Odd levels swap the two lists' roles, which transposes
       the cells.
    3. level random cells between pillars get a chest or a coffin.
    4. The cell south of the arrival cell (1, 1) is opened, and ladders
       go at (7, 3) and (3, 7), down and up on even levels and up and
       down on odd ones. Level 10 loses its ladder down, and level 1
       has its only ladder up at (1, 1).
*/
#include "dng.h"

/* The generator's state. */
static uint8_t seed_a;
static uint8_t seed_b;

/* The cells that pass 2 can wall, one coordinate from each list. */
static const uint8_t WALL_POS_A[16] = {
    0x04, 0x08, 0x05, 0x02, 0x08, 0x01, 0x05, 0x04,
    0x06, 0x01, 0x03, 0x07, 0x03, 0x09, 0x02, 0x06,
};
static const uint8_t WALL_POS_B[16] = {
    0x01, 0x01, 0x02, 0x03, 0x03, 0x04, 0x04, 0x05,
    0x05, 0x06, 0x06, 0x06, 0x08, 0x08, 0x09, 0x09,
};

/* Pass 1's features, picked from at random. Entries 2 and 3, a
 * trapdoor and a hole, become secret doors when picked. */
static const uint8_t EDGE_FEATURE[20] = {
    0x00, 0x00, 0x02, 0x09, 0x00, 0x00, 0x03, 0x03, 0x03, 0x03,
    0x00, 0x00, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04, 0x04,
};

const uint8_t LEVEL_SQ[12] = {
    0x00, 0x01, 0x04, 0x09, 0x10, 0x19, 0x24, 0x31, 0x40, 0x51, 0x64, 0x79,
};

static const uint8_t DNG_TEMPLATE[11][11] = {
    {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01},
    {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01},
    {0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01},
    {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01},
    {0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01},
    {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01},
    {0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01},
    {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01},
    {0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01},
    {0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01},
    {0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01},
};

/* Steps the generator and returns the new seed_a, which is seed_a +
 * seed_b + 9, plus 1 when seed_a + 9 passes 255, because the carry
 * out of the first addition goes into the second. seed_b takes the
 * old seed_a. */
static uint8_t seed_rnd(void)
{
    uint8_t a = seed_a + 9 + seed_b + (seed_a >= 0xF7);
    seed_b = seed_a;
    seed_a = a;
    return a;
}

/* Returns a random feature for a cell between two pillars. */
static uint8_t edge_pick(void)
{
    uint8_t r;
    do {
        r = seed_rnd() & 0x1F;
    } while (r >= 20);
    uint8_t f = EDGE_FEATURE[r];
    if (f == FEAT_HOLE || f == FEAT_TRAPDOOR)
        f = FEAT_SECRET;
    return f;
}

void dng_gen(void)
{
    seed_a = (uint8_t)(player.place << 3) ^ player.out_x ^ dng_level;
    seed_b = (uint8_t)(player.out_y << 2) ^ player.cont;
    for (uint8_t y = 0; y < 11; y++)
        for (uint8_t x = 0; x < 11; x++)
            DNG_MAP[y][x] = DNG_TEMPLATE[y][x];

    for (uint8_t x = 8; x != 0; x -= 2) {
        for (int8_t y = 9; y > 0; y -= 2) {
            DNG_MAP[y][x] = edge_pick();
            DNG_MAP[x][y] = edge_pick();
        }
    }

    for (uint8_t n = 2 * dng_level + 1; n != 0; n--) {
        uint8_t feat = seed_rnd() < 0xA0 ? FEAT_WALL : FEAT_FIELD;
        uint8_t i = seed_rnd() & 0x0F;
        if (dng_level & 1)
            DNG_MAP[WALL_POS_B[i]][WALL_POS_A[i]] = feat;
        else
            DNG_MAP[WALL_POS_A[i]][WALL_POS_B[i]] = feat;
    }

    for (uint8_t n = dng_level; n != 0; n--) {
        uint8_t x = ((seed_rnd() & 3) + 1) * 2;
        uint8_t y = ((seed_rnd() & 3) + 1) * 2;
        if (seed_rnd() & 0x80)
            x++;
        else
            y++;
        DNG_MAP[y][x] = FEAT_CHEST + (rnd() & 1);
    }

    DNG_MAP[2][1] = FEAT_OPEN;
    if (dng_level & 1) {
        DNG_MAP[3][7] = FEAT_LADDER_UP;
        DNG_MAP[7][3] = FEAT_LADDER_DN;
    } else {
        DNG_MAP[3][7] = FEAT_LADDER_DN;
        DNG_MAP[7][3] = FEAT_LADDER_UP;
    }
    if (dng_level == 10)
        DNG_MAP[3][7] = FEAT_OPEN;
    if (dng_level == 1) {
        DNG_MAP[1][1] = FEAT_LADDER_UP;
        DNG_MAP[3][7] = FEAT_OPEN;
    }
    level_init();
}
