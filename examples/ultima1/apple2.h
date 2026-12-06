/*
    apple2.h -- the Apple II and ProDOS that every program of Ultima I
    reaches: the soft switches, the Monitor ROM's routines and ID bytes,
    the ProDOS global page, and the call into the ProDOS MLI.

    Each declaration names what's at a fixed address. The names are the
    original's EQU names (output/*.asm of
    https://github.com/XekriRedmane/ultima1_reveng). Where two programs
    gave one address different names, this header uses the name from the
    first program in load order.
*/
#ifndef ULTIMA1_APPLE2_H
#define ULTIMA1_APPLE2_H

#include <stdint.h>

/* ---- Soft switches ------------------------------------------------------ */

/* Bit 7 is set while a key is waiting, and the low seven bits hold the
 * key's ASCII code. */
extern volatile uint8_t KBD [[c6502::address(0xC000)]];
/* A write to SET_STDZP selects main memory's zero page and stack, and a
 * write to SET_ALTZP selects auxiliary memory's. */
extern volatile uint8_t SET_STDZP [[c6502::address(0xC008)]];
extern volatile uint8_t SET_ALTZP [[c6502::address(0xC009)]];
/* Any access clears bit 7 of KBD. */
extern volatile uint8_t KBDSTRB [[c6502::address(0xC010)]];
/* Bit 7 changes at the start and at the end of vertical blanking, on the
 * IIe and later. It is clear during blanking on the IIe and set during
 * blanking on the IIgs, so a wait for a change of bit 7 works on both. */
extern volatile uint8_t RDVBL [[c6502::address(0xC019)]];
/* Each access toggles the speaker. */
extern volatile uint8_t SPKR [[c6502::address(0xC030)]];
/* The IIgs speed register. Bit 7 set runs the CPU fast. */
extern volatile uint8_t CYAREG [[c6502::address(0xC036)]];
/* Any access sends a pulse on the game port's strobe line. */
extern volatile uint8_t STROBE [[c6502::address(0xC040)]];
/* An access to TXTCLR selects graphics, MIXCLR full-screen graphics,
 * TXTPAGE1 or TXTPAGE2 display page 1 or 2, and HIRES hi-res graphics. */
extern volatile uint8_t TXTCLR [[c6502::address(0xC050)]];
extern volatile uint8_t MIXCLR [[c6502::address(0xC052)]];
extern volatile uint8_t TXTPAGE1 [[c6502::address(0xC054)]];
extern volatile uint8_t TXTPAGE2 [[c6502::address(0xC055)]];
extern volatile uint8_t HIRES [[c6502::address(0xC057)]];
/* An access makes reads of $D000-$FFFF come from ROM and write-protects
 * the language card. */
extern volatile uint8_t ROMIN [[c6502::address(0xC082)]];
/* An access turns slot 6's drive motor off. Accelerator boards such as
 * the Zip Chip drop to 1 MHz for a while after any access to a Disk II
 * soft switch, so the game reads DRIVE_OFF before a delay loop. */
extern volatile uint8_t DRIVE_OFF [[c6502::address(0xC0E8)]];

/* ---- The Monitor ROM ---------------------------------------------------- */

/* Holds $06 on the IIe and later. */
extern const uint8_t ROM_MACHID [[c6502::address(0xFBB3)]];
/* Holds $EA on the original IIe, $E0 on the enhanced IIe and the IIgs,
 * and $00 on the IIc. */
extern const uint8_t ROM_SUBID [[c6502::address(0xFBC0)]];

/* Selects lo-res and display page 1, and then does what MON_SETTXT does. */
[[c6502::zp_abi, c6502::address(0xFB2F)]] void MON_INIT(void);
/* Selects text mode and makes the whole screen the text window. */
[[c6502::zp_abi, c6502::address(0xFB39)]] void MON_SETTXT(void);
/* Sets the cursor's row to row. */
[[c6502::zp_abi, c6502::address(0xFB5B)]] void MON_TABV(uint8_t row [[c6502::in_a]]);
/* Clears the text window and homes the cursor. */
[[c6502::zp_abi, c6502::preserves_x, c6502::address(0xFC58)]] void MON_HOME(void);
/* Waits (26 + 27a + 5a^2) / 2 cycles. */
[[c6502::zp_abi, c6502::preserves_x, c6502::preserves_y, c6502::address(0xFCA8)]]
void MON_WAIT(uint8_t a [[c6502::in_a]]);
/* Prints a carriage return. */
[[c6502::zp_abi, c6502::address(0xFD8E)]] void MON_CROUT(void);
/* Prints byte as two hex digits. */
[[c6502::zp_abi, c6502::address(0xFDDA)]] void MON_PRBYTE(uint8_t byte [[c6502::in_a]]);
/* Prints c, a high-bit ASCII character, through the output hook CSW. */
[[c6502::zp_abi, c6502::preserves_x, c6502::preserves_y, c6502::address(0xFDED)]]
void MON_COUT(uint8_t c [[c6502::in_a]]);
/* Returns false (carry clear) on a IIgs and true on any other machine. */
[[c6502::zp_abi, c6502::return_bool_in_carry, c6502::address(0xFE1F)]]
bool MON_IDROUTINE(void);
/* Copies the bytes from the address in A1 ($3C-$3D) through the address
 * in A2 ($3E-$3F) to the address in A4 ($42-$43). Y indexes both the
 * source and the destination, and the copy is correct only when Y is 0
 * on entry. */
[[c6502::zp_abi, c6502::address(0xFE2C)]] void MON_MOVE(void);
/* MON_SETKBD points the input hook KSW at the keyboard, as IN#0 does,
 * and MON_SETVID points the output hook CSW at the screen, as PR#0
 * does. */
[[c6502::zp_abi, c6502::address(0xFE89)]] void MON_SETKBD(void);
[[c6502::zp_abi, c6502::address(0xFE93)]] void MON_SETVID(void);

/* ---- ProDOS -------------------------------------------------------------- */

/* These are in the ProDOS global page, $BF00-$BFFF. */
extern uint8_t GP_DEVNUM [[c6502::address(0xBF30)]];       /* unit number last used */
extern uint8_t GP_DEVCNT [[c6502::address(0xBF31)]];       /* number of devices, less one */
extern uint8_t GP_DEVLST [[c6502::address(0xBF32)]][14];   /* each device's unit number */
extern uint8_t GP_BITMAP [[c6502::address(0xBF58)]][24];   /* the system bitmap, a bit per page */
extern uint8_t GP_DATE [[c6502::address(0xBF90)]][4];      /* date and time */
extern uint8_t GP_MACHID [[c6502::address(0xBF98)]];       /* machine ID, bits 4-5 = 11 for 128K */
extern uint8_t GP_IBAKVER [[c6502::address(0xBFFC)]];
extern uint8_t GP_IVERSION [[c6502::address(0xBFFD)]];

/*
    Calls the ProDOS MLI with call number call and the parameter block
    at params, and returns the MLI's error code, 0 when the call
    succeeded. The MLI reads its call number and parameter block's
    address from the three bytes after its JSR, which C can't write, so
    prodos_mli.asm writes them into its own code before the JSR.
*/
[[c6502::zp_abi]] uint8_t prodos_mli(uint8_t call [[c6502::in_a]], void *params [[c6502::in_xy]]);

#endif
