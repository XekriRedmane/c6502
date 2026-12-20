/*
    cas_items.c -- the castle's Cast, Drop, Get, Quit, Ready, and Steal
    commands, the storerooms, and the reading of a number.

    Translates from CAS: CMD_CAST, CMD_DROP, DROP_KEYS, DROP_JMP,
    DROP_PENCE, DROP_WEAPON, DROP_ARMOUR, CAP_FOOD, DROP_STRINGS,
    DROP_PICK, PICK_CNT, CMD_GET, CMD_QUIT, CMD_READY, CMD_STEAL,
    STOREROOM_FIND, NUM_INPUT, RND_BYTE, RND_TWO, and MUL8.

    Pence dropped on one of the three altar cells buy food, raise an
    attribute, or give a weapon. A storeroom gives a random
    item of its kind to a player who has the King's permission or who
    steals without being caught.

    Departures from the original:

    - CMD_DROP matches the key against DROP_KEYS and pushes the address
      from DROP_JMP for an RTS. Here that's a switch. DROP_KEYS starts
      with $60, an RTS, which is where DROP_JMP's entry for no key
      leads.
    - DROP_PICK takes its count, owned-item array, and name table from
      the bytes after its JSR, through the engine's MSG_GETC, and keeps
      them in PICK_CNT, ZP_PICK_PTR, and PICK_TBL, the operand of its
      call of STR_NTH_CAP. It patches each item's letter into the text
      "a) ". Here they're parameters, and the letter is printed with
      char_out().
    - When the player owns none of the items, DROP_PICK leaves by
      discarding the return address its caller pushed, so that the
      caller doesn't redraw the map. drop_pick() returns PICK_EMPTY
      then, and its callers return.
    - NUM_INPUT keeps its four latest values in NUM_UNDO, NUM_T,
      PENCE_HALF, and AMOUNT, which are num_history here.
    - MUL8 multiplies by shifting and adding. cas_mul8() multiplies.
*/
#include "cas.h"

/* "nothing", "pence", "weapon:", and "armour:", which the Drop command
 * echoes. */
static const uint8_t DROP_STRINGS[26] =
    "nothin\xE7"
    "penc\xE5"
    "weapon\xBA"
    "armour\xBA";

/* ---- Numbers --------------------------------------------------------------- */

/*
    The values cas_num_input() has held, oldest first. Each digit typed
    pushes the next value onto the end, dropping the oldest, and each
    backspace pops one, duplicating the oldest. num_history[3] is the
    number typed, and num_history[2] is the number before the last
    digit. cas_num_input() clears only those two. The other two keep an
    earlier call's values, which never return to the end, since a
    backspace with no digits typed is ignored.
*/
static uint16_t num_history[4];
static uint8_t num_digits;

uint16_t cas_num_input(void)
{
    num_history[3] = 0;
    num_history[2] = 0;
    num_digits = 0;
    for (;;) {
        uint8_t key;
        do {
            key = key_get();
        } while (key == 0);
        if (key == '\r') {
            if (num_digits == 0)
                msg_print("0");
            return num_history[3];
        }
        if (key == '\b' || key == 0x7F) {
            if (num_digits != 0) {
                num_digits--;
                num_history[3] = num_history[2];
                num_history[2] = num_history[1];
                num_history[1] = num_history[0];
                MON_CH--;
            }
            continue;
        }
        if (key < '0' || key > '9')
            continue;
        char_out(key);
        num_history[0] = num_history[1];
        num_history[1] = num_history[2];
        num_history[2] = num_history[3];
        num_history[3] = num_history[3] * 10 + (key - '0');
        if (++num_digits >= 4)
            return num_history[3];
    }
}

/* Returns the high byte of a times the low seven bits of m inverted.
 * MUL8 adds a shifted multiplicand for each of the multiplier's low
 * seven bits that's clear, where a multiply adds one for each bit
 * that's set. */
static uint8_t cas_mul8(uint8_t a, uint8_t m)
{
    return (uint16_t)(a * (uint8_t)(~m & 0x7F)) >> 8;
}

/* Returns cas_mul8() of a random byte by itself, which is at most 63. */
static uint8_t rnd_byte(void)
{
    uint8_t r = rnd();
    return cas_mul8(r, r);
}

/* Returns cas_mul8() of cas_mul8(r, r) by r, for a random byte r. */
static uint8_t rnd_two(void)
{
    uint8_t r = rnd();
    return cas_mul8(cas_mul8(r, r), r);
}

