/*
    dng_monsters.c -- the dungeon's monsters: stocking a level, their
    turns, their attacks, and the distance from each to the player.

    Translates from DNG: MON_TURNS, MON_NEXT, MON_STRIKE, MON_DAMAGE,
    THIEF_STEAL, CUBE_ARMOUR, GREMLIN_FOOD, LEVEL_INIT, MON_XY,
    RND_CELL, MUL_ADD, MON_DIST, SLOT_SAVE, DIST, SQRT_STEP, FIGHT_FLAG,
    STEP_X, STEP_Y, and NEG_TMP.

    A monster beside the player, north, south, east, or west, attacks.
    Its distance is 1 with a remainder of 0. Any other monster less than
    four cells away steps one cell toward the player, across if it can
    and otherwise up or down. That includes a monster diagonally next to
    the player, whose distance is 1 with a remainder of 1. Walls, hidden trapdoors, force
    fields, and other monsters stop a monster, and doors and secret
    doors don't.

    Departures from the original:

    - MON_TURNS keeps the slot it's working on in MON_SLOT, and here
      it's a local, which mon_strike() and its helpers take as a
      parameter. A successful theft and a mental attack end the
      monsters' turns, which the original does by returning from
      MON_TURNS in the middle of its loop, and here mon_strike()
      returns false.
    - LEVEL_INIT and MON_KILLED each have a copy of the code that puts
      a random free kind on the map, and OPEN_CMD has a copy of its
      pick of a free kind. Here they call mon_spawn() and
      mon_pick_free().
    - MUL_ADD adds A * Y to the 16-bit ACC by adding A Y times, and
      here its callers multiply. MON_XY loads a monster's cell into X
      and Y, and here its callers index mon_x and mon_y.
    - MON_DIST squares by repeated addition and takes the root by
      subtracting odd numbers. Here it squares with C's multiplication
      and keeps the subtraction for the root, and it returns the root
      and the remainder's low byte in a struct, where the original
      returns them in A and X.
    - The mind whipper's mental attack halves the low byte of the
      intelligence, adds 5, and stores the low byte, keeping the high
      byte. Here the whole intelligence is set. The two differ only for
      an intelligence above 255.
*/
#include "dng.h"

bool fight_flag;

uint8_t rnd_cell(void)
{
    uint8_t r;
    do {
        r = rnd() & 0x0F;
    } while (r == 0 || r >= 10);
    return r;
}

uint8_t mon_pick_free(void)
{
    for (;;) {
        uint8_t slot = rnd() & 0x07;
        if (slot != 0 && slot < 6 && mon_free[slot] != 0)
            return slot;
    }
}

void mon_spawn(void)
{
    uint8_t slot = mon_pick_free();
    mon_free[slot]--;
    uint8_t m = LEVEL_SQ[dng_level];
    if (m != 1)
        m = rnd_mod(m);
    mon_hp[slot] = 10 + m * slot;
    uint8_t x;
    uint8_t y;
    do {
        y = rnd_cell();
        x = rnd_cell();
    } while (DNG_MAP[y][x] != 0 || (x == dng_x && y == dng_y));
    mon_x[slot] = x;
    mon_y[slot] = y;
    DNG_MAP[y][x] = slot << 4;
}

void level_init(void)
{
    mon_base = (dng_level - 1) / 2 * 5 + 20;
    for (uint8_t slot = 5; slot != 0; slot--)
        mon_free[slot] = 1;
    for (uint8_t n = 3; n != 0; n--)
        mon_spawn();
}

/* The distance from a monster to the player, rounded down, and the
 * low byte of what the rounding dropped from its square, which is 0
 * when the distance is exact. */
struct mon_dist {
    uint8_t root;
    uint8_t rem;
};

/* Returns the distance from monster slot to the player. A coordinate
 * of $FF, or a square too large for 16 bits, gives a distance of
 * $FF. */
static struct mon_dist mon_dist(uint8_t slot)
{
    struct mon_dist d = {0xFF, 0};
    if (mon_x[slot] == 0xFF || dng_x == 0xFF)
        return d;
    uint8_t ax = dng_x >= mon_x[slot] ? dng_x - mon_x[slot] : mon_x[slot] - dng_x;
    uint8_t ay = dng_y >= mon_y[slot] ? dng_y - mon_y[slot] : mon_y[slot] - dng_y;
    uint16_t sx = (uint16_t)ax * ax;
    uint16_t sum = sx + (uint16_t)ay * ay;
    if (sum < sx)
        return d;
    /* 1 + 3 + 5 + ... + (2k - 1) = k^2 */
    uint16_t odd = 1;
    d.root = 0;
    while (sum >= odd) {
        sum -= odd;
        odd += 2;
        d.root++;
    }
    d.rem = (uint8_t)sum;
    return d;
}

/* Returns -1, 0, or 1, the step from from toward to. */
static int8_t step_toward(uint8_t to, uint8_t from)
{
    if (to == from)
        return 0;
    return (int8_t)(to - from) < 0 ? -1 : 1;
}

