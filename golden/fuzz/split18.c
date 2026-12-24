// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
[[c6502::preserves_y]] uint8_t f2(uint8_t p0, const uint32_t p1, const uint16_t p2);
static uint16_t f3(uint8_t p0, uint8_t p1, uint8_t *p2) {
    uint32_t l0 = (uint32_t)p0;
    uint32_t l1 = (uint32_t)((uint32_t)(uint32_t)l0 & (uint32_t)(uint32_t)p0);
    p2[0] = (uint8_t)((uint16_t)(uint8_t)g8 ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 * (uint16_t)(uint8_t)arr[3]));
    vv = (uint8_t)200;
    l1 = (uint32_t)((uint32_t)0x12345678UL | (uint32_t)(uint32_t)l1);
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2[1] + (uint16_t)l0 + (uint16_t)l1);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f2((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)vv / ((uint16_t)(uint8_t)arr[3] | 1u)) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 - (uint16_t)(uint8_t)200)), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 - (uint32_t)(uint32_t)g32) - (uint32_t)(((int8_t)arr[g8 & 7] != (int8_t)2) ? (uint32_t)z8 : (uint32_t)g32)), (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 | (uint16_t)(uint16_t)g16) >> ((uint16_t)(uint16_t)((uint16_t)(uint16_t)g32 & (uint16_t)(uint16_t)z8) & 15u))));
    mix((uint16_t)f2((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 << ((uint16_t)(uint8_t)z8 & 15u)) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] ^ (uint16_t)(uint8_t)g16)), 0UL, (uint16_t)g32));
    mix((uint16_t)f3((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 | (uint16_t)(uint8_t)vv) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] + (uint16_t)(uint8_t)g8)), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 / ((uint16_t)(uint8_t)z8 | 1u)) << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] - (uint16_t)(uint8_t)127) & 15u)), &arr[1]));
    mix((uint16_t)f3((uint8_t)((uint16_t)(((int8_t)g16 != (int8_t)7) ? (uint8_t)g16 : (uint8_t)vv) / ((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] & (uint16_t)(uint8_t)g16) | 1u)), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] * (uint16_t)(uint8_t)z8) ^ (uint16_t)(uint8_t)1), &arr[0]));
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
[[c6502::preserves_y]] static uint8_t f0(uint32_t p0) {
    int16_t l0 = (int16_t)((uint16_t)(int16_t)p0 | (uint16_t)(int16_t)((uint16_t)(int16_t)p0 | (uint16_t)(int16_t)32768u));
    int8_t l1 = (int8_t)1;
    uint32_t l2 = (uint32_t)l0;
    for (uint8_t i0 = 0; i0 < 3; i0++) { g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)i0 - (uint32_t)65536UL) * (uint32_t)(uint32_t)((uint32_t)65536UL * (uint32_t)(uint32_t)arr[g8 & 7])); }
    g8 = (uint8_t)g32;
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)2 ^ (uint16_t)(uint8_t)2) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 * (uint16_t)(uint8_t)2));
    g16 = (uint16_t)l0;
    g32 = (uint32_t)l1;
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)l0 + (uint16_t)l1 + (uint16_t)l2);
}
uint8_t f1(uint8_t p0, const uint8_t p1) {
    uint8_t *l0 = &arr[2];
    int16_t l1 = (int16_t)arr[g8 & 7];
    l0[2] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0[0] / ((uint16_t)(uint8_t)p1 | 1u)) >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0[2] | (uint16_t)(uint8_t)z8) & 15u));
    g8 ^= (uint8_t)f0((uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 << ((uint32_t)0xFFFFFFFFUL & 31u)) >> ((uint32_t)(uint32_t)((uint32_t)(uint32_t)l1 * (uint32_t)(uint32_t)p0) & 31u)));
    for (uint8_t i0 = 0; i0 < 2; i0++) { l1 = (int16_t)((uint16_t)l1 ^ (uint16_t)f0((uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p1 - (uint32_t)(uint32_t)l0[0]) + (uint32_t)(uint32_t)g32))); }
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] & (uint16_t)(uint8_t)vv) | (uint16_t)(uint8_t)127);
    vv = (uint8_t)((uint16_t)(uint8_t)l0[1] + (uint16_t)(uint8_t)p1);
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0[1] + (uint16_t)l1);
}
[[c6502::preserves_y]] uint8_t f2(uint8_t p0, uint32_t p1, uint16_t p2) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 * (uint16_t)(uint8_t)p1) - (uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 ^ (uint16_t)(uint8_t)127));
    uint8_t *l1 = &arr[0];
    g8 = (uint8_t)((uint16_t)(((int8_t)p0 != (int8_t)p1) ? (uint8_t)p0 : (uint8_t)2) | (uint16_t)(((uint16_t)255u < (uint16_t)g32) ? (uint8_t)p1 : (uint8_t)l1[2]));
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f1(l0, l0));
    l0 = (uint8_t)p1;
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0 + (uint16_t)l1[1]);
}
