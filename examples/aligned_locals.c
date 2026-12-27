#include <stdalign.h>
#include <stdbool.h>
#include <stdint.h>

/*
    Automatic objects that start at a multiple of an alignment, on a
    soft stack whose pointer can have any value when a function is
    called.
*/

struct sprite {
    alignas(16) uint8_t rows[14];
    uint8_t x, y;
};

static bool aligned(const void *p, unsigned alignment) {
    return (uintptr_t)p % alignment == 0;
}

/*
    Returns the number of bits set in the n bytes at p. The table starts
    a page, so no lookup in it crosses one, and with -O each load from it
    takes the same 5 cycles.
*/
unsigned count_bits(const uint8_t *p, uint8_t n) {
    alignas(256) uint8_t ones[256];
    ones[0] = 0;
    for (uint8_t b = 1; b != 0; ++b) {
        ones[b] = (uint8_t)(ones[b >> 1] + (b & 1));
    }
    unsigned total = 0;
    for (uint8_t i = 0; i < n; ++i) {
        total += ones[p[i]];
    }
    return aligned(ones, 256) ? total : 0;
}

/* Returns s moved right by dx, or an empty sprite if s isn't aligned. */
struct sprite moved(struct sprite s, uint8_t dx) {
    if (!aligned(&s, alignof(struct sprite))) {
        return (struct sprite){};
    }
    s.x += dx;
    return s;
}

/*
    Descends n levels. Each one passes 3 bytes and puts objects of
    three alignments on the stack, next to a buffer with none, and
    checks after the levels below it have returned that nothing wrote
    to them. Returns the number of checks that failed in all the levels.
*/
uint8_t descend(uint8_t n, uint16_t seed) {
    char before[2] = {1, 2};
    alignas(2) char pair[3] = {(char)seed, 0, 5};
    alignas(64) uint16_t words[5] = {seed};
    struct sprite s = {.x = n};
    for (uint8_t i = 0; i < sizeof s.rows; ++i) {
        s.rows[i] = n;
    }

    uint8_t faults = 0;
    if (n != 0) {
        faults = descend(n - 1, seed * 5 + 1);
    }
    s = moved(s, 1);

    if (before[0] != 1 || before[1] != 2 || pair[0] != (char)seed || pair[2] != 5 ||
        words[0] != seed || words[4] != 0 || s.rows[13] != n || s.x != n + 1) {
        ++faults;
    }
    if (!aligned(pair, 2) || !aligned(words, 64) || !aligned(&s, 16)) {
        ++faults;
    }
    return faults;
}

/* Returns 0 when every object is aligned and holds what was put there. */
int main(void) {
    static const uint8_t bytes[] = {0x00, 0x01, 0x80, 0xFF, 0x5A};
    if (count_bits(bytes, sizeof bytes) != 14) {
        return 1;
    }
    return descend(20, 7);
}
