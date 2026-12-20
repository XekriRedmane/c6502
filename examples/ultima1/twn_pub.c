/*
    twn_pub.c -- the pub, with its rumours, and the transport shop.

    Translates from TWN: BUY_PUB, PUB_HINT, HINT_SPACE, HINT_JESTER,
    HINT_PRINCESS, HINT_TIME, HINT_GEM, HINT_LAKES, HINT_GAME,
    HINT_QUEST, PUB_HINT_TBL, BUY_TRANSPORT, TRANSPORT_PRICE, and
    TRANSPORT_TERRAIN.

    A drink costs a penny. Once the drinks of this visit number a
    quarter of the player's stamina or more, a drink with the wench
    next to the player ends in a seduction that costs half the
    player's coin and a point of wisdom. Otherwise the keeper usually
    tells one of the eight rumours, which are the game's hints.

    The transport shop sells only what can be parked in the cells
    around the town's entrance, which OUT recorded in
    player.court_cells as their terrain: 0 water, 1 grass, and 2
    forest. A craft bought is written into one of those cells as its
    map cell code, and OUT parks it there when the player leaves.

    Departures from the original:

    - PUB_HINT calls the rumour through a JSR whose operand it patches
      from PUB_HINT_TBL, and here it's a switch, with each rumour's
      text in its case.
    - BUY_TRANSPORT keeps the craft it offers in BUY_AVAIL and its
      counts of each terrain in AVAIL_LAND, AVAIL_SEA, and AVAIL_AIR,
      which count the water, grass, and forest cells. Here they're
      locals.
    - The original decrements only the low byte of the 16-bit wisdom.
      The attributes stay below 256, and here the whole word is
      decremented.
*/
#include "twn.h"

/* The terrain each transport parks on, 1 (grass) for the horse, the
 * cart, the air car, and the shuttle, 0 (water) for the raft and the
 * frigate. The horse and the cart park on forest too. */
static const uint8_t TRANSPORT_TERRAIN[7] = {
    0x01, 0x01, 0x01, 0x00, 0x00, 0x01, 0x01,
};

/* The slot of TOWN_MAP that holds the wench, in the towns that have
 * one. */
constexpr uint8_t WENCH_SLOT = 1;

/* ---- The pub --------------------------------------------------------------- */

/* Tells one of the eight rumours, 181 times in 256, and waits. */
static void pub_hint(void)
{
    if (rnd() < 0x4B)
        return;
    msg_print("\x7F\x06Thou had best know~");
    switch (rnd() >> 5) {
    case 0:
        msg_print("\x7F\x05" "about space travel!~\x7F\x05Thou must destroy at~"
                  "\x7F\x04least 20 enemy vessels~\x7F\x06to become an ace!");
        break;
    case 1:
        msg_print("\x7F\x05to watch the ");
        str_nth(STR_NPCS, NPC_WENCH);
        char_out('.');
        break;
    case 2:
        msg_print(" that the princess will give~ great reward to the one who~"
                  "rescues her, and an extra gift~\x7F\x05to an 8th level ace!");
        break;
    case 3:
        msg_print("  thou must go back in time.");
        break;
    case 4:
        msg_print("\x7F\x05thou should destroy~\x7F\x08the evil gem!");
        break;
    case 5:
        msg_print("  that many lakes and ponds~ have strong magical powers!");
        break;
    case 6:
        msg_print("\x7F\x05this is a great game!");
        break;
    case 7:
        msg_print("  that over 1000 years ago,~Mondain the Wizard created an~"
                  " evil gem.  With this gem, he~  is immortal and cannot be~"
                  "\x7F\x0A" "defeated.");
        pause_abortable();
        twn_clear_msgs();
        MON_CV = 8;
        msg_print("The quest of --Ultima-- is to~ traverse the lands in search~"
                  "\x7F\x03of a time machine.  Upon~ finding such a device, thou~"
                  "should go back in time to the~ days before Mondain created~"
                  "the evil gem and destroy him.");
        pause_abortable();
        break;
    }
    pause_abortable();
}

/* Sells the player a drink, and then either the wench seduces the
 * player or the keeper may tell a rumour. */
