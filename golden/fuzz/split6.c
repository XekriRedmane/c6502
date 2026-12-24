// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
int16_t f1(const uint8_t p0, uint32_t p1, const uint8_t p2);
int8_t f2(uint8_t p0, uint8_t p1, int16_t p2, uint16_t p3);
uint8_t f5(uint16_t p0, uint8_t *p1);
[[c6502::preserves_x, c6502::preserves_y]] void f4(uint16_t p0, const uint8_t p1, const int16_t p2) {
    uint8_t *l0 = &arr[0];
    p0 = (uint16_t)32767u;
    p0 = (uint16_t)((uint16_t)p0 + (uint16_t)f1(p1, (uint32_t)((uint32_t)(uint32_t)((uint32_t)1UL / ((uint32_t)(uint32_t)p0 | 1u)) * (uint32_t)(uint32_t)((uint32_t)(uint32_t)l0[2] >> ((uint32_t)(uint32_t)p1 & 31u))), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 & (uint16_t)(uint8_t)g32) >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)7 | (uint16_t)(uint8_t)g8) & 15u))));
    p0 = (uint16_t)p2;
    p0 = (uint16_t)((uint16_t)p0 - (uint16_t)f2(p1, (uint8_t)vv, p2, (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 + (uint16_t)(uint16_t)32767u) / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 & (uint16_t)(uint16_t)p0) | 1u))));
    g32 ^= (uint32_t)f2(p1, p1, p2, p0);
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)p2 ^ (uint16_t)l0[0];
}
int16_t f6(void) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 >> ((uint16_t)(uint8_t)arr[g8 & 7] & 15u)) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] * (uint16_t)(uint8_t)1));
    l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 * (uint16_t)(uint8_t)g16) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)vv));
    for (uint8_t i0 = 0; i0 < 3; i0++) { f4((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)g16 << ((uint16_t)(uint16_t)32768u & 15u)) >> ((uint16_t)(uint16_t)((uint16_t)(uint16_t)l0 + (uint16_t)(uint16_t)g32) & 15u)), i0, (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)l0 - (uint16_t)(int16_t)g32) | (uint16_t)(int16_t)((uint16_t)(int16_t)g8 & (uint16_t)(int16_t)i0))); }
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f1((uint8_t)0, (uint32_t)((uint32_t)(uint32_t)l0 | (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] + (uint32_t)(uint32_t)l0)), (((uint8_t)7 == (uint8_t)l0) ? (uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)l0) : (uint8_t)((uint16_t)(uint8_t)l0 + (uint16_t)(uint8_t)arr[g8 & 7]))));
    g16 = (uint16_t)l0;
    g8 = (uint8_t)((uint16_t)(uint8_t)l0 / ((uint16_t)(uint8_t)200 | 1u));
    return (int16_t)((uint16_t)0 + (uint16_t)l0);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f5((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 - (uint16_t)(uint16_t)arr[g8 & 7]) >> ((uint16_t)(uint16_t)arr[g8 & 7] & 15u)), &arr[3]));
    mix((uint16_t)f5((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)vv + (uint16_t)(uint16_t)g8) - (uint16_t)(uint16_t)z8), &arr[4]));
    mix((uint16_t)f6());
    mix((uint16_t)f6());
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
[[c6502::preserves_x, c6502::preserves_y]] void f4(uint16_t p0, const uint8_t p1, const int16_t p2);
[[c6502::preserves_x, c6502::preserves_y]] static void f0(void) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)z8 / ((uint32_t)0UL | 1u)) & (uint32_t)(uint32_t)z8);
    uint8_t l1 = (uint8_t)g32;
    uint16_t l2 = (uint16_t)g32;
    l1 = (uint8_t)((uint16_t)(uint8_t)l1 | (uint16_t)(uint8_t)((uint16_t)(uint8_t)l2 - (uint16_t)(uint8_t)l2));
    vv = (uint8_t)z8;
    l0 = (((int16_t)l1 < (int16_t)g16) ? (uint32_t)l1 : (((int16_t)l1 < (int16_t)l2) ? (uint32_t)vv : (uint32_t)g32));
    if ((uint16_t)((uint16_t)(uint16_t)l2 + (uint16_t)(uint16_t)g8) < (uint16_t)((uint16_t)(uint16_t)1u * (uint16_t)(uint16_t)g32)) { l2 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)l0 & (uint16_t)(uint16_t)l1) + (uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] ^ (uint16_t)(uint16_t)1000u)); } else { g32 = 65536UL; }
    g16 += (uint16_t)0 ^ (uint16_t)l0 ^ (uint16_t)l1 ^ (uint16_t)l2;
}
int16_t f1(uint8_t p0, uint32_t p1, uint8_t p2) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)g16 * (uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 & (uint16_t)(uint8_t)7));
    uint8_t l1 = (uint8_t)z8;
    z8 = (uint8_t)((uint16_t)(uint8_t)p0 ^ (uint16_t)(uint8_t)g16);
    l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 ^ (uint16_t)(uint8_t)p1) - (uint16_t)((0x12345678UL >= (uint32_t)arr[3]) ? (uint8_t)l1 : (uint8_t)200));
    for (uint8_t i0 = 0; i0 < 3; i0++) { f0(); }
    return (int16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0 + (uint16_t)l1);
}
int8_t f2(uint8_t p0, uint8_t p1, const int16_t p2, const uint16_t p3) {
    int16_t l0 = (int16_t)p0;
    g8 = (uint8_t)g8;
    for (uint8_t i0 = 0; i0 < 2; i0++) { f0(); }
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)p3 + (uint16_t)l0);
}
uint16_t f3(int8_t p0, int8_t p1, uint8_t *p2, int8_t p3) {
    int8_t l0 = (int8_t)((uint16_t)(((uint8_t)200 == (uint8_t)p3) ? (int8_t)p0 : (int8_t)g8) ^ (uint16_t)(int8_t)7);
    uint16_t l1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)32767u * (uint16_t)(uint16_t)l0) ^ (uint16_t)(uint16_t)((uint16_t)(uint16_t)g16 + (uint16_t)(uint16_t)p2[3]));
    g8 ^= (uint8_t)f1((uint8_t)p2[0], (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)l0 | (uint32_t)65536UL) & (uint32_t)(uint32_t)((uint32_t)65535UL - (uint32_t)(uint32_t)p0)), (uint8_t)p0);
    if ((uint8_t)((uint16_t)(uint8_t)255 - (uint16_t)(uint8_t)z8) == (uint8_t)((uint16_t)(uint8_t)0 * (uint16_t)(uint8_t)p1)) { l0 = (int8_t)((uint16_t)l0 - (uint16_t)f2((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 + (uint16_t)(uint8_t)g16) >> ((uint16_t)(uint8_t)p1 & 15u)), ((0UL < 0UL) ? (uint8_t)((uint16_t)(uint8_t)p2[2] ^ (uint16_t)(uint8_t)arr[g8 & 7]) : (uint8_t)((uint16_t)(uint8_t)p1 - (uint16_t)(uint8_t)vv)), (int16_t)l1, (uint16_t)256u)); } else { l1 = (uint16_t)z8; }
    p1 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)g8 * (uint16_t)(int8_t)l1) ^ (uint16_t)(int8_t)255);
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2[1] + (uint16_t)p3 + (uint16_t)l0 + (uint16_t)l1);
}
uint8_t f5(uint16_t p0, uint8_t *p1) {
    uint8_t *l0 = p1;
    if ((uint16_t)((uint16_t)(uint16_t)g32 + (uint16_t)(uint16_t)arr[g8 & 7]) != (uint16_t)((uint16_t)(uint16_t)l0[2] * (uint16_t)(uint16_t)p0)) { vv = (uint8_t)(uint8_t)200; } else { g32 ^= (uint32_t)f2((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 << ((uint16_t)(uint8_t)p1[3] & 15u)) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)2 * (uint16_t)(uint8_t)p0)), (uint8_t)l0[3], (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)g16 - (uint16_t)(int16_t)g16) - (uint16_t)(int16_t)((uint16_t)(int16_t)l0[2] | (uint16_t)(int16_t)g16)), (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)l0[0] & (uint16_t)(uint16_t)p1[2]) ^ (uint16_t)(uint16_t)((uint16_t)(uint16_t)g32 ^ (uint16_t)(uint16_t)l0[1]))); }
    for (uint8_t i0 = 0; i0 < 2; i0++) { f4(p0, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)i0 & (uint16_t)(uint8_t)1) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0[2] & (uint16_t)(uint8_t)p0)), (int16_t)((uint16_t)(int16_t)256u ^ (uint16_t)(int16_t)((uint16_t)(int16_t)1000u | (uint16_t)(int16_t)p0))); }
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)g16 / ((uint16_t)(uint16_t)p0 | 1u)) - (uint16_t)(uint16_t)((uint16_t)(uint16_t)p1[3] + (uint16_t)(uint16_t)p0));
    g16 = (uint16_t)((uint16_t)(uint16_t)p1[2] >> ((uint16_t)(uint16_t)arr[3] & 15u));
    vv = (uint8_t)(uint8_t)vv;
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1[1] + (uint16_t)l0[1]);
}
