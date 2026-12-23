// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
int8_t f0(uint8_t p0, int16_t p1);
uint32_t f2(void);
static uint32_t f3(const uint16_t p0, int8_t p1, int8_t p2) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p2 | (uint16_t)(uint16_t)p1) >> ((uint16_t)(uint16_t)arr[g8 & 7] & 15u));
    uint8_t l1 = (uint8_t)255;
    uint32_t l2 = (((int8_t)arr[3] != (int8_t)p2) ? (uint32_t)((uint32_t)(uint32_t)p1 | (uint32_t)(uint32_t)p0) : (uint32_t)((uint32_t)(uint32_t)vv & (uint32_t)65536UL));
    g8 ^= (uint8_t)f2();
    z8 = (uint8_t)((uint16_t)(uint8_t)0 - (uint16_t)(uint8_t)arr[g8 & 7]);
    if ((uint16_t)p0 >= (uint16_t)p1) { p1 = (int8_t)p0; } else { l2 = (uint32_t)p2; }
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2 + (uint32_t)l0 + (uint32_t)l1 + (uint32_t)l2);
}
void f4(const uint16_t p0, uint8_t p1, uint32_t p2, uint32_t p3) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g8 / ((uint32_t)(uint32_t)p0 | 1u)) + (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] * (uint32_t)(uint32_t)p2));
    uint8_t *l1 = &arr[1];
    int16_t l2 = (int16_t)p2;
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)255 / ((uint16_t)(uint8_t)2 | 1u)) & (uint16_t)(uint8_t)g32);
    p1 = (uint8_t)((uint16_t)p1 ^ (uint16_t)f3(p0, (int8_t)((uint16_t)(((uint32_t)p0 == (uint32_t)arr[g8 & 7]) ? (int8_t)g8 : (int8_t)l0) >> ((uint16_t)(((int16_t)32768u == (int16_t)p0) ? (int8_t)z8 : (int8_t)g32) & 15u)), (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)g32 - (uint16_t)(int8_t)z8) * (uint16_t)(int8_t)vv)));
    l0 = (uint32_t)((uint32_t)(uint32_t)p2 ^ (uint32_t)(uint32_t)((uint32_t)1UL + (uint32_t)(uint32_t)l1[3]));
    if ((((uint8_t)127 < (uint8_t)z8) ? (uint32_t)l2 : (uint32_t)l1[3]) != (uint32_t)l1[1]) { l2 = (int16_t)((uint16_t)l2 + (uint16_t)f2()); } else { l0 = (uint32_t)((uint32_t)(((uint8_t)g32 < (uint8_t)p1) ? 65536UL : (uint32_t)l2) ^ (uint32_t)(uint32_t)((uint32_t)0xFFFFFFFFUL >> ((uint32_t)65535UL & 31u))); }
    if ((int8_t)((uint16_t)(int8_t)p2 ^ (uint16_t)(int8_t)2) >= (int8_t)((uint16_t)(int8_t)p3 * (uint16_t)(int8_t)z8)) { g8 ^= (uint8_t)f0((uint8_t)7, l2); } else { if ((uint8_t)((uint16_t)(uint8_t)p1 / ((uint16_t)(uint8_t)g16 | 1u)) == (uint8_t)2) { l2 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)p3 ^ (uint16_t)(int16_t)g16) / ((uint16_t)(int16_t)((uint16_t)(int16_t)p2 - (uint16_t)(int16_t)l0) | 1u)); } else { g32 = (uint32_t)((uint32_t)(uint32_t)arr[3] * (uint32_t)(((uint8_t)255 < (uint8_t)arr[g8 & 7]) ? (uint32_t)p3 : (uint32_t)l0)); } }
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)p2 ^ (uint16_t)p3 ^ (uint16_t)l0 ^ (uint16_t)l1[0] ^ (uint16_t)l2;
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    { uint32_t t = f3((((uint8_t)z8 < (uint8_t)g8) ? (uint16_t)z8 : (uint16_t)((uint16_t)(uint16_t)g32 >> ((uint16_t)(uint16_t)g32 & 15u))), (int8_t)((uint16_t)(int8_t)g8 ^ (uint16_t)(int8_t)g8), (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)vv << ((uint16_t)(int8_t)255 & 15u)) / ((uint16_t)(int8_t)((uint16_t)(int8_t)g8 + (uint16_t)(int8_t)g32) | 1u))); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f3((uint16_t)((uint16_t)(uint16_t)arr[3] * (uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] * (uint16_t)(uint16_t)g16)), (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)arr[g8 & 7] << ((uint16_t)(int8_t)arr[3] & 15u)) | (uint16_t)(int8_t)((uint16_t)(int8_t)g8 - (uint16_t)(int8_t)arr[3])), (int8_t)z8); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    f4((uint16_t)g8, (((int8_t)z8 != (int8_t)127) ? (uint8_t)((uint16_t)(uint8_t)127 & (uint16_t)(uint8_t)z8) : (uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] - (uint16_t)(uint8_t)0)), (uint32_t)g16, (((int16_t)g16 == (int16_t)arr[g8 & 7]) ? 1UL : (uint32_t)g32));
    f4((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] | (uint16_t)(uint16_t)g8) + (uint16_t)(uint16_t)0u), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)0 - (uint16_t)(uint8_t)z8) & (uint16_t)(uint8_t)arr[g8 & 7]), (uint32_t)((uint32_t)(((uint32_t)arr[g8 & 7] != (uint32_t)vv) ? 0UL : 0UL) - (uint32_t)(uint32_t)vv), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g8 / ((uint32_t)(uint32_t)arr[g8 & 7] | 1u)) | (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[3] * (uint32_t)(uint32_t)g16)));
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
int8_t f0(uint8_t p0, int16_t p1) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 & (uint16_t)(uint8_t)g8) - (uint16_t)(((uint32_t)arr[g8 & 7] == (uint32_t)p0) ? (uint8_t)p1 : (uint8_t)p1));
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)128 + (uint16_t)(((int8_t)g32 == (int8_t)128) ? (uint8_t)7 : (uint8_t)l0));
    if ((uint16_t)((uint16_t)(uint16_t)l0 - (uint16_t)(uint16_t)0u) != (uint16_t)((uint16_t)(uint16_t)1u + (uint16_t)(uint16_t)p1)) { p1 = (int16_t)p1; } else { if ((int16_t)((uint16_t)(int16_t)l1 / ((uint16_t)(int16_t)p0 | 1u)) < (int16_t)g16) { g16 = (((uint8_t)p0 >= (uint8_t)1) ? (uint16_t)((uint16_t)(uint16_t)0u << ((uint16_t)(uint16_t)l1 & 15u)) : (uint16_t)p0); } else { g32 = 0x12345678UL; } }
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 >> ((uint16_t)(uint8_t)p0 & 15u)) & (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 / ((uint16_t)(uint8_t)200 | 1u)));
    g32 = (uint32_t)((uint32_t)(uint32_t)l0 * (uint32_t)(((uint8_t)l1 < (uint8_t)l1) ? (uint32_t)g16 : 65536UL));
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1);
}
[[c6502::preserves_y]] uint8_t f1(uint16_t p0, int16_t p1, uint8_t *p2, int16_t p3) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g8 ^ (uint32_t)1UL) << ((uint32_t)(uint32_t)((uint32_t)65536UL / ((uint32_t)(uint32_t)g8 | 1u)) & 31u));
    p2[3] = (uint8_t)arr[3];
    l0 = (uint32_t)((uint32_t)l0 + (uint32_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p2[3] & (uint16_t)(uint8_t)g32) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 ^ (uint16_t)(uint8_t)p2[3])), p1));
    for (uint8_t i0 = 0; i0 < 3; i0++) { g32 = (uint32_t)((uint32_t)(((uint32_t)p3 == 65535UL) ? 0UL : 1UL) ^ (uint32_t)(uint32_t)l0); }
    g8 ^= (uint8_t)f0((uint8_t)p2[1], p1);
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2[1] + (uint16_t)p3 + (uint16_t)l0);
}
uint32_t f2(void) {
    int16_t l0 = (int16_t)vv;
    l0 = (int16_t)((uint16_t)l0 ^ (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 * (uint16_t)(uint8_t)vv) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 + (uint16_t)(uint8_t)255)), (((uint8_t)l0 != (uint8_t)128) ? (int16_t)((uint16_t)(int16_t)l0 << ((uint16_t)(int16_t)g32 & 15u)) : (int16_t)g32)));
    l0 = (int16_t)((uint16_t)l0 ^ (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)g32 ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)127 & (uint16_t)(uint8_t)l0)), (int16_t)32768u));
    l0 = (int16_t)arr[3];
    g8 ^= (uint8_t)f0((uint8_t)((uint16_t)(uint8_t)l0 - (uint16_t)(uint8_t)l0), (int16_t)((uint16_t)(int16_t)256u + (uint16_t)(int16_t)256u));
    z8 = (uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 * (uint16_t)(uint8_t)g16));
    return (uint32_t)((uint32_t)0 + (uint32_t)l0);
}
