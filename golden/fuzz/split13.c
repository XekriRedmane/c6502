// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
int8_t f0(uint8_t p0, uint8_t p1, uint8_t p2, const uint32_t p3);
void f2(int16_t p0, int8_t p1);
uint16_t f3(uint8_t p0, uint16_t p1, const uint8_t p2);
int16_t f5(uint8_t p0, uint16_t p1);
void f1(uint16_t p0, uint8_t p1, uint8_t p2, uint32_t p3) {
    uint16_t l0 = (uint16_t)((uint16_t)(((uint32_t)p0 >= (uint32_t)p3) ? (uint16_t)p2 : (uint16_t)p2) + (uint16_t)(uint16_t)g16);
    int8_t l1 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)2 << ((uint16_t)(int8_t)1 & 15u)) * (uint16_t)(int8_t)((uint16_t)(int8_t)arr[3] / ((uint16_t)(int8_t)p3 | 1u)));
    if ((uint32_t)((uint32_t)(uint32_t)p1 / ((uint32_t)65535UL | 1u)) < (uint32_t)((uint32_t)65535UL - (uint32_t)(uint32_t)p0)) { p0 = (uint16_t)((uint16_t)(uint16_t)p2 + (uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] / ((uint16_t)(uint16_t)arr[g8 & 7] | 1u))); } else { l1 = (int8_t)((uint16_t)l1 + (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 ^ (uint16_t)(uint8_t)p2) ^ (uint16_t)(uint8_t)7), p1, (uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] & (uint16_t)(uint8_t)g8)), p3)); }
    l1 = (int8_t)((uint16_t)l1 ^ (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)arr[3] * (uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] - (uint16_t)(uint8_t)l0)), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 * (uint16_t)(uint8_t)g8) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)7 - (uint16_t)(uint8_t)z8)), p1, (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)vv - (uint32_t)(uint32_t)g16) / ((uint32_t)(uint32_t)((uint32_t)(uint32_t)vv ^ (uint32_t)(uint32_t)p3) | 1u))));
    l1 = (int8_t)((uint16_t)(((int8_t)200 >= (int8_t)0) ? (int8_t)128 : (int8_t)p1) | (uint16_t)(((uint16_t)p2 < (uint16_t)z8) ? (int8_t)l0 : (int8_t)p2));
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)p2 ^ (uint16_t)p3 ^ (uint16_t)l0 ^ (uint16_t)l1;
}
static int8_t f4(uint8_t *p0, uint8_t p1) {
    uint32_t l0 = (uint32_t)g8;
    p1 = (uint8_t)((uint16_t)(uint8_t)g16 * (uint16_t)(uint8_t)0);
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)255u << ((uint16_t)(uint16_t)arr[g8 & 7] & 15u)) * (uint16_t)(uint16_t)l0);
    p1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 + (uint16_t)(uint8_t)p1) ^ (uint16_t)(uint8_t)p0[1]);
    g8 ^= (uint8_t)f3((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g8 & (uint16_t)(uint8_t)2) & (uint16_t)(uint8_t)0), (uint16_t)p1, (uint8_t)1);
    if ((uint16_t)((uint16_t)(uint16_t)z8 << ((uint16_t)(uint16_t)l0 & 15u)) >= (uint16_t)((uint16_t)(uint16_t)32768u * (uint16_t)(uint16_t)256u)) { p1 = (uint8_t)p1; } else { if ((int16_t)((uint16_t)(int16_t)65535u * (uint16_t)(int16_t)z8) != (int16_t)p1) { l0 = (uint32_t)l0; } else { f2((int16_t)l0, (int8_t)((uint16_t)(int8_t)p1 + (uint16_t)(int8_t)p1)); } }
    return (int8_t)((uint16_t)0 + (uint16_t)p0[1] + (uint16_t)p1 + (uint16_t)l0);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f4(&arr[3], (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 >> ((uint16_t)(uint8_t)255 & 15u)) ^ (uint16_t)(((uint8_t)7 != (uint8_t)127) ? (uint8_t)g32 : (uint8_t)2))));
    mix((uint16_t)f4(&arr[4], (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 ^ (uint16_t)(uint8_t)g8) + (uint16_t)(((uint16_t)32767u >= (uint16_t)1u) ? (uint8_t)0 : (uint8_t)g16))));
    mix((uint16_t)f5((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)255 | (uint16_t)(uint8_t)arr[3]) & (uint16_t)(uint8_t)g8), (((int16_t)32768u >= (int16_t)0u) ? (uint16_t)g32 : (uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] * (uint16_t)(uint16_t)g32))));
    mix((uint16_t)f5((uint8_t)z8, (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)32767u | (uint16_t)(uint16_t)32768u) / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)vv ^ (uint16_t)(uint16_t)g8) | 1u))));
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
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
void f1(uint16_t p0, uint8_t p1, const uint8_t p2, uint32_t p3);
int8_t f0(uint8_t p0, uint8_t p1, const uint8_t p2, uint32_t p3) {
    int16_t l0 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)256u * (uint16_t)(int16_t)p0) - (uint16_t)(int16_t)((uint16_t)(int16_t)p2 - (uint16_t)(int16_t)p0));
    vv = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 ^ (uint16_t)(uint8_t)g16) | (uint16_t)(uint8_t)p2);
    if ((uint8_t)((uint16_t)(uint8_t)p2 | (uint16_t)(uint8_t)l0) >= (uint8_t)((uint16_t)(uint8_t)p0 / ((uint16_t)(uint8_t)g16 | 1u))) { p1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 / ((uint16_t)(uint8_t)p2 | 1u)) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 | (uint16_t)(uint8_t)p0)); } else { p1 = (uint8_t)l0; }
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)p3 + (uint16_t)l0);
}
void f2(int16_t p0, int8_t p1) {
    uint8_t *l0 = &arr[0];
    int16_t l1 = (int16_t)p1;
    g16 ^= (uint16_t)f0((uint8_t)p0, (uint8_t)g16, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)2 * (uint16_t)(uint8_t)p0) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)2 & (uint16_t)(uint8_t)127)), (uint32_t)l1);
    l0[0] = (uint8_t)((uint16_t)(uint8_t)p0 / ((uint16_t)(((int16_t)32768u < (int16_t)l1) ? (uint8_t)7 : (uint8_t)l1) | 1u));
    f1((uint16_t)z8, (uint8_t)l0[3], (uint8_t)0, (uint32_t)((uint32_t)(uint32_t)l1 & (uint32_t)(uint32_t)((uint32_t)(uint32_t)l0[1] << ((uint32_t)(uint32_t)vv & 31u))));
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)l0[0] ^ (uint16_t)l1;
}
uint16_t f3(uint8_t p0, uint16_t p1, uint8_t p2) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)p0 & (uint16_t)(int8_t)((uint16_t)(int8_t)p0 / ((uint16_t)(int8_t)p1 | 1u)));
    g32 ^= (uint32_t)f0(p0, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)0) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)0 * (uint16_t)(uint8_t)0)), p2, (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p1 & (uint32_t)(uint32_t)g8) << ((uint32_t)(uint32_t)((uint32_t)(uint32_t)vv + (uint32_t)(uint32_t)p0) & 31u)));
    vv = (uint8_t)1;
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)vv - (uint16_t)(uint8_t)z8) | (uint16_t)(uint8_t)l0);
    l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)l0 + (uint16_t)(int8_t)p1) & (uint16_t)(int8_t)p1);
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
int16_t f5(uint8_t p0, uint16_t p1) {
    int16_t l0 = (int16_t)((uint16_t)(int16_t)p1 / ((uint16_t)(int16_t)p1 | 1u));
    int16_t l1 = (int16_t)((uint16_t)(int16_t)z8 + (uint16_t)(int16_t)p0);
    f2((int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)p0 + (uint16_t)(int16_t)l0) | (uint16_t)(int16_t)((uint16_t)(int16_t)l1 ^ (uint16_t)(int16_t)l0)), (int8_t)g32);
    for (uint8_t i0 = 0; i0 < 3; i0++) { f1(p1, p0, p0, (((int8_t)l1 >= (int8_t)p1) ? (uint32_t)i0 : (uint32_t)((uint32_t)(uint32_t)z8 + (uint32_t)(uint32_t)l1))); }
    p0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 / ((uint16_t)(uint8_t)200 | 1u)) - (uint16_t)((65536UL == (uint32_t)arr[g8 & 7]) ? (uint8_t)l1 : (uint8_t)1));
    return (int16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1);
}
