/*
    tm_spells.c -- the Cast command and its spells, the Get command,
    which destroys the gem, and the Inform command.

    Translates from TM: TM_CAST, TM_SPELL_TBL, CAST_CHECK, SPELL_FAILED,
    SPELL_PRAYER, SPELL_STATUS, TM_GET, GEM_GONE, and TM_INFORM.

    Five spells do something here. Magic Missile hits Mondain the way a
    blow does. Blink moves the player to a random empty cell, Create
    puts a force field in the next cell, and Destroy removes one. Kill
    doubles the gem's hits. Prayer has no effect, and the others aren't
    applicable. Each of the five but Prayer uses up one of the player's
    charges of it at the cast check, even when it then fails, and Blink
    can use up several. An inapplicable spell, or a cast with no
    direction chosen, uses up nothing.

    Getting the gem destroys it, which hurts the player for three
    quarters of the player's hits, rounded down to a multiple of 3.
    Once the gem is gone, Mondain dies for good the next time a blow
    takes the gem's hits below 0, or at once if he's already down.

    Departures from the original:

    - TM_CAST jumps to the spell's routine through a JMP whose operand it
      copies from TM_SPELL_TBL. Here the dispatch is a switch.
    - The spells that take a direction keep pick_dir()'s results on the
      stack while CAST_CHECK runs. Here they're locals.
    - The step of each direction for Create and Destroy, and the routine
      that adds it to the player's cell, have no labels in the original
      (the bytes at $946D and the code at $9436). Here they're
      DIR_DX, DIR_DY, and step_from_player().
    - CAST_CHECK returns the carry clear on success. Here it returns
      true.
    - TM_INFORM's texts have bit 7 set, which msg_print() ignores. Here
      they're plain ASCII.
*/
#include "tm.h"

/* The spells of STR_SPELLS that do something here. */
enum : uint8_t {
    SPELL_PRAYER_IX = 0,
    SPELL_MAGIC_MISSILE = 3,
    SPELL_BLINK = 7,
    SPELL_CREATE = 8,
    SPELL_DESTROY = 9,
    SPELL_KILL = 10,
};

bool gem_gone;

/* The step of each direction of pick_dir(): north, east, south, and
 * west. */
static const int8_t DIR_DX[4] = {0, 1, 0, -1};
static const int8_t DIR_DY[4] = {-1, 0, 1, 0};

/* Uses up a charge of the readied spell unless it's Prayer, and returns
 * whether the spell works. A spell fails one time in three, except for
 * a cleric. Every
 * spell but Create and Destroy fails when Mondain is 7 or more cells
 * away. After those checks, the odds of success are (128 + the
 * intelligence) in 256. */
static bool cast_check(void)
{
    uint8_t spell = player.ready_spell;
    if (spell != SPELL_PRAYER_IX)
        player.owned_spells[spell]--;
    if ((uint8_t)player.class != 2 && rnd_mod(3) == 0)
        return false;
    if (spell != SPELL_CREATE && spell != SPELL_DESTROY && cell_distance() >= 7)
        return false;
    sfx_play(SFX_SIREN);
    return rnd() < (uint8_t)((uint8_t)player.stats[STAT_INT] + 0x80);
}

/* Prints that the spell failed, starting a new line first when it
 * wouldn't fit. */
static void spell_failed(void)
{
    if (MON_CH >= 22)
        newline();
    msg_print(" failed!");
    beep_cmd();
}

/* Sets the destination to the player's cell moved one step in
 * direction dir, and returns what the destination's cell holds. */
static uint8_t step_from_player(uint8_t dir)
{
    dst_y = ZP_PLR_Y + DIR_DY[dir];
    dst_x = ZP_PLR_X + DIR_DX[dir];
    return cell_lookup();
}

static void spell_magic_missile(void)
{
    msg_print(": ");
    uint8_t dir;
    uint8_t aim = pick_dir(&dir);
    if (aim == AIM_NONE) {
        msg_print("pass");
        return;
    }
    if (!cast_check()) {
        spell_failed();
        return;
    }
    if (aim != AIM_MONDAIN) {
        msg_print("~Missed!");
        return;
    }
    /* The damage is a byte, so the multiples for the amulet, the wand,
     * the staff, and the triangle wrap past 255, as the original's do. */
    uint8_t damage = rnd_mod((uint8_t)player.stats[STAT_INT]);
    if (damage == 0)
        damage = 1;
    switch (player.ready_weapon) {
    case 8:     /* amulet */
        damage += damage / 2;
        break;
    case 9:     /* wand */
        damage *= 2;
        break;
    case 10:    /* staff */
    case 11:    /* triangle */
        damage *= 3;
        break;
    }
    dmg_amt = damage;
    hit_resolve();
}

