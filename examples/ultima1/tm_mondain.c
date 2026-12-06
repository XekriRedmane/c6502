/*
    tm_mondain.c -- the player's moves on the grid, the scene's turn,
    Mondain's moves, blows, and spells, and the player's death.

    Translates from TM: TM_MOVE_N, TM_MOVE_S, TM_MOVE_E, TM_MOVE_W,
    SCREEN_FLASH, SCENE_TICK, MONDAIN_TURN, MONDAIN_STEP, MONDAIN_MELEE,
    MONDAIN_CAST, MONDAIN_SPELL_TBL, MONDAIN_HIT, TM_DEATH, and
    NEGATE_SIGN.

    Before the fight starts, the scene's turn only hints at Mondain's
    chanting. Once the fight has started, Mondain strikes when he's next
    to the player. Within 6 cells he casts a spell half the time and
    otherwise steps toward the player, and farther away he always
    steps. While the gem is below 500 he flees, and each turn he's
    cornered the gem regains 5 hits, until at 500 he turns back to
    fight. While he's down the gem regains 25 hits a turn, and he gets
    up, fleeing, once the gem's hits are back to 0 or more.

    Departures from the original:

    - TM_MOVE_N, TM_MOVE_S, TM_MOVE_E, and TM_MOVE_W load the step and
      fall into the shared code. Here tm_move() takes the step.
    - SCENE_TICK computes Mondain's step toward the player in ZP_M2 and
      ZP_M3 and falls into MONDAIN_TURN, which passes them on to
      MONDAIN_STEP. Here they're parameters.
    - MONDAIN_TURN, fleeing, turns a step of 0 into a random one and
      flips the step's sign bit. A random step of 0 becomes $80, minus
      zero, which leads MONDAIN_STEP to try Mondain's own cell. That
      cell holds him, so the try fails as a step of 0 does. Here the
      step is negated.
    - MONDAIN_CAST jumps to the spell through a JMP whose operand it
      copies from MONDAIN_SPELL_TBL. Here the dispatch is a switch.
    - The original keeps the burn's damage in $B626-$B627 and its other
      scratch values in zero page. Here they're locals.
    - SCENE_TICK's and TM_DEATH's texts have bit 7 set, which
      msg_print() ignores. Here they're plain ASCII.
    - The mind blaster reads and writes the low byte of each attribute.
      Here it works on the whole value, since no attribute goes past 99.
*/
#include "tm.h"

/* Prints that the move was blocked, plays SFX_TICK, and charges the
 * turn. */
static void blocked(void)
{
    cursor_col1();
    msg_print("Blocked!");
    clr_eol();
    sfx_play(SFX_TICK);
    tm_pass();
}

void tm_move(int8_t dx, int8_t dy)
{
    dst_x = ZP_PLR_X + dx;
    dst_y = ZP_PLR_Y + dy;
    uint8_t cell = cell_lookup();
    if (cell == CELL_CRAFT) {
        blocked();
        return;
    }
    if (cell != CELL_EMPTY) {
        blocked();
        screen_flash();
        msg_print("~Burned! ");
        uint16_t burn = player.stats[STAT_HITS] / 10;
        player.stats[STAT_HITS] -= burn;
        print_num16(burn);
        msg_print(" points");
        sfx_play(SFX_RUMBLE);
        screen_flash();
        return;
    }
    cell_clear();
    ZP_PLR_X = dst_x;
    ZP_PLR_Y = dst_y;
    cell_place();
    sfx_play(SFX_THUD);
    tm_pass();
    /* Coming next to the gem starts the fight. */
    if (player.cur_mon == MONDAIN_IDLE && coord_sub(ZP_PLR_X, ZP_PLR_Y, gem_x, gem_y) < 2) {
        player.cur_mon = MONDAIN_FIGHTING;
        draw_obj3();
        gem_actor = ACTOR_GEM_LIVE;
        draw_gem();
    }
}

void screen_flash(void)
{
    for (uint8_t s = 8; s < 152; s++) {
        uint8_t *row = hgr1_row(s);
        for (uint8_t i = 38; i != 0; i--)
            row[i] ^= 0x7F;
    }
    frame_sync();
}

int8_t negate_sign(uint8_t value)
{
    if (value & 0x80)
        return -1;
    return value != 0;
}

/* Returns 1, 0, or -1 as a is above, equal to, or below b. */
static int8_t step_toward(uint8_t a, uint8_t b)
{
    if (a < b)
        return -1;
    return a != b;
}

/* Moves Mondain one step into an empty cell. The step across (dx) is
 * tried first half the time, then the step up or down (dy), then the
 * step across. An axis whose step is 0 isn't tried. Returns whether he
 * moved. */
static bool mondain_step(int8_t dx, int8_t dy)
{
    if (!((rnd_mod(2) != 0 && dx != 0 && cell_delta_x(dx) == CELL_EMPTY)
          || (dy != 0 && cell_delta_y(dy) == CELL_EMPTY)
          || (dx != 0 && cell_delta_x(dx) == CELL_EMPTY)))
        return false;
    erase_mondain();
    mondain_x = dst_x;
    mondain_y = dst_y;
    draw_mondain();
    return true;
}

