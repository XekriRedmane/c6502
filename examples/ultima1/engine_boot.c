/*
    engine_boot.c -- the engine's entry at $7000 and the startup code
    at $8956, which the first overlay loads over.

    Translates from MI.U1: MIU1_ENTRY and OVERLAY_ENTRY.

    Running MI.U1 runs whatever is at the overlay address. The first
    time, that's the startup code, which comes in the same file as the
    engine. It hooks Reset to quit(), loads STUPH, clears the bytes of
    hi-res page 2 that the screen doesn't show, sets up the library and
    double-buffering, restores the sound setting, and loads GEN, which
    replaces it. ultima1.ld places miu1_entry at $7000, and bootstrap at
    $8956 in an OVERLAY member of its own, since each overlay loads over
    it there.

    Departures from the original:

    - The startup code masks interrupts (SEI) before it resets the 6502
      stack. bootstrap() masks them right after, since
      __c6502_reset_stack() has to be the first statement of its
      function.
    - Its loop over page 2 patches the high bytes of two STAs, which
      here is the pointer page.
*/
#include "engine.h"

[[c6502::section(".miu1_entry")]] void miu1_entry(void)
{
    overlay_entry();
}

/* Sets the game's zero-page objects to their initial values, and hooks
 * Reset to quit(). hook_reset() and __init_game() are in the engine,
 * since in the section .bootstrap they would put bootstrap() past the
 * end of the region boot (ultima1.ld). */
[[c6502::section(".text.hook_reset")]] static void hook_reset(void)
{
    __init_game();
    quit_vec = RESET_VEC;
    RESET_VEC = (uint16_t)(uintptr_t)quit;
    PWREDUP = (uint8_t)((uintptr_t)quit >> 8) ^ 0xA5;
}

[[noreturn, c6502::section(".bootstrap")]] void bootstrap(void)
{
    __c6502_reset_stack();
    __c6502_sei();
    hook_reset();
    while (mlib_bload("STUPH") != 0) {
    }
    /* Each 128-byte half of a page of page 2 ends in 8 bytes that the
     * screen doesn't show. */
    for (uint8_t hi = 0x40; hi < 0x60; hi++) {
        uint8_t *page = (uint8_t *)(hi << 8);
        for (uint8_t i = 0x78; i < 0x80; i++) {
            page[i] = 0;
            page[i + 0x80] = 0;
        }
    }
    win_full();
    MON_HOME();
    lib_init();
    ZP_PAGE_XOR = 0x60;
    ZP_PAGE_TGL = 0x60;
    page_flip();
    page1_lock();
    (void)TXTPAGE2;
    sound_set(sound_on);
    game_load(LOC_GEN);
}