static void spell_blink(void)
{
    /* The original branches back to the cast check whenever the random
     * cell is taken, so each try uses up a charge and can fail. */
    do {
        if (!cast_check()) {
            spell_failed();
            return;
        }
        dst_x = rnd_mod(19) + 1;
        dst_y = rnd_mod(9) + 1;
    } while (cell_lookup() != CELL_EMPTY);
    cell_clear();
    ZP_PLR_X = dst_x;
    ZP_PLR_Y = dst_y;
    cell_place();
    msg_print("~Done");
}

static void spell_create(void)
{
    msg_print(": ");
    uint8_t dir;
    if (pick_dir(&dir) == AIM_NONE) {
        msg_print("pass");
        return;
    }
    if (!cast_check() || step_from_player(dir) != CELL_EMPTY) {
        spell_failed();
        return;
    }
    project_xy(ACTOR_FIELD, dst_x, dst_y);
    plot_vertex2(ACTOR_FIELD, 0, 1);
    cell_state[dst_y][dst_x] = CELL_FIELD;
    msg_print("~Done");
}

static void spell_destroy(void)
{
    msg_print(": ");
    uint8_t dir;
    if (pick_dir(&dir) == AIM_NONE) {
        msg_print("pass");
        return;
    }
    if (!cast_check() || step_from_player(dir) != CELL_FIELD) {
        spell_failed();
        return;
    }
    project_cell(dst_x, dst_y);
    cell_state[dst_y][dst_x] = CELL_EMPTY;
    msg_print("~Done");
}

static void spell_kill(void)
{
    if (!cast_check()) {
        spell_failed();
        return;
    }
    msg_print("~\"INTERFICIO-NUNC!\"~The spell doth seem~to make him stronger!");
    /* The original adds without clearing the carry, which the last
     * character printed leaves set, so the gem gains one more. */
    if ((int16_t)player.gem_hp >= 0)
        player.gem_hp = player.gem_hp * 2 + 1;
}

void tm_cast(void)
{
    print_spell();
    uint8_t spell = player.ready_spell;
    if (spell != SPELL_PRAYER_IX && player.owned_spells[spell] == 0) {
        msg_print("~Thou hast used up that spell!");
        beep_cmd();
        return;
    }
    if (player.cur_mon == MONDAIN_IDLE)
        player.cur_mon = MONDAIN_FIGHTING;
    switch (spell) {
    case SPELL_PRAYER_IX:
        if (cast_check())
            no_effect_msg();
        else
            spell_failed();
        break;
    case SPELL_MAGIC_MISSILE:
        spell_magic_missile();
        break;
    case SPELL_BLINK:
        spell_blink();
        break;
    case SPELL_CREATE:
        spell_create();
        break;
    case SPELL_DESTROY:
        spell_destroy();
        break;
    case SPELL_KILL:
        spell_kill();
        break;
    default:
        msg_print("~Not applicable!");
        beep_cmd();
        break;
    }
}

void tm_get(void)
{
    if (!gem_gone) {
        if (player.cur_mon == MONDAIN_IDLE)
            player.cur_mon = MONDAIN_FIGHTING;
        if (coord_sub(ZP_PLR_X, ZP_PLR_Y, gem_x, gem_y) < 2) {
            gem_gone = true;
            draw_obj3();
            dmg_amt = player.stats[STAT_HITS] / 4 * 3;
            for (uint8_t n = 6; n != 0; n--)
                sfx_play(SFX_RUMBLE);
            msg_print("...");
            print_num16(dmg_amt);
            msg_print(" damage");
            player.stats[STAT_HITS] -= dmg_amt;
            msg_print("~The Gem is DESTROYED!");
            if (player.cur_mon == MONDAIN_DOWN)
                tm_victory();
            return;
        }
    }
    msg_print("...'tis nothing here!?!");
}

void tm_inform(void)
{
    if (gem_gone)
        msg_print("~Mondain's magical aura doth~seem substantially diminished~"
                  "in the absence of the gem.");
    else
        msg_print("...it looks~as if he is creating the evil~gem?!");
}
