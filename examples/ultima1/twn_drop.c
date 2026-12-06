/*
    twn_drop.c -- the Drop and Steal commands, the number reader, and
    the random numbers that Steal uses.

    Translates from TWN: CMD_DROP, DROP_SEL, DROP_DISP, DROP_PENCE,
    DROP_WEAPON, DROP_ARMOUR, CAP_FOOD, CAP_COIN, DROP_PROMPTS,
    DROP_PICK, CMD_STEAL, NUM_INPUT, RND_BITS, RND_BITS2, and BIT_DIST.

    Pence dropped on the cell of code $61 come back as hits, half again
    as many as the pence, and one time in 16 also as a spell. Weapons
    and armour are dropped all of a kind at once. Stealing works only
    on the cells of codes $65, $67, and $69, which are counters of the
    armour, food, and weapon shops, and a thief is caught less often
    than anyone else.

    Departures from the original:

    - CMD_DROP dispatches through DROP_DISP by pushing the handler's
      address less one and returning. Here it's a switch.
    - DROP_PICK takes its count, owned-item array, and name table from
      the bytes after its JSR, and patches each item's letter into the
      text "a) " and the table into its call of STR_NTH_CAP. Here they're
      parameters, and drop_pick() prints the letter with char_out().
    - When nothing is owned, DROP_PICK pulls its own return address off
      the stack and so returns to its caller's caller, which keeps
      DROP_WEAPON and DROP_ARMOUR from redrawing the map. Otherwise
      they redraw it after the popup. Here drop_pick() redraws the map
      itself when it showed the popup.
    - NUM_INPUT keeps the last three values of the number in a history,
      and a backspace pops the last one back. Here a backspace divides
      the number by 10, which gives the same value, since each digit
      added multiplies the number by 10 and adds the digit.
    - BIT_DIST forms its product by shifting and adding into PRICE, the
      price routines' result, and leaves the whole product there. Here
      it multiplies, and returns only the high byte.
*/
#include "twn.h"

/* The letters of Drop's three choices. */
static const char DROP_SEL[3] = {'P', 'W', 'A'};

/* "nothing", "pence", "weapon:", and "armour:", which Drop echoes for
 * no choice and for each letter of DROP_SEL. */
static const uint8_t DROP_PROMPTS[26] =
    "nothin\xE7" /* 0: nothing */
    "penc\xE5" /* 1: pence */
    "weapon\xBA" /* 2: weapon: */
    "armour\xBA" /* 3: armour: */
    ;

/* drop_pick()'s result when nothing was picked. */
constexpr uint8_t PICK_NONE = 0xFF;

void cap_food(void)
{
    if (player.food > 9999)
        player.food = 9999;
}

void cap_coin(void)
{
    if (player.coin > 9999)
        player.coin = 9999;
}

/* ---- The number reader ----------------------------------------------------- */

uint16_t num_input(void)
{
    uint16_t amount = 0;
    uint8_t digits = 0;
    for (;;) {
        uint8_t key;
        do
            key = key_get();
        while (key == 0);
        if (key == '\r') {
            if (digits == 0)
                msg_print("0");
            return amount;
        }
        if (key == 0x08 || key == 0x7F) {
            if (digits != 0) {
                digits--;
                amount /= 10;
                MON_CH--;
            }
            continue;
        }
        if (key < '0' || key > '9')
            continue;
        char_out(key);
        amount = amount * 10 + (key - '0');
        if (++digits >= 4)
            return amount;
    }
}

/* ---- Drop ------------------------------------------------------------------ */

/* Drop Pence. Reads an amount and takes it from the coin. Dropped on
 * the cell of code $61, the pence give back hits, half again as many,
 * and one time in 16 a spell from Open through Create, other than
 * Steal. */
static void drop_pence(void)
{
    msg_print("~How much? ");
    uint16_t amount = num_input();
    if (amount == 0)
        return;
    if (player.coin < amount) {
        msg_print("~Thou hast not that much!");
        beep_huh();
        return;
    }
    player.coin -= amount;
    struct cell here;
    npc_at(ZP_PLR_X, ZP_PLR_Y, &here);
    if (here.code != 0x61) {
        msg_print("~Ok!");
        return;
    }
    player.stats[STAT_HITS] += amount + amount / 2;
    if (player.stats[STAT_HITS] > 9999)
        player.stats[STAT_HITS] = 9999;
    if (rnd() >= 0x10) {
        msg_print("~Shazam!");
        sfx_play(SFX_SIREN);
        return;
    }
    uint8_t spell;
    do
        spell = rnd() & 0x0F;
    while (spell >= 8 || spell == 3);
    player.owned_spells[spell + 1]++;
    msg_print("~Alakazot!");
    sfx_play(SFX_SIREN);
}

/* Lists, in a popup over the viewport, each item from 1 to count whose
 * entry in owned is nonzero, lettered by index and named from the name
 * table names, and waits for a key. Returns the item whose letter it
 * is when that item is owned, and PICK_NONE for any other key, echoing
 * the item's name or "none", and then redraws the map. When none of
 * the items is owned, it shows no popup, and only echoes "none" and
 * returns PICK_NONE. */