void buy_pub(void)
{
    if (player.coin == 0) {
        msg_print("\x7F\x07Thou art broke!~~\x7F\x03" "Come back when thou hast~"
                  "\x7F\x05some money to spend.");
        pause_abortable();
        shop_nothing(16);
        return;
    }
    player.coin--;
    msg_print("~\x7F\x02The tavern keeper sayeth:~~\x7F\x03Here, have a cold one!");
    win_save();
    win_text();
    msg_at(15, 23, "ale");
    win_restore();
    pause_abortable();
    twn_clear_msgs();
    MON_CV = 8;
    pub_visits++;
    if (((uint8_t)player.stats[STAT_STA] >> 2) > pub_visits || npc_dist(WENCH_SLOT) >= 2) {
        pub_hint();
        return;
    }
    msg_print("\x7F\x03Thou hast been seduced!~~\x7F\x05" "After a long night,~"
              "\x7F\x07thou art back.");
    player.coin >>= 1;
    player.stats[STAT_WIS]--;
    if (player.stats[STAT_WIS] < 5)
        player.stats[STAT_WIS] = 5;
    pause_abortable();
}

/* ---- The transport shop ---------------------------------------------------- */

/* Marks transport item as offered and prints its price at the end of
 * its line. */
static void transport_price(uint8_t item, uint8_t *offered)
{
    offered[item]++;
    num_pad = 0;
    print_num16(price_transport(item));
    putch_nl_col1();
}

/* Offers the horse and the cart when there's grass or forest to park
 * them on, the raft and the frigate when there's water, and the air
 * car and the shuttle when there's grass and the game has gone on long
 * enough, the shuttle only to a player who has none. Buys the one
 * whose letter is typed, and parks it in a cell of its terrain, or in
 * the first cell when none is free. The move count is BCD, and
 * moves_at_least() reads it as binary, so the air car appears after
 * 1,000 moves, where the original's $0BB8 looks meant as 3,000. */
void buy_transport(void)
{
    uint8_t water = 0;
    uint8_t grass = 0;
    uint8_t forest = 0;
    uint8_t offered[7] = {0};
    for (int8_t i = 3; i >= 0; i--) {
        uint8_t terrain = player.court_cells[i];
        if (terrain == 0)
            water++;
        if (terrain == 1)
            grass++;
        if (terrain == 2)
            forest++;
    }
    if ((water | grass | forest) == 0) {
        msg_print("\x7F\x06" "Closed for the day");
        pause_abortable();
        shop_nothing(15);
        return;
    }
    if ((grass | forest) != 0) {
        msg_print("\x7F\x07" "a) Horse   - ");
        transport_price(1, offered);
        msg_print("\x7F\x07" "b) Cart    - ");
        transport_price(2, offered);
    }
    if (water != 0) {
        msg_print("\x7F\x07" "c) Raft    - ");
        transport_price(3, offered);
        msg_print("\x7F\x07" "d) Frigate - ");
        transport_price(4, offered);
    }
    if (grass != 0 && moves_at_least(3000)) {
        msg_print("\x7F\x07" "e) Air Car - ");
        transport_price(5, offered);
        if (player.owned_transport[6] == 0) {
            msg_print("\x7F\x07" "f) Shuttle - ");
            transport_price(6, offered);
        }
    }
    uint8_t key = shop_getkey();
    if (key < 'A' || key >= 'G' || offered[key - '@'] == 0) {
        shop_nothing(15);
        return;
    }
    uint8_t item = key - '@';
    uint16_t price = price_transport(item);
    if (!shop_can_afford(price)) {
        shop_refuse();
        return;
    }
    player.owned_transport[item]++;
    if (item == 6) {
        player.fuel = 1000;
        player.shield = 1000;
    }
    uint8_t terrain = TRANSPORT_TERRAIN[item];
    int8_t cell = 3;
    for (; cell >= 0; cell--) {
        uint8_t c = player.court_cells[cell];
        if (c == terrain || (item < 3 && c == 2))
            break;
    }
    if (cell < 0)
        cell = 0;
    player.court_cells[cell] = item + 8;
    shop_debit(price);
    shop_echo(15, STR_TRANSPORT, item);
}
