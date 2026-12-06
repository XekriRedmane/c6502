/*
    system.h -- what U1.SYSTEM's units share. The file library that
    U1.SYSTEM installs at $B700 is declared in mlib.h, which this
    header includes.
*/
#ifndef ULTIMA1_SYSTEM_H
#define ULTIMA1_SYSTEM_H

#include <stdint.h>

#include "apple2.h"
#include "mlib.h"

/* ---- The Monitor's zero page, and memory at fixed addresses -------------- */

/* The column of the text cursor. */
extern uint8_t MON_CH [[c6502::address(0x24)]];
/* MON_MOVE's arguments, the addresses of the first and the last byte to
 * copy and of the destination. */
extern uint8_t *MON_A1 [[c6502::address(0x3C)]];
extern uint8_t *MON_A2 [[c6502::address(0x3E)]];
extern uint8_t *MON_A4 [[c6502::address(0x42)]];
/* The bottom of the 6502's stack page. With SET_ALTZP selected, this
 * is the auxiliary bank's stack page. */
extern volatile uint8_t STACK_PAGE [[c6502::address(0x0100)]][2];
/* The pathname ProDOS ran U1.SYSTEM from, a length byte followed by the
 * text. */
extern uint8_t SYS_PATH [[c6502::address(0x0280)]][64];
/* U1.SYSTEM copies the startup file's pathname here, a length byte
 * followed by the text, before it runs the startup file. */
extern uint8_t SAVED_PATH [[c6502::address(0x02C0)]][64];
/* The warm-reset vector, the address the Apple II goes to when Reset
 * is pressed. U1.SYSTEM and the library stop the machine by jumping to
 * the address it holds. */
extern void *RESET_VEC [[c6502::address(0x03F2)]];

#endif
