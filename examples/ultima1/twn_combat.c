/*
    twn_combat.c -- the Attack command, the townspeople's turn, and the
    distance from a townsperson to the player.

    Translates from TWN: CMD_ATTACK, TOWN_TICK, GUARD_COMBAT,
    NPC_WANDER, WANDER_BARD, WANDER_PUSH, RAND_STEP, RAND_ADJ, NPC_DIST,
    ISQRT, and WEAPON_HITKIND.

    Until the player has been caught stealing or has hit someone, the
    jester and the wench wander one cell at a time. The jester steals
    from the player when the player is in his way, and sometimes sings
    when something else is. After that, each guard within 8 cells
    steps toward the player, and each guard next to the player attacks.

    Departures from the original:

    - The loops over the townspeople keep the slot in NPC_IDX, which
      the routines they call read. Here the slot is a parameter.
    - RAND_ADJ leaves the cell it picks in ZP_TX and ZP_TY, and here
      rand_adj() writes it to a struct pos.
    - NPC_DIST also leaves its result in DIST_LO, which nothing reads.
    - WANDER_BARD adds $80 to the wisdom before its roll and doesn't
      use the sum, which looks like the start of a check against
      wisdom. Here the sum is left out.
    - NPC_DIST and ISQRT form the squares by repeated addition and the
      square root by subtracting odd numbers. Here the squares are
      multiplications, and isqrt() subtracts the odd numbers.
*/
#include "twn.h"

/* The number of cells each weapon reaches, 3 for the bow and the three
 * guns, 1 for the rest. */
static const uint8_t WEAPON_HITKIND[16] = {
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03,
    0x01, 0x01, 0x01, 0x01, 0x03, 0x01, 0x03, 0x03,
};

/* A cell of the map. */
struct pos {
    uint8_t col;
    uint8_t row;
};

/* Moves the person in slot slot to column col and row row, drawing
 * glyph glyph there and clearing the old cell. */
static void move_npc(uint8_t slot, uint8_t col, uint8_t row, uint8_t glyph)
{
    plot_glyph(TOWN_MAP.npc_x[slot], TOWN_MAP.npc_y[slot], GLYPH_BLANK);
    TOWN_MAP.npc_y[slot] = row;
    TOWN_MAP.npc_x[slot] = col;
    plot_glyph(col, row, glyph);
}

/* ---- The Attack command --------------------------------------------------- */

static void attack_missed(void)
{
    sfx_play(SFX_BUZZ);
    msg_print("Missed!");
}

/* Echoes the readied weapon and reads a direction. The blow travels
 * through open cells and cells below $16, as far as the weapon
 * reaches, and lands on the first person in its way, if it doesn't
 * miss. Hitting anyone sets aggro. A person killed is gone from the
 * map, and gives 15 experience, or less for the merchant, the
 * jester, and the wench. */
