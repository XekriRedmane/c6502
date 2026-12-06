/*
    dng_combat.c -- the dungeon's Attack and Cast commands and the ten
    spells, a monster's death and its replacement, treasure, and the
    Open and Unlock commands.

    Translates from DNG: ATTACK_CMD, ATK_NOTHING, ATK_MISS, ATK_HIT,
    CAST_CMD, SPELL_VEC, SPELL_TBL, SP_OPEN, SP_OPENED, SPELL_FAIL,
    SP_UNLOCK, SP_MISSILE, SP_STEAL, SP_LADDER_DN, LADDER_PUT,
    SP_LADDER_UP, SP_BLINK, SP_CREATE, SP_DESTROY, SP_KILL, MON_KILLED,
    TREASURE, OPEN_CMD, UNLOCK_CMD, NONE_HERE, LOOT_CELL, TGT_X, TGT_Y,
    ADDEND, ADDEND_HI, ACC, ACC_HI, TMP_CNT, RANGE_CNT, KILL_SLOT,
    STR_INCANT, and WPN_RANGE.

    A kill pays experience, banked in winnings too, and treasure, and
    puts a new monster of a random free kind on the level. Killing the
    fifth kind of levels 3 to 10 completes the quest that a king gave
    for it.

    Departures from the original:

    - CAST_CMD dispatches through SPELL_VEC, the operand of a JMP that
      it patches with an address from SPELL_TBL. Here it's a switch on
      the spell, and SPELL_TBL is its case labels.
    - MON_KILLED takes the victim's slot in ACC and its cell in TGT_X
      and TGT_Y, and ATK_HIT takes the damage in ACC_HI and TMP_CNT.
      Here they're parameters. The original's other uses of its scratch
      bytes (ACC, ACC_HI, ADDEND, ADDEND_HI, TMP_CNT, RANGE_CNT, and
      KILL_SLOT) are locals.
    - TREASURE divides by repeated subtraction and multiplies through
      MUL_ADD, and MON_KILLED multiplies the slot by the level by
      repeated addition. Here the C multiplies and divides.
    - TREASURE prints the silver with PRINT_NUM16, whose high byte is
      left over from the count of gold. That count is at most 11, so the
      high byte is 0, and here the silver is printed alone.
*/
#include "dng.h"

/* The words of each spell 1-10, which casting it prints. */
static const uint8_t STR_INCANT[97] =
    "\"APERTUS!\xA2" /* 1: "APERTUS!" */
    "\"PECUNIA!\xA2" /* 2: "PECUNIA!" */
    "\"VASTO!\xA2" /* 3: "VASTO!" */
    "\"NUDO!\xA2" /* 4: "NUDO!" */
    "\"INFERUS\xA2" /* 5: "INFERUS" */
    "\"ASCENDO\xA2" /* 6: "ASCENDO" */
    "\"DUCIS-EDUCO!\xA2" /* 7: "DUCIS-EDUCO!" */
    "\"STRUXI!\xA2" /* 8: "STRUXI!" */
    "\"DELIO!\xA2" /* 9: "DELIO!" */
    "\"INTERFICIO!\xA2" /* 10: "INTERFICIO!" */
    ;

/* How many cells each weapon reaches. */
static const uint8_t WPN_RANGE[16] = {
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x05,
    0x05, 0x05, 0x05, 0x01, 0x05, 0x01, 0x05, 0x05,
};

/* The spells, by index into STR_SPELLS. Spell 0 is Prayer. */
enum : uint8_t {
    SPELL_OPEN = 1,
    SPELL_UNLOCK,
    SPELL_MISSILE,
    SPELL_STEAL,
    SPELL_LADDER_DN,
    SPELL_LADDER_UP,
    SPELL_BLINK,
    SPELL_CREATE,
    SPELL_DESTROY,
    SPELL_KILL,
};

/* Pays 9 + rnd(level^2) * (5 to 12) copper pence, a random 0 or 1 in
 * place of rnd(level^2) on level 1, and prints it as gold crowns,
 * silver pieces, and copper pence. The coin stops at 9999. */
