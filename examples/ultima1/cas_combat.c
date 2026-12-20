/*
    cas_combat.c -- the Attack command, and the people's turn: the
    Princess and the guards closing in on a player the King has turned
    against, the guards' blows, and the jester's and the Princess's
    wandering.

    Translates from CAS: CMD_ATTACK, ATTACK_HIT, ATTACK_KILL, AWARD_EXP,
    CASTLE_TICK, GUARD_HOME, GUARD_COMBAT, NPC_WANDER, WANDER_JESTER,
    WANDER_DRIFT, RAND_STEP, RAND_ADJ, NPC_DIST, STR_NPCS, and
    WEAPON_HITKIND.

    Departures from the original:

    - NPC_DIST squares each distance by repeated addition and takes the
      square root by subtracting the odd numbers in turn. npc_dist()
      multiplies, and keeps the subtraction, which is how a C programmer
      would take an integer square root without a library.
    - The guard's step in GUARD_HOME tries the two axes in a random
      order, and tries the second even after the first step was taken.
      By then the target of the second try is the guard's own new cell,
      which is never open, so the guard takes at most one step.
      guard_step() returns after the first step.
    - ATTACK_KILL compares the kind of the person killed with $CA, a
      kind no person has, to award 2 experience points. The comparison
      is left out.
    - The original keeps the loop's slot in NPC_IDX, the attack's
      reach in ATK_CNT, NPC_DIST's working values in DIST_IDX, DIST_LO,
      DIST_HI, and ABS_TMP, and the step's toggle in TICK_PHASE. Here
      they're locals.
*/
#include "cas.h"

/* The name of each kind of person, by its NPC_xxx index. */
static const uint8_t STR_NPCS[36] =
    "Kin\xE7"
    "Merchan\xF4"
    "Princes\xF3"
    "Guar\xE4"
    "Jeste\xF2"
    "Wenc\xE8";

/* The cells each weapon reaches along the direction of an attack. */
static const uint8_t WEAPON_HITKIND[16] = {
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x03,
    0x01, 0x01, 0x01, 0x01, 0x03, 0x01, 0x03, 0x03,
};

/* ---- Moving people --------------------------------------------------------- */

/* Returns -1, 0, or 1, the step from a toward b. The sign of the byte
 * b - a, which the original takes too, orders the two because the map's
 * columns and rows are all below 128. */
static int8_t step_toward(uint8_t a, uint8_t b)
{
    int8_t d = (int8_t)(uint8_t)(b - a);
    return d == 0 ? 0 : d < 0 ? -1 : 1;
}

/* Moves the person in slot to column x and row y and draws glyph g
 * there. */
static void move_npc(uint8_t slot, uint8_t x, uint8_t y, uint8_t g)
{
    cas_plot_glyph(CASTLE_MAP.npc_x[slot], CASTLE_MAP.npc_y[slot], GLYPH_BLANK);
    CASTLE_MAP.npc_x[slot] = x;
    CASTLE_MAP.npc_y[slot] = y;
    cas_plot_glyph(x, y, g);
}

/* Returns the distance from the player to the person in slot, rounded
 * down, or $FF when the slot is empty or the sum of the squares passes
 * 65,535. */
static uint8_t npc_dist(uint8_t slot)
{
    uint8_t nx = CASTLE_MAP.npc_x[slot];
    if (nx == 0xFF || ZP_PLR_X == 0xFF)
        return 0xFF;
    uint8_t dx = ZP_PLR_X >= nx ? ZP_PLR_X - nx : nx - ZP_PLR_X;
    uint8_t ny = CASTLE_MAP.npc_y[slot];
    uint8_t dy = ZP_PLR_Y >= ny ? ZP_PLR_Y - ny : ny - ZP_PLR_Y;
    uint16_t dx2 = (uint16_t)dx * dx;
    uint16_t dy2 = (uint16_t)dy * dy;
    if (dy2 > 0xFFFF - dx2)
        return 0xFF;
    uint16_t sum = dx2 + dy2;
    /* The sum of the first n odd numbers is n squared. */
    uint8_t root = 0;
    for (uint16_t odd = 1; sum >= odd; odd += 2) {
        sum -= odd;
        root++;
    }
    return root;
}

/* Returns -1, 0, or 1 at random, each about a third of the time. */
static int8_t rand_step(void)
{
    uint8_t r = rnd();
    if (r < 0x55)
        return -1;
    if (r < 0xAA)
        return 0;
    return 1;
}

/* A column and a row of the map. */
struct cell_xy {
    uint8_t x, y;
};

/* Returns a random cell next to the person in slot, or the person's own
 * cell. */
static struct cell_xy rand_adj(uint8_t slot)
{
    struct cell_xy t;
    t.x = CASTLE_MAP.npc_x[slot] + rand_step();
    t.y = CASTLE_MAP.npc_y[slot] + rand_step();
    return t;
}

/* ---- Attack --------------------------------------------------------------- */

/* Adds n to the player's experience, at most 9,999, and erases the
 * person killed at column x, row y. */
