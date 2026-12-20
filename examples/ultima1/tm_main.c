/*
    tm_main.c -- TM's entry, the story of the flight, the setting of the
    scene, the command loop, the short commands, and the idle animation.

    Translates from TM: OVERLAY_ENTRY, TM_ENTRY, MAIN_LOOP, TURN_TOP,
    DISPATCH, DISPATCH_TBL, TM_QUIT, TM_READY, TM_STEAL, TM_TRANSACT,
    TM_ZTATS, TM_PASS, TURN_END, IDLE_POLL, IDLE_CNT, IDLE_FRAME,
    ANIM_CNT, POPUP_TEXT, POPUP_TEXT_NF, and DRAW_SOCKET.

    The overlay starts by telling, in four screens of text, how the
    player finds the craft's four gem holes and its launch button and
    how the craft carries the player to Mondain. Then it draws the
    chamber, puts the time machine, the player, Mondain, and the gem in
    their cells, and runs the command loop. Each turn of the loop gives
    the scene its turn, checks for starvation and death, and animates
    the scene while waiting for a key. When no key comes in
    idle_poll()'s time, turn_end() charges the turn, scene_redraw() may
    flash a spark, and the scene takes its next turn. The game leaves
    the loop by dying (respawn()) or by winning (tm_victory()).

    Departures from the original:

    - OVERLAY_ENTRY, at $8956, jumps to TM_ENTRY. Here tm_entry() is
      at $8956 itself.
    - TM_ENTRY calls SETUP_SHAPE and SCENE_CLEAR, which set up the
      renderer's zero-page pointers and its tables of x / 7 and x % 7.
      tm_render.c needs neither.
    - MAIN_LOOP resets the 6502 stack (LDX #$FF; TXS) before each
      command, and DISPATCH calls the command's routine through a JSR
      whose operand it copies from DISPATCH_TBL. Here the loop is a
      for loop and the dispatch is a switch.
    - The four move commands' entries load the step and fall into the
      shared code. Here the switch passes the step to tm_move().
    - IDLE_POLL and IDLE_FRAME keep their counts in IDLE_CNT and
      ANIM_CNT, which here are locals.
    - TM_QUIT's, TM_STEAL's, and TM_TRANSACT's texts have bit 7 set,
      which msg_print() ignores. Here they're plain ASCII.
    - POPUP_TEXT and POPUP_TEXT_NF end by jumping to MSG_PRINT, which
      prints the text after their caller's JSR. Here the text is a
      parameter.
    - DRAW_SOCKET keeps the left and right ends of each line in $6C and
      $6D, which here are its parameter x and x + 4.
*/
#include "tm.h"

/* Draws one of the four gem holes, a block of four short lines in
 * color from pixel column x. */
static void draw_socket(uint8_t x, uint8_t color)
{
    color_set(color);
    for (uint8_t y = 0x22; y < 0x26; y++) {
        ZP_PX = x;
        ZP_PY = y;
        line_to(x + 4, y);
    }
}

/* Charges the scene's turn, five hundredths of a food and half a move,
 * with the step's thump, and plays the queued sound effects. */
static void turn_end(void)
{
    tick(0x05, 0x50, true);
    while (sfx_drain()) {
    }
}

