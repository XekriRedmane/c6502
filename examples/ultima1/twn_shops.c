/*
    twn_shops.c -- the Transact command, the shops' names, and what the
    shops' handlers share: the prices, the replies, and the keys.

    Translates from TWN: CMD_TRANSACT, SHOP_OPEN, SHOP_NAME,
    SHOP_REFUSE, SHOP_NOTHING, SHOP_NOTHING_A, SHOP_DEBIT,
    SHOP_CANAFFORD, SHOP_GETKEY, SHOP_SOLD, SHOP_DONE, SHOP_TOOPOOR,
    PRICE_BY_WIS, PRICE_BY_INT, PRICE_WEAPON, PRICE_TRANSPORT,
    PRICE_MUL, CLEAR_MSGS, FLUSH_KEYS, SHOP_NAME_POOL, NPC_SHOPCLASS,
    ITEM_COST, SHOP_NAME_TBL, SHOP_BUY_TBL, and SHOP_SELL_TBL.

    Each counter's cell code, $64 through $6C, picks one of six kinds
    of shop, and each kind has eight names, one for each town. A trade
    opens a popup with the shop's name, lists the wares with their
    prices, and reads a letter at the bottom of the message window.

    The prices read only the low byte of each 16-bit attribute, as the
    original does, and the attributes never reach 256.

    Departures from the original:

    - CMD_TRANSACT calls the handler through a JSR whose operand it
      patches from SHOP_BUY_TBL or SHOP_SELL_TBL, so here it's a switch
      on the kind of shop.
    - SHOP_NAME patches the name table into its call of STR_NTH, and the
      town's index is the operand of its LDX, which OVERLAY_ENTRY
      patches. Here both are arguments of str_nth().
    - The price routines take the item in X and leave the price in
      PRICE, and PRICE_MUL, which they share, takes the factor in
      ZP_T0. Here they take the item and return the price. PRICE_MUL
      multiplies by repeated addition, and here each price is a
      multiplication.
    - The handlers print each line of their lists, and end each trade,
      with the same instructions, which here are print_ware() and
      shop_echo().
    - SHOP_NAME_POOL ends in 21 zero bytes, which are the BSS variables
      DIST_IDX through PUB_VISITS. Here those are locals and the state
      variables of twn_main.c.
*/
#include "twn.h"

/* The kinds of shop, the values of NPC_SHOPCLASS. */
enum : uint8_t {
    SHOP_ARMOUR,
    SHOP_FOOD,
    SHOP_WEAPON,
    SHOP_MAGIC,
    SHOP_PUB,
    SHOP_TRANSPORT,
};

/* The kind of shop of each counter code from $64 to $6C. */
static const uint8_t NPC_SHOPCLASS[9] = {
    SHOP_ARMOUR, SHOP_ARMOUR, SHOP_FOOD, SHOP_FOOD, SHOP_WEAPON,
    SHOP_WEAPON, SHOP_MAGIC, SHOP_PUB, SHOP_TRANSPORT,
};

const uint8_t ITEM_COST[16] = {
    0x00, 0x01, 0x04, 0x09, 0x10, 0x19, 0x24, 0x31,
    0x40, 0x51, 0x64, 0x79, 0x90, 0xA9, 0xC4, 0xE1,
};

/* ---- The shops' names ------------------------------------------------------- */

/* Each is a name table of a kind of shop's eight names, by map_index. */
static const uint8_t SHOP_NAMES_TRANSPORT[207] =
    "Super Duper's Transport, Inc\xAE" /* 0: Super Duper's Transport, Inc. */
    " Horse and Carriage Transpor\xF4" /* 1:  Horse and Carriage Transport */
    " The Reliable Transportation~\x7F\x0CShopp\xE5" /* 2:  The Reliable Transportation~..Shoppe */
    "\x7F\x06Quality Transpor\xF4" /* 3: ..Quality Transport */
    "\x7F\x04" "Comfort Ride Tranport\xF3" /* 4: ..Comfort Ride Tranports */
    "O.K. New & Used Transportatio\xEE" /* 5: O.K. New & Used Transportation */
    "\x7F\x0ASly Sam'\xF3" /* 6: ..Sly Sam's */
    "  Transportation Specialist\xF3" /* 7:   Transportation Specialists */
    ;

static const uint8_t SHOP_NAMES_PUB[146] =
    "\x7F\x09Pub de Var\xE7" /* 0: ..Pub de Varg */
    "\x7F\x07Ye Old Local Pu\xE2" /* 1: ..Ye Old Local Pub */
    "\x7F\x08" "Dr. Cat's Lai\xF2" /* 2: ..Dr. Cat's Lair */
    "\x7F\x06" "Dav's House-O-Sud\xF3" /* 3: ..Dav's House-O-Suds */
    "\x7F\x03The Slaughtered Lamb In\xEE" /* 4: ..The Slaughtered Lamb Inn */
    "\x7F\x05The Blue Boar Taver\xEE" /* 5: ..The Blue Boar Tavern */
    "\x7F\x09The Open Ke\xE7" /* 6: ..The Open Keg */
    "\x7F\x07The Running Ta\xF0" /* 7: ..The Running Tap */
    ;