static void award_exp(uint8_t n, uint8_t x, uint8_t y)
{
    player.exp += n;
    if (player.exp >= 9999)
        player.exp = 9999;
    cas_plot_glyph(x, y, GLYPH_BLANK);
}

/* Prints the miss of an attack. */
static void attack_miss(void)
{
    sfx_play(SFX_BUZZ);
    msg_print("Missed!");
}

/* Empties the slot of the person killed, whose kind is kind and who
 * stood at column x, row y, and awards the experience. A dead jester
 * leaves a key, silver or gold at even odds. */
static void attack_kill(uint8_t slot, uint8_t kind, uint8_t x, uint8_t y)
{
    CASTLE_MAP.npc_type[slot] = NPC_NONE;
    CASTLE_MAP.npc_x[slot] = 0xFF;
    CASTLE_MAP.npc_y[slot] = 0xFF;
    CASTLE_MAP.npc_hp_hi[slot] = 0xFF;
    msg_print("Killed!");
    switch (kind) {
    case NPC_JESTER:
        key_kind = 1;
        if (rnd() < 0x80)
            key_kind++;
        msg_print("~Thou hast found a key!");
        award_exp(1, x, y);
        break;
    case NPC_KING:
        award_exp(20, x, y);
        break;
    case NPC_MERCHANT:
        award_exp(1, x, y);
        break;
    default:
        award_exp(15, x, y);
        break;
    }
}

/* Strikes the person of kind kind at column x, row y. Striking at the
 * King angers him whether the blow lands or not, and any blow that
 * lands angers him too. */
static void attack_hit(uint8_t kind, uint8_t x, uint8_t y)
{
    if (kind == NPC_KING)
        king_reject = 1;
    if (rnd() >= (uint8_t)(0x80 + player.stats[STAT_AGI])) {
        attack_miss();
        return;
    }
    king_reject = 1;
    sfx_play(SFX_BUZZ);
    msg_print("Hit ");
    str_nth(STR_NPCS, kind);
    msg_print("! ");
    /* A limit of 0 or 1 would loop forever, but strength is at least 10. */
    uint8_t limit = (uint8_t)(player.stats[STAT_STR] + 3 * player.ready_weapon);
    uint8_t damage;
    do {
        damage = rnd();
    } while (damage == 0 || damage >= limit);
    sfx_play(SFX_RUMBLE);
    uint8_t slot = hit_slot;
    /* Lord British, the King in slot 0 of place 0, takes no damage. */
    if (slot != 0 || player.place != 0) {
        uint16_t hp = CASTLE_MAP.npc_hp_lo[slot] | CASTLE_MAP.npc_hp_hi[slot] << 8;
        uint16_t left = hp - damage;
        CASTLE_MAP.npc_hp_lo[slot] = (uint8_t)left;
        CASTLE_MAP.npc_hp_hi[slot] = (uint8_t)(left >> 8);
        if (damage > hp) {
            attack_kill(slot, kind, x, y);
            return;
        }
    }
    num_pad = 0;
    print_num8(damage);
    msg_print(" damage");
}

/* The Attack command. Asks for a direction and strikes the first person
 * within the readied weapon's reach along it. The attack passes over
 * open cells and over the cells below $16, and stops at anything else. */
void cas_cmd_attack(void)
{
    msg_print("with ");
    str_nth(STR_WEAPONS_S, player.ready_weapon);
    uint8_t weapon = player.ready_weapon;
    /* The rope and spikes (4) and the amulet, wand, and staff (8-10)
     * don't strike, so they get only a question mark. */
    if (weapon == 4 || (weapon >= 8 && weapon < 11)) {
        query_mark();
        return;
    }
    msg_print(": ");
    int8_t dx = 0;
    int8_t dy = 0;
    uint8_t key = cas_key_idle();
    if (key != 0) {
        key = key_alias(key);
        switch (key) {
        case 0x0B: dy = -1; break;
        case 0x0A: dy = 1; break;
        case 0x15: dx = 1; break;
        case 0x08: dx = -1; break;
        default: break;
        }
    }
    if (dx == 0 && dy == 0) {
        msg_print("Pass");
        return;
    }
    get_command(key);
    putch_nl_col1();
    uint8_t x = ZP_PLR_X;
    uint8_t y = ZP_PLR_Y;
    for (uint8_t reach = WEAPON_HITKIND[weapon]; reach != 0; reach--) {
        x += dx;
        y += dy;
        struct cell c = cas_cell_probe(x, y);
        if (c.code < 0x16 || c.open)
            continue;
        if (c.code >= CELL_NPC && c.code < CELL_NPC + 6)
            attack_hit(c.code - CELL_NPC, x, y);
        else
            attack_miss();
        return;
    }
    attack_miss();
}

/* ---- The people's turn --------------------------------------------------- */

/* A guard next to the player strikes. The player's stamina and armour
 * make a miss likelier, and the player's hit points make the blow
 * harder. Death leaves the castle. */
