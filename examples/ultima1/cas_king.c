/*
    cas_king.c -- the King's audience, his quests and their rewards, the
    four gems and their prophecies, the Unlock and Ztats commands.

    Translates from CAS: CMD_TRANSACT, KING_PENCE, QUEST_ASSIGN,
    QUEST_KILL, QUEST_COMPLETE, QUEST_REWARD_HINT, GEM_HINT_TBL,
    HINT_CONT0, HINT_CONT1, HINT_CONT2, HINT_CONT3, CMD_UNLOCK,
    CMD_ZTATS, CLEAR_MSGS, and CASTLE_COL.

    Each castle's King gives one quest at a time, its state in the
    castle's entry of player.quest_flags: 0 for none, 1 while it's open,
    and a value with bit 7 set once another overlay has marked it done.
    An even castle's King sends the player to find a place and rewards
    the quest with strength. An odd castle's King sends the player to
    kill a monster and rewards the quest with a gem and a piece of the
    way to win, which depends on the continent.

    Departures from the original:

    - QUEST_REWARD_HINT patches the operand of a JSR with the address
      from GEM_HINT_TBL, and here it's a switch on the continent.
    - CMD_UNLOCK writes the open door through the patched operand
      DOOR_OP, which it sets from MAP_ROW_LO and MAP_ROW_HI. Here it's
      an assignment to the map's array.
*/
#include "cas.h"

/* The column, by castle_idx, of the quest's name in the King's speech,
 * which centers the name. */
static const uint8_t CASTLE_COL[8] = {
    0x04, 0x07, 0x03, 0x07, 0x08, 0x0C, 0x02, 0x0B,
};

void cas_clear_msgs(void)
{
    win_text();
    text_scroll();
    press_space();
}

/* Adds amount and half of it to the player's hit points, at most
 * 9,999, for the pence the player gives. */
static void king_pence(void)
{
    msg_print("pence~How much? ");
    uint16_t amount = cas_num_input();
    if (amount == 0)
        return;
    if (player.coin < amount) {
        msg_print("~Thou hast not that much!");
        beep_huh();
        return;
    }
    player.coin -= amount;
    uint16_t hits = amount + amount / 2;
    msg_print("~In return I give unto~thee ");
    num_pad = 0;
    print_num16(hits);
    msg_print(" hit points!");
    player.stats[STAT_HITS] += hits;
    if (player.stats[STAT_HITS] >= 9999)
        player.stats[STAT_HITS] = 9999;
}

/* Gives this castle's quest, unless one is open. An even castle's quest
 * is to find place 2 of continent 3 - player.cont, and an odd castle's
 * is to kill a monster of kind 30 + 5 * player.cont. */
static void quest_assign(void)
{
    msg_print("service");
    uint8_t *flag = &player.quest_flags[castle_idx];
    if (*flag != 0) {
        msg_print("~Thou art on a quest~for me already!");
        return;
    }
    ++*flag;
    popup_frame();
    if (castle_idx & 1) {
        msg_at(7, 7, "Go now and kill a||");
        MON_CH = CASTLE_COL[castle_idx];
        str_nth(STR_MONSTERS, 5 * player.cont + 30);
    } else {
        msg_at(7, 7, "Go forth and find||");
        MON_CH = CASTLE_COL[castle_idx];
        str_nth(STR_PLACES, 2 + 21 * (3 - player.cont));
    }
    msg_print("||\x7F\x06" "Do not return until|\x7F\x06" "thy quest is done!");
    cas_clear_msgs();
    cas_map_draw();
}

/* Tells the prophecy of the player's continent and gives its gem.
 * Continent 3's King also gives permission to take nine items from the
 * storerooms. */
static void quest_reward_hint(void)
{
    msg_print("For this I shall tell thee~");
    switch (player.cont) {
    case 0:
        msg_print("that it requires all four gems~to launch a time machine!~~"
                  "The king gives thee a red gem.");
        player.owned_gems[0]++;
        break;
    case 1:
        msg_print("that the time machine must be~used in order to win!~~"
                  "The king gives thee a~green gem!");
        player.owned_gems[1]++;
        break;
    case 2:
        msg_print("the princess will help a~space ace through time!~~"
                  "The king gives thee a~blue gem!");
        player.owned_gems[2]++;
        break;
    case 3:
        msg_print("to take nine items from my~storerooms - but only nine!~~"
                  "The king also gives thee a~white gem!");
        player.owned_gems[3]++;
        store_permit = 9;
        break;
    default:
        break;
    }
    cas_clear_msgs();
    cas_map_draw();
}

/* Ends this castle's quest and rewards it. An even castle's King gives
 * an eighth of what strength lacks of 99, and at least 1 below 99. */
static void quest_complete(void)
{
    popup_frame();
    player.quest_flags[castle_idx] = 0;
    msg_print("~Ah, ");
    print_name();
    msg_print("!  Thou hast~completed thy quest!~");
    if (castle_idx & 1) {
        quest_reward_hint();
        return;
    }
    msg_print("~For this I will give thee~");
    /* The arithmetic is on the low byte of strength, and only that byte
     * is written back. */
    uint8_t str = (uint8_t)player.stats[STAT_STR];
    uint8_t points = (uint8_t)(99 - str) >> 3;
    if (points == 0 && str != 99)
        points = 1;
    num_pad = 0;
    print_num8(points);
    msg_print(" point");
    if (points != 1)
        char_out('s');
    msg_print(" of strength.");
    player.stats[STAT_STR] = (player.stats[STAT_STR] & 0xFF00) | (uint8_t)(str + points);
    cas_clear_msgs();
    cas_map_draw();
}

/* The Transact command, an audience with the King, given from the cell
 * in front of him. He refuses the player once king_reject is set,
 * rewards a quest done, and otherwise takes pence for hit points or
 * gives a quest. */
void cas_cmd_transact(void)
{
    msg_print(" with King");
    if (cell_at(ZP_PLR_X, ZP_PLR_Y).code != CELL_KING) {
        msg_print("~He is not here!");
        return;
    }
    if (king_reject != 0) {
        msg_print("~He rejects thine offer!");
        return;
    }
    if (player.quest_flags[castle_idx] & 0x80) {
        quest_complete();
        return;
    }
    msg_print("~Dost thou offer pence~or service: ");
    uint8_t key = cas_key_idle();
    if (key == 'P')
        king_pence();
    else if (key == 'S')
        quest_assign();
    else
        msg_print("neither");
}

/* The Unlock command. The player stands on a door's cell, below the
 * door, and opens it with the key of its kind. */
void cmd_unlock(void)
{
    uint8_t code = cell_at(ZP_PLR_X, ZP_PLR_Y).code;
    uint8_t need;
    if (code == CELL_DOOR_SILVER) {
        need = 1;
    } else if (code == CELL_DOOR_GOLD) {
        need = 2;
    } else {
        msg_print(" what");
        query_mark();
        return;
    }
    if (key_kind != need) {
        msg_print("~Thou hast not ");
        if (key_kind == 0)
            char_out('a');
        else
            msg_print("the~correct");
        msg_print(" key!");
        return;
    }
    CASTLE_MAP.cells[ZP_PLR_Y - 1][ZP_PLR_X] = CELL_FLOOR;
    msg_print("~The door is open!");
    cas_plot_glyph(ZP_PLR_X, ZP_PLR_Y - 1, GLYPH_BLANK);
}

void cas_cmd_ztats(void)
{
    inventory();
    cas_map_draw();
}