static uint8_t drop_pick(uint8_t count, const uint8_t *owned, const uint8_t *names)
{
    uint8_t n = 0;
    for (uint8_t item = count; item != 0; item--) {
        if (owned[item] != 0)
            n++;
    }
    if (n == 0) {
        msg_print("none");
        return PICK_NONE;
    }
    win_save();
    win_view();
    msg_at(15, 0, "\x0E Drop \x18");
    clr_window();
    MON_CV = (uint8_t)(20 - n) >> 1;
    for (uint8_t item = 1; item <= count; item++) {
        if (owned[item] == 0)
            continue;
        MON_CH = 13;
        char_out('a' + item);
        msg_print(") ");
        str_nth_cap(names, item);
        MON_CV++;
    }
    win_restore();
    uint8_t key = key_wait();
    popup_close();
    uint8_t item = key - 'A';
    if (key > 'A' && item <= count && owned[item] != 0) {
        str_nth_cap(names, item);
    } else {
        item = PICK_NONE;
        msg_print("none");
    }
    map_draw();
    return item;
}

/* Drop Weapon and Drop Armour. Each drops every one of the kind
 * picked, and unreadies the kind when it was readied. */
static void drop_weapon(void)
{
    uint8_t item = drop_pick(15, player.owned_weapons, STR_WEAPONS);
    if (item == PICK_NONE)
        return;
    player.owned_weapons[item] = 0;
    if (item == player.ready_weapon)
        player.ready_weapon = 0;
}

static void drop_armour(void)
{
    uint8_t item = drop_pick(5, player.owned_armour, STR_ARMOUR);
    if (item == PICK_NONE)
        return;
    player.owned_armour[item] = 0;
    if (item == player.ready_armour)
        player.ready_armour = 0;
}

/* The Drop command. Reads P, W, or A, echoes what it chose, and drops it. */
void cmd_drop(void)
{
    msg_print(" Pence,Weapon,Armour: ");
    uint8_t key = key_idle();
    MON_CH = 6;
    uint8_t sel = 3;
    while (sel != 0 && key != DROP_SEL[sel - 1])
        sel--;
    str_nth(DROP_PROMPTS, sel);
    clr_eol();
    MON_CH++;
    switch (sel) {
    case 1:
        drop_pence();
        break;
    case 2:
        drop_weapon();
        break;
    case 3:
        drop_armour();
        break;
    }
}

/* ---- Steal ----------------------------------------------------------------- */

/* Returns the high byte of a times m's low seven bits inverted. */
static uint8_t bit_dist(uint8_t a, uint8_t m)
{
    return (uint16_t)(a * (~m & 0x7F)) >> 8;
}

/* Each returns a random number weighted toward small values, from
 * one call of rnd(). */
static uint8_t rnd_bits(void)
{
    uint8_t r = rnd();
    return bit_dist(r, r);
}

static uint8_t rnd_bits2(void)
{
    uint8_t r = rnd();
    return bit_dist(bit_dist(r, r), r);
}

/* The Steal command. On a cell of code $65, $67, or $69, a counter of
 * the armour, food, or weapon shop, the player takes a random armour,
 * 2 to 30 bags of food, or a random weapon, usually one below the
 * pistol. A thief is caught 38 times in
 * 256, anyone else 77 times in 256, and anyone already caught always.
 * Being caught sets aggro. */
void cmd_steal(void)
{
    struct cell here;
    npc_at(ZP_PLR_X, ZP_PLR_Y, &here);
    uint8_t counter = here.code;
    if (counter != 0x65 && counter != 0x67 && counter != 0x69) {
        msg_print("~Nothing here");
        query_mark();
        return;
    }
    uint8_t r = rnd();
    if (r < 0x26 || aggro || (player.class != 4 && r < 0x4D)) {
        msg_print("~Oh no! Thou wert caught!");
        aggro = true;
        return;
    }
    msg_print("~Thou dost find~");
    if (counter == 0x65) {
        uint8_t armour;
        do
            armour = rnd_bits() >> 3 & 7;
        while (armour == 0 || armour >= 6);
        player.owned_armour[armour]++;
        str_nth(STR_ARMOUR, armour);
    } else if (counter == 0x67) {
        uint8_t bags;
        do
            bags = rnd() & 0x1F;
        while (bags < 2 || bags >= 31);
        num_pad = 0;
        print_num8(bags);
        msg_print(" bags of food!");
        player.food += bags;
        cap_food();
    } else {
        uint8_t weapon;
        for (;;) {
            weapon = rnd_bits2() >> 1 & 0x0F;
            if (weapon == 0)
                continue;
            if (weapon < 12 || rnd() < 0x30)
                break;
        }
        char_out('a');
        if (weapon == 3 || weapon == 8)
            char_out('n');
        char_out(' ');
        player.owned_weapons[weapon]++;
        str_nth(STR_WEAPONS, weapon);
    }
}
