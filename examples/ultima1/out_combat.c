/*
    out_combat.c -- OUT's aiming, the Attack, Cast, and Fire commands,
    Prayer, and the damage, loot, and experience of a hit.

    Translates from OUT: DIR_PROMPT, PROJ_WALK, MON_FIND, CMD_ATTACK,
    MISS_MSG, MON_HIT, COIN_DIGIT, PRINT_THE_MON, TGT_REMOVE,
    SCORE_CLAMP, CMD_CAST, INCANT, PRAYER, CMD_FIRE, and WEAP_RANGE.

    Attack, Cast, and Fire aim the same way. dir_prompt() reads a
    direction, proj_walk() moves along it from the player until it
    finds a monster, and mon_hit() deals the damage.

    Departures from the original:

    - DIR_PROMPT leaves the aim in ZP_TGT_X, ZP_TGT_Y, ZP_STEP_X, and
      ZP_STEP_Y, PROJ_WALK leaves the cell it reached there, and
      MON_FIND leaves the record it found in ZP_REC and its cell in
      ZP_CELL_PTR. Here the aim is a struct aim, the record is a return
      value and a parameter, and the cell is a pointer from obj_cell().
    - Where CMD_CAST jumps back to OUT_MAIN, which skips the world's
      turn, cmd_cast() returns false.
    - MON_HIT stores the damage in the low byte of DMG_AMT alone, and
      here dmg_amt gets the whole 16 bits, the high byte 0. Nothing
      reads the high byte after OUT writes it.
    - COIN_DIGIT reads its text from the bytes after its JSR, and here
      the text is a parameter.
    - CMD_CAST compares the class by its low byte alone, and
      cmd_cast() compares the whole class, which is 0-4.
    - TGT_REMOVE also sets ZP_REC to 0, which nothing reads before
      TURN_PASS sets it again.
*/
#include "out.h"

/* An aim, from dir_prompt(). The shot starts at the player's cell
 * (x, y) and moves (dx, dy) a step. */
struct aim {
    uint8_t x;
    uint8_t y;
    int8_t dx;
    int8_t dy;
};

/* The reach of each weapon of STR_WEAPONS for Attack. A reach of 0
 * means the weapon can't attack. Those are the rope and spikes, the
 * amulet, the wand, and the staff, and the last three scale Magic
 * Missile in Cast instead. */
static const uint8_t WEAP_RANGE[16] = {
    0x01, 0x01, 0x01, 0x01, 0x00, 0x01, 0x01, 0x03,
    0x00, 0x00, 0x00, 0x01, 0x03, 0x01, 0x03, 0x03,
};

/* The spoken spells, a name table: Magic Missile's, then Kill's. */
static const uint8_t INCANT[38] =
    "~\"DELCIO-ERE-UI!\"\xA0"
    "~\"INTERFICIO-NUNC!\"\xA0";

/* Prints ": ", reads a key, and when it's one of the four directions,
 * echoes its name and fills in *aim. Prints "nothing" and returns
 * false for any other key. */
static bool dir_prompt(struct aim *aim)
{
    msg_print(": ");
    uint8_t key = key_alias(key_or_idle());
    for (int8_t i = CMD_WEST; i >= CMD_NORTH; i--) {
        if (CMD_KEYS[i] == key) {
            str_nth(STR_COMMANDS, (uint8_t)i);
            aim->x = ZP_PLR_X;
            aim->y = ZP_PLR_Y;
            aim->dx = 0;
            aim->dy = 0;
            switch (i) {
            case CMD_NORTH:
                aim->dy = -1;
                break;
            case CMD_SOUTH:
                aim->dy = 1;
                break;
            case CMD_EAST:
                aim->dx = 1;
                break;
            default:
                aim->dx = -1;
                break;
            }
            return true;
        }
    }
    str_first(READY_CLASSES);
    return false;
}

/* Returns the record of the monster at (x, y), or NO_REC. A monster
 * found becomes the current fight, so player.cur_mon is set to its
 * index into STR_MONSTERS and player.tgt_rec to its record. */
static uint8_t mon_find(uint8_t x, uint8_t y)
{
    for (uint8_t i = player.obj_count; i != 0;) {
        i--;
        uint8_t tile = player.obj_tile[i];
        if (player.obj_x[i] == x && (player.obj_yc[i] & 0x3F) == y && is_monster(tile)) {
            player.cur_mon = (tile >> 2) - 2;
            player.tgt_rec = i;
            return i;
        }
    }
    return NO_REC;
}

