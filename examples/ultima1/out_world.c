/*
    out_world.c -- OUT's movement, the monsters' spawning, walking, and
    attacks, the object records, and reading the map.

    Translates from OUT: POS_LOAD, CMD_NORTH, CMD_SOUTH, CMD_EAST,
    CMD_WEST, MOVE_STEP, MOVE_DO, FOOD_TBL, TIME_TBL, FIND_LAND,
    MON_SPAWN, TIER_HP, MON_CLEAR, TURN_PASS, MON_DONE, AGGR_TBL,
    MON_ROAM, SIGN_ABS, MON_ACT, MON_MELEE, OBJ_PTR, OBJ_PTR_X,
    OBJ_PLACE_T, OBJ_SPAWN, OBJ_FIND_REMOVE, OBJ_REMOVE, CELL_RAND,
    CELL_TYPE, and CELL_HERE.

    Departures from the original:

    - The original passes cells in X and Y, the record being worked on
      in ZP_REC, a monster's step and its distance from the player in
      ZP_STEP_X, ZP_STEP_Y, ZP_SGN_X, and ZP_SGN_Y, and a map cell's
      address in ZP_CELL_PTR, all zero-page bytes. Here they're
      parameters, locals, and the pointer obj_cell() returns.
      MON_TCLASS, a byte past the end of the overlay's file, is a local
      of mon_roam().
    - MON_SPAWN counts its tries at finding a cell outside the viewport
      in ZP_TILE_TMP ($60), which it never sets, so each count starts
      where the last left off, or at the cell byte OBJ_REMOVE last
      stored there. Here the count is the static spawn_tries, which
      obj_remove() doesn't touch.
    - SIGN_ABS negates through the operand of an SBC that it writes,
      and the distance code in MON_ACT hides a TAY in the operand of a
      CMP. Both are ordinary arithmetic here.
    - CELL_TYPE keeps the row in the operand of an LDY, so that it
      returns with Y unchanged. cell_type() takes the row as a
      parameter, and doesn't promise to give Y back, because its
      callers would be no smaller for it.
    - OBJ_REMOVE returns the removed cell byte, which no caller uses,
      and obj_remove() returns nothing.
    - The four movement commands share POS_LOAD's position and branch
      into MOVE_STEP. Here they're one function, cmd_move().
    - FIND_WATER, SPAWN_AT_WATER, and SPAWN_AT_LAND aren't translated,
      because nothing in OUT calls SPAWN_AT_WATER or SPAWN_AT_LAND, and
      only SPAWN_AT_WATER calls FIND_WATER.
*/
#include "out.h"

/* The food each step costs, in BCD hundredths, by transport. */
static const uint8_t FOOD_TBL[10] = {
    0x50, 0x43, 0x36, 0x29, 0x21, 0x14, 0x07, 0x00,
    0x00, 0x00,
};
/* The moves each step costs, in BCD hundredths, by transport. A step
 * on foot adds its whole move with move_cnt_inc() instead. */
static const uint8_t TIME_TBL[11] = {
    0x00, 0x86, 0x71, 0x57, 0x43, 0x29, 0x14, 0x00,
    0x00, 0x00, 0x00,
};

const uint8_t TIER_HP[11] = {
    0x00, 0x0A, 0x14, 0x1E, 0x28, 0x32, 0x3C, 0x46,
    0x50, 0x5A, 0x64,
};

/* The least roll of rnd() with which a monster acts at all, by the
 * player's transport. A faster craft makes the monsters act less
 * often. */
static const uint8_t AGGR_TBL[11] = {
    0x00, 0x80, 0xAA, 0x00, 0x80, 0xC0, 0xE6, 0xE6,
    0xE6, 0xE6, 0xE6,
};

/* The messages for a refused step, a name table. They are for water,
 * mountains, an aircar in the woods, and a raft or a frigate at the
 * shore, whose message follows the transport's name. */
static const uint8_t STR_BLOCKED[87] =
    "You can't walk on water\xA1"
    "Mountains are impassable\xA1"
    "Aircars can't pass woods\xA1"
    "s like water\xA1";

/* The tries mon_spawn() has left at finding a cell outside the
 * viewport. */
static uint8_t spawn_tries;

bool is_monster(uint8_t tile)
{
    return tile >= 0x20 && tile < 0x5A;
}

uint8_t *obj_cell(uint8_t rec)
{
    return &MAP_BASE[player.obj_yc[rec] & 0x3F][player.obj_x[rec]];
}

uint8_t cell_type(uint8_t x, uint8_t y)
{
    if (x >= 64 || y >= 64)
        return 0;
    return MAP_BASE[y][x] >> 1;
}

uint8_t cell_here(void)
{
    return cell_type(ZP_PLR_X, ZP_PLR_Y);
}

