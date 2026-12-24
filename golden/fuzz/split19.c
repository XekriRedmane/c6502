// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint8_t f1(void);
uint16_t f0(uint16_t p0, uint8_t *p1) {
    uint8_t l0 = (uint8_t)p1[0];
    l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 / ((uint16_t)(uint8_t)7 | 1u)) ^ (uint16_t)(uint8_t)p1[0]);
    l0 = (uint8_t)l0;
    z8 = (uint8_t)g8;
    g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)l0 * (uint32_t)1UL) | (uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 - (uint32_t)0UL));
    g8 = (uint8_t)((uint16_t)(((int8_t)p0 == (int8_t)g16) ? (uint8_t)127 : (uint8_t)128) ^ (uint16_t)(uint8_t)p1[1]);
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1[1] + (uint16_t)l0);
}
[[c6502::preserves_x]] static void f2(uint8_t *p0) {
    uint8_t l0 = (uint8_t)p0[2];
    uint32_t l1 = (((uint16_t)l0 < (uint16_t)l0) ? (((uint8_t)l0 < (uint8_t)127) ? (uint32_t)p0[2] : (uint32_t)p0[3]) : (((int16_t)g8 != (int16_t)vv) ? (uint32_t)g8 : (uint32_t)l0));
    l0 = (uint8_t)((uint16_t)l0 + (uint16_t)f1());
    l0 = (uint8_t)((uint16_t)l0 + (uint16_t)f1());
    g16 += (uint16_t)0 ^ (uint16_t)p0[0] ^ (uint16_t)l0 ^ (uint16_t)l1;
}
static uint32_t f3(uint32_t p0, int8_t p1, uint32_t p2) {
    uint8_t *l0 = &arr[3];
    int8_t l1 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)g32 | (uint16_t)(int8_t)p1) + (uint16_t)(((int16_t)vv == (int16_t)vv) ? (int8_t)0 : (int8_t)200));
    if ((uint32_t)((uint32_t)0x12345678UL >> ((uint32_t)(uint32_t)l1 & 31u)) != (((uint8_t)p2 != (uint8_t)z8) ? (uint32_t)z8 : (uint32_t)p0)) { f2(&arr[3]); } else { g8 ^= (uint8_t)f1(); }
    p1 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)p2 / ((uint16_t)(int8_t)200 | 1u)) / ((uint16_t)(int8_t)((uint16_t)(int8_t)g16 - (uint16_t)(int8_t)0) | 1u));
    for (uint8_t i0 = 0; i0 < 2; i0++) { l0[2] = (uint8_t)((uint16_t)(uint8_t)p2 - (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 ^ (uint16_t)(uint8_t)128)); }
    g16 ^= (uint16_t)f0((uint16_t)((uint16_t)((0xFFFFFFFFUL < 0UL) ? (uint16_t)p2 : (uint16_t)l1) << ((uint16_t)(uint16_t)((uint16_t)(uint16_t)l1 ^ (uint16_t)(uint16_t)g16) & 15u)), &arr[3]);
    l1 = (int8_t)7;
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2 + (uint32_t)l0[1] + (uint32_t)l1);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    f2(&arr[3]);
    f2(&arr[0]);
    { uint32_t t = f3(65536UL, (int8_t)((uint16_t)(((uint16_t)g16 != (uint16_t)vv) ? (int8_t)arr[g8 & 7] : (int8_t)z8) ^ (uint16_t)(int8_t)g8), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[3] | (uint32_t)(uint32_t)vv) - (uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 & (uint32_t)(uint32_t)z8))); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f3((uint32_t)vv, (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)7 + (uint16_t)(int8_t)2) / ((uint16_t)(int8_t)200 | 1u)), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] * (uint32_t)(uint32_t)g16) | (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] / ((uint32_t)(uint32_t)z8 | 1u)))); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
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
uint16_t f0(const uint16_t p0, uint8_t *p1);
uint8_t f1(void) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)arr[3] * (uint16_t)(int8_t)vv) >> ((uint16_t)(int8_t)((uint16_t)(int8_t)arr[g8 & 7] + (uint16_t)(int8_t)arr[g8 & 7]) & 15u));
    uint16_t l1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)l0 | (uint16_t)(uint16_t)1u) * (uint16_t)(uint16_t)((uint16_t)(uint16_t)1u + (uint16_t)(uint16_t)l0));
    uint16_t l2 = (uint16_t)l0;
    l1 = (uint16_t)((uint16_t)l1 - (uint16_t)f0((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)l2 >> ((uint16_t)(uint16_t)l2 & 15u)) + (uint16_t)(uint16_t)((uint16_t)(uint16_t)l1 / ((uint16_t)(uint16_t)255u | 1u))), &arr[3]));
    l1 = (uint16_t)((uint16_t)l1 + (uint16_t)f0((uint16_t)l2, &arr[1]));
    if ((((uint8_t)l1 >= (uint8_t)l1) ? (int16_t)l1 : (int16_t)l1) < (int16_t)((uint16_t)(int16_t)g16 + (uint16_t)(int16_t)z8)) { g8 ^= (uint8_t)f0((uint16_t)g8, &arr[1]); } else { z8 = (uint8_t)g32; }
    return (uint8_t)((uint16_t)0 + (uint16_t)l0 + (uint16_t)l1 + (uint16_t)l2);
}