static void guard_combat(void)
{
    win_text();
    text_scroll();
    msg_print(" Attacked by guard!~");
    sfx_play(SFX_NOISE);
    uint8_t defence = (uint8_t)((uint8_t)player.stats[STAT_STA] / 2
                                + 8 * player.ready_armour + 0x38);
    /* The original stores the defence as the flag, which makes the
     * command loop print its prompt again, since it's never 0. */
    cas_idle_msg = defence;
    if (rnd() < defence) {
        msg_print("Missed!");
        return;
    }
    uint8_t limit = (uint8_t)((player.stats[STAT_HITS] >> 8) * 4 + 0x14);
    uint8_t damage;
    do {
        damage = rnd();
    } while (damage == 0 || damage >= limit);
    msg_print("Hit... ");
    num_pad = 0;
    print_num8(damage);
    msg_print(" damage");
    sfx_play(SFX_RUMBLE);
    uint16_t hits = player.stats[STAT_HITS];
    player.stats[STAT_HITS] = hits - damage;
    if (damage > hits)
        cas_death();
}

/* Moves the guard in slot one cell toward column tx or row ty, along the
 * axis that horizontal picks first and along the other if that cell is
 * closed. */
static void guard_step(uint8_t slot, uint8_t tx, uint8_t ty, bool horizontal)
{
    for (uint8_t tries = 0; tries < 2; tries++) {
        uint8_t x = CASTLE_MAP.npc_x[slot];
        uint8_t y = CASTLE_MAP.npc_y[slot];
        if (horizontal) {
            if (cas_cell_probe(tx, y).open) {
                move_npc(slot, tx, y, GLYPH_GUARD);
                return;
            }
        } else {
            if (cas_cell_probe(x, ty).open) {
                move_npc(slot, x, ty, GLYPH_GUARD);
                return;
            }
        }
        horizontal = !horizontal;
    }
}

/* The people's turn once the King is angry. The Princess walks toward
 * the player, and each guard next to the player strikes, while each
 * guard fewer than 8 cells away steps toward the player. */
static void guard_home(void)
{
    if (npc_dist(1) >= 2) {
        uint8_t nx = CASTLE_MAP.npc_x[1];
        uint8_t ny = CASTLE_MAP.npc_y[1];
        uint8_t tx = nx + step_toward(nx, ZP_PLR_X);
        uint8_t ty = ny + step_toward(ny, ZP_PLR_Y);
        if (cas_cell_probe(tx, ty).open)
            move_npc(1, tx, ty, GLYPH_WALKER);
    }
    for (int8_t i = NPC_SLOTS - 1; i >= 0; i--) {
        if (CASTLE_MAP.npc_type[i] != NPC_GUARD)
            continue;
        uint8_t d = npc_dist((uint8_t)i);
        if (d < 2) {
            guard_combat();
            continue;
        }
        if (d >= 8)
            continue;
        uint8_t nx = CASTLE_MAP.npc_x[i];
        uint8_t ny = CASTLE_MAP.npc_y[i];
        uint8_t tx = nx + step_toward(nx, ZP_PLR_X);
        uint8_t ty = ny + step_toward(ny, ZP_PLR_Y);
        guard_step((uint8_t)i, tx, ty, (rnd() & 0x80) != 0);
    }
}

/* The jester's turn. He picks a random cell next to him and steps there
 * if it's open. If it's the player's cell, he takes one of each weapon
 * the player owns other than the readied one, and the player notices on
 * a roll that the player's wisdom makes likelier. If the cell is closed
 * for another reason, he sings of the key he carries about one turn in
 * six. */
static void wander_jester(uint8_t slot)
{
    struct cell_xy t = rand_adj(slot);
    struct cell c = cas_cell_probe(t.x, t.y);
    if (c.open) {
        move_npc(slot, t.x, t.y, GLYPH_JESTER);
        return;
    }
    if (c.code != CELL_PLAYER) {
        if (rnd() < 0x28) {
            cas_idle_msg++;
            text_scroll();
            msg_print(" Gwino the Jester sings:~I've got the key!");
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
    if (rnd() < (uint8_t)(0x80 + player.stats[STAT_WIS]) && stolen != 0) {
        cas_idle_msg++;
        text_scroll();
        msg_print(" The jester stole something!");
    }
}

/* The Princess's turn. She picks a random cell next to her and steps
 * there if it's open. */
static void wander_drift(uint8_t slot)
{
    struct cell_xy t = rand_adj(slot);
    if (cas_cell_probe(t.x, t.y).open)
        move_npc(slot, t.x, t.y, GLYPH_WALKER);
}

/* The people's turn while the King is calm. */
static void npc_wander(void)
{
    for (int8_t i = NPC_SLOTS - 1; i >= 0; i--) {
        uint8_t kind = CASTLE_MAP.npc_type[i];
        if (kind == NPC_JESTER)
            wander_jester((uint8_t)i);
        else if (kind == NPC_PRINCESS)
            wander_drift((uint8_t)i);
    }
}

void castle_tick(void)
{
    if (king_reject != 0)
        guard_home();
    else
        npc_wander();
}