/* Returns whether a monster can step onto cell. */
static bool mon_can_enter(uint8_t cell)
{
    return cell != FEAT_WALL && cell != FEAT_TRAPDOOR && cell < FEAT_FIELD;
}

/* Moves monster slot to (x, y), leaving the feature of its old cell
 * there. */
static void mon_move(uint8_t slot, uint8_t x, uint8_t y)
{
    DNG_MAP[mon_y[slot]][mon_x[slot]] &= 0x0F;
    mon_x[slot] = x;
    mon_y[slot] = y;
    DNG_MAP[y][x] |= slot << 4;
}

/* Deals monster slot's ordinary blow, a random 1 to 256 hits. */
static void mon_damage(uint8_t slot)
{
    /* The limit, level + slot * level^2, can pass 255, but the original
     * rolls the sample's high byte only when that byte is already
     * nonzero, and it's zeroed before the loop. So the sample is one
     * rnd() byte, and the damage is at most 256. */
    uint16_t limit = dng_level + LEVEL_SQ[dng_level] * slot;
    uint16_t sample;
    do {
        sample = rnd();
    } while (sample >= limit);
    uint16_t damage = sample + 1;
    msg_print("Hit... ");
    num_pad = 0;
    print_num16(damage);
    msg_print(" damage");
    sfx_queue(SFX_RUMBLE);
    uint16_t hits = player.stats[STAT_HITS];
    player.stats[STAT_HITS] = hits - damage;
    if (hits < damage)
        dng_death();
}

/* The thief steals the first weapon the player owns besides hands and
 * the readied one, or deals an ordinary blow when there's none.
 * Returns false after a theft, which ends the monsters' turns. */
static bool thief_steal(uint8_t slot)
{
    for (uint8_t w = 1; w < 16; w++) {
        if (player.owned_weapons[w] == 0 || w == player.ready_weapon)
            continue;
        player.owned_weapons[w]--;
        msg_print("Thief stole a");
        if (w == WPN_AXE || w == WPN_AMULET)
            char_out('n');
        char_out(' ');
        str_nth(STR_WEAPONS, w);
        char_out('!');
        return false;
    }
    mon_damage(slot);
    return true;
}

/* The gelatinous cube dissolves the readied armour, or deals an
 * ordinary blow to a player in skin. */
static void cube_armour(uint8_t slot)
{
    if (player.ready_armour == 0) {
        mon_damage(slot);
        return;
    }
    msg_print("Armour destroyed!");
    player.owned_armour[player.ready_armour]--;
    player.ready_armour = 0;
}

/* Monster slot attacks the player. The attack misses unless rnd() is
 * at least half the stamina + 8 * the readied armour + 56. A hit is
 * an ordinary blow, except from the four kinds with blows of their own.
 * Returns false when the monsters' turns end with this attack. */
static bool mon_strike(uint8_t slot)
{
    MON_CV = 23;
    msg_print("~Attacked by ");
    uint8_t kind = slot + mon_base;
    str_nth_cap(STR_MONSTERS, kind);
    msg_print("!~");
    sfx_queue(SFX_NOISE);
    uint8_t defense = (uint8_t)player.stats[STAT_STA] / 2 + 8 * player.ready_armour + 56;
    fight_flag = true;
    if (rnd() < defense) {
        msg_print("Missed!");
        return true;
    }
    switch (kind) {
    case MON_THIEF:
        return thief_steal(slot);
    case MON_CUBE:
        cube_armour(slot);
        return true;
    case MON_GREMLIN:
        msg_print("A gremlin stole some food!");
        player.food /= 2;
        return true;
    case MON_WHIPPER:
        if (rnd() & 0x80) {
            msg_print("Mental attack!");
            player.stats[STAT_INT] = (uint8_t)player.stats[STAT_INT] / 2 + 5;
            return false;
        }
        break;
    }
    mon_damage(slot);
    return true;
}

void mon_turns(void)
{
    for (uint8_t slot = 5; slot != 0; slot--) {
        if (mon_free[slot] != 0)
            continue;
        struct mon_dist d = mon_dist(slot);
        if (d.root == 0 || (d.root == 1 && d.rem == 0)) {
            if (!mon_strike(slot))
                return;
            continue;
        }
        if (d.root >= 4)
            continue;
        uint8_t tx = mon_x[slot] + step_toward(dng_x, mon_x[slot]);
        uint8_t ty = mon_y[slot] + step_toward(dng_y, mon_y[slot]);
        if (tx != mon_x[slot] && mon_can_enter(DNG_MAP[mon_y[slot]][tx])) {
            mon_move(slot, tx, mon_y[slot]);
            continue;
        }
        if (mon_can_enter(DNG_MAP[ty][mon_x[slot]]))
            mon_move(slot, mon_x[slot], ty);
    }
}
