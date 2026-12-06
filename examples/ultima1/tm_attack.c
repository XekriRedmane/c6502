/*
    tm_attack.c -- the Attack command, the damage to the gem, the
    victory, and the choice of a direction.

    Translates from TM: TM_ATTACK, HIT_RESOLVE, TM_VICTORY, STR_RESTART,
    PICK_DIR, CELL_INDEX, and BITMASK_TBL.

    A blow or a magic missile that hits takes its damage from the gem.
    Mondain changes his figure when the gem falls below 500, when he
    turns to flee, and again when it reaches 0, when he's struck down.
    If the gem falls below 0 he's dead, but unless the player has
    destroyed the gem with Get, he recovers (scene_tick()).

    The victory shows "THOU ART VICTORIOUS!", loads the NIF screen,
    makes Control-Reset leave the game, dissolves page 1 to black, and
    scrolls the NIF screen up from the bottom, a row each frame. Then
    it shows the screen, and each key shows "Press Control-RESET to
    restart." for a moment.

    Departures from the original:

    - TM_ATTACK keeps the weapon's reach in CRAFT_GFX+10, and stores 5
      or 0 in CRAFT_GFX+11, which nothing reads. Here the reach is a
      local, and the other byte isn't kept.
    - TM_VICTORY moves the screen by patching the addresses of its own
      loads and stores, and keeps its counts in $6D. Here they're
      pointers and locals.
    - TM_ATTACK's ": " has bit 7 set, which msg_print() ignores. Here
      it's plain ASCII.
    - PICK_DIR returns its result in X and the direction in Y. Here the
      direction goes through a pointer.
    - CELL_INDEX keeps the shift register in ZP_PTR, which is the
      player's cell ZP_PLR_X and ZP_PLR_Y, and its count in $07-$08.
      Here they're locals.
*/
#include "tm.h"

/* The keys that key_alias() returns for the arrows. */
enum : uint8_t {
    KEY_LEFT = 0x08,
    KEY_DOWN = 0x0A,
    KEY_UP = 0x0B,
    KEY_RIGHT = 0x15,
};

/* The bytes of each pixel row of the NIF screen and of the screen. */
enum : uint8_t { ROW_BYTES = 40 };

void tm_attack(void)
{
    if (player.cur_mon == MONDAIN_IDLE)
        player.cur_mon = MONDAIN_FIGHTING;
    msg_print("with ");
    str_nth(STR_WEAPONS_S, player.ready_weapon);
    uint8_t weapon = player.ready_weapon;
    /* The rope, the amulet, the wand, and the staff aren't weapons. */
    if (weapon == 4 || (weapon >= 8 && weapon < 11)) {
        query_mark();
        return;
    }
    msg_print(": ");
    uint8_t dir;
    uint8_t aim = pick_dir(&dir);
    if (aim == AIM_NONE) {
        msg_print("pass");
        return;
    }
    if (aim == AIM_MONDAIN) {
        sfx_play(SFX_BUZZ);
        /* The bow, the pistol, the phazor, and the blaster reach 4
         * cells, and the rest only the next cell. */
        uint8_t reach = 1;
        if (weapon == 7 || weapon == 12 || weapon >= 14)
            reach = 4;
        if (rnd() < (uint8_t)(0x80 + (uint8_t)player.stats[STAT_AGI])) {
            uint8_t damage = rnd_mod((uint8_t)(weapon * 3 + (uint8_t)player.stats[STAT_STR]));
            if (damage == 0)
                damage = 1;
            dmg_amt = damage;
            if (cell_distance() <= reach) {
                hit_resolve();
                return;
            }
        }
    }
    msg_print("~Missed!");
}

void hit_resolve(void)
{
    msg_print("~Hit Mondain! ");
    print_num8((uint8_t)dmg_amt);
    msg_print(" damage");
    sfx_play(SFX_RUMBLE);
    player.gem_hp -= (uint8_t)dmg_amt;
    int16_t hp = (int16_t)player.gem_hp;
    if (hp >= 500)
        return;
    if (hp > 0) {
        if (mondain_actor != ACTOR_MONDAIN_HURT) {
            erase_mondain();
            mondain_actor = ACTOR_MONDAIN_HURT;
            player.cur_mon = MONDAIN_FLEEING;
            draw_mondain();
        }
        return;
    }
    if (player.cur_mon == MONDAIN_DOWN)
        return;
    erase_mondain();
    mondain_actor = ACTOR_MONDAIN_DOWN;
    player.cur_mon = MONDAIN_DOWN;
    draw_mondain();
    if (hp >= 0)
        return;
    msg_print("~Mondain is dead!");
    if (gem_gone)
        tm_victory();
    msg_print(" ...or is he?");
}

/* A pixel's mask in a screen byte, by the top three bits of
 * cell_index()'s shift register: 0 masks nothing, and 1 to 7 mask out
 * bits 6 down to 0. */