/* Prints a miss of Mondain's. */
static void mondain_missed(void)
{
    msg_print("Missed!|\x0E");
}

/* Prints that the player is dead, shows that Mondain has won, and
 * respawns the player outdoors. */
[[noreturn]] static void tm_death(void)
{
    msg_print("~THOU ART DEAD!");
    player.stats[STAT_HITS] = 0;
    stats_values();
    popup_text("|| Thou hast been defeated by|     Mondain the Wizard!|||"
               "  THE UNIVERSE IS DOOMED!!");
    win_restore();
    popup_redraw();
    respawn();
}

/* Takes dmg_amt from the player's hits, or kills the player when
 * dmg_amt is at least the player's hits. */
static void mondain_hit(void)
{
    msg_print("Hit! ");
    print_num16(dmg_amt);
    msg_print(" damage");
    sfx_play(SFX_RUMBLE);
    if (dmg_amt >= player.stats[STAT_HITS])
        tm_death();
    msg_print("|\x0E");
    player.stats[STAT_HITS] -= dmg_amt;
}

/* Returns whether one of Mondain's attacks hits. The odds are base
 * minus defence, taken as a byte. Odds with bit 7 set always hit, and
 * the rest hit when a random byte is below twice the odds. */
static bool odds_hit(uint8_t base, uint8_t defence)
{
    uint8_t odds = base - defence;
    return (odds & 0x80) || rnd() < (uint8_t)(odds * 2);
}

static void mondain_melee(void)
{
    sfx_play(SFX_NOISE);
    msg_print("Attacked by Mondain!~");
    uint8_t defence = (uint8_t)(player.ready_armour * 8 + (uint8_t)player.stats[STAT_STA] / 2);
    if (!odds_hit(0xB9, defence)) {
        mondain_missed();
        return;
    }
    dmg_amt = (player.stats[STAT_HITS] >> 5) + rnd_mod(20);
    mondain_hit();
}

static void mondain_cast(void)
{
    msg_print("Mondain casts ");
    switch (rnd_mod(3)) {
    case 0:
        msg_print("magic missile!~");
        sfx_play(SFX_SIREN);
        if (!odds_hit(0xC3, (uint8_t)((uint8_t)player.stats[STAT_WIS] + (uint8_t)player.stats[STAT_INT]) >> 1)) {
            mondain_missed();
            return;
        }
        dmg_amt = rnd_mod(101);
        mondain_hit();
        return;
    case 1:
        msg_print("mind blaster!~");
        sfx_play(SFX_SIREN);
        if (rnd_mod(100) < 70) {
            mondain_missed();
            return;
        }
        msg_print("Hit! Stats are reduced.|\x0E");
        /* Each attribute above 0 loses a sixteenth of itself, and at
         * least 1. */
        for (uint8_t i = STAT_INT; i >= STAT_STR; i--) {
            uint16_t value = player.stats[i];
            if (value != 0)
                player.stats[i] = value - (value < 16 ? 1 : value >> 4);
        }
        return;
    default:
        msg_print("psionic shock!~");
        screen_flash();
        sfx_play(SFX_SIREN);
        screen_flash();
        if (rnd_mod(100) < 70) {
            mondain_missed();
            return;
        }
        /* rnd_mod(0) never returns, so this hangs the game when the
         * player has fewer than 32 hits. That's a bug of the
         * original's, kept. */
        dmg_amt = rnd_mod((uint8_t)(player.stats[STAT_HITS] >> 5));
        mondain_hit();
        return;
    }
}

/* Mondain's turn, with dx and dy the step toward the player. */
static void mondain_turn(int8_t dx, int8_t dy)
{
    if (player.cur_mon == MONDAIN_FLEEING) {
        dx = -(dx != 0 ? dx : negate_sign(rnd()));
        dy = -(dy != 0 ? dy : negate_sign(rnd()));
        if (mondain_step(dx, dy) || (int16_t)player.gem_hp < 0)
            return;
        player.gem_hp += 5;
        if (player.gem_hp < 500)
            return;
        player.cur_mon = MONDAIN_FIGHTING;
        erase_mondain();
        mondain_actor = ACTOR_MONDAIN;
        draw_mondain();
        return;
    }
    uint8_t distance = cell_distance();
    if (distance < 2)
        mondain_melee();
    else if (distance < 7 && rnd_mod(2) != 0)
        mondain_cast();
    else
        mondain_step(dx, dy);
}

void scene_tick(void)
{
    if (player.cur_mon == MONDAIN_IDLE) {
        if (rnd_mod(6) == 0)
            msg_print("You hear a strange chanting|\x0E");
        return;
    }
    if (player.cur_mon == MONDAIN_DOWN) {
        player.gem_hp += 25;
        if ((int16_t)player.gem_hp < 0)
            return;
        erase_mondain();
        mondain_actor = ACTOR_MONDAIN_HURT;
        draw_mondain();
        player.cur_mon = MONDAIN_FLEEING;
        return;
    }
    mondain_turn(step_toward(ZP_PLR_X, mondain_x), step_toward(ZP_PLR_Y, mondain_y));
}