[[noreturn, c6502::section(".entry")]] void tm_entry(void)
{
    __init_tm();
    player.gem_hp = 1000;
    player.cur_mon = MONDAIN_IDLE;
    place_shape(ALL_ACTORS, false);
    popup_text_nf("|\x7F\x03" "Entering the craft, thou dost|"
                  "\x7F\x03remark upon four holes marked:|||"
                  "\x7F\x0DR  G  B  W|| The proper gems fit in each hole.||"
                  "\x7F\x05" "Further examination leads|"
                  "\x7F\x06thee to two discoveries:||"
                  "\x7F\x02There is a button marked LAUNCH,|"
                  "\x7F\x04" "and thou art locked in, with|"
                  "\x7F\x04nothing to do but press it!");
    /* Red, green, blue, and white. */
    draw_socket(0x5E, 5);
    draw_socket(0x73, 1);
    draw_socket(0x88, 6);
    draw_socket(0x9D, 7);
    popup_redraw();

    MON_CV++;
    popup_text_nf("|||  As soon as thou hast pressed the|"
                  "large black button, lights begin to|"
                  " dance across the control screens.||"
                  "\x7F\x02Generators shake the very floor|"
                  "\x7F\x09" "beneath thy feet.||"
                  " The small craft begins to tremble|"
                  "\x7F\x05" "and rattle as thy journey|"
                  "\x7F\x07through time begins...");
    popup_redraw();
    MON_CV++;
    popup_text_nf("|||||| After but a few moments thou dost|"
                  " feel a strong magic pulling thee|"
                  "\x7F\x09" "from thy craft...");
    popup_redraw();
    MON_CV++;
    popup_text_nf("||||\x7F\x09...A moment later,|"
                  "\x7F\x07thou art face to face|"
                  "\x7F\x03with the evil Mondain himself!||||"
                  "\x7F\x07Good luck, this is it!");
    popup_redraw();

    MON_CV++;
    craft_redraw();
    mondain_actor = ACTOR_MONDAIN;
    gem_actor = ACTOR_GEM;
    gem_gone = false;
    project_xy(ACTOR_CRAFT, 3, 5);
    place_shape(ACTOR_CRAFT, true);
    cell_state[5][3] = CELL_CRAFT;
    ZP_PLR_X = 4;
    ZP_PLR_Y = 5;
    cell_place();
    mondain_x = 16;
    mondain_y = 5;
    draw_mondain();
    gem_x = 15;
    gem_y = 5;
    draw_gem();

    for (;;) {
        msg_print("|\x0E");
        uint8_t key;
        for (;;) {
            scene_tick();
            stats_values();
            if (player.food == 0 || player.stats[STAT_HITS] == 0)
                respawn();
            key = idle_poll();
            if (key != 0)
                break;
            turn_end();
            scene_redraw();
        }
        struct command c = get_command(key);
        if (c.none)
            continue;
        switch (c.cmd) {
        case CMD_NORTH:
            tm_move(0, -1);
            break;
        case CMD_SOUTH:
            tm_move(0, 1);
            break;
        case CMD_EAST:
            tm_move(1, 0);
            break;
        case CMD_WEST:
            tm_move(-1, 0);
            break;
        case CMD_PASS:
            tm_pass();
            break;
        case CMD_ACCEL:
            sound_toggle();
            break;
        case CMD_ATTACK:
            tm_attack();
            break;
        case CMD_CAST:
            tm_cast();
            break;
        case CMD_GET:
            tm_get();
            break;
        case CMD_INFORM:
            tm_inform();
            break;
        case CMD_NOISE:
            sfx_toggle();
            break;
        case CMD_QUIT:
            msg_print("~is not allowed!");
            break;
        case CMD_READY:
            ready_cmd(idle_poll());
            craft_redraw();
            break;
        case CMD_STEAL:
            msg_print("...he's watching,~that would be foolish!");
            break;
        case CMD_TRANSACT:
            msg_print("...Mondain will~not negotiate!");
            break;
        case CMD_ZTATS:
            inventory();
            num_pad = 0;
            craft_redraw();
            break;
        default:
            query_mark();
            break;
        }
        kbd_clear();
    }
}

void tm_pass(void)
{
    tick(0x01, 0x10, false);
}

/* Runs 15 passes of the renderer, flashes the cursor, and returns the
 * key typed, or 0 for none. */
static uint8_t idle_frame(void)
{
    for (uint8_t n = 15; n != 0; n--) {
        anim_frame();
        accel_nudge();
    }
    cursor_flash();
    if (key_pending() == 0)
        return 0;
    return key_wait();
}

uint8_t idle_poll(void)
{
    uint8_t key;
    for (uint8_t n = 35; n != 0; n--) {
        key = idle_frame();
        if (key != 0)
            break;
    }
    return key;
}

void popup_text(const char *text [[c6502::inline_arg(text)]])
{
    popup_frame();
    win_shrink();
    msg_print(text);
}

void popup_text_nf(const char *text [[c6502::inline_arg(text)]])
{
    win_save();
    view_clear();
    win_view();
    win_shrink();
    msg_print(text);
}
