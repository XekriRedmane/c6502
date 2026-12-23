// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
[[c6502::preserves_x, c6502::preserves_y]] int8_t f0(void);
[[c6502::preserves_x]] void f3(const int8_t p0, uint32_t p1, uint32_t p2);
uint16_t f4(uint16_t p0, uint8_t *const p1);
uint8_t f1(uint8_t *const p0, uint8_t p1, uint8_t *p2) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)arr[g8 & 7] & (uint16_t)(int8_t)7) & (uint16_t)(int8_t)((uint16_t)(int8_t)g32 * (uint16_t)(int8_t)127));
    int16_t l1 = (int16_t)((uint16_t)(int16_t)32767u & (uint16_t)(((uint32_t)arr[g8 & 7] < 0UL) ? (int16_t)p1 : (int16_t)l0));
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)32768u - (uint16_t)(uint16_t)g8) | (uint16_t)(uint16_t)p1);
    l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)2 | (uint16_t)(int8_t)p0[0]) ^ (uint16_t)(int8_t)((uint16_t)(int8_t)7 * (uint16_t)(int8_t)p2[1]));
    if ((uint32_t)p1 != (uint32_t)z8) { p2[1] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 - (uint16_t)(uint8_t)2) | (uint16_t)(uint8_t)g8); } else { g8 ^= (uint8_t)f0(); }
    return (uint8_t)((uint16_t)0 + (uint16_t)p0[1] + (uint16_t)p1 + (uint16_t)p2[1] + (uint16_t)l0 + (uint16_t)l1);
}
static uint32_t f2(uint8_t p0, uint8_t p1, int16_t p2) {
    uint8_t *l0 = &arr[1];
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)255 ^ (uint16_t)(uint8_t)7) - (uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 | (uint16_t)(uint8_t)127));
    uint8_t l2 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 + (uint16_t)(uint8_t)arr[g8 & 7]) - (uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] >> ((uint16_t)(uint8_t)p1 & 15u)));
    z8 = (uint8_t)g16;
    l2 = (uint8_t)((uint16_t)l2 + (uint16_t)f1(&arr[3], p1, l0));
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2 + (uint32_t)l0[1] + (uint32_t)l1 + (uint32_t)l2);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    f3((int8_t)((uint16_t)(int8_t)g8 ^ (uint16_t)(int8_t)((uint16_t)(int8_t)200 - (uint16_t)(int8_t)z8)), (uint32_t)((uint32_t)(uint32_t)((uint32_t)0x12345678UL | (uint32_t)(uint32_t)arr[g8 & 7]) * (uint32_t)(uint32_t)vv), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] / ((uint32_t)(uint32_t)arr[3] | 1u)) | (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[3] & (uint32_t)(uint32_t)arr[g8 & 7])));
    f3((int8_t)vv, (uint32_t)((uint32_t)(uint32_t)((uint32_t)0xFFFFFFFFUL | (uint32_t)0UL) + (uint32_t)(uint32_t)g32), (uint32_t)((uint32_t)1UL / ((uint32_t)(uint32_t)((uint32_t)(uint32_t)z8 * (uint32_t)65535UL) | 1u)));
    mix((uint16_t)f4((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)g16 ^ (uint16_t)(uint16_t)arr[3]) * (uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 - (uint16_t)(uint16_t)arr[3])), &arr[3]));
    mix((uint16_t)f4((uint16_t)z8, &arr[3]));
    mix(g8); mix(g16); mix((uint16_t)g32); mix((uint16_t)(g32 >> 16)); mix(z8);
    for (uint8_t k = 0; k < 8; k++) mix(arr[k]);
    return h & 0x7FFF;
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
[[c6502::preserves_x, c6502::preserves_y]] int8_t f0(void) {
    uint8_t *l0 = &arr[4];
    uint16_t l1 = (uint16_t)l0[3];
    uint8_t *l2 = l0;
    for (uint8_t i0 = 0; i0 < 2; i0++) { g32 = (uint32_t)((uint32_t)(((int8_t)l1 == (int8_t)l1) ? (uint32_t)i0 : (uint32_t)i0) | (uint32_t)(uint32_t)((uint32_t)(uint32_t)l1 & (uint32_t)(uint32_t)g16)); }
    z8 = (((uint16_t)32768u < (uint16_t)l1) ? (uint8_t)((uint16_t)(uint8_t)l0[1] & (uint16_t)(uint8_t)g8) : (uint8_t)((uint16_t)(uint8_t)l0[3] / ((uint16_t)(uint8_t)g32 | 1u)));
    for (uint8_t i1 = 0; i1 < 2; i1++) { g16 = (uint16_t)((uint16_t)(uint16_t)g8 | (uint16_t)(uint16_t)l0[2]); }
    g16 = (uint16_t)((uint16_t)(uint16_t)l1 + (uint16_t)(uint16_t)((uint16_t)(uint16_t)l1 ^ (uint16_t)(uint16_t)l1));
    g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g16 | (uint32_t)(uint32_t)g16) * (uint32_t)(uint32_t)((uint32_t)(uint32_t)l2[0] >> ((uint32_t)(uint32_t)l1 & 31u)));
    return (int8_t)((uint16_t)0 + (uint16_t)l0[1] + (uint16_t)l1 + (uint16_t)l2[1]);
}
[[c6502::preserves_x]] void f3(const int8_t p0, uint32_t p1, const uint32_t p2) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 + (uint32_t)1UL) * (uint32_t)(uint32_t)p0);
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)200 / ((uint16_t)(uint8_t)255 | 1u)) / ((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 * (uint16_t)(uint8_t)p0) | 1u));
    p1 = (uint32_t)((uint32_t)(uint32_t)p0 - (uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 + (uint32_t)(uint32_t)p1));
    l0 = (uint32_t)((uint32_t)l0 - (uint32_t)f0());
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)p2 ^ (uint16_t)l0 ^ (uint16_t)l1;
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
[[c6502::preserves_x, c6502::preserves_y]] int8_t f0(void);
uint8_t f1(uint8_t *p0, uint8_t p1, uint8_t *const p2);
uint16_t f4(uint16_t p0, uint8_t *const p1) {
    uint8_t l0 = (uint8_t)g16;
    uint8_t l1 = (((uint32_t)p0 >= (uint32_t)l0) ? (uint8_t)l0 : (uint8_t)((uint16_t)(uint8_t)p1[0] & (uint16_t)(uint8_t)arr[3]));
    g32 = (((int8_t)128 != (int8_t)127) ? (uint32_t)((uint32_t)(uint32_t)g32 / ((uint32_t)(uint32_t)l1 | 1u)) : (uint32_t)((uint32_t)(uint32_t)p1[2] << ((uint32_t)(uint32_t)l0 & 31u)));
    p0 = (uint16_t)((uint16_t)p0 + (uint16_t)f1(p1, l1, &arr[1]));
    l1 = (uint8_t)((uint16_t)l1 + (uint16_t)f0());
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1[1] + (uint16_t)l0 + (uint16_t)l1);
}
