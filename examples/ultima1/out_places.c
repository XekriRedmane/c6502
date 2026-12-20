/*
    out_places.c -- OUT's Board command and the time machine, the Enter
    command and the landmarks, the X-it command, the Inform command,
    and the player's tile.

    Translates from OUT: CMD_BOARD, TM_GO, TM_BOARD, GEM_MARK,
    CELL_PROBE, ENTER_HUH, CMD_ENTER, LANDMARK, LM_JINGLE, CMD_XIT,
    CMD_INFORM, TRANSPORT_NAME, PLAYER_TILE_SET, STR_YOUARE, STR_SIGNS,
    LM_PLACE, LM_STAT, and LM_QUEST.

    Departures from the original:

    - TM_BOARD ends by calling PAUSE_ABORTABLE and then jumping to
      PAUSE_ABORTABLE+3, past its KBD_CLEAR, so that a key typed
      during the first pause cuts the second one short. The engine has
      no C entry there, so pause_keeping_keys() repeats the rest of
      pause_abortable().
    - CMD_INFORM leaves the cell code it named in UNDER_TYPE, a byte
      past the end of the overlay's file, which CMD_ENTER reads. Here
      out_cmd_inform() returns it. LANDMARK keeps its landmark in LM_SAVE,
      another such byte, and here it's a parameter.
    - GEM_MARK draws its six strokes by calling its own tail, and here
      it's a loop.
*/
#include "out.h"

/* Inform's report for each of the terrains 0-2, a name table.
 * out_cmd_inform() prints the continent's name after "the lands of". */
static const uint8_t STR_YOUARE[58] =
    "You are at se\xE1"
    "You are in the lands~of\xA0"
    "You are in the wood\xF3";

/* The inscriptions of the eight landmarks, a name table, in the order
 * of LM_PLACE. */
static const uint8_t STR_SIGNS[557] =
    "~~~\x7F\x07The sign reads:~~\x7F\x04\"GO EAST TO GO EAST!\xA2"
    "~~~\x7F\x05The grave is marked:~~"
    "\x7F\x09\"VAE VICTIS\xA2"
    "~~~\x7F\x07The sign reads:~~\x7F\x06\"OMNIA MUTANTUR!\xA2"
    "~~\x7F\x07The sign reads:~~\x7F\x07\"ULTIMA THULE!\"~~"
    "\x7F\x02The sky grows dark, and a~"
    "\x7F\x02strong magic engulfs you\xA1"
    "~~~\x7F\x08" "A sign reads:~~\x7F\x02\"FORTES FORTUNA ADIUVAT!\xA2"
    "\x7F\x08On a pedestal,~\x7F\x05these words appear:~~"
    "\x7F\x03\"MY NAME IS OZYMANDIAS,~"
    "\x7F\x08KING OF KINGS:~\x7F\x06LOOK ON MY WORKS,~"
    "\x7F\x03YE MIGHTY, AND DESPAIR!\"~~"
    "\x7F\x03Nothing beside remains.~"
    "\x7F\x02You feel a strange force\xA1"
    "~~~~\x7F\x03You feel a strong magic~"
    "\x7F\x07surrounding you\xA1"
    "~~~\x7F\x04You hear someone say,~~"
    " \"TURRIS-SCIENTIA-MAGNOPERE\xA2";

/* The places of STR_PLACES that are the eight landmarks, local places
 * 2 and 3 of each continent's 21. */
static const uint8_t LM_PLACE[8] = {
    0x42, 0x41, 0x2D, 0x2C, 0x18, 0x17, 0x03, 0x02,
};
/* The stat (a STAT_xxx) that each landmark raises, or 0 for none. */
static const uint8_t LM_STAT[8] = {
    0x00, 0x03, 0x04, 0x03, 0x00, 0x05, 0x02, 0x06,
};
/* The slot of player.quest_flags that each landmark completes, or $FF
 * for none. */
static const uint8_t LM_QUEST[8] = {
    0xFF, 0x06, 0xFF, 0x04, 0xFF, 0x02, 0xFF, 0x00,
};

/* The landmark that is the signpost, whose boon is a weapon. */
constexpr uint8_t LM_SIGNPOST = 4;

/* Draws the marker of one gem over its hole in the time machine's
 * popup in color color, as six strokes on rows 58-63, each from pixel
 * column left to left + 4. */
static void gem_mark(uint8_t left, uint8_t color)
{
    color_set(color);
    for (uint8_t row = 58; row < 64; row++) {
        ZP_PX = left;
        ZP_PY = row;
        line_to(left + 4, row);
    }
}

/* Does what pause_abortable() does after its kbd_clear(): calls
 * vdelay(0) up to 61 times, returning as soon as a key is waiting. */
