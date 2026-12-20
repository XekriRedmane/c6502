/*
    twn_buy.c -- buying at the armour, food, weapon, and magic shops.

    Translates from TWN: BUY_ARMOUR, BUY_FOOD, BUY_WEAPON,
    WEAPON_PRICE_AT, BUY_SPELL, and TWN_BSS.

    What a shop sells depends on the town and on how long the game has
    gone on. The vacuum suit and the reflect suit, and the better
    weapons, appear after enough moves, and the towns with an even
    index sell different weapons and spells from those with an odd
    one.

    Departures from the original:

    - BUY_WEAPON patches the address of the row of TWN_BSS it uses into
      WEAPON_PRICE_AT, which reads the row's entry for an item. Here
      the row is an index into WEAPON_STOCK, which is TWN_BSS.
    - BUY_FOOD patches the price into its message, and here the price
      is printed with char_out() between two pieces of the message.
    - The handlers keep the item in ITEM_IDX and ZP_T1, the price in
      PRICE, and the number of packs in AMOUNT. Here they're locals.
*/
#include "twn.h"

/* The weapons a weapon shop sells, a row of 16 per stage: entry i of
 * row r is 1 when weapon i is for sale. The stage is the number of
 * whole 3,000s of moves, up to 4, plus 1 in a town with an even index,
 * so the rows alternate the odd and the even weapons and grow longer.
 * The original's listing calls this table TWN_BSS. */
static const uint8_t WEAPON_STOCK[6][16] = {
    {0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01},
    {0x00, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00, 0x01, 0x00},
};

/* Lists the armours from leather armour up, the two suits only after
 * enough moves, and buys the one whose letter is typed. The move count
 * is BCD, and moves_at_least() reads it as binary, so the suits
 * appear after 800 moves, where the original's $07D0 looks meant as
 * 2,000. */
void buy_armour(void)
{
    uint8_t item = 1;
    for (;;) {
        MON_CH = 5;
        print_ware(item, STR_ARMOUR, price_by_int(item));
        item++;
        if (item == 6)
            break;
        if (item >= 4 && !moves_at_least(2000))
            break;
    }
    uint8_t key = shop_getkey();
    if (key < 'B' || key >= 'G' || (key >= 'E' && item < 6)) {
        shop_nothing(15);
        return;
    }
    item = key - 'A';
    uint16_t price = price_by_int(item);
    if (!shop_can_afford(price)) {
        shop_refuse();
        return;
    }
    player.owned_armour[item]++;
    shop_debit(price);
    shop_echo(15, STR_ARMOUR, item);
}

/* Sells packs of 10 food at 1 to 5 pence a pack, less for a cleverer
 * player, up to 6,655 packs at once. The food is the number of packs
 * times 10 in 16 bits, so 6,554 packs or more give 65,536 less food
 * than the packs hold, as in the original. */
void buy_food(void)
{
    uint8_t steps = (uint8_t)player.stats[STAT_INT] / 20;
    uint8_t price = steps < 5 ? 5 - steps : 1;
    msg_print("~ Packs of 10 food cost ");
    char_out('0' + price);
    msg_print(" pence~  each.  How many dost thou~\x7F\x06wish to purchase?");
    win_save();
    win_text();
    MON_CV = 23;
    MON_CH = 15;
    uint16_t packs = twn_num_input();
    win_restore();
    if (packs >= 0x1A00 || packs == 0) {
        shop_nothing(15);
        return;
    }
    uint16_t cost = packs * price;
    uint16_t food = packs * 10;
    if (!shop_can_afford(cost)) {
        shop_refuse();
        return;
    }
    player.coin -= cost;
    player.food += food;
    shop_sold();
    win_text();
    MON_CV = 23;
    MON_CH = 23;
    cursor_to_text();
    msg_print(" packs food");
    cap_food();
}

/* Lists the weapons that WEAPON_STOCK's row for the town and the move
 * count holds, and buys the one whose letter is typed. The move count
 * is BCD and is read as binary here too, so stages 1 to 4 begin at
 * 1,000, 1,800, 2,328, and 3,000 moves, where 3,000, 6,000, 9,000,
 * and 12,000 look meant. */
void buy_weapon(void)
{
    MON_CV = 7;
    const uint8_t *m = player.move_cnt;
    uint8_t stage;
    if ((m[3] | m[4]) != 0) {
        stage = 4;
    } else {
        stage = (uint16_t)(m[1] | m[2] << 8) / 3000;
        if (stage > 4)
            stage = 4;
    }
    if ((map_index & 1) == 0)
        stage++;
    const uint8_t *stock = WEAPON_STOCK[stage];
    for (uint8_t item = 1; item < 16; item++) {
        MON_CH = 6;
        if (stock[item] != 0)
            print_ware(item, STR_WEAPONS, price_weapon(item));
    }
    uint8_t key = shop_getkey();
    if (key < 'B' || key >= 'Q' || stock[key - 'A'] == 0) {
        shop_nothing(15);
        return;
    }
    uint8_t item = key - 'A';
    uint16_t price = price_weapon(item);
    if (!shop_can_afford(price)) {
        shop_refuse();
        return;
    }
    player.owned_weapons[item]++;
    shop_debit(price);
    shop_echo(15, STR_WEAPONS, item);
}

/* Lists the spells from Open to Kill whose index has the other parity
 * from the town's index, except Steal, and except Blink through Kill
 * for anyone but a wizard. Kill also costs 10 experience. The letter
 * typed is checked only for its parity, so a spell left off the list
 * can still be bought by its letter. */
void buy_spell(void)
{
    uint8_t parity = map_index & 1;
    for (uint8_t item = 1; item < 11; item++) {
        MON_CH = 6;
        if (item == 4 || (item >= 7 && player.class != 3) || (item & 1) == parity)
            continue;
        print_ware(item, STR_SPELLS, price_by_wis(item));
    }
    uint8_t key = shop_getkey();
    if (key < 'B' || key >= 'L' || ((key - 'A') & 1) == parity) {
        shop_nothing(15);
        return;
    }
    uint8_t item = key - 'A';
    uint16_t price = price_by_wis(item);
    if (!shop_can_afford(price)) {
        shop_refuse();
        return;
    }
    if (item == 10) {
        if (player.exp < 10) {
            shop_refuse();
            return;
        }
        player.exp -= 10;
    }
    player.owned_spells[item]++;
    shop_debit(price);
    shop_echo(15, STR_SPELLS, item);
}