/* Moves along the aim up to range cells, and returns the record of the
 * first monster met, or NO_REC when mountains stop the shot or it
 * reaches no monster. */
static uint8_t proj_walk(const struct aim *aim, uint8_t range)
{
    uint8_t x = aim->x;
    uint8_t y = aim->y;
    do {
        x += aim->dx;
        y += aim->dy;
        if (cell_type(x, y) == 3)
            return NO_REC;
        uint8_t rec = mon_find(x, y);
        if (rec != NO_REC)
            return rec;
    } while (--range != 0);
    return NO_REC;
}

/* Shows splash, a cell byte, over record rec for one frame. */
static void hit_flash(uint8_t rec, uint8_t splash)
{
    uint8_t *c = obj_cell(rec);
    *c = splash;
    draw_map();
    *c = player.obj_tile[rec];
}

/* Prints " the <monster>! " for the current fight. */
static void print_the_mon(void)
{
    msg_print(" the ");
    str_nth(STR_MONSTERS, player.cur_mon);
    msg_print("! ");
}

/* Prints the digit d, skips a column, and prints text, which follows
 * the JSR as in the original. A new line is started first when the
 * cursor is past column 20. */
static void coin_digit(uint8_t d, const char *text [[c6502::inline_string]])
{
    if (MON_CH >= 21)
        putch_nl_col1();
    print_digit(d);
    MON_CH++;
    msg_print(text);
}

/* Caps the experience and the coin at 9999, so that the stats panel's
 * four digits hold them, and redraws the stats. */
static void score_clamp(void)
{
    if (player.exp >= 10000)
        player.exp = 9999;
    if (player.coin >= 10000)
        player.coin = 9999;
    stats_values();
}

bool tgt_remove(void)
{
    uint8_t rec = player.tgt_rec;
    if (rec >= player.obj_count || !is_monster(player.obj_tile[rec]))
        return false;
    obj_remove(rec);
    player.cur_mon = 0;
    player.tgt_rec = 0xFF;
    return true;
}

/* Deals dmg to the monster of record rec, the current fight. When the
 * monster survives, the damage is printed. When it dies, it's removed,
 * and the player gains experience and coin, with the coin printed as
 * digits of copper, silver, and gold. */
static void mon_hit(uint8_t rec, uint8_t dmg)
{
    dmg_amt = dmg;
    num_pad = 0;
    uint8_t hp = OBJ_HP[rec];
    if (hp > dmg) {
        OBJ_HP[rec] = hp - dmg;
        msg_print("~Hit");
        print_the_mon();
        if (MON_CH >= 21)
            putch_nl_col1();
        print_num8(dmg);
        msg_print(" damage");
        sfx_play(SFX_RUMBLE);
        return;
    }
    msg_print("~Killed");
    print_the_mon();
    sfx_play(SFX_RUMBLE);
    uint8_t tier = MON_TIER[player.cur_mon];
    uint8_t exp = TIER_HP[tier] >> 1;
    /* RND_MOD returns with the carry set, and the ADC after it adds the
     * carry, so a gain of 2 or more becomes a random 1 to exp. */
    if (exp >= 2)
        exp = rnd_mod(exp) + 1;
    player.exp += exp;
    uint8_t coin = rnd_mod(tier * 4) + 10;
    uint32_t bcd = bin2bcd(coin);
    if ((bcd & 0x0F) != 0)
        coin_digit(bcd & 0x0F, "copper! ");
    if (((bcd >> 4) & 0x0F) != 0)
        coin_digit((bcd >> 4) & 0x0F, "silver! ");
    if (((bcd >> 8) & 0xFF) != 0)
        coin_digit((bcd >> 8) & 0xFF, "gold!");
    player.coin += coin;
    score_clamp();
    tgt_remove();
}

void cmd_attack(void)
{
    msg_print("with ");
    uint8_t weapon = player.ready_weapon;
    str_nth(STR_WEAPONS_S, weapon);
    uint8_t range = WEAP_RANGE[weapon];
    if (range == 0) {
        query_mark();
        return;
    }
    struct aim aim;
    if (!dir_prompt(&aim))
        return;
    sfx_queue(SFX_BUZZ);
    uint8_t rec = proj_walk(&aim, range);
    if (rec == NO_REC) {
        msg_print("~Miss!");
        return;
    }
    hit_flash(rec, 0x5E);
    if (rnd() >= (uint8_t)(player.stats[STAT_AGI] + 0x80)) {
        msg_print("~Missed");
        print_the_mon();
        return;
    }
    uint8_t dmg = rnd_mod(player.ready_weapon * 8 + player.stats[STAT_STR]);
    mon_hit(rec, (dmg >> 1) + 1);
}

