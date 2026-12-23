// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint16_t f2(uint16_t p0, uint16_t p1, uint32_t p2);
[[c6502::preserves_y]] void f3(const uint8_t p0, uint16_t p1);
uint32_t f5(int16_t p0, int16_t p1);
uint16_t f4(uint8_t p0 [[c6502::in_a]], uint8_t p1, uint8_t p2, uint32_t p3) {
    uint8_t l0 = (((uint8_t)p2 >= (uint8_t)p1) ? (uint8_t)((uint16_t)(uint8_t)p1 | (uint16_t)(uint8_t)p1) : (uint8_t)127);
    g16 ^= (uint16_t)f2((uint16_t)p2, (uint16_t)p0, p3);
    if ((int8_t)((uint16_t)(int8_t)p0 / ((uint16_t)(int8_t)p3 | 1u)) < (int8_t)((uint16_t)(int8_t)g8 + (uint16_t)(int8_t)vv)) { if ((int16_t)((uint16_t)(int16_t)256u * (uint16_t)(int16_t)65535u) == (int16_t)((uint16_t)(int16_t)p2 | (uint16_t)(int16_t)p2)) { p2 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g8 >> ((uint16_t)(uint8_t)g16 & 15u)) & (uint16_t)(((uint32_t)z8 >= (uint32_t)p2) ? (uint8_t)p1 : (uint8_t)p2)); } else { p3 = (uint32_t)((uint32_t)(((uint32_t)g8 == (uint32_t)p3) ? (uint32_t)p3 : 65536UL) * (uint32_t)(uint32_t)g16); } } else { g32 = ((65536UL != 1UL) ? (uint32_t)((uint32_t)(uint32_t)vv / ((uint32_t)(uint32_t)p0 | 1u)) : (uint32_t)p2); }
    for (uint8_t i0 = 0; i0 < 3; i0++) { f3(p0, (uint16_t)arr[g8 & 7]); }
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)p3 + (uint16_t)l0);
}
uint32_t f6(void) {
    uint16_t l0 = (uint16_t)arr[g8 & 7];
    uint8_t *l1 = &arr[4];
    int8_t l2 = (int8_t)g16;
    for (uint8_t i0 = 0; i0 < 2; i0++) { g32 = (((int16_t)255u != (int16_t)i0) ? (uint32_t)((uint32_t)65535UL + (uint32_t)(uint32_t)arr[3]) : (uint32_t)g32); }
    z8 = (uint8_t)z8;
    g8 ^= (uint8_t)f2((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)l1[2] * (uint16_t)(uint16_t)l1[3]) + (uint16_t)(uint16_t)((uint16_t)(uint16_t)0u & (uint16_t)(uint16_t)l1[1])), (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)0u ^ (uint16_t)(uint16_t)l2) * (uint16_t)(uint16_t)((uint16_t)(uint16_t)1u << ((uint16_t)(uint16_t)l1[3] & 15u))), 1UL);
    return (uint32_t)((uint32_t)0 + (uint32_t)l0 + (uint32_t)l1[1] + (uint32_t)l2);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    { uint32_t t = f5((int16_t)g32, (((int8_t)g16 == (int8_t)z8) ? (int16_t)g32 : (int16_t)g8)); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f5((int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)g16 & (uint16_t)(int16_t)arr[3]) | (uint16_t)(int16_t)z8), (int16_t)g32); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f6(); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f6(); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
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
uint32_t f1(uint8_t *p0, uint8_t *p1);
uint16_t f4(uint8_t p0 [[c6502::in_a]], const uint8_t p1, uint8_t p2, uint32_t p3);
uint8_t f0(uint8_t p0, const int16_t p1) {
    uint8_t *l0 = &arr[0];
    l0[3] = (uint8_t)g32;
    vv = (uint8_t)g8;
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0[1]);
}
uint16_t f2(uint16_t p0, uint16_t p1, const uint32_t p2) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)p2 & (uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 | (uint16_t)(uint8_t)p2));
    g16 ^= (uint16_t)f1(&arr[3], &arr[2]);
    g8 ^= (uint8_t)f0(l0, (int16_t)((uint16_t)(int16_t)p0 ^ (uint16_t)(int16_t)((uint16_t)(int16_t)g16 / ((uint16_t)(int16_t)p0 | 1u))));
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
uint32_t f5(int16_t p0, int16_t p1) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)p1 - (uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] * (uint16_t)(uint16_t)32767u));
    uint16_t l1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)32767u + (uint16_t)(uint16_t)p0) | (uint16_t)(uint16_t)((uint16_t)(uint16_t)1000u ^ (uint16_t)(uint16_t)p1));
    g32 ^= (uint32_t)f4((uint8_t)((uint16_t)(uint8_t)p1 * (uint16_t)(uint8_t)((uint16_t)(uint8_t)127 & (uint16_t)(uint8_t)l0)), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 & (uint16_t)(uint8_t)g8) & (uint16_t)(uint8_t)g32), (uint8_t)l1, (uint32_t)l1);
    g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] ^ (uint32_t)0xFFFFFFFFUL) ^ (uint32_t)(uint32_t)p1);
    p0 = (int16_t)((uint16_t)p0 + (uint16_t)f0((((uint16_t)p1 >= (uint16_t)l1) ? (uint8_t)l1 : (uint8_t)((uint16_t)(uint8_t)2 & (uint16_t)(uint8_t)g32)), p0));
    g8 ^= (uint8_t)f4((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 ^ (uint16_t)(uint8_t)1) - (uint16_t)(uint8_t)((uint16_t)(uint8_t)1 & (uint16_t)(uint8_t)p1)), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] | (uint16_t)(uint8_t)p1) << ((uint16_t)(uint8_t)p1 & 15u)), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 & (uint16_t)(uint8_t)0) << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 << ((uint16_t)(uint8_t)7 & 15u)) & 15u)), 0x12345678UL);
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)l0 + (uint32_t)l1);
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
uint8_t f0(uint8_t p0, int16_t p1);
uint32_t f1(uint8_t *p0, uint8_t *p1) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)p1[3] ^ (uint16_t)(uint16_t)p0[3]);
    l0 = (uint16_t)((uint16_t)l0 ^ (uint16_t)f0((uint8_t)g32, (int16_t)p1[1]));
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1[1] ^ (uint16_t)(uint16_t)65535u) - (uint16_t)(uint16_t)((uint16_t)(uint16_t)1000u & (uint16_t)(uint16_t)l0));
    if ((uint32_t)((uint32_t)(uint32_t)arr[3] & (uint32_t)(uint32_t)g8) == (uint32_t)p0[2]) { if ((uint8_t)((uint16_t)(uint8_t)p1[1] ^ (uint16_t)(uint8_t)g16) != (uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)g16)) { p0[1] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] / ((uint16_t)(uint8_t)127 | 1u)) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)7 - (uint16_t)(uint8_t)p0[3])); } else { l0 = (uint16_t)((uint16_t)l0 + (uint16_t)f0((((uint8_t)p0[1] >= (uint8_t)7) ? (uint8_t)((uint16_t)(uint8_t)1 * (uint16_t)(uint8_t)l0) : (uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] - (uint16_t)(uint8_t)p1[0])), (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)32768u * (uint16_t)(int16_t)vv) & (uint16_t)(int16_t)g32))); } } else { l0 = (uint16_t)((uint16_t)l0 - (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 / ((uint16_t)(uint8_t)l0 | 1u)) + (uint16_t)(((int16_t)arr[3] < (int16_t)255u) ? (uint8_t)z8 : (uint8_t)p1[0])), (int16_t)256u)); }
    for (uint8_t i0 = 0; i0 < 3; i0++) { l0 = (uint16_t)0u; }
    l0 = (uint16_t)((uint16_t)(uint16_t)z8 | (uint16_t)(uint16_t)p1[3]);
    return (uint32_t)((uint32_t)0 + (uint32_t)p0[1] + (uint32_t)p1[1] + (uint32_t)l0);
}
[[c6502::preserves_y]] void f3(const uint8_t p0, uint16_t p1) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)255u + (uint16_t)(uint16_t)((uint16_t)(uint16_t)vv | (uint16_t)(uint16_t)p0));
    uint16_t l1 = (uint16_t)p1;
    l1 = (uint16_t)((uint16_t)l1 - (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)z8 << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 >> ((uint16_t)(uint8_t)l0 & 15u)) & 15u)), (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)32768u * (uint16_t)(int16_t)l0) + (uint16_t)(int16_t)((uint16_t)(int16_t)32768u >> ((uint16_t)(int16_t)p0 & 15u)))));
    z8 = (uint8_t)((uint16_t)(uint8_t)p1 >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 & (uint16_t)(uint8_t)p0) & 15u));
    l0 = (uint16_t)l0;
    l0 = (uint16_t)z8;
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)l0 ^ (uint16_t)l1;
}
