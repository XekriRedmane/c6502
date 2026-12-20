/*
    tm_math.c -- TM's multiply, divide, and BCD conversion routines.

    Translates from TM: MUL8, MUL16, MUL16B, DIV16, BCD_DBL, BIN2BCD16,
    BCD_ADD_HI, BCD_ADD_LO, BCD_WEIGHTS, BCD_FROM8, BCD_FROM16,
    BCD_W_HI, BCD_W_LO, and BCD_WEIGHTS2.

    The routines come in the overlay ahead of TM_ENTRY, and nothing in
    TM calls any of them but DIV16, whose one division tm_move() writes
    with C's /.

    Departures from the original:

    - The routines multiply by shifting and adding, divide by shifting
      and subtracting, and convert between binary and BCD by adding the
      weight of each digit or nibble from BCD_WEIGHTS and BCD_WEIGHTS2,
      in decimal mode for the conversions to BCD. Here they use C's *,
      /, and %, and the weights aren't needed.
    - Each routine takes its operands in zero page ($00-$09), and the
      conversions work in place on the word that ZP_PTR points at. Here
      they're parameters and return values.
    - BCD_FROM8 leaves the hundreds digit, which it doesn't store, in a
      byte it never cleared. bcd_from8() returns the two digits it
      stores.
*/
#include "tm.h"

uint16_t tm_mul8(uint8_t a, uint8_t b)
{
    return (uint16_t)a * b;
}

uint32_t tm_mul16(uint16_t a, uint8_t b)
{
    return (uint32_t)a * b;
}

uint32_t tm_mul16b(uint16_t a, uint16_t b)
{
    return (uint32_t)a * b;
}

uint16_t tm_div16(uint16_t n, uint16_t d, uint16_t *rem)
{
    /* Subtracting a divisor of 0 never borrows, so the restoring
     * division sets every quotient bit and shifts all of n into the
     * remainder. */
    if (d == 0) {
        *rem = n;
        return 0xFFFF;
    }
    *rem = n % d;
    return n / d;
}

uint8_t bcd_dbl(uint8_t bcd)
{
    return (bcd >> 4) * 10 + (bcd & 0x0F);
}

uint16_t bin2bcd16(uint16_t bcd)
{
    return (bcd >> 12) * 1000 + (bcd >> 8 & 0x0F) * 100 + bcd_dbl((uint8_t)bcd);
}

uint8_t bcd_from8(uint8_t value)
{
    value %= 100;
    return (uint8_t)(value / 10 << 4 | value % 10);
}

uint16_t bcd_from16(uint16_t value)
{
    value %= 10000;
    uint16_t bcd = 0;
    for (uint8_t shift = 0; shift < 16; shift += 4) {
        bcd |= (value % 10) << shift;
        value /= 10;
    }
    return bcd;
}
