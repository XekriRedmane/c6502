// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint8_t f0(const uint8_t p0 [[c6502::in_a]]);
uint16_t f4(uint32_t p0, const int16_t p1, const uint8_t p2);
int8_t f1(const uint32_t p0, uint8_t *p1) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)p0 - (uint32_t)(uint32_t)((uint32_t)(uint32_t)p1[0] + (uint32_t)(uint32_t)g32));
    l0 = (uint32_t)((uint32_t)l0 - (uint32_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 ^ (uint16_t)(uint8_t)p1[1]) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)g16 / ((uint16_t)(uint8_t)vv | 1u)))));
    l0 = (uint32_t)((uint32_t)l0 - (uint32_t)f0((uint8_t)1));
    vv = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1[0] * (uint16_t)(uint8_t)p0) ^ (uint16_t)(((uint16_t)p0 == (uint16_t)1u) ? (uint8_t)1 : (uint8_t)z8));
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1[1] + (uint16_t)l0);
}
static uint16_t f3(uint8_t p0, int8_t p1, uint8_t p2, uint8_t *p3) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)1000u << ((uint16_t)(uint16_t)p2 & 15u)) / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] ^ (uint16_t)(uint16_t)p0) | 1u));
    vv = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 + (uint16_t)(uint8_t)l0) >> ((uint16_t)(uint8_t)arr[3] & 15u));
    l0 = (uint16_t)l0;
    if ((int16_t)((uint16_t)(int16_t)l0 | (uint16_t)(int16_t)p2) == (int16_t)((uint16_t)(int16_t)l0 + (uint16_t)(int16_t)p2)) { l0 = (uint16_t)((uint16_t)l0 ^ (uint16_t)f1((uint32_t)p3[3], p3)); } else { l0 = (uint16_t)p1; }
    l0 = (uint16_t)((uint16_t)(uint16_t)g8 & (uint16_t)(uint16_t)arr[g8 & 7]);
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)p3[1] + (uint16_t)l0);
}
int8_t f5(int8_t p0 [[c6502::in_a]], uint8_t *p1) {
    uint8_t *l0 = p1;
    int16_t l1 = (int16_t)p0;
    for (uint8_t i0 = 0; i0 < 3; i0++) { p0 = (int8_t)((uint16_t)(int8_t)2 / ((uint16_t)(int8_t)p1[0] | 1u)); }
    if ((int16_t)arr[g8 & 7] != (int16_t)p1[0]) { l0[2] = (((int8_t)p0 != (int8_t)1) ? (uint8_t)7 : (uint8_t)((uint16_t)(uint8_t)p1[0] ^ (uint16_t)(uint8_t)g32)); } else { p0 = (int8_t)((uint16_t)p0 + (uint16_t)f0((uint8_t)255)); }
    l0[1] = (uint8_t)vv;
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1[1] + (uint16_t)l0[1] + (uint16_t)l1);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f4((uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[3] + (uint32_t)(uint32_t)z8) & (uint32_t)(uint32_t)g32), (int16_t)vv, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] * (uint16_t)(uint8_t)g32) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)200 + (uint16_t)(uint8_t)g8))));
    mix((uint16_t)f4((uint32_t)((uint32_t)(uint32_t)z8 & (uint32_t)(uint32_t)vv), (int16_t)g32, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 - (uint16_t)(uint8_t)g32) * (uint16_t)(((uint16_t)z8 != (uint16_t)g32) ? (uint8_t)g32 : (uint8_t)g16))));
    mix((uint16_t)f5((((uint16_t)g8 >= (uint16_t)g32) ? (int8_t)((uint16_t)(int8_t)vv + (uint16_t)(int8_t)g8) : (int8_t)((uint16_t)(int8_t)g8 | (uint16_t)(int8_t)vv)), &arr[3]));
    mix((uint16_t)f5((int8_t)((uint16_t)(int8_t)127 * (uint16_t)(int8_t)((uint16_t)(int8_t)arr[g8 & 7] * (uint16_t)(int8_t)vv)), &arr[2]));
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
int8_t f1(uint32_t p0, uint8_t *p1);
uint8_t f0(uint8_t p0 [[c6502::in_a]]) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)p0 * (uint16_t)(int8_t)((uint16_t)(int8_t)0 & (uint16_t)(int8_t)g8));
    uint8_t *l1 = &arr[1];
    uint16_t l2 = (uint16_t)((uint16_t)(uint16_t)l1[0] / ((uint16_t)(uint16_t)32768u | 1u));
    g16 = (uint16_t)((uint16_t)(uint16_t)g8 & (uint16_t)(((uint8_t)p0 == (uint8_t)p0) ? (uint16_t)l1[1] : (uint16_t)l1[0]));
    z8 = (uint8_t)l1[2];
    vv = (uint8_t)127;
    for (uint8_t i0 = 0; i0 < 2; i0++) { g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)255u * (uint16_t)(uint16_t)i0) * (uint16_t)(uint16_t)((uint16_t)(uint16_t)p0 << ((uint16_t)(uint16_t)p0 & 15u))); }
    l0 = (int8_t)l2;
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)l0 + (uint16_t)l1[1] + (uint16_t)l2);
}
static int16_t f2(const uint16_t p0, uint8_t p1, uint32_t p2) {
    uint32_t l0 = (uint32_t)((uint32_t)0UL - (uint32_t)(uint32_t)p2);
    vv = (uint8_t)l0;
    p1 = (uint8_t)((uint16_t)p1 ^ (uint16_t)f1(0xFFFFFFFFUL, &arr[0]));
    return (int16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
int8_t f1(const uint32_t p0, uint8_t *const p1);
uint16_t f4(const uint32_t p0, const int16_t p1, uint8_t p2) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 + (uint16_t)(uint8_t)p2) - (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 & (uint16_t)(uint8_t)1));
    l0 = (uint8_t)((uint16_t)l0 - (uint16_t)f1(p0, &arr[4]));
    g32 = 65536UL;
    l0 = (uint8_t)((uint16_t)(((int16_t)p2 == (int16_t)255u) ? (uint8_t)1 : (uint8_t)p1) | (uint16_t)(uint8_t)vv);
    l0 = (uint8_t)p2;
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