void cmd_attack(void)
{
    msg_print("with ");
    uint8_t weapon = player.ready_weapon;
    str_nth(STR_WEAPONS_S, weapon);
    /* Rope and spikes, the amulet, the wand, and the staff don't hit. */
    if (weapon == 4 || (weapon >= 8 && weapon < 11)) {
        query_mark();
        return;
    }
    msg_print(": ");
    uint8_t key = key_alias(key_idle());
    uint8_t dx = 0;
    uint8_t dy = 0;
    switch (key) {
    case 0x0B:
        dy = 0xFF;
        break;
    case 0x0A:
        dy = 1;
        break;
    case 0x15:
        dx = 1;
        break;
    case 0x08:
        dx = 0xFF;
        break;
    default:
        msg_print("Nothing");
        return;
    }
    get_command(key);
    putch_nl_cond();

    uint8_t range = WEAPON_HITKIND[weapon];
    uint8_t col = ZP_PLR_X;
    uint8_t row = ZP_PLR_Y;
    struct cell c;
    for (;;) {
        col += dx;
        row += dy;
        cell_probe(col, row, &c);
        if (c.code >= 0x16 && !c.open)
            break;
        if (--range == 0) {
            attack_missed();
            return;
        }
    }
    if (c.code < NPC_CODE + NPC_KING || c.code > NPC_CODE + NPC_WENCH) {
        attack_missed();
        return;
    }
    uint8_t kind = c.code - NPC_CODE;
    if (rnd() >= (uint8_t)(0x80 + (uint8_t)player.stats[STAT_AGI])) {
        attack_missed();
        return;
    }

    aggro = true;
    sfx_play(SFX_BUZZ);
    msg_print("Hit ");
    str_nth(STR_NPCS, kind);
    msg_print("! ");
    uint8_t limit = (uint8_t)player.stats[STAT_STR] + 3 * weapon;
    uint8_t damage;
    do
        damage = rnd();
    while (damage == 0 || damage >= limit);
    sfx_play(SFX_RUMBLE);

    uint8_t slot = c.slot;
    uint16_t hp = TOWN_MAP.npc_hp_lo[slot] | TOWN_MAP.npc_hp_hi[slot] << 8;
    uint16_t left = hp - damage;
    TOWN_MAP.npc_hp_lo[slot] = (uint8_t)left;
    TOWN_MAP.npc_hp_hi[slot] = (uint8_t)(left >> 8);
    if (damage <= hp) {
        num_pad = 0;
        print_num8(damage);
        msg_print(" damage");
        return;
    }
    TOWN_MAP.npc_type[slot] = NPC_NONE;
    TOWN_MAP.npc_x[slot] = 0xFF;
    TOWN_MAP.npc_y[slot] = 0xFF;
    TOWN_MAP.npc_hp_hi[slot] = 0xFF;
    msg_print("Killed!");
    uint8_t exp;
    if (kind == NPC_JESTER || kind == NPC_MERCHANT)
        exp = 1;
    else if (kind == NPC_WENCH)
        exp = 2;
    else
        exp = 15;
    player.exp += exp;
    if (player.exp > 9999)
        player.exp = 9999;
    plot_glyph(col, row, GLYPH_BLANK);
}

/* ---- The townspeople's turn ---------------------------------------------- */

/* Returns a random step, $FF for -1, 0, or 1, each a third of the
 * time. */
static uint8_t rand_step(void)
{
    uint8_t r = rnd();
    if (r < 0x55)
        return 0xFF;
    if (r < 0xAA)
        return 0;
    return 1;
}

/* Writes a random cell next to, or at, the person in slot slot to *p.
 * TODO: compiler bug. It should return the struct (twn.h, npc_at()). */
static void rand_adj(uint8_t slot, struct pos *p)
{
    p->col = TOWN_MAP.npc_x[slot] + rand_step();
    p->row = TOWN_MAP.npc_y[slot] + rand_step();
}

/* The guard next to the player attacks. A blow that takes more hits
 * than the player has kills the player. */
static void guard_combat(void)
{
    win_text();
    MON_CV = 23;
    msg_print("~Attacked by guard!~");
    sfx_play(SFX_NOISE);
    uint8_t defense = ((uint8_t)player.stats[STAT_STA] >> 1) + player.ready_armour * 8 + 0x38;
    idle_msg = true;
    if (rnd() < defense) {
        msg_print("Missed!");
        return;
    }
    uint8_t limit = (uint8_t)(player.stats[STAT_HITS] >> 8) * 2 + 15;
    uint8_t damage;
    do
        damage = rnd();
    while (damage == 0 || damage >= limit);
    msg_print("Hit... ");
    num_pad = 0;
    print_num8(damage);
    msg_print(" damage");
    sfx_play(SFX_RUMBLE);
    bool dead = player.stats[STAT_HITS] < damage;
    player.stats[STAT_HITS] -= damage;
    if (dead)
        twn_death();
}

/* The guard in slot slot steps toward the player, along the row or
 * the column, picked at random, or along the other when that cell is
 * taken. After a step, the second try probes the guard's own new cell,
 * which is never open, so a guard never steps twice. */
