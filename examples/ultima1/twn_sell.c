/*
    twn_sell.c -- selling to the shops. Only the weapon and armour shops
    buy, and the other four say why they don't.

    Translates from TWN: SELL_WEAPON, SELL_ARMOUR, SELL_FOOD,
    SELL_TRANSPORT, SELL_SPELL, and SELL_PUB.

    Departures from the original:

    - SELL_WEAPON patches the letter after the last weapon it lists into
      its own CMP that checks the key, and tests that operand to learn
      whether it listed any. Here it's the local bound.
    - The handlers keep the item in ITEM_IDX and ZP_T1, the price in
      PRICE, and SELL_ARMOUR its count of armours in BUY_AVAIL. Here
      they're locals.
*/
#include "twn.h"

/* What the weapon shop pays for weapon item, a share of its ITEM_COST
 * that grows with the charisma. */
static uint16_t weapon_value(uint8_t item)
{
    uint8_t factor = (uint8_t)player.stats[STAT_CHA] + 40;
    return ((uint16_t)ITEM_COST[item] * factor >> 8) + 1;
}

/* What the armour shop pays for armour item, the item's index times a
 * quarter of the charisma. */
static uint16_t armour_value(uint8_t item)
{
    return (uint16_t)item * ((uint8_t)player.stats[STAT_CHA] >> 2);
}

/* Lists up to eight of the weapons the player has, with what the shop
 * pays, and buys the one whose letter is typed. Selling the last of a
 * kind unreadies the readied weapon, whichever it is, as in the
 * original. */
void sell_weapon(void)
{
    uint8_t bound = 0;
    MON_CV = 7;
    for (uint8_t item = 1; item < 16; item++) {
        MON_CH = 6;
        if (MON_CV == 15 || player.owned_weapons[item] == 0)
            continue;
        bound = 'B' + item;
        print_ware(item, STR_WEAPONS, weapon_value(item));
    }
    if (bound == 0) {
        msg_print("~\x7F\x04Thou hast no weaponry!");
        pause_abortable();
        shop_nothing(16);
        return;
    }
    uint8_t key = shop_getkey();
    if (key < 'B' || key >= bound || player.owned_weapons[key - 'A'] == 0) {
        shop_nothing(16);
        return;
    }
    uint8_t item = key - 'A';
    player.coin += weapon_value(item);
    cap_coin();
    if (--player.owned_weapons[item] == 0)
        player.ready_weapon = 0;
    shop_done();
    shop_echo(16, STR_WEAPONS, item);
}

/* Lists the armours the player has, with what the shop pays, and buys
 * the one whose letter is typed. Selling the last of a kind unreadies
 * the readied armour, whichever it is, as in the original. */
void sell_armour(void)
{
    uint8_t listed = 0;
    for (uint8_t item = 1; item < 6; item++) {
        MON_CH = 5;
        if (player.owned_armour[item] == 0)
            continue;
        listed++;
        print_ware(item, STR_ARMOUR, armour_value(item));
    }
    if (listed == 0) {
        msg_print("~ Thou hast no armour to sell!");
        pause_abortable();
        shop_nothing(16);
        return;
    }
    win_save();
    win_text();
    MON_CV = 23;
    MON_CH = 16;
    uint8_t key = key_wait();
    win_restore();
    if (key < 'B' || key >= 'G' || player.owned_armour[key - 'A'] == 0) {
        shop_nothing(16);
        return;
    }
    uint8_t item = key - 'A';
    uint16_t price = armour_value(item);
    if (--player.owned_armour[item] == 0)
        player.ready_armour = 0;
    player.coin += price;
    cap_coin();
    shop_done();
    shop_echo(16, STR_ARMOUR, item);
}

/* Each of the shops that buy nothing says so, waits, and ends the
 * trade. */
void sell_food(void)
{
    msg_print("~\x7F\x04Used food?  No thanks!");
    pause_abortable();
    shop_nothing(16);
}

void sell_transport(void)
{
    msg_print("~\x7F\x03Sorry, we don't deal in~\x7F\x09used stuff.");
    pause_abortable();
    shop_nothing(16);
}

void sell_spell(void)
{
    msg_print("~\x7F\x05We don't buy spells!");
    pause_abortable();
    shop_nothing(16);
}

void sell_pub(void)
{
    msg_print("~\x7F\x03We have plenty of booze~\x7F\x0A" "already!");
    pause_abortable();
    shop_nothing(16);
}