static const uint8_t SHOP_NAMES_MAGIC[176] =
    " Chad the Mad's Magic Shopp\xE5" /* 0:  Chad the Mad's Magic Shoppe */
    "\x7F\x07Mystic Melinda'\xF3" /* 1: ..Mystic Melinda's */
    "\x7F\x08Words of Powe\xF2" /* 2: ..Words of Power */
    "Psychic Sam's Magical Emporiu\xED" /* 3: Psychic Sam's Magical Emporium */
    "\x7F\x03The Alchemist's Worksho\xF0" /* 4: ..The Alchemist's Workshop */
    "\x7F\x07The Crystal Bal\xEC" /* 5: ..The Crystal Ball */
    "\x7F\x06Herbs and Potion\xF3" /* 6: ..Herbs and Potions */
    "\x7F\x05The Unleashed Spel\xEC" /* 7: ..The Unleashed Spell */
    ;

static const uint8_t SHOP_NAMES_ARMOUR[190] =
    "  The Armour Shoppe of Lord~\x7F\x05" "Eldric D'Charbonneu\xF8" /* 0:   The Armour Shoppe of Lord~..Eldric D'Charbonneux */
    "\x7F\x08Max's Armour\xF9" /* 1: ..Max's Armoury */
    "\x7F\x08The Iron Fis\xF4" /* 2: ..The Iron Fist */
    "\x7F\x05The Hammer -n- Anvi\xEC" /* 3: ..The Hammer -n- Anvil */
    "Defense Specialties, Unlimite\xE4" /* 4: Defense Specialties, Unlimited */
    "\x7F\x08The Armour Bi\xEE" /* 5: ..The Armour Bin */
    "\x7F\x05Protective Product\xF3" /* 6: ..Protective Products */
    "\x7F\x05" "Custom Armour Work\xF3" /* 7: ..Custom Armour Works */
    ;

static const uint8_t SHOP_NAMES_WEAPON[156] =
    "\x7F\x03Naughty Nomaan's Weapon\xF3" /* 0: ..Naughty Nomaan's Weapons */
    "\x7F\x06The Tempered Stee\xEC" /* 1: ..The Tempered Steel */
    "\x7F\x07The Razor's Edg\xE5" /* 2: ..The Razor's Edge */
    "\x7F\x06The Polished Hil\xF4" /* 3: ..The Polished Hilt */
    "\x7F\x07The Bloody Blad\xE5" /* 4: ..The Bloody Blade */
    "\x7F\x08The Duelo Sho\xF0" /* 5: ..The Duelo Shop */
    "\x7F\x07Weaponry Suppl\xF9" /* 6: ..Weaponry Supply */
    "\x7F\x05" "Cold Steel Creation\xF3" /* 7: ..Cold Steel Creations */
    ;

static const uint8_t SHOP_NAMES_FOOD[179] =
    "\x7F\x03Little Karelia's Finnish~\x7F\x0BGrocer\xF9" /* 0: ..Little Karelia's Finnish~..Grocery */
    "\x7F\x04" "Adventurer Supply Pos\xF4" /* 1: ..Adventurer Supply Post */
    "\x7F\x08The Brown Ba\xE7" /* 2: ..The Brown Bag */
    "\x7F\x0AThe Marke\xF4" /* 3: ..The Market */
    "\x7F\x04" "Fresh Food Marketplac\xE5" /* 4: ..Fresh Food Marketplace */
    "\x7F\x06Rations Unlimite\xE4" /* 5: ..Rations Unlimited */
    "\x7F\x04" "Fast Fresh Foodmarke\xF4" /* 6: ..Fast Fresh Foodmarket */
    "\x7F\x03" "Exploration Provisioner\xF3" /* 7: ..Exploration Provisioners */
    ;
/* Each kind of shop's names. */
static const uint8_t *const SHOP_NAME_TBL[6] = {
    SHOP_NAMES_ARMOUR, SHOP_NAMES_FOOD, SHOP_NAMES_WEAPON,
    SHOP_NAMES_MAGIC, SHOP_NAMES_PUB, SHOP_NAMES_TRANSPORT,
};

/* Opens the popup of a shop of kind shop, one column narrower than
 * popup_frame() makes it, with the shop's name on its first line. */
static void shop_open(uint8_t shop)
{
    clr_eol();
    popup_frame();
    MON_WNDWDTH--;
    str_nth(SHOP_NAME_TBL[shop], map_index);
    putch_nl_col1();
    putch_nl_col1();
}

/* ---- The Transact command ------------------------------------------------- */