/* A cell of the map with its cell code. */
struct coded_cell {
    struct cell at;
    uint8_t code;
};

/* Returns a random cell of the map with its cell code. The original
 * draws the row first. */
static struct coded_cell cell_rand(void)
{
    uint8_t y = rnd() & 0x3F;
    uint8_t x = rnd() & 0x3F;
    return (struct coded_cell){{x, y}, cell_type(x, y)};
}

struct cell find_land(void)
{
    struct coded_cell c;
    uint8_t tries = 0;
    do {
        c = cell_rand();
        /* Not water, mountains, or an object. */
        if (c.code != 0 && c.code < 8 && c.code != 3)
            break;
    } while (--tries != 0);
    return c.at;
}

/* Moves the player to (x, y) and charges the step, whose food and
 * moves depend on the transport. A step on a horse, a cart, or foot
 * also thumps. */
static void move_do(uint8_t x, uint8_t y)
{
    ZP_PLR_X = x;
    ZP_PLR_Y = y;
    edge_cross();
    uint8_t t = player.ready_transport;
    if (t == 0)
        move_cnt_inc();
    tick(FOOD_TBL[t], TIME_TBL[t], t < 3);
}

/* Refuses a step with message n of STR_BLOCKED. */
static void move_refuse(uint8_t n)
{
    str_nth(STR_BLOCKED, n);
    sfx_play_flush(SFX_TICK);
}

/* Water takes a raft, a frigate, or an aircar. Mountains stop
 * everyone, an aircar can't come down in forest, a raft or a frigate
 * can't go ashore, and the shuttle and the time machine don't travel
 * on the surface at all. A monster in the way is named. */
void cmd_move(int8_t dx, int8_t dy)
{
    uint8_t x = ZP_PLR_X + dx;
    uint8_t y = ZP_PLR_Y + dy;
    cursor_col1();
    uint8_t t = player.ready_transport;
    if (t >= 6) {
        msg_print("Can't travel on land!");
        sfx_play_flush(SFX_TICK);
        return;
    }
    uint8_t code = cell_type(x, y);
    if (code == 0) {
        if (t >= 3)
            move_do(x, y);
        else
            move_refuse(0);
        return;
    }
    if (code == 3) {
        move_refuse(1);
        return;
    }
    if (code >= 16) {
        msg_print("Blocked by a");
        uint8_t mon = (code - 4) >> 1;
        /* An evil trent, an orc, an evil ranger. */
        if (mon == 14 || mon == 16 || mon == 19)
            char_out('n');
        MON_CH++;
        /* The wandering warlock's name doesn't fit on the line. */
        if (mon == 20)
            putch_nl_col1();
        str_nth(STR_MONSTERS, mon);
        char_out('!');
        sfx_play_flush(SFX_TICK);
        return;
    }
    if (code == 2 && t == 5) {
        move_refuse(2);
        return;
    }
    if (t == 3 || t == 4) {
        str_nth_cap(STR_TRANSPORT, t);
        move_refuse(3);
        return;
    }
    move_do(x, y);
}

/* Spawns at most one monster, out of sight. Spawns when rnd() < 12,
 * or else when that same roll's low six bits are below the high byte
 * of the experience and its low three bits are 0. The kind is one of
 * the 15 outdoor monsters whose tier is below a bar of 2-14, and it
 * goes on its own terrain, which is water for kinds 0-3, forest for
 * 4-8, and grass for 9-14. Its hits are (exp / 256 + TIER_HP[tier]) / 2, randomized when
 * that's 5 or more. */
static void mon_spawn(void)
{
    if (player.obj_count >= 65)
        return;
    uint8_t r = rnd();
    if (r >= 12) {
        r &= 0x3F;
        if (r >= (uint8_t)(player.exp >> 8) || (r & 7) != 0)
            return;
        r = 0;
    }
    /* The original draws up to as many kinds as the roll that passed,
     * and 256 for a roll of 0. */
    uint8_t tries = r;
    uint8_t bar = rnd() & 7;
    if (bar == 0)
        return;
    bar <<= 1;
    uint8_t kind;
    for (;;) {
        kind = rnd_mod(15);
        if (MON_TIER[6 + kind] < bar)
            break;
        if (--tries == 0)
            return;
    }
    uint8_t terrain = kind < 4 ? 0 : kind < 9 ? 2 : 1;
    /* The original keeps the kind, relative to monster 6, in
     * player.cur_mon while it spawns. */
    player.cur_mon = kind;
    uint8_t code = 16 + 2 * kind;
    /* The box that the viewport's 19 x 9 cells cover. The original
     * chains the carry through its four subtractions and additions,
     * so the box reaches one cell further left and up than the
     * viewport, and shifts by a cell where a subtraction borrows or an
     * addition carries. */
    uint8_t px = ZP_PLR_X;
    uint8_t py = ZP_PLR_Y;
    uint8_t left = px - 10;
    if ((int8_t)left < 0)
        left = 0;
    uint16_t sum = px + 9 + (px >= 10);
    uint8_t right = (uint8_t)sum;
    bool carry = sum > 0xFF;
    uint8_t top = py - 4 - !carry;
    carry = py >= 4 + !carry;
    if ((int8_t)top < 0)
        top = 0;
    uint8_t bottom = py + 4 + carry;
    struct coded_cell c;
    for (;;) {
        c = cell_rand();
        if (c.code != terrain)
            continue;
        if (c.at.x < left || c.at.x >= right || c.at.y < top || c.at.y >= bottom)
            break;
        if (--spawn_tries == 0)
            return;
    }
    if (!obj_spawn(code, c.at.x, c.at.y))
        return;
    uint8_t hp = ((player.exp >> 8) + TIER_HP[MON_TIER[6 + kind]]) >> 1;
    if (hp >= 5)
        hp = (hp + rnd_mod(hp) + 1) >> 1;
    OBJ_HP[player.obj_count - 1] = hp;
}