/* ---- Cast, Quit, and Ready ----------------------------------------------- */

void cas_cmd_cast(void)
{
    msg_print("-- Hmmmm... no effect?");
    sfx_play(SFX_TONE);
}

void cmd_quit(void)
{
    MON_CH = 0x12;
    msg_print(" is~only allowed outdoors!");
    beep_huh();
}

void cmd_ready(void)
{
    uint8_t key = cas_key_idle();
    if (key == 'S' || key == 'W' || key == 'A') {
        ready_cmd(key);
        cas_map_draw();
    }
}

/* ---- Drop ------------------------------------------------------------------ */

/* Holds player.food at 9,999 at most. */
static void cap_food(void)
{
    if (player.food >= 9999)
        player.food = 9999;
}

/* Drops pence. Pence dropped on CELL_ALTAR_FOOD buy five food each.
 * Pence dropped on CELL_ALTAR_STAT raise a random attribute by the
 * number typed before its last digit, to 99 at most, and pence dropped
 * on CELL_ALTAR_WEAPON give a random weapon when that number isn't 0. */
static void drop_pence(void)
{
    msg_print("~How much? ");
    uint16_t amount = cas_num_input();
    if (amount == 0)
        return;
    if (player.coin < amount) {
        msg_print("~Thou dost not have so much!");
        beep_huh();
        return;
    }
    player.coin -= amount;
    uint8_t code = cell_at(ZP_PLR_X, ZP_PLR_Y).code;
    if (code < CELL_ALTAR_STAT || code > CELL_ALTAR_FOOD) {
        msg_print("~Ok!");
        return;
    }
    msg_print("~Shazam!");
    sfx_play(SFX_SIREN);
    /* The original reads the number before the last digit from
     * PENCE_HALF, which NUM_INPUT sets as it goes. */
    uint16_t bonus = num_history[2];
    if (code == CELL_ALTAR_STAT) {
        uint8_t s;
        do {
            s = rnd() & 7;
        } while (s >= 6);
        /* The sum is a byte, and only the attribute's low byte is
         * written. */
        uint16_t *stat = &player.stats[STAT_STR + s];
        uint8_t v = (uint8_t)*stat + (uint8_t)bonus;
        if (v >= 99)
            v = 99;
        *stat = (*stat & 0xFF00) | v;
    } else if (code == CELL_ALTAR_WEAPON) {
        if (bonus == 0)
            return;
        uint8_t w;
        do {
            w = rnd() & 0x0F;
        } while (w >= 15);
        player.owned_weapons[w + 1]++;
    } else {
        player.food += amount * 5;
        cap_food();
    }
}

enum : uint8_t {
    PICK_NONE = 0xFF,   /* no item picked */
    PICK_EMPTY = 0xFE,  /* none owned */
};

/* Lists, in the viewport, each item from 1 to count whose entry in
 * owned is nonzero, lettered by index from "b)", and named from the
 * name table names. Waits for a key and returns the item whose letter
 * it is when that item is owned, and PICK_NONE for any other key.
 * Echoes the item's name, or "none". Returns PICK_EMPTY after "none"
 * when no item is owned. */
static uint8_t drop_pick(uint8_t count, uint8_t *owned, const uint8_t *names)
{
    uint8_t n = 0;
    for (uint8_t i = count; i != 0; i--) {
        if (owned[i] != 0)
            n++;
    }
    if (n == 0) {
        msg_print("none");
        return PICK_EMPTY;
    }
    win_save();
    win_view();
    msg_at(15, 0, "\x0E Drop \x18");
    clr_window();
    MON_CV = (uint8_t)(20 - n) >> 1;
    for (uint8_t i = 1; i <= count; i++) {
        if (owned[i] == 0)
            continue;
        MON_CH = 13;
        char_out('a' + i);
        msg_print(") ");
        str_nth_cap(names, i);
        MON_CV++;
    }
    win_restore();
    uint8_t key = key_wait();
    popup_close();
    uint8_t i = key - 'A';
    if (i != 0 && (i & 0x80) == 0 && i <= count && owned[i] != 0) {
        str_nth_cap(names, i);
        return i;
    }
    msg_print("none");
    return PICK_NONE;
}

/* Drops a weapon the player picks, which unreadies it, and redraws the
 * map. */