/* The Transact command. At a counter, reads B or S and runs the shop's
 * buying or selling, then redraws the map over the popup. Nobody
 * trades with a player who has been caught stealing or has hit
 * someone. */
void cmd_transact(void)
{
    if (aggro) {
        msg_print("~None will talk to thee!");
        return;
    }
    struct cell here;
    npc_at(ZP_PLR_X, ZP_PLR_Y, &here);
    uint8_t counter = here.code;
    if (counter < 0x64 || counter >= 0x6D) {
        msg_print("~Thou art not by a counter!");
        return;
    }
    uint8_t shop = NPC_SHOPCLASS[counter - 0x64];
    msg_print("-Buy, Sell: ");
    uint8_t key = key_idle();
    MON_CH = 9;
    if (key == 'B') {
        msg_print("-Buy: ");
        shop_open(shop);
        switch (shop) {
        case SHOP_ARMOUR:
            buy_armour();
            break;
        case SHOP_FOOD:
            buy_food();
            break;
        case SHOP_WEAPON:
            buy_weapon();
            break;
        case SHOP_MAGIC:
            buy_spell();
            break;
        case SHOP_PUB:
            buy_pub();
            break;
        case SHOP_TRANSPORT:
            buy_transport();
            break;
        }
        map_draw();
    } else if (key == 'S') {
        msg_print("-Sell: ");
        shop_open(shop);
        switch (shop) {
        case SHOP_ARMOUR:
            sell_armour();
            break;
        case SHOP_FOOD:
            sell_food();
            break;
        case SHOP_WEAPON:
            sell_weapon();
            break;
        case SHOP_MAGIC:
            sell_spell();
            break;
        case SHOP_PUB:
            sell_pub();
            break;
        case SHOP_TRANSPORT:
            sell_transport();
            break;
        }
        map_draw();
    } else {
        msg_print("-none");
        clr_eol();
    }
}

/* ---- What the handlers share -------------------------------------------- */

void print_ware(uint8_t item, const uint8_t *names, uint16_t price)
{
    char_out('a' + item);
    msg_print(") ");
    str_nth(names, item);
    MON_CH = 23;
    msg_print("- ");
    num_pad = 0;
    print_num16(price);
    putch_nl_col1();
}

void shop_echo(uint8_t col, const uint8_t *names, uint8_t item)
{
    win_text();
    MON_CV = 23;
    MON_CH = col;
    str_nth(names, item);
    flush_keys();
}

void shop_nothing(uint8_t col)
{
    win_text();
    MON_CH = col;
    MON_CV = 23;
    msg_print("nothing");
}

void shop_refuse(void)
{
    shop_toopoor();
    shop_nothing(15);
}

uint8_t shop_getkey(void)
{
    win_save();
    win_text();
    MON_CV = 23;
    MON_CH = 15;
    uint8_t key = key_wait();
    win_restore();
    return key;
}

bool shop_can_afford(uint16_t price)
{
    return player.coin >= price;
}

void shop_debit(uint16_t price)
{
    player.coin -= price;
    shop_sold();
}

void shop_sold(void)
{
    clear_msgs();
    msg_print("\x7F\x0BSold!");
}

void shop_done(void)
{
    clear_msgs();
    msg_print("\x7F\x0B" "Done!");
}

void shop_toopoor(void)
{
    clear_msgs();
    msg_print("  Thou canst not afford it!   ");
    beep_huh();
    flush_keys();
}

void clear_msgs(void)
{
    MON_CV = 6;
    cursor_col1();
    do {
        msg_print("~");
        clr_eol();
    } while (MON_CV != 14);
    MON_CV = 10;
}

void flush_keys(void)
{
    kbd_clear();
    for (uint8_t waits = 24; waits != 0; waits--) {
        if (key_pending() != 0)
            break;
        vdelay(0);
    }
    kbd_clear();
}

bool moves_at_least(uint16_t n)
{
    const uint8_t *m = player.move_cnt;
    return (m[3] | m[4]) != 0 || (uint16_t)(m[1] | m[2] << 8) >= n;
}

/* ---- Prices ---------------------------------------------------------------- */

uint16_t price_by_wis(uint8_t item)
{
    uint8_t factor = (uint8_t)(200 - (uint8_t)player.stats[STAT_WIS]) >> 5;
    return (uint16_t)item * factor;
}

uint16_t price_by_int(uint8_t item)
{
    uint8_t factor = (uint8_t)(200 - (uint8_t)player.stats[STAT_INT]) >> 2;
    return (uint16_t)item * factor;
}

uint16_t price_weapon(uint8_t item)
{
    uint8_t factor = 255 - (uint8_t)player.stats[STAT_INT];
    return ((uint16_t)ITEM_COST[item] * factor >> 8) + 5;
}

uint16_t price_transport(uint8_t item)
{
    uint8_t factor = (uint8_t)(200 - (uint8_t)player.stats[STAT_INT]) / 5 + 1;
    return (uint16_t)ITEM_COST[item] * factor;
}