static void treasure(void)
{
    uint8_t m;
    if (LEVEL_SQ[dng_level] == 1)
        m = rnd() & 1;
    else
        m = rnd_mod(LEVEL_SQ[dng_level]);
    uint8_t k = (rnd() & 7) + 5;
    uint16_t amount = 9 + m * k;
    player.coin += amount;
    if (player.coin >= 9999)
        player.coin = 9999;

    msg_print("~Thou dost find: ");
    num_pad = 0;
    uint8_t items = 0;
    uint16_t gold = amount / 100;
    uint8_t silver = amount % 100 / 10;
    uint8_t copper = amount % 10;
    if (gold != 0) {
        items++;
        print_num16(gold);
        msg_print(" gold");
    }
    if (silver != 0) {
        if (items != 0) {
            msg_print(",~");
            if (copper == 0)
                msg_print("and ");
        }
        items++;
        print_num16(silver);
        msg_print(" silver");
    }
    if (copper != 0) {
        if (items != 0) {
            msg_print(", ");
            if (items == 1)
                putch_nl_col1();
            msg_print("and ");
        }
        print_num8(copper);
        msg_print(" copper");
    }
    char_out('!');
}

/* Takes monster slot off the map at (x, y), puts a monster of a random
 * free kind on the map with mon_spawn(), pays rnd(1 to 5 * slot *
 * level) experience, up to 9999, completes the monster's quest, and
 * pays treasure. */
static void mon_killed(uint8_t slot, uint8_t x, uint8_t y)
{
    mon_free[slot] = 1;
    DNG_MAP[y][x] &= 0x0F;
    mon_spawn();
    uint8_t most = slot * dng_level * 5;
    uint8_t exp;
    do {
        exp = rnd();
    } while (exp >= most);
    exp++;
    winnings += exp;
    player.exp += exp;
    if (player.exp >= 9999)
        player.exp = 9999;
    if (slot == 5) {
        /* The quest of the fifth kind of levels 2t + 1 and 2t + 2 is
         * quest 2t - 1. Levels 1 and 2 have none. */
        uint8_t tier = (dng_level - 1) / 2;
        if (tier != 0) {
            uint8_t q = tier * 2 - 1;
            if (player.quest_flags[q] != 0 && !(player.quest_flags[q] & 0x80)) {
                player.quest_flags[q] = 0xFF;
                msg_print("~A quest is completed!");
            }
        }
    }
    treasure();
}

/* Takes damage from monster slot's hits, at (x, y), and kills it when
 * the damage is more than its hits. */
static void atk_hit(uint8_t slot, uint8_t x, uint8_t y, uint16_t damage)
{
    msg_print("Hit! ");
    uint16_t hp = mon_hp[slot];
    mon_hp[slot] = hp - damage;
    if (hp >= damage) {
        num_pad = 0;
        print_num16(damage);
        msg_print(" damage");
        return;
    }
    str_nth_cap(STR_MONSTERS, slot + mon_base);
    msg_print(" killed!");
    mon_killed(slot, x, y);
}

void attack_cmd(void)
{
    msg_print("with ");
    uint8_t w = player.ready_weapon;
    str_nth(STR_WEAPONS_S, w);
    /* Rope and spikes, and the amulet, the wand, and the staff, which
     * serve spells, are no weapons. */
    if (w == WPN_ROPE || (w >= WPN_AMULET && w < WPN_TRIANGLE)) {
        query_mark();
        return;
    }
    msg_print("~");
    uint8_t range = WPN_RANGE[w];
    uint8_t x = dng_x;
    uint8_t y = dng_y;
    uint8_t cell;
    for (;;) {
        x += dng_dx;
        y += dng_dy;
        cell = DNG_MAP[y][x];
        if (cell == FEAT_WALL || cell == FEAT_SECRET || cell == FEAT_DOOR
            || cell == FEAT_FIELD) {
            msg_print("Nothing");
            return;
        }
        if (cell >= 0x10)
            break;
        if (--range == 0) {
            msg_print("Nothing");
            return;
        }
    }
    uint8_t slot = cell >> 4;
    uint8_t chance = player.stats[STAT_AGI] + 128;
    if (rnd() >= chance) {
        sfx_play(SFX_BUZZ);
        msg_print("Missed!");
        return;
    }
    sfx_play(SFX_BUZZ);
    uint8_t limit = player.stats[STAT_STR] + 3 * w;
    uint8_t damage;
    do {
        damage = rnd();
    } while (damage == 0 || damage >= limit);
    sfx_play(SFX_RUMBLE);
    atk_hit(slot, x, y, damage);
}

