#include <stdalign.h>
#include <stdint.h>

/*
    reversed[b] is b with the order of its bits reversed. An absolute,X
    or absolute,Y read takes a cycle more when the table's address plus
    the index crosses a page, and a table that starts a page never
    crosses one for an index of one byte, so `alignas(256)` makes every
    lookup take the same 4 cycles.
*/
alignas(256) static uint8_t reversed[256];

/*
    Fills reversed[]. Reversing b moves its low bit to the top and puts
    the other seven bits, reversed, below it, and those are the top
    seven bits of reversed[b >> 1], which an earlier step filled.
*/
void fill_reversed(void) {
    for (uint8_t b = 1; b != 0; ++b) {
        reversed[b] = (uint8_t)((reversed[b >> 1] >> 1) | ((b & 1) << 7));
    }
}

uint8_t reverse_bits(uint8_t b) {
    return reversed[b];
}

/* Returns 0 when the table is right and starts a page. */
int main(void) {
    fill_reversed();
    if (reverse_bits(0x01) != 0x80 || reverse_bits(0xF0) != 0x0F ||
        reverse_bits(0x12) != 0x48 || reverse_bits(0xA5) != 0xA5) {
        return 1;
    }
    return (int)((uintptr_t)reversed & 0xFF);
}
