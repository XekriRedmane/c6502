// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint32_t f0(void);
uint16_t f5(void);
int16_t f6(uint8_t p0, const uint8_t p1 [[c6502::in_a]], int8_t p2);
uint16_t f1(uint16_t p0, const int8_t p1, int16_t p2, uint8_t *p3) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)2 + (uint16_t)(uint8_t)p1) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)200 ^ (uint16_t)(uint8_t)g16));
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f0());
    l0 = (uint8_t)1;
    p2 = (int16_t)p1;
    for (uint8_t i0 = 0; i0 < 3; i0++) { g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p2 | (uint32_t)(uint32_t)p3[3]) & (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[g8 & 7] | (uint32_t)1UL)); }
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)p3[1] + (uint16_t)l0);
}
uint32_t f3(void) {
    uint8_t *l0 = &arr[2];
    uint8_t l1 = (uint8_t)l0[1];
    uint32_t l2 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g8 + (uint32_t)(uint32_t)l0[1]) - (uint32_t)(uint32_t)((uint32_t)(uint32_t)arr[3] | (uint32_t)(uint32_t)g8));
    l0[3] = (uint8_t)l2;
    g32 = (uint32_t)((uint32_t)(uint32_t)l0[3] ^ (uint32_t)(uint32_t)l2);
    return (uint32_t)((uint32_t)0 + (uint32_t)l0[1] + (uint32_t)l1 + (uint32_t)l2);
}
[[c6502::preserves_x, c6502::preserves_y]] static uint8_t f4(uint16_t p0) {
    int8_t l0 = (int8_t)arr[g8 & 7];
    l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)arr[3] * (uint16_t)(int8_t)p0) ^ (uint16_t)(int8_t)((uint16_t)(int8_t)l0 + (uint16_t)(int8_t)2));
    if ((uint8_t)2 >= (uint8_t)((uint16_t)(uint8_t)p0 << ((uint16_t)(uint8_t)2 & 15u))) { l0 = (int8_t)g16; } else { g32 = ((0UL < (uint32_t)g16) ? (uint32_t)((uint32_t)0x12345678UL ^ (uint32_t)65535UL) : (uint32_t)l0); }
    g16 ^= (uint16_t)f0();
    g32 ^= (uint32_t)f3();
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)l0);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f5());
    mix((uint16_t)f5());
    mix((uint16_t)f6((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)7 / ((uint16_t)(uint8_t)arr[3] | 1u)) - (uint16_t)(uint8_t)arr[3]), (uint8_t)arr[3], (int8_t)((uint16_t)(int8_t)g16 - (uint16_t)(int8_t)((uint16_t)(int8_t)128 / ((uint16_t)(int8_t)vv | 1u)))));
    mix((uint16_t)f6((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g8 - (uint16_t)(uint8_t)g8) / ((uint16_t)(uint8_t)g32 | 1u)), (uint8_t)g32, (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)vv + (uint16_t)(int8_t)2) * (uint16_t)(int8_t)((uint16_t)(int8_t)g8 << ((uint16_t)(int8_t)0 & 15u)))));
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
uint16_t f1(uint16_t p0, const int8_t p1, int16_t p2, uint8_t *p3);
uint32_t f3(void);
uint32_t f0(void) {
    uint8_t l0 = (uint8_t)1;
    uint8_t l1 = (((uint16_t)l0 >= (uint16_t)g32) ? (uint8_t)((uint16_t)(uint8_t)l0 + (uint16_t)(uint8_t)arr[g8 & 7]) : (uint8_t)l0);
    g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)0xFFFFFFFFUL | (uint32_t)(uint32_t)g32) & (uint32_t)(uint32_t)((uint32_t)(uint32_t)l1 | (uint32_t)(uint32_t)l1));
    g16 = (uint16_t)((uint16_t)(uint16_t)0u & (uint16_t)(uint16_t)((uint16_t)(uint16_t)l1 >> ((uint16_t)(uint16_t)l1 & 15u)));
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 << ((uint16_t)(uint8_t)vv & 15u)) * (uint16_t)(uint8_t)arr[3]);
    vv = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 + (uint16_t)(uint8_t)127) ^ (uint16_t)(uint8_t)1);
    return (uint32_t)((uint32_t)0 + (uint32_t)l0 + (uint32_t)l1);
}
static uint16_t f2(uint16_t p0, uint8_t p1 [[c6502::in_a]]) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)p1 / ((uint16_t)(int8_t)p1 | 1u)) / ((uint16_t)(int8_t)p0 | 1u));
    int8_t l1 = (int8_t)((uint16_t)(((uint32_t)l0 < 0x12345678UL) ? (int8_t)z8 : (int8_t)z8) / ((uint16_t)(int8_t)((uint16_t)(int8_t)p0 * (uint16_t)(int8_t)g8) | 1u));
    uint32_t l2 = (uint32_t)arr[g8 & 7];
    l0 = (int8_t)((uint16_t)l0 + (uint16_t)f1(p0, l1, (int16_t)((uint16_t)(int16_t)l1 | (uint16_t)(int16_t)((uint16_t)(int16_t)vv * (uint16_t)(int16_t)32767u)), &arr[4]));
    g16 = (uint16_t)256u;
    if ((((int8_t)200 == (int8_t)l0) ? (int8_t)p1 : (int8_t)l2) >= (int8_t)((uint16_t)(int8_t)l1 * (uint16_t)(int8_t)p0)) { l1 = (int8_t)((uint16_t)l1 + (uint16_t)f0()); } else { if ((int16_t)((uint16_t)(int16_t)l1 | (uint16_t)(int16_t)l0) < (int16_t)((uint16_t)(int16_t)l2 ^ (uint16_t)(int16_t)vv)) { g16 ^= (uint16_t)f0(); } else { l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)7 * (uint16_t)(int8_t)p1) - (uint16_t)(int8_t)((uint16_t)(int8_t)l1 ^ (uint16_t)(int8_t)l1)); } }
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1 + (uint16_t)l2);
}
uint16_t f5(void) {
    uint8_t l0 = (uint8_t)z8;
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g16 * (uint16_t)(uint8_t)arr[3]) * (uint16_t)(uint8_t)l0);
    int16_t l2 = (int16_t)((uint16_t)(((uint16_t)l0 < (uint16_t)l0) ? (int16_t)arr[3] : (int16_t)vv) ^ (uint16_t)(int16_t)((uint16_t)(int16_t)l1 & (uint16_t)(int16_t)l1));
    l2 = (int16_t)((uint16_t)l2 - (uint16_t)f2((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)l2 * (uint16_t)(uint16_t)l0) | (uint16_t)(uint16_t)((uint16_t)(uint16_t)1u >> ((uint16_t)(uint16_t)1u & 15u))), l0));
    g8 ^= (uint8_t)f3();
    g8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 >> ((uint16_t)(uint8_t)l2 & 15u)) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 & (uint16_t)(uint8_t)l2));
    vv = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] - (uint16_t)(uint8_t)l0) >> ((uint16_t)(uint8_t)vv & 15u));
    return (uint16_t)((uint16_t)0 + (uint16_t)l0 + (uint16_t)l1 + (uint16_t)l2);
}
int16_t f6(uint8_t p0, uint8_t p1 [[c6502::in_a]], int8_t p2) {
    uint8_t l0 = (uint8_t)p1;
    p0 = (uint8_t)p1;
    g8 ^= (uint8_t)f1((uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p2 - (uint16_t)(uint16_t)p0) & (uint16_t)(uint16_t)((uint16_t)(uint16_t)l0 | (uint16_t)(uint16_t)p2)), (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)l0 & (uint16_t)(int8_t)z8) & (uint16_t)(int8_t)((uint16_t)(int8_t)vv | (uint16_t)(int8_t)p0)), (int16_t)((uint16_t)(int16_t)g16 * (uint16_t)(int16_t)((uint16_t)(int16_t)p1 / ((uint16_t)(int16_t)p0 | 1u))), &arr[3]);
    if ((int8_t)1 >= (int8_t)g16) { vv = (uint8_t)p1; } else { g16 = (uint16_t)arr[g8 & 7]; }
    return (int16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