/* Reports a spell that found nothing to work on. */
static void spell_fail(void)
{
    msg_print("Failed!");
    sfx_play(SFX_TONE);
}

/* Empties the container the player stands on and pays its treasure,
 * for the spells Open and Unlock. */
static void sp_opened(void)
{
    msg_print(" opened!");
    DNG_MAP[dng_y][dng_x] = FEAT_OPEN;
    sfx_play(SFX_SIREN);
    treasure();
}

/* Casts Open, which opens the coffin the player stands on with no risk
 * of its occupant. */
static void sp_open(void)
{
    if (DNG_MAP[dng_y][dng_x] != FEAT_COFFIN) {
        spell_fail();
        return;
    }
    msg_print("Coffin");
    sp_opened();
}

/* Casts Unlock, which opens the chest the player stands on with no
 * risk of its trap. */
static void sp_unlock(void)
{
    if (DNG_MAP[dng_y][dng_x] != FEAT_CHEST) {
        spell_fail();
        return;
    }
    msg_print("Chest");
    sp_opened();
}

/* Casts Magic Missile, which strikes the first monster within 5 cells
 * ahead for rnd(1 to the intelligence) hits, half as much again with
 * the amulet readied, twice as much with the wand, and three times as
 * much with the staff or the triangle. Walls, hidden trapdoors, secret
 * doors, and doors stop it. */
static void sp_missile(void)
{
    uint8_t x = dng_x;
    uint8_t y = dng_y;
    for (uint8_t reach = 5; reach != 0; reach--) {
        x += dng_dx;
        y += dng_dy;
        uint8_t cell = DNG_MAP[y][x];
        if (cell >= 0x10) {
            uint8_t base;
            do {
                base = rnd() & 0x7F;
            } while (base >= (uint8_t)player.stats[STAT_INT]);
            uint16_t damage = base + 1;
            switch (player.ready_weapon) {
            case WPN_AMULET:
                damage += damage / 2;
                break;
            case WPN_WAND:
                damage *= 2;
                break;
            case WPN_STAFF:
            case WPN_TRIANGLE:
                damage *= 3;
                break;
            }
            sfx_play(SFX_SIREN);
            atk_hit(cell >> 4, x, y, damage);
            return;
        }
        if (cell != FEAT_OPEN && cell < FEAT_CHEST)
            break;
    }
    spell_fail();
}

/* Finishes Ladder Down or Ladder Up by putting ladder, a ladder's
 * feature, where the player stands. */
static void ladder_put(uint8_t ladder)
{
    DNG_MAP[dng_y][dng_x] = ladder;
    msg_print("Ladder created!");
    sfx_play(SFX_SIREN);
}

/* Casts Blink, which moves the player to a random empty cell. */
static void sp_blink(void)
{
    uint8_t x;
    uint8_t y;
    do {
        x = rnd_cell();
        y = rnd_cell();
    } while ((x == dng_x && y == dng_y) || DNG_MAP[y][x] != 0);
    dng_y = y;
    dng_x = x;
    msg_print("Teleported!");
    sfx_play(SFX_SIREN);
}

/* Casts Create, which puts a force field in the empty cell ahead. */
static void sp_create(void)
{
    uint8_t *cell = cell_ahead();
    if (*cell != 0) {
        spell_fail();
        return;
    }
    *cell = FEAT_FIELD;
    msg_print("Field created!");
    sfx_play(SFX_SIREN);
}

/* Casts Destroy, which removes the force field ahead. */
static void sp_destroy(void)
{
    uint8_t *cell = cell_ahead();
    if (*cell != FEAT_FIELD) {
        spell_fail();
        return;
    }
    *cell = FEAT_OPEN;
    msg_print("Field destroyed!");
    sfx_play(SFX_SIREN);
}

/* Casts Kill, which kills the monster ahead. */
static void sp_kill(void)
{
    uint8_t x = dng_x + dng_dx;
    uint8_t y = dng_y + dng_dy;
    uint8_t cell = DNG_MAP[y][x];
    if (cell < 0x10) {
        spell_fail();
        return;
    }
    uint8_t slot = cell >> 4;
    str_nth_cap(STR_MONSTERS, slot + mon_base);
    msg_print(" destroyed!");
    sfx_play(SFX_SIREN);
    mon_killed(slot, x, y);
}