static void drop_weapon(void)
{
    uint8_t w = drop_pick(15, player.owned_weapons, STR_WEAPONS);
    if (w == PICK_EMPTY)
        return;
    if (w != PICK_NONE) {
        player.owned_weapons[w] = 0;
        if (w == player.ready_weapon)
            player.ready_weapon = 0;
    }
    cas_map_draw();
}

/* Drops an armour the player picks, which unreadies it, and redraws the
 * map. */
static void drop_armour(void)
{
    uint8_t a = drop_pick(5, player.owned_armour, STR_ARMOUR);
    if (a == PICK_EMPTY)
        return;
    if (a != PICK_NONE) {
        player.owned_armour[a] = 0;
        if (a == player.ready_armour)
            player.ready_armour = 0;
    }
    cas_map_draw();
}

/* The Drop command. Asks for pence, a weapon, or an armour, and echoes
 * the choice over the question. */
void cas_cmd_drop(void)
{
    enum : uint8_t { NOTHING, PENCE, WEAPON, ARMOUR };
    msg_print(" Pence,Weapon,Armour: ");
    uint8_t choice;
    switch (cas_key_idle()) {
    case 'P': choice = PENCE; break;
    case 'W': choice = WEAPON; break;
    case 'A': choice = ARMOUR; break;
    default: choice = NOTHING; break;
    }
    MON_CH = 6;
    str_nth(DROP_STRINGS, choice);
    clr_eol();
    MON_CH++;
    switch (choice) {
    case PENCE: drop_pence(); break;
    case WEAPON: drop_weapon(); break;
    case ARMOUR: drop_armour(); break;
    default: break;
    }
}

/* ---- The storerooms ------------------------------------------------------ */

/* Gives the player a random item from the storeroom whose cell is code:
 * an armour, 2-30 bags of food, or a weapon, the last four weapons more
 * rarely than the rest. */
static void storeroom_find(uint8_t code)
{
    msg_print("~Thou dost find~");
    if (code == CELL_STORE_ARMOUR) {
        /* rnd_byte() favors small values, so about two armours in three
         * are leather armour (1). */
        uint8_t a;
        do {
            a = rnd_byte() >> 3 & 7;
        } while (a == 0 || a >= 6);
        player.owned_armour[a]++;
        str_nth(STR_ARMOUR, a);
    } else if (code == CELL_STORE_FOOD) {
        uint8_t bags;
        do {
            bags = rnd() & 0x1F;
        } while (bags < 2 || bags >= 31);
        num_pad = 0;
        print_num8(bags);
        msg_print(" bags of food!");
        player.food += bags;
        cap_food();
    } else {
        uint8_t w;
        for (;;) {
            w = rnd_two() >> 1 & 0x0F;
            if (w == 0)
                continue;
            if (w < 12 || rnd() < 0x30)
                break;
        }
        char_out('a');
        if (w == 3 || w == 8)
            char_out('n');
        char_out(' ');
        player.owned_weapons[w]++;
        str_nth(STR_WEAPONS, w);
    }
}

/* Returns the storeroom cell the player stands on, or 0 after saying
 * there's none. */
static uint8_t storeroom_here(void)
{
    uint8_t code = cell_at(ZP_PLR_X, ZP_PLR_Y).code;
    if (code == CELL_STORE_ARMOUR || code == CELL_STORE_FOOD || code == CELL_STORE_WEAPON)
        return code;
    msg_print("~Nothing here");
    query_mark();
    return 0;
}

/* The Get command, which takes an item from a storeroom while the King's
 * permission lasts. */
void cmd_get(void)
{
    uint8_t code = storeroom_here();
    if (code == 0)
        return;
    if (store_permit == 0) {
        msg_print("~Thou hast not the king's~permission!");
        beep_huh();
        return;
    }
    store_permit--;
    storeroom_find(code);
}

/* The Steal command, which takes an item from a storeroom unless the
 * player is caught, which angers the King. A thief is caught only on the
 * lowest rolls, and anyone is caught once the King is angry. */
void cas_cmd_steal(void)
{
    uint8_t code = storeroom_here();
    if (code == 0)
        return;
    uint8_t r = rnd();
    if (r >= 0x26 && king_reject == 0
        && (player.class == 4 || r >= 0x4D)) {
        storeroom_find(code);
        return;
    }
    msg_print("~Oh no! Thou wert caught!");
    king_reject = 1;
}