void mon_clear(void)
{
    for (uint8_t i = player.obj_count; i != 0;) {
        i--;
        if (is_monster(player.obj_tile[i]))
            obj_remove(i);
    }
    player.cur_mon = 0;
    OBJ_HP[0] = 0xFF;
}

/* Returns whether a monster of terrain class cls can step onto
 * (x, y): a cell of the map that isn't the player's, whose terrain is
 * the class's, or forest for a land monster. A place counts as grass,
 * and an object as no terrain. */
static bool roam_ok(uint8_t x, uint8_t y, uint8_t cls)
{
    if (x >= 64 || y >= 64)
        return false;
    if (x == ZP_PLR_X && y == ZP_PLR_Y)
        return false;
    uint8_t code = cell_type(x, y);
    if (code >= 4 && code < 8)
        code = 1;
    return code == cls || (code == 2 && cls == 1);
}

/* Moves record rec to (x, y), putting back the terrain it covered. */
static void roam_to(uint8_t rec, uint8_t x, uint8_t y)
{
    *obj_cell(rec) = player.obj_under[rec];
    player.obj_x[rec] = x;
    player.obj_yc[rec] = y | player.cont_bits;
    uint8_t *c = obj_cell(rec);
    player.obj_under[rec] = *c;
    *c = player.obj_tile[rec];
}

/* Steps monster rec one cell toward the player, when its roll against
 * AGGR_TBL lets it act and the terrain lets it. It tests the two axes
 * in a random order, so that pursuit wiggles. Sea monsters (cell bytes
 * below $30) keep to water, the hidden archer ($38) and the evil trent
 * ($40) to forest, and the others to grass and forest. */
static void mon_roam(uint8_t rec)
{
    if (rnd() < AGGR_TBL[player.ready_transport])
        return;
    uint8_t tile = player.obj_tile[rec];
    uint8_t cls = 1;
    if (tile < 0x30)
        cls = 0;
    else if (tile == 0x38 || tile == 0x40)
        cls = 2;
    uint8_t tx = player.obj_x[rec];
    uint8_t ty = player.obj_yc[rec] & 0x3F;
    /* A player in the margin west or north of the map, a negative
     * position, is always toward the low side. */
    int8_t sx = 0;
    if ((int8_t)ZP_PLR_X < 0 || ZP_PLR_X < tx)
        sx = -1;
    else if (ZP_PLR_X != tx)
        sx = 1;
    int8_t sy = 0;
    if ((int8_t)ZP_PLR_Y < 0 || ZP_PLR_Y < ty)
        sy = -1;
    else if (ZP_PLR_Y != ty)
        sy = 1;
    /* With the x axis first, the original tests the x step a second
     * time when the y step fails, with the same result. */
    if ((rnd() & 0x80) == 0 && roam_ok(tx + sx, ty, cls))
        roam_to(rec, tx + sx, ty);
    else if (roam_ok(tx, ty + sy, cls))
        roam_to(rec, tx, ty + sy);
    else if (roam_ok(tx + sx, ty, cls))
        roam_to(rec, tx + sx, ty);
}

/* Monster rec strikes the player. It becomes the current fight, the
 * record that Prayer can remove. It hits when
 * rnd() < 200 - 8 * armour - stamina / 2, and deals rnd(2 * tier) + 1,
 * down to 0 hits. */
