// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
void f3(uint8_t p0 [[c6502::in_x]], const uint8_t p1, uint8_t *p2, int8_t p3);
[[c6502::preserves_y]] uint8_t f5(void);
int8_t f6(uint8_t *p0, uint16_t p1, const uint32_t p2);
uint16_t f4(const uint8_t p0, uint8_t *p1, int8_t p2, uint8_t p3) {
    int16_t l0 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)p1[3] | (uint16_t)(int16_t)p1[0]) - (uint16_t)(int16_t)65535u);
    if ((uint8_t)((uint16_t)(uint8_t)p0 & (uint16_t)(uint8_t)p2) < (uint8_t)l0) { f3(p0, (uint8_t)((uint16_t)(uint8_t)p1[1] / ((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)p2) | 1u)), &arr[4], (int8_t)p1[1]); } else { l0 = (int16_t)((uint16_t)(int16_t)p2 << ((uint16_t)(int16_t)p0 & 15u)); }
    if ((uint8_t)((uint16_t)(uint8_t)p2 << ((uint16_t)(uint8_t)p2 & 15u)) < (uint8_t)((uint16_t)(uint8_t)p0 * (uint16_t)(uint8_t)7)) { g32 = (uint32_t)((uint32_t)(uint32_t)l0 - (uint32_t)(uint32_t)arr[3]); } else { g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)z8 ^ (uint32_t)(uint32_t)p3) ^ (uint32_t)(uint32_t)((uint32_t)(uint32_t)l0 / ((uint32_t)(uint32_t)p2 | 1u))); }
    l0 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)p3 * (uint16_t)(int16_t)1000u) ^ (uint16_t)(int16_t)((uint16_t)(int16_t)p2 + (uint16_t)(int16_t)256u));
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1[1] + (uint16_t)p2 + (uint16_t)p3 + (uint16_t)l0);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f5());
    mix((uint16_t)f5());
    mix((uint16_t)f6(&arr[1], (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 / ((uint16_t)(uint16_t)vv | 1u)) * (uint16_t)(uint16_t)((uint16_t)(uint16_t)0u & (uint16_t)(uint16_t)g32)), (uint32_t)vv));
    mix((uint16_t)f6(&arr[2], (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] / ((uint16_t)(uint16_t)g16 | 1u)) / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] | (uint16_t)(uint16_t)256u) | 1u)), (((int16_t)g16 < (int16_t)vv) ? (uint32_t)((uint32_t)(uint32_t)g16 ^ (uint32_t)(uint32_t)g32) : 65535UL)));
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
uint32_t f0(uint8_t p0, int8_t p1, uint8_t *const p2, int16_t p3) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)p1 - (uint16_t)(int8_t)p1) - (uint16_t)(int8_t)vv);
    uint32_t l1 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 ^ (uint32_t)(uint32_t)p3) << ((uint32_t)(uint32_t)((uint32_t)(uint32_t)l0 - (uint32_t)(uint32_t)g8) & 31u));
    int8_t l2 = (int8_t)((uint16_t)(int8_t)7 + (uint16_t)(int8_t)((uint16_t)(int8_t)p1 * (uint16_t)(int8_t)p2[1]));
    z8 = (((uint16_t)arr[3] < (uint16_t)255u) ? (uint8_t)((uint16_t)(uint8_t)g16 ^ (uint16_t)(uint8_t)255) : (uint8_t)((uint16_t)(uint8_t)l1 * (uint16_t)(uint8_t)p2[2]));
    p3 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)32768u | (uint16_t)(int16_t)p3) | (uint16_t)(int16_t)z8);
    g8 = (uint8_t)g32;
    l2 = (int8_t)255;
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2[1] + (uint32_t)p3 + (uint32_t)l0 + (uint32_t)l1 + (uint32_t)l2);
}
uint16_t f1(const int16_t p0, uint8_t p1, uint32_t p2) {
    int8_t l0 = (int8_t)0;
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)z8 | (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 * (uint16_t)(uint8_t)p1));
    l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 - (uint16_t)(uint8_t)p1) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 + (uint16_t)(uint8_t)p0));
    l0 = (int8_t)((uint16_t)(int8_t)l0 + (uint16_t)(int8_t)((uint16_t)(int8_t)arr[3] ^ (uint16_t)(int8_t)255));
    l1 = (uint8_t)((uint16_t)(uint8_t)vv << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] ^ (uint16_t)(uint8_t)p0) & 15u));
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0 + (uint16_t)l1);
}
static void f2(uint8_t *p0, int8_t p1, int16_t p2) {
    int16_t l0 = (int16_t)p2;
    p1 = (int8_t)p1;
    p0[0] = (uint8_t)p2;
    if ((uint32_t)((uint32_t)0UL - (uint32_t)65536UL) == (uint32_t)((uint32_t)0UL ^ (uint32_t)(uint32_t)vv)) { g16 = (uint16_t)1u; } else { l0 = (int16_t)((uint16_t)l0 + (uint16_t)f1((((int8_t)255 == (int8_t)p0[1]) ? (int16_t)((uint16_t)(int16_t)p0[2] | (uint16_t)(int16_t)p2) : (int16_t)((uint16_t)(int16_t)256u | (uint16_t)(int16_t)p0[1])), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g16 ^ (uint16_t)(uint8_t)127) & (uint16_t)(uint8_t)((uint16_t)(uint8_t)7 | (uint16_t)(uint8_t)p2)), (uint32_t)vv)); }
    if ((uint8_t)((uint16_t)(uint8_t)p0[1] & (uint16_t)(uint8_t)z8) >= (uint8_t)p1) { l0 = (int16_t)((uint16_t)l0 + (uint16_t)f1((int16_t)p0[2], (uint8_t)0, (uint32_t)p0[2])); } else { if ((uint8_t)((uint16_t)(uint8_t)g32 * (uint16_t)(uint8_t)z8) >= (uint8_t)arr[g8 & 7]) { p0[1] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 ^ (uint16_t)(uint8_t)arr[g8 & 7]) << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 << ((uint16_t)(uint8_t)1 & 15u)) & 15u)); } else { p0[3] = (uint8_t)200; } }
    g16 += (uint16_t)0 ^ (uint16_t)p0[0] ^ (uint16_t)p1 ^ (uint16_t)p2 ^ (uint16_t)l0;
}
void f3(uint8_t p0 [[c6502::in_x]], uint8_t p1, uint8_t *p2, int8_t p3) {
    uint8_t l0 = (uint8_t)arr[g8 & 7];
    uint8_t *l1 = p2;
    uint16_t l2 = (uint16_t)arr[g8 & 7];
    if ((uint16_t)((uint16_t)(uint16_t)65535u - (uint16_t)(uint16_t)p1) < (uint16_t)((uint16_t)(uint16_t)1u / ((uint16_t)(uint16_t)l1[3] | 1u))) { g16 ^= (uint16_t)f0(p0, (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)l1[0] ^ (uint16_t)(int8_t)p3) + (uint16_t)(int8_t)((uint16_t)(int8_t)p1 * (uint16_t)(int8_t)128)), &arr[3], (int16_t)((uint16_t)(int16_t)g32 & (uint16_t)(int16_t)((uint16_t)(int16_t)255u / ((uint16_t)(int16_t)p2[2] | 1u)))); } else { p0 = (uint8_t)((uint16_t)p0 + (uint16_t)f0(p0, p3, p2, (int16_t)((uint16_t)(((uint16_t)256u < (uint16_t)0u) ? (int16_t)p2[2] : (int16_t)vv) << ((uint16_t)(int16_t)p1 & 15u)))); }
    for (uint8_t i0 = 0; i0 < 2; i0++) { g32 = (uint32_t)l2; }
    p0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] / ((uint16_t)(uint8_t)p1 | 1u)) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)0 | (uint16_t)(uint8_t)p2[3]));
    g32 = (uint32_t)((uint32_t)0xFFFFFFFFUL & (uint32_t)(uint32_t)((uint32_t)(uint32_t)p1 * (uint32_t)(uint32_t)z8));
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)p2[0] ^ (uint16_t)p3 ^ (uint16_t)l0 ^ (uint16_t)l1[0] ^ (uint16_t)l2;
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
uint32_t f0(uint8_t p0, int8_t p1, uint8_t *const p2, int16_t p3);
uint16_t f1(int16_t p0, const uint8_t p1, uint32_t p2);
[[c6502::preserves_y]] uint8_t f5(void) {
    uint8_t *l0 = &arr[3];
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0[1] - (uint16_t)(uint8_t)l0[0]) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)g8 | (uint16_t)(uint8_t)1));
    l1 = (uint8_t)l0[2];
    g16 ^= (uint16_t)f1((int16_t)32768u, l1, (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)l1 << ((uint32_t)0xFFFFFFFFUL & 31u)) & (uint32_t)(uint32_t)((uint32_t)(uint32_t)l0[3] + (uint32_t)65535UL)));
    l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 * (uint16_t)(uint8_t)l0[3]) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 ^ (uint16_t)(uint8_t)255));
    g16 ^= (uint16_t)f1((int16_t)((uint16_t)(int16_t)l1 * (uint16_t)(int16_t)l0[2]), l1, (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)l0[3] | (uint32_t)(uint32_t)l0[2]) | (uint32_t)(((uint32_t)l0[1] < 65536UL) ? 65536UL : 65535UL)));
    return (uint8_t)((uint16_t)0 + (uint16_t)l0[1] + (uint16_t)l1);
}
int8_t f6(uint8_t *p0, uint16_t p1, const uint32_t p2) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0[3] << ((uint16_t)(uint8_t)p0[2] & 15u)) >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 << ((uint16_t)(uint8_t)p2 & 15u)) & 15u));
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f1((int16_t)((uint16_t)(int16_t)p0[3] / ((uint16_t)(int16_t)((uint16_t)(int16_t)vv & (uint16_t)(int16_t)p1) | 1u)), l0, (uint32_t)l0));
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f0((((uint16_t)p2 == (uint16_t)1u) ? (uint8_t)((uint16_t)(uint8_t)p1 + (uint16_t)(uint8_t)l0) : (uint8_t)((uint16_t)(uint8_t)l0 + (uint16_t)(uint8_t)z8)), (int8_t)p0[2], p0, (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)1u * (uint16_t)(int16_t)g16) + (uint16_t)(int16_t)((uint16_t)(int16_t)l0 - (uint16_t)(int16_t)p0[0]))));
    g8 = (uint8_t)2;
    return (int8_t)((uint16_t)0 + (uint16_t)p0[1] + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