static void pause_keeping_keys(void)
{
    for (uint8_t n = 61; n != 0; n--) {
        if (key_pending() != 0)
            return;
        vdelay(0);
    }
}

/* Boards the time machine. A player with all four gems goes to the TM
 * overlay. Any other gets a popup of the craft's four gem holes, with
 * a colored mark over each gem owned, and is told what's missing. */
static void tm_board(void)
{
    const uint8_t *gems = player.owned_gems;
    if (gems[0] != 0 && gems[1] != 0 && gems[2] != 0 && gems[3] != 0)
        exit_to(LOC_TM);
    win_save();
    view_clear();
    win_view();
    /* The popup is drawn on one page. */
    ZP_PAGE_TGL = 0;
    win_shrink();
    msg_print("||||\x7F\x03" "Entering the craft, thou dost|\x7F\x03"
              "remark upon four holes marked:||\x7F\x0D"
              "o  o  o  o|\x7F\x0D" "R  G  B  W||");
    if ((gems[0] | gems[1] | gems[2] | gems[3]) == 0) {
        msg_print("\x7F\x02Thou canst not determine how to|\x7F\x02"
                  "operate the craft at this time.");
    } else {
        /* Orange, green, blue, and white, as color_set() numbers
         * them. */
        if (gems[0] != 0)
            gem_mark(0x5E, 5);
        if (gems[1] != 0)
            gem_mark(0x73, 1);
        if (gems[2] != 0)
            gem_mark(0x88, 6);
        if (gems[3] != 0)
            gem_mark(0x9D, 7);
        msg_print("\x7F\x05Thou hast not all the gems|\x7F\x04"
                  "needed to operate thy craft!");
    }
    ZP_PAGE_TGL = 0x60;
    page_flip();
    win_restore();
    pause_abortable();
    pause_keeping_keys();
}

/* Boards the craft parked under the player, which then rides. A
 * parked time machine (code 15) boards as transport 10. Boarding the
 * shuttle (6) leaves for space, and boarding the time machine leads to
 * tm_board(). */
void cmd_board(void)
{
    if (player.ready_transport != 0) {
        cursor_col1();
        msg_print("X-it thy craft first!");
        beep_huh();
        return;
    }
    uint8_t code = cell_here();
    if (code < 8 || code >= 16) {
        cursor_col1();
        msg_print("nothing to Board!");
        beep_huh();
        return;
    }
    uint8_t t = code & 7;
    if (t == 7)
        t = 10;
    player.ready_transport = t;
    obj_find_remove();
    player_tile_set();
    draw_map();
    /* Only the horse (1) and the cart (2) are mounted. */
    if (t < 3) {
        cursor_col1();
        msg_print("Mount ");
    }
    transport_name();
    if (player.ready_transport == 6)
        exit_to(LOC_SPA);
    if (player.ready_transport > 6)
        tm_board();
}

/* Returns the terrain at (x, y), 0-2, when a craft can be parked
 * there, and counts the craft in park_cnt. Returns $FF when the cell
 * isn't open terrain or the world already holds 53 craft. */
static uint8_t cell_probe(uint8_t x, uint8_t y)
{
    if (park_cnt >= 53)
        return 0xFF;
    uint8_t code = cell_type(x, y);
    if (code >= 3)
        return 0xFF;
    park_cnt++;
    return code;
}

/* Rings the landmark's chime: flashes the popup's border white, plays
 * SFX_SIREN, and puts the border back to blue. */
static void lm_jingle(void)
{
    popup_border_a(7);
    sfx_play(SFX_SIREN);
    vdelay(0xE6);
    popup_border();
    vdelay(0xE6);
}

/* Shows landmark lm's inscription and grants its boon. A landmark
 * completes its quest when the quest is active, then raises its stat
 * by (108 - stat) / 10, up to 99, or, for the signpost, gives the
 * first weapon the player lacks. A boon isn't given at the landmark
 * visited last. */