/* Casts the readied spell, using one of it up. A spell other than
 * Prayer fails unless rnd() is below the intelligence + 128, or the
 * player is a cleric (class 2). Prayer casts a random spell 1-10. */
void cast_cmd(void)
{
    uint8_t s = player.ready_spell;
    if (s != 0 && player.owned_spells[s] == 0) {
        msg_print("~Thou hast used up that spell!");
        sfx_play(SFX_TONE);
        return;
    }
    /* Prayer is never used up, but its count is still decremented,
     * so it can wrap from 0 to 255. */
    player.owned_spells[s]--;
    str_nth_cap(STR_SPELLS, s);
    if (s != 0 && player.class != 2) {
        uint8_t chance = player.stats[STAT_INT] + 128;
        if (rnd() >= chance) {
            msg_print(" - failed!");
            sfx_play(SFX_TONE);
            return;
        }
    }
    uint8_t spell = s;
    if (s == 0) {
        do {
            spell = rnd() & 0x0F;
        } while (spell == 0 || spell >= 11);
        msg_print("~\"POTENTIS-LAUDIS!\"");
    } else {
        msg_print("~");
        str_nth(STR_INCANT, spell - 1);
    }
    msg_print("~");
    switch (spell) {
    case SPELL_OPEN: sp_open(); break;
    case SPELL_UNLOCK: sp_unlock(); break;
    case SPELL_MISSILE: sp_missile(); break;
    case SPELL_STEAL: spell_fail(); break;    /* town magic */
    case SPELL_LADDER_DN:
        if (dng_level == 10)
            spell_fail();
        else
            ladder_put(FEAT_LADDER_DN);
        break;
    case SPELL_LADDER_UP: ladder_put(FEAT_LADDER_UP); break;
    case SPELL_BLINK: sp_blink(); break;
    case SPELL_CREATE: sp_create(); break;
    case SPELL_DESTROY: sp_destroy(); break;
    case SPELL_KILL: sp_kill(); break;
    }
}

/* Reports that the player stands on no container of the kind asked
 * for. */
static void none_here(void)
{
    msg_print(" - none here!");
    beep_huh();
}

/* Empties the container the player stands on and pays its
 * treasure. */
static void loot_cell(void)
{
    DNG_MAP[dng_y][dng_x] = FEAT_OPEN;
    treasure();
}

/* Opens the coffin the player stands on. Half the time, when a kind is
 * off the map and the cell ahead is empty, a monster of a random free
 * kind climbs out into the cell ahead, with 5 * level + slot hits, and
 * the coffin stays. Otherwise the coffin pays its treasure. */
void open_cmd(void)
{
    msg_print(" coffin");
    if (DNG_MAP[dng_y][dng_x] != FEAT_COFFIN) {
        none_here();
        return;
    }
    /* The original branches on the sign of rnd() - $68, so the
     * coffin pays when rnd() is $68-$E7. */
    uint8_t luck = rnd() - 0x68;
    uint8_t any_free = mon_free[0] | mon_free[1] | mon_free[2] | mon_free[3]
                       | mon_free[4] | mon_free[5];
    uint8_t *ahead = cell_ahead();
    if (luck < 0x80 || any_free == 0 || *ahead != 0) {
        loot_cell();
        return;
    }
    uint8_t slot = mon_pick_free();
    mon_free[slot] = 0;
    msg_print("~Watch out!");
    mon_x[slot] = dng_x + dng_dx;
    mon_y[slot] = dng_y + dng_dy;
    *ahead = slot << 4;
    mon_hp[slot] = (uint8_t)(dng_level * 5 + slot);
}

/* Opens the chest the player stands on. Unless the player is a thief
 * (class 4) or rnd() is below the agility + 128, its trap goes off for
 * level hits, and the chest stays shut. */
void unlock_cmd(void)
{
    msg_print(" chest");
    if (DNG_MAP[dng_y][dng_x] != FEAT_CHEST) {
        none_here();
        return;
    }
    if (player.class != 4) {
        uint8_t chance = player.stats[STAT_AGI] + 128;
        if (rnd() >= chance) {
            msg_print("~Thou hast set off a trap!");
            sfx_play(SFX_RUMBLE);
            uint16_t hits = player.stats[STAT_HITS];
            player.stats[STAT_HITS] = hits - dng_level;
            if (hits < dng_level)
                dng_death();
            return;
        }
    }
    loot_cell();
}