static void guard_step(uint8_t slot)
{
    uint8_t x = TOWN_MAP.npc_x[slot];
    uint8_t y = TOWN_MAP.npc_y[slot];
    uint8_t dx = 0;
    if (ZP_PLR_X > x)
        dx = 1;
    else if (ZP_PLR_X < x)
        dx = 0xFF;
    uint8_t dy = 0;
    if (ZP_PLR_Y > y)
        dy = 1;
    else if (ZP_PLR_Y < y)
        dy = 0xFF;
    uint8_t col = x + dx;
    uint8_t row = y + dy;
    bool across = rnd() & 0x80;
    for (uint8_t tries = 0; tries < 2; tries++) {
        struct cell c;
        if (across) {
            cell_probe(col, TOWN_MAP.npc_y[slot], &c);
            if (c.open) {
                row = TOWN_MAP.npc_y[slot];
                move_npc(slot, col, row, GLYPH_GUARD);
            }
        } else {
            cell_probe(TOWN_MAP.npc_x[slot], row, &c);
            if (c.open) {
                col = TOWN_MAP.npc_x[slot];
                move_npc(slot, col, row, GLYPH_GUARD);
            }
        }
        across = !across;
    }
}

/* The jester in slot slot steps to a random cell next to him when
 * it's open. When the player is in the way, he takes one of each
 * weapon the player has and hasn't readied, and when something else
 * is, he sometimes sings. */
static void wander_bard(uint8_t slot)
{
    struct pos to;
    rand_adj(slot, &to);
    struct cell c;
    cell_probe(to.col, to.row, &c);
    if (c.open) {
        move_npc(slot, to.col, to.row, GLYPH_JESTER);
        return;
    }
    if (c.code != PLAYER_CODE) {
        if (rnd() < 40) {
            MON_CV = 23;
            idle_msg = true;
            msg_print("~Iolo the Bard sings:~Ho eyoh he hum!");
        }
        return;
    }
    uint8_t stolen = 0;
    for (uint8_t w = 15; w != 0; w--) {
        if (player.owned_weapons[w] != 0 && w != player.ready_weapon) {
            player.owned_weapons[w]--;
            stolen++;
        }
    }
    /* The weapons are gone whether or not the roll below says so. */
    if (rnd() < stolen) {
        MON_CV = 23;
        idle_msg = true;
        msg_print("~Iolo stole something!");
    }
}

/* The wench in slot slot steps to a random cell next to her when it's
 * open, except onto a cell of code $6D. */
static void wander_push(uint8_t slot)
{
    struct pos to;
    rand_adj(slot, &to);
    struct cell c;
    cell_probe(to.col, to.row, &c);
    if (!c.open || c.code == 0x6D)
        return;
    move_npc(slot, to.col, to.row, GLYPH_WENCH);
}

/* Gives the jesters and the wenches their turn. */
static void npc_wander(void)
{
    for (int8_t slot = NPC_SLOTS - 1; slot >= 0; slot--) {
        uint8_t type = TOWN_MAP.npc_type[slot];
        if (type == NPC_JESTER)
            wander_bard((uint8_t)slot);
        else if (type == NPC_WENCH)
            wander_push((uint8_t)slot);
    }
}

void town_tick(void)
{
    if (!aggro) {
        npc_wander();
        return;
    }
    for (int8_t slot = NPC_SLOTS - 1; slot >= 0; slot--) {
        if (TOWN_MAP.npc_type[slot] != NPC_GUARD)
            continue;
        uint8_t dist = npc_dist((uint8_t)slot);
        if (dist < 2)
            guard_combat();
        else if (dist < 9)
            guard_step((uint8_t)slot);
    }
}

/* ---- Distance ------------------------------------------------------------ */

/* Returns the square root of n, rounded down. */
static uint8_t isqrt(uint16_t n)
{
    uint8_t root = 0;
    uint16_t odd = 1;
    while (n >= odd) {
        n -= odd;
        odd += 2;
        root++;
    }
    return root;
}

uint8_t npc_dist(uint8_t slot)
{
    uint8_t x = TOWN_MAP.npc_x[slot];
    if (x == 0xFF || ZP_PLR_X == 0xFF)
        return 0xFF;
    uint8_t dx = ZP_PLR_X >= x ? ZP_PLR_X - x : x - ZP_PLR_X;
    uint8_t y = TOWN_MAP.npc_y[slot];
    uint8_t dy = ZP_PLR_Y >= y ? ZP_PLR_Y - y : y - ZP_PLR_Y;
    uint16_t dx2 = (uint16_t)dx * dx;
    uint16_t sum = dx2 + (uint16_t)dy * dy;
    if (sum < dx2)
        return 0xFF;
    return isqrt(sum);
}