static void mon_melee(uint8_t rec)
{
    putch_nl_cond();
    player.tgt_rec = rec;
    uint8_t mon = (player.obj_tile[rec] >> 2) - 2;
    player.cur_mon = mon;
    str_nth_cap(STR_MONSTERS, mon);
    msg_print(" attacks! ");
    sfx_queue(SFX_NOISE);
    player_tile = 0x5E;
    draw_map();
    uint8_t defense = player.ready_armour * 8 + ((uint8_t)player.stats[STAT_STA] >> 1);
    if (rnd() < (uint8_t)(200 - defense)) {
        if (MON_CH >= 26)
            putch_nl_col1();
        msg_print("Hit! ");
        if (MON_CH >= 21)
            putch_nl_col1();
        uint8_t dmg = rnd_mod(MON_TIER[player.cur_mon] * 2) + 1;
        dmg_amt = dmg;
        print_num8(dmg);
        msg_print(" damage");
        int16_t hits = (int16_t)(player.stats[STAT_HITS] - dmg);
        player.stats[STAT_HITS] = hits < 0 ? 0 : (uint16_t)hits;
        stats_values();
        sfx_play(SFX_RUMBLE);
    } else {
        if (MON_CH >= 23)
            putch_nl_col1();
        msg_print("Missed!");
    }
    player_tile_set();
    draw_map();
}

/* The sign of a signed difference (-1, 0, or 1) and its absolute value,
 * as SIGN_ABS returns them in Y and A. */
struct sign_abs {
    int8_t sign;
    uint8_t abs;
};

static struct sign_abs sign_abs(int8_t d)
{
    if (d > 0)
        return (struct sign_abs){ 1, (uint8_t)d };
    if (d < 0)
        return (struct sign_abs){ -1, (uint8_t)-d };
    return (struct sign_abs){ 0, 0 };
}

/* Monster rec acts. It strikes a player one cell away along an axis.
 * At 2-3 cells along an axis, or 1-2 on a diagonal, which counts one
 * more, the four shooters (the dragon turtle, the pirate ship, the
 * hidden archer, and the wandering warlock) strike when no mountain
 * lies on the two cells toward the player. Any other monster walks. */
static void mon_act(uint8_t rec)
{
    uint8_t tx = player.obj_x[rec];
    uint8_t ty = player.obj_yc[rec] & 0x3F;
    struct sign_abs x = sign_abs((int8_t)(tx - ZP_PLR_X));
    struct sign_abs y = sign_abs((int8_t)(ty - ZP_PLR_Y));
    uint8_t dist;
    if (x.abs == 0)
        dist = y.abs;
    else if (y.abs == 0)
        dist = x.abs;
    else if (y.abs == x.abs)
        dist = y.abs + 1;
    else {
        mon_roam(rec);
        return;
    }
    if (dist >= 2) {
        uint8_t tile = player.obj_tile[rec];
        if (dist >= 4 || (tile != 0x28 && tile != 0x2C && tile != 0x38 && tile != 0x58)) {
            mon_roam(rec);
            return;
        }
        for (uint8_t range = 2; range != 0; range--) {
            tx -= x.sign;
            ty -= y.sign;
            if (cell_type(tx, ty) == 3) {
                mon_roam(rec);
                return;
            }
        }
    }
    mon_melee(rec);
}

void turn_pass(void)
{
    mon_spawn();
    for (uint8_t i = player.obj_count; i != 0;) {
        i--;
        if (is_monster(player.obj_tile[i]))
            mon_act(i);
    }
}

bool obj_spawn(uint8_t code, uint8_t x, uint8_t y)
{
    uint8_t n = player.obj_count;
    if (x >= 64 || y >= 64 || n >= 80)
        return false;
    uint8_t tile = code << 1;
    player.obj_tile[n] = tile;
    player.obj_yc[n] = y | player.cont_bits;
    player.obj_x[n] = x;
    uint8_t *c = obj_cell(n);
    player.obj_under[n] = *c;
    *c = tile;
    player.obj_count = n + 1;
    return true;
}

void obj_place_t(uint8_t code, uint8_t x, uint8_t y)
{
    if (code >= 8 && code < 16)
        obj_spawn(code, x, y);
}

void obj_find_remove(void)
{
    uint8_t x = ZP_PLR_X;
    uint8_t y = ZP_PLR_Y;
    if (x >= 64 || y >= 64)
        return;
    uint8_t yc = y | player.cont_bits;
    for (uint8_t i = player.obj_count; i != 0;) {
        i--;
        if (player.obj_yc[i] == yc && player.obj_x[i] == x) {
            obj_remove(i);
            return;
        }
    }
}

void obj_remove(uint8_t rec)
{
    if ((player.obj_yc[rec] & 0xC0) == player.cont_bits)
        *obj_cell(rec) = player.obj_under[rec];
    player.obj_count--;
    for (uint8_t i = rec; i < player.obj_count; i++) {
        player.obj_x[i] = player.obj_x[i + 1];
        player.obj_yc[i] = player.obj_yc[i + 1];
        player.obj_tile[i] = player.obj_tile[i + 1];
        player.obj_under[i] = player.obj_under[i + 1];
        OBJ_HP[i] = OBJ_HP[i + 1];
    }
}
