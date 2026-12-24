// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint16_t f3(uint32_t p0, uint32_t p1, uint8_t p2);
int8_t f4(const uint16_t p0, const int8_t p1);
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f3((uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] | (uint32_t)(uint32_t)g16) + (uint32_t)(uint32_t)((uint32_t)1UL & (uint32_t)(uint32_t)arr[3])), (uint32_t)((uint32_t)(((int8_t)g8 == (int8_t)arr[g8 & 7]) ? (uint32_t)arr[g8 & 7] : 0UL) | (uint32_t)(uint32_t)g8), (uint8_t)((uint16_t)(uint8_t)g32 * (uint16_t)(((int8_t)arr[g8 & 7] < (int8_t)z8) ? (uint8_t)g16 : (uint8_t)255))));
    mix((uint16_t)f3((uint32_t)((uint32_t)1UL ^ (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] + (uint32_t)(uint32_t)z8)), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g16 ^ (uint32_t)65535UL) - (uint32_t)(uint32_t)g16), (uint8_t)z8));
    mix((uint16_t)f4((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 & (uint16_t)(uint16_t)g8) - (uint16_t)(uint16_t)((uint16_t)(uint16_t)g8 + (uint16_t)(uint16_t)z8)), (int8_t)g16));
    mix((uint16_t)f4((uint16_t)g32, (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)arr[g8 & 7] & (uint16_t)(int8_t)127) << ((uint16_t)(int8_t)arr[g8 & 7] & 15u))));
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
uint32_t f0(uint8_t p0, const uint32_t p1) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)1 + (uint16_t)(int8_t)((uint16_t)(int8_t)127 * (uint16_t)(int8_t)p1));
    l0 = (int8_t)((uint16_t)(int8_t)p1 >> ((uint16_t)(int8_t)((uint16_t)(int8_t)g8 >> ((uint16_t)(int8_t)vv & 15u)) & 15u));
    if ((uint8_t)l0 != (uint8_t)p1) { g32 = (uint32_t)p1; } else { g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] | (uint16_t)(uint16_t)g8) << ((uint16_t)(((int16_t)g8 != (int16_t)32767u) ? (uint16_t)l0 : (uint16_t)p1) & 15u)); }
    if ((uint16_t)((uint16_t)(uint16_t)p1 + (uint16_t)(uint16_t)p1) < (uint16_t)((uint16_t)(uint16_t)p1 | (uint16_t)(uint16_t)l0)) { g32 = 0x12345678UL; } else { z8 = (uint8_t)2; }
    g16 = (uint16_t)((uint16_t)(uint16_t)l0 - (uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 & (uint16_t)(uint16_t)g16));
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)l0);
}
static uint32_t f1(uint32_t p0, int16_t p1, uint8_t p2, uint8_t *p3) {
    int16_t l0 = (int16_t)g32;
    p0 = (uint32_t)((uint32_t)0x12345678UL | (uint32_t)(uint32_t)p0);
    p2 = (uint8_t)((uint16_t)p2 + (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 / ((uint16_t)(uint8_t)p3[1] | 1u)) | (uint16_t)(uint8_t)l0), ((0x12345678UL == (uint32_t)p0) ? (uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] >> ((uint32_t)(uint32_t)g32 & 31u)) : (uint32_t)((uint32_t)65535UL >> ((uint32_t)(uint32_t)p0 & 31u)))));
    for (uint8_t i0 = 0; i0 < 3; i0++) { l0 = (int16_t)((uint16_t)l0 ^ (uint16_t)f0(i0, (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 / ((uint32_t)1UL | 1u)) + (uint32_t)(uint32_t)p1))); }
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2 + (uint32_t)p3[1] + (uint32_t)l0);
}
static int16_t f2(void) {
    uint8_t l0 = (uint8_t)z8;
    g8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 * (uint16_t)(uint8_t)1) << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 ^ (uint16_t)(uint8_t)vv) & 15u));
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f1((uint32_t)((uint32_t)(uint32_t)l0 + (uint32_t)(uint32_t)((uint32_t)(uint32_t)l0 / ((uint32_t)65536UL | 1u))), (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)l0 + (uint16_t)(int16_t)z8) | (uint16_t)(int16_t)arr[3]), l0, &arr[1]));
    return (int16_t)((uint16_t)0 + (uint16_t)l0);
}
uint16_t f3(uint32_t p0, uint32_t p1, uint8_t p2) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)p0 / ((uint16_t)(((uint32_t)z8 < 0UL) ? (int8_t)200 : (int8_t)vv) | 1u));
    int8_t l1 = (int8_t)2;
    p0 = (uint32_t)((uint32_t)p0 ^ (uint32_t)f0(p2, (((uint16_t)l0 == (uint16_t)g32) ? (uint32_t)((uint32_t)(uint32_t)l1 | (uint32_t)(uint32_t)g8) : (uint32_t)((uint32_t)(uint32_t)p2 * (uint32_t)(uint32_t)p0))));
    if ((int16_t)((uint16_t)(int16_t)vv - (uint16_t)(int16_t)l0) == (int16_t)l0) { l1 = (((int8_t)l0 >= (int8_t)l1) ? (int8_t)((uint16_t)(int8_t)p1 | (uint16_t)(int8_t)g16) : (((uint16_t)l0 != (uint16_t)g16) ? (int8_t)z8 : (int8_t)g32)); } else { l1 = (int8_t)1; }
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0 + (uint16_t)l1);
}
int8_t f4(uint16_t p0, int8_t p1) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)p0 + (uint16_t)(((int8_t)p1 == (int8_t)1) ? (uint8_t)p0 : (uint8_t)p0));
    uint16_t l1 = (uint16_t)l0;
    l1 = (uint16_t)((uint16_t)l1 ^ (uint16_t)f2());
    g32 ^= (uint32_t)f3((uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)l1 + (uint32_t)65535UL) ^ (uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 + (uint32_t)(uint32_t)l0)), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)l0 - (uint32_t)(uint32_t)p1) & (uint32_t)0xFFFFFFFFUL), l0);
    l1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 | (uint16_t)(uint16_t)p1) & (uint16_t)(uint16_t)((uint16_t)(uint16_t)l0 + (uint16_t)(uint16_t)p1));
    if ((uint16_t)((uint16_t)(uint16_t)p0 << ((uint16_t)(uint16_t)1u & 15u)) != (uint16_t)((uint16_t)(uint16_t)arr[3] & (uint16_t)(uint16_t)vv)) { l1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)l1 * (uint16_t)(uint16_t)g16) / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)l0 & (uint16_t)(uint16_t)32768u) | 1u)); } else { l1 = (uint16_t)((uint16_t)l1 - (uint16_t)f2()); }
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1);
}