static void landmark(uint8_t lm)
{
    popup_frame();
    str_nth(STR_SIGNS, lm);
    win_restore();
    kbd_clear();
    uint8_t q = LM_QUEST[lm];
    if (q != 0xFF) {
        uint8_t flag = player.quest_flags[q];
        if (flag != 0 && (flag & 0x80) == 0) {
            player.quest_flags[q] = 0xFF;
            msg_print("}A Quest is completed!");
            lm_jingle();
        }
    }
    uint8_t stat = LM_STAT[lm];
    if (stat == 0) {
        if (lm == LM_SIGNPOST) {
            uint8_t w = 0;
            if (lm != player.lastmark) {
                for (w = 1; player.owned_weapons[w] != 0; w++) {
                    if (w >= 15) {
                        w = 0;
                        break;
                    }
                }
            }
            if (w == 0) {
                no_effect_msg();
            } else {
                player.owned_weapons[w] = 1;
                msg_print("~You find a");
                /* An axe, an amulet. */
                if (w == 3 || w == 8)
                    char_out('n');
                MON_CH++;
                str_nth(STR_WEAPONS, w);
                char_out('!');
                lm_jingle();
            }
        }
    } else {
        /* The original reads and writes the stat's low byte alone. */
        uint8_t old = (uint8_t)player.stats[stat];
        uint8_t gain = 0;
        if (lm != player.lastmark && old <= 99) {
            uint8_t raised = (108 - old) / 10 + old;
            if (raised > 99)
                raised = 99;
            player.stats[stat] = (player.stats[stat] & 0xFF00) | raised;
            gain = raised - old;
        }
        if (gain == 0) {
            no_effect_msg();
        } else {
            msg_print("}Thou dost gain ");
            print_digit(gain);
            MON_CH++;
            str_nth(STR_STATS, stat);
            lm_jingle();
        }
    }
    player.lastmark = lm;
    pause_abortable();
}

/* Enters the place under the player: a castle, a town, or a dungeon,
 * each its own overlay, or a landmark. Entering a town first counts
 * the craft for the shops and probes the four cells around it for
 * parking. */
void cmd_enter(void)
{
    player.out_x = ZP_PLR_X;
    player.out_y = ZP_PLR_Y;
    uint8_t code = cell_here();
    if (code < 4 || code >= 8) {
        query_mark();
        return;
    }
    /* Completes the echo, "Entering...". */
    msg_print("ing...");
    code = out_cmd_inform();
    if (code == 5) {
        for (int8_t lm = 7; lm >= 0; lm--) {
            if (player.place == LM_PLACE[lm]) {
                landmark((uint8_t)lm);
                return;
            }
        }
        return;
    }
    if (code == 4)
        exit_to(LOC_CAS);
    if (code == 6) {
        census();
        uint8_t x = ZP_PLR_X;
        uint8_t y = ZP_PLR_Y;
        player.court_cells[0] = cell_probe(x, y - 1);
        player.court_cells[1] = cell_probe(x - 1, y);
        player.court_cells[2] = cell_probe(x + 1, y);
        player.court_cells[3] = cell_probe(x, y + 1);
        exit_to(LOC_TWN);
    }
    exit_to(LOC_DNG);
}

/* Parks the ridden transport on the player's cell, which has to be
 * open terrain, and goes on foot. A transport of 7 or more parks as a
 * time machine. */
void cmd_xit(void)
{
    uint8_t t = player.ready_transport;
    if (t == 0) {
        msg_print(" what");
        query_mark();
        return;
    }
    if (cell_here() < 3) {
        if (t > 7)
            t = 7;
        if (obj_spawn(t | 8, ZP_PLR_X, ZP_PLR_Y)) {
            player.ready_transport = 0;
            return;
        }
    }
    cursor_col1();
    msg_print("Thou canst not leave it here!");
    beep_huh();
}

/* Mountains are reported as "the lands of", and so is an object whose
 * record can't be found. Standing on an object, the terrain under its
 * record is reported. */
uint8_t out_cmd_inform(void)
{
    putch_nl_cond();
    uint8_t code = cell_here();
    if (code == 3) {
        code = 1;
    } else if (code >= 8) {
        uint8_t yc = ZP_PLR_Y | player.cont_bits;
        code = 1;
        for (uint8_t i = player.obj_count; i != 0; i--) {
            if (player.obj_yc[i - 1] == yc && player.obj_x[i - 1] == ZP_PLR_X) {
                code = player.obj_under[i - 1] >> 1;
                break;
            }
        }
    }
    if (code < 4) {
        str_nth(STR_YOUARE, code);
        if (code == 1)
            str_nth(STR_CONTINENTS, player.cont);
        return code;
    }
    if (code == 6)
        msg_print("the city of ");
    uint8_t yc = player.cont_bits | ZP_PLR_Y;
    for (int8_t p = 83; p >= 0; p--) {
        if (PLACE_Y[p] == yc && PLACE_X[p] == ZP_PLR_X) {
            player.place = (uint8_t)p;
            str_nth(STR_PLACES, (uint8_t)p);
            return code;
        }
    }
    player.place = 0xFF;
    return code;
}

void transport_name(void)
{
    str_nth(STR_TRANSPORT, player.ready_transport);
}

void player_tile_set(void)
{
    uint8_t t = player.ready_transport;
    if (t >= 11) {
        t = 0;
        player.ready_transport = 0;
    }
    if (t >= 7) {
        player.ready_transport = 10;
        t = 7;
    }
    player_tile = (t | 8) << 1;
}