static const uint8_t BITMASK_TBL[8] = {
    0xFF, 0xBF, 0xDF, 0xEF, 0xF7, 0xFB, 0xFD, 0xFE,
};

/* Dissolves page 1 to black, pixel by pixel, in the order of a 16-bit
 * shift register with feedback $B400. Each of its 65536 steps clears
 * the pixel that the register's low 13 bits and top 3 bits pick. */
static void cell_index(void)
{
    uint16_t lfsr = 0xFFFF;
    uint16_t n = 0;
    do {
        bool out = lfsr & 1;
        lfsr >>= 1;
        if (out)
            lfsr ^= 0xB400;
        HGR1[lfsr & 0x1FFF] &= BITMASK_TBL[lfsr >> 13];
    } while (++n != 0);
    HGR1[0] = 0;
}

/* The text the victory shows each key, with no terminator. */
static const char STR_RESTART[31] = "Press Control-RESET to restart.";

void tm_victory(void)
{
    popup_text("||||\x7F\x05THOU ART VICTORIOUS!");
    while (mlib_bload("NIF") != 0)
        disk_prompt(DISK_ULTIMA);
    RESET_VEC = quit_vec;
    PWREDUP = (uint8_t)(quit_vec >> 8) ^ 0xA5;
    /* NIF loads on page 2 as 192 rows of 40 bytes one after another,
     * which isn't the order of a hi-res page's rows, so the screen is
     * copied to MAP_BASE, $6000-$7FFF, and page 2 is cleared for the
     * scroll. The copy runs over the engine from $7000, and nothing
     * after this calls the engine. */
    uint8_t *const nif = &MAP_BASE[0][0];
    for (uint16_t i = 0; i < 0x2000; i++) {
        nif[i] = HGR2[i];
        HGR2[i] = 0;
    }
    sfx_on = 0xFF;
    for (uint8_t n = 3; n != 0; n--)
        sfx_play(SFX_SIREN);
    cell_index();
    ZP_PAGE_TGL = 0x60;
    ZP_PAGE_XOR = 0x60;
    const uint8_t *next_row = nif;
    for (uint8_t n = 192; n != 0; n--) {
        /* Draw the shown page moved up a row, with the NIF screen's next
         * row at the bottom. */
        uint8_t shown = ZP_PAGE_XOR ^ 0x60;
        for (uint8_t s = 191; s != 0; s--) {
            const uint8_t *src = (const uint8_t *)((uint16_t)hgr1_row(s) ^ shown << 8);
            uint8_t *dst = (uint8_t *)((uint16_t)hgr1_row(s - 1) ^ ZP_PAGE_XOR << 8);
            for (uint8_t i = 0; i < ROW_BYTES; i++)
                dst[i] = src[i];
        }
        uint8_t *bottom = (uint8_t *)((uint16_t)hgr1_row(191) ^ ZP_PAGE_XOR << 8);
        for (uint8_t i = 0; i < ROW_BYTES; i++)
            bottom[i] = next_row[i];
        next_row += ROW_BYTES;
        page_flip();
        (void)KBDSTRB;
    }
    /* The NIF screen is now on page 1, which is shown, and drawing goes
     * to page 2. */
    win_full();
    ZP_PAGE_TGL = 0;
    clr_window();
    MON_CV = 11;
    MON_CH = 34;
    for (uint8_t i = sizeof STR_RESTART; i != 0; i--) {
        font_draw(STR_RESTART[i - 1]);
        MON_CH--;
    }
    ZP_PAGE_TGL = 0x60;
    for (;;) {
        (void)KBDSTRB;
        while (!(KBD & 0x80)) {
        }
        page_flip();
        (void)KBDSTRB;
        for (uint8_t n = 20; n != 0; n--) {
            vdelay(0);
            if (KBD & 0x80)
                break;
        }
        page_flip();
    }
}

uint8_t pick_dir(uint8_t *dir)
{
    for (;;) {
        uint8_t key = idle_poll();
        if (key == 0)
            return AIM_NONE;
        switch (key_alias(key)) {
        case KEY_UP:
            msg_print("North");
            *dir = 0;
            return ZP_PLR_X == mondain_x && ZP_PLR_Y >= mondain_y ? AIM_MONDAIN : AIM_MISS;
        case KEY_RIGHT:
            msg_print("East");
            *dir = 1;
            return ZP_PLR_Y == mondain_y && ZP_PLR_X < mondain_x ? AIM_MONDAIN : AIM_MISS;
        case KEY_DOWN:
            msg_print("South");
            *dir = 2;
            return ZP_PLR_X == mondain_x && ZP_PLR_Y < mondain_y ? AIM_MONDAIN : AIM_MISS;
        case KEY_LEFT:
            msg_print("West");
            *dir = 3;
            return ZP_PLR_Y == mondain_y && ZP_PLR_X >= mondain_x ? AIM_MONDAIN : AIM_MISS;
        }
    }
}
