// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
int8_t f5(uint8_t *const p0, const int8_t p1);
int8_t f3(int8_t p0, int16_t p1) {
    uint32_t l0 = (uint32_t)vv;
    uint16_t l1 = (uint16_t)((uint16_t)(uint16_t)p1 & (uint16_t)((1UL != (uint32_t)l0) ? (uint16_t)l0 : (uint16_t)p1));
    uint8_t *l2 = &arr[2];
    l1 = (uint16_t)l1;
    l1 = (uint16_t)256u;
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1 + (uint16_t)l2[1]);
}
static uint16_t f4(int8_t p0, int16_t p1, int16_t p2) {
    uint8_t *l0 = &arr[1];
    uint16_t l1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p2 & (uint16_t)(uint16_t)32768u) | (uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] & (uint16_t)(uint16_t)arr[g8 & 7]));
    g32 = (uint32_t)p2;
    g32 = (uint32_t)((uint32_t)65536UL << ((uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 ^ (uint32_t)(uint32_t)l1) & 31u));
    p1 = (int16_t)((uint16_t)p1 + (uint16_t)f3(p0, p1));
    l1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)g32 >> ((uint16_t)(uint16_t)p1 & 15u)) >> ((uint16_t)(uint16_t)((uint16_t)(uint16_t)l1 | (uint16_t)(uint16_t)l0[1]) & 15u));
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0[1] + (uint16_t)l1);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f4((int8_t)arr[g8 & 7], (int16_t)arr[g8 & 7], (int16_t)255u));
    mix((uint16_t)f4((int8_t)arr[g8 & 7], (int16_t)((uint16_t)(int16_t)g8 >> ((uint16_t)(int16_t)((uint16_t)(int16_t)arr[g8 & 7] >> ((uint16_t)(int16_t)32768u & 15u)) & 15u)), (int16_t)((uint16_t)(int16_t)g8 ^ (uint16_t)(int16_t)arr[3])));
    mix((uint16_t)f5(&arr[2], (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)z8 | (uint16_t)(int8_t)z8) * (uint16_t)(int8_t)((uint16_t)(int8_t)arr[3] << ((uint16_t)(int8_t)g8 & 15u)))));
    mix((uint16_t)f5(&arr[1], (int8_t)((uint16_t)(int8_t)255 - (uint16_t)(int8_t)arr[3])));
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
uint32_t f0(uint32_t p0, uint32_t p1, const int8_t p2);
uint8_t f1(const uint8_t p0 [[c6502::in_a]], uint16_t p1) {
    int16_t l0 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)p1 ^ (uint16_t)(int16_t)p1) ^ (uint16_t)(int16_t)p0);
    for (uint8_t i0 = 0; i0 < 3; i0++) { g8 = (uint8_t)z8; }
    l0 = (int16_t)((uint16_t)l0 ^ (uint16_t)f0((uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p1 << ((uint32_t)0xFFFFFFFFUL & 31u)) ^ (uint32_t)0x12345678UL), (uint32_t)l0, (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)0 * (uint16_t)(int8_t)l0) + (uint16_t)(int8_t)((uint16_t)(int8_t)z8 ^ (uint16_t)(int8_t)127))));
    for (uint8_t i1 = 0; i1 < 2; i1++) { g16 ^= (uint16_t)f0((uint32_t)((uint32_t)(uint32_t)i1 / ((uint32_t)(uint32_t)((uint32_t)0x12345678UL / ((uint32_t)0x12345678UL | 1u)) | 1u)), (uint32_t)p0, (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)l0 & (uint16_t)(int8_t)255) / ((uint16_t)(((uint32_t)arr[3] < (uint32_t)l0) ? (int8_t)p1 : (int8_t)l0) | 1u))); }
    p1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p0 >> ((uint16_t)(uint16_t)p1 & 15u)) * (uint16_t)(((int16_t)arr[3] == (int16_t)p1) ? (uint16_t)g8 : (uint16_t)l0));
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0);
}
int8_t f5(uint8_t *p0, int8_t p1) {
    uint8_t *l0 = p0;
    uint32_t l1 = (uint32_t)vv;
    int8_t l2 = (int8_t)((uint16_t)(int8_t)z8 | (uint16_t)(int8_t)((uint16_t)(int8_t)127 << ((uint16_t)(int8_t)l1 & 15u)));
    if ((uint8_t)((uint16_t)(uint8_t)p0[0] + (uint16_t)(uint8_t)p1) != (uint8_t)((uint16_t)(uint8_t)2 - (uint16_t)(uint8_t)128)) { l1 = (uint32_t)((uint32_t)(uint32_t)arr[3] ^ (uint32_t)(uint32_t)l0[0]); } else { z8 = (uint8_t)128; }
    g8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0[0] - (uint16_t)(uint8_t)128) ^ (uint16_t)(((uint8_t)p1 < (uint8_t)128) ? (uint8_t)l2 : (uint8_t)g16));
    l0[1] = (uint8_t)((uint16_t)(uint8_t)l0[3] >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] >> ((uint16_t)(uint8_t)p1 & 15u)) & 15u));
    z8 = (uint8_t)((uint16_t)(((int16_t)g16 == (int16_t)g32) ? (uint8_t)vv : (uint8_t)arr[3]) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0[3] | (uint16_t)(uint8_t)2));
    for (uint8_t i0 = 0; i0 < 2; i0++) { l1 = (uint32_t)((uint32_t)l1 - (uint32_t)f1((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 | (uint16_t)(uint8_t)p0[3]) & (uint16_t)(((uint32_t)g32 == (uint32_t)l0[0]) ? (uint8_t)l1 : (uint8_t)127)), (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)32768u + (uint16_t)(uint16_t)arr[3]) & (uint16_t)(uint16_t)((uint16_t)(uint16_t)l2 + (uint16_t)(uint16_t)p1)))); }
    return (int8_t)((uint16_t)0 + (uint16_t)p0[1] + (uint16_t)p1 + (uint16_t)l0[1] + (uint16_t)l1 + (uint16_t)l2);
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
uint8_t f1(const uint8_t p0 [[c6502::in_a]], uint16_t p1);
uint32_t f0(uint32_t p0, uint32_t p1, int8_t p2) {
    uint8_t *l0 = &arr[1];
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)p2 * (uint16_t)(uint8_t)p2);
    if ((int8_t)l0[1] == ((65535UL < 0x12345678UL) ? (int8_t)128 : (int8_t)7)) { vv = (uint8_t)l1; } else { if ((uint8_t)((uint16_t)(uint8_t)p0 << ((uint16_t)(uint8_t)z8 & 15u)) != (uint8_t)((uint16_t)(uint8_t)p1 ^ (uint16_t)(uint8_t)g8)) { vv = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)vv + (uint16_t)(uint8_t)arr[3]) - (uint16_t)(uint8_t)200); } else { z8 = (uint8_t)((uint16_t)(uint8_t)arr[3] ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)200 >> ((uint16_t)(uint8_t)l0[1] & 15u))); } }
    l1 = (uint8_t)((uint16_t)(uint8_t)g8 ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)7 / ((uint16_t)(uint8_t)p0 | 1u)));
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2 + (uint32_t)l0[1] + (uint32_t)l1);
}
static uint32_t f2(uint8_t *p0) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] ^ (uint16_t)(uint16_t)p0[3]) - (uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 + (uint16_t)(uint16_t)32767u));
    uint8_t l1 = (uint8_t)p0[0];
    uint8_t l2 = (uint8_t)vv;
    if ((uint32_t)((uint32_t)(uint32_t)l1 + (uint32_t)(uint32_t)l1) >= (((uint32_t)l0 == (uint32_t)l1) ? 65535UL : (uint32_t)l2)) { l1 = (uint8_t)l2; } else { g32 ^= (uint32_t)f1(l2, l0); }
    l2 = (uint8_t)p0[0];
    return (uint32_t)((uint32_t)0 + (uint32_t)p0[1] + (uint32_t)l0 + (uint32_t)l1 + (uint32_t)l2);
}