/* Spell 0, which costs nothing. Raises hits below 15 to 15, or else
 * food below 15 to 15, or else removes the current fight one time in
 * four. */
static void prayer(void)
{
    msg_print("~\"POTENTIS-LAUDIS!\"");
    sfx_queue(SFX_SIREN);
    if (player.stats[STAT_HITS] < 15) {
        player.stats[STAT_HITS] = 15;
        msg_print(" Shazam!");
        return;
    }
    if (player.food < 15) {
        player.food = 15;
        msg_print(" Shazam!");
        return;
    }
    if ((rnd() & 3) == 0 && tgt_remove()) {
        msg_print("~Monster removed!");
        return;
    }
    no_effect_msg();
}

/* Outdoors only Magic Missile (spell 3) and Kill (spell 10) can be
 * cast, and any other spell is used up for nothing. A cast aims like
 * an attack with a reach of 3, and fails when rnd() >= wisdom + 128,
 * except for a cleric (class 2). */
bool cmd_cast(void)
{
    print_spell();
    uint8_t spell = player.ready_spell;
    if (spell == 0) {
        prayer();
        return true;
    }
    if (player.owned_spells[spell] == 0) {
        msg_print("~You've used up that spell!");
        beep_cmd();
        return true;
    }
    if (spell != 3 && spell != 10) {
        player.owned_spells[spell]--;
        msg_print("~Failed, dungeon spell only!");
        beep_cmd();
        return true;
    }
    struct aim aim;
    if (!dir_prompt(&aim))
        return false;
    sfx_queue(SFX_SIREN);
    player.owned_spells[spell]--;
    str_nth(INCANT, spell >= 10 ? 1 : 0);
    if (player.class != 2 && rnd() >= (uint8_t)(player.stats[STAT_WIS] + 0x80)) {
        msg_print("Failed!");
        beep_cmd();
        return false;
    }
    uint8_t rec = proj_walk(&aim, 3);
    if (rec == NO_REC) {
        msg_print("Miss!");
        beep_cmd();
        return false;
    }
    hit_flash(rec, 0x5C);
    if (player.ready_spell != 3) {
        /* Kill deals 255, which is at least any monster's hits. */
        mon_hit(rec, 0xFF);
        return true;
    }
    /* Magic Missile deals rnd(intelligence) + 1, times 1.5 with the
     * amulet (weapon 8), 2 with the wand (9), and 3 with the staff or
     * the triangle (10, 11). Each product is a byte, so three times a
     * base above 85 wraps around, and the amulet halves the wrapped
     * product. The C keeps this bug of the original. */
    uint8_t base = rnd_mod(player.stats[STAT_INT]) + 1;
    uint8_t dmg = base;
    uint8_t weapon = player.ready_weapon;
    if (weapon >= 8 && weapon < 12) {
        dmg = base * 2;
        if (weapon != 9) {
            dmg += base;
            if (weapon == 8)
                dmg >>= 1;
        }
    }
    mon_hit(rec, dmg);
    return true;
}

/* Fires the cannons of a frigate (transport 4) or the lasers of an
 * aircar (5), with a reach of 3. A shot misses 51 times in 256, and a
 * hit deals rnd(TIER_HP[transport]) + 31. */
void cmd_fire(void)
{
    uint8_t t = player.ready_transport;
    if (t == 4) {
        msg_print("cannons");
    } else if (t == 5) {
        msg_print("lasers");
    } else {
        msg_print("what");
        query_mark();
        return;
    }
    struct aim aim;
    if (!dir_prompt(&aim))
        return;
    sfx_queue(SFX_FADE);
    uint8_t rec = proj_walk(&aim, 3);
    if (rec == NO_REC) {
        msg_print("~Miss!");
        return;
    }
    hit_flash(rec, 0x5E);
    if (rnd() < 0x33) {
        msg_print("~Missed");
        print_the_mon();
        return;
    }
    /* The original adds 30 with an ADC, which also adds the carry that
     * RND_MOD returns set. */
    mon_hit(rec, rnd_mod(TIER_HP[player.ready_transport]) + 31);
}
