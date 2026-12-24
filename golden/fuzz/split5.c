// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
[[c6502::preserves_x]] uint8_t f1(uint8_t p0, uint8_t *p1, uint8_t p2, uint8_t p3);
int16_t f4(uint8_t *p0, int8_t p1);
uint8_t f5(uint8_t p0, const uint32_t p1, const uint32_t p2);
[[c6502::preserves_x]] static uint8_t f3(uint32_t p0, uint32_t p1) {
    uint32_t l0 = (((uint8_t)p1 >= (uint8_t)p1) ? (uint32_t)vv : (uint32_t)((uint32_t)(uint32_t)p1 * (uint32_t)(uint32_t)p0));
    int16_t l1 = (int16_t)p0;
    for (uint8_t i0 = 0; i0 < 3; i0++) { l0 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)z8 - (uint32_t)(uint32_t)p1) ^ (uint32_t)(uint32_t)l1); }
    p1 = (uint32_t)((uint32_t)p1 + (uint32_t)f1((uint8_t)200, &arr[2], (uint8_t)((uint16_t)(uint8_t)p1 - (uint16_t)(uint8_t)255), (uint8_t)((uint16_t)(uint8_t)127 & (uint16_t)(uint8_t)((uint16_t)(uint8_t)128 + (uint16_t)(uint8_t)p0))));
    l0 = (uint32_t)arr[3];
    p0 = (uint32_t)p1;
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f4(&arr[2], (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)vv + (uint16_t)(int8_t)g8) << ((uint16_t)(int8_t)200 & 15u))));
    mix((uint16_t)f4(&arr[0], (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)g16 ^ (uint16_t)(int8_t)z8) ^ (uint16_t)(int8_t)vv)));
    mix((uint16_t)f5((uint8_t)g32, (uint32_t)vv, 0UL));
    mix((uint16_t)f5((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)vv * (uint16_t)(uint8_t)vv) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)vv * (uint16_t)(uint8_t)z8)), 65535UL, (uint32_t)g8));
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
int16_t f0(const int8_t p0, int16_t p1, const uint8_t p2 [[c6502::in_x]]);
int8_t f2(const int16_t p0, uint8_t p1, uint8_t *const p2);
[[c6502::preserves_x]] uint8_t f1(uint8_t p0, uint8_t *p1, uint8_t p2, uint8_t p3) {
    uint8_t l0 = (uint8_t)g16;
    uint32_t l1 = (uint32_t)p1[0];
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f0((int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)z8 ^ (uint16_t)(int8_t)p2) << ((uint16_t)(int8_t)((uint16_t)(int8_t)l0 ^ (uint16_t)(int8_t)z8) & 15u)), (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)g8 ^ (uint16_t)(int16_t)0u) - (uint16_t)(int16_t)((uint16_t)(int16_t)p3 ^ (uint16_t)(int16_t)1000u)), p2));
    for (uint8_t i0 = 0; i0 < 3; i0++) { l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f0((int8_t)arr[3], (((int8_t)l1 >= (int8_t)i0) ? (int16_t)((uint16_t)(int16_t)i0 | (uint16_t)(int16_t)32767u) : (int16_t)256u), (((uint8_t)p1[0] >= (uint8_t)p1[0]) ? (uint8_t)arr[g8 & 7] : (uint8_t)((uint16_t)(uint8_t)p1[3] - (uint16_t)(uint8_t)i0)))); }
    for (uint8_t i1 = 0; i1 < 2; i1++) { if ((uint16_t)p2 != (uint16_t)((uint16_t)(uint16_t)vv << ((uint16_t)(uint16_t)l0 & 15u))) { vv = (uint8_t)g32; } else { l1 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)p1[3] | (uint32_t)1UL) + (uint32_t)0xFFFFFFFFUL); } }
    g32 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)vv ^ (uint32_t)(uint32_t)p1[3]) + (uint32_t)(uint32_t)((uint32_t)(uint32_t)p1[2] & (uint32_t)(uint32_t)p2));
    g32 = (uint32_t)((uint32_t)(uint32_t)p0 | (uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 & (uint32_t)0UL));
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1[1] + (uint16_t)p2 + (uint16_t)p3 + (uint16_t)l0 + (uint16_t)l1);
}
int16_t f4(uint8_t *p0, int8_t p1) {
    uint8_t *l0 = p0;
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)arr[3] & (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0[0] + (uint16_t)(uint8_t)p1));
    uint8_t *l2 = &arr[3];
    l1 = (uint8_t)((uint16_t)l1 - (uint16_t)f2((((uint16_t)g16 == (uint16_t)l0[0]) ? (int16_t)((uint16_t)(int16_t)1u * (uint16_t)(int16_t)p1) : (int16_t)((uint16_t)(int16_t)0u + (uint16_t)(int16_t)l0[0])), l1, &arr[1]));
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] | (uint16_t)(uint8_t)p1) & (uint16_t)(uint8_t)p0[2]);
    p1 = (int8_t)((uint16_t)p1 + (uint16_t)f1((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)7 + (uint16_t)(uint8_t)p1) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)1 * (uint16_t)(uint8_t)200)), l0, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)0 + (uint16_t)(uint8_t)g32) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0[2] / ((uint16_t)(uint8_t)l0[2] | 1u))), l1));
    return (int16_t)((uint16_t)0 + (uint16_t)p0[1] + (uint16_t)p1 + (uint16_t)l0[1] + (uint16_t)l1 + (uint16_t)l2[1]);
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
[[c6502::preserves_x]] uint8_t f1(uint8_t p0, uint8_t *p1, uint8_t p2, uint8_t p3);
int16_t f0(int8_t p0, const int16_t p1, const uint8_t p2 [[c6502::in_x]]) {
    uint8_t l0 = (uint8_t)g32;
    vv = (uint8_t)g32;
    g8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 * (uint16_t)(uint8_t)z8) ^ (uint16_t)(uint8_t)g32);
    z8 = (uint8_t)0;
    return (int16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
int8_t f2(int16_t p0, const uint8_t p1, uint8_t *p2) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)p0 / ((uint32_t)(uint32_t)((uint32_t)(uint32_t)p1 * (uint32_t)0xFFFFFFFFUL) | 1u));
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)g32 * (uint16_t)(uint8_t)((uint16_t)(uint8_t)p2[2] + (uint16_t)(uint8_t)2));
    uint8_t *l2 = &arr[0];
    g32 ^= (uint32_t)f1((uint8_t)((uint16_t)(((uint16_t)1000u != (uint16_t)z8) ? (uint8_t)200 : (uint8_t)arr[3]) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)p2[1] ^ (uint16_t)(uint8_t)z8)), p2, p1, p1);
    l1 = (uint8_t)((uint16_t)(((uint8_t)z8 == (uint8_t)z8) ? (uint8_t)g8 : (uint8_t)l1) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 / ((uint16_t)(uint8_t)p0 | 1u)));
    l1 = (uint8_t)((uint16_t)l1 + (uint16_t)f0((int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)p2[3] >> ((uint16_t)(int8_t)128 & 15u)) * (uint16_t)(int8_t)l1), (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)g32 >> ((uint16_t)(int16_t)p2[1] & 15u)) + (uint16_t)(int16_t)((uint16_t)(int16_t)p1 >> ((uint16_t)(int16_t)g8 & 15u))), p1));
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2[1] + (uint16_t)l0 + (uint16_t)l1 + (uint16_t)l2[1]);
}
uint8_t f5(const uint8_t p0, uint32_t p1, uint32_t p2) {
    uint16_t l0 = (((int16_t)p1 >= (int16_t)p2) ? (uint16_t)((uint16_t)(uint16_t)p1 | (uint16_t)(uint16_t)p0) : (uint16_t)((uint16_t)(uint16_t)1000u - (uint16_t)(uint16_t)p2));
    uint32_t l1 = (uint32_t)g16;
    l0 = (uint16_t)32768u;
    for (uint8_t i0 = 0; i0 < 2; i0++) { l0 = (uint16_t)((uint16_t)(uint16_t)g32 << ((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 - (uint16_t)(uint16_t)arr[g8 & 7]) & 15u)); }
    l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)65535u + (uint16_t)(uint16_t)l0) | (uint16_t)(uint16_t)((uint16_t)(uint16_t)32767u * (uint16_t)(uint16_t)l1));
    l1 = (uint32_t)((uint32_t)l1 - (uint32_t)f1(p0, &arr[0], p0, (uint8_t)vv));
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)0 / ((uint16_t)(uint8_t)128 | 1u)) + (uint16_t)(((int8_t)127 >= (int8_t)p0) ? (uint8_t)7 : (uint8_t)p0));
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0 + (uint16_t)l1);
}
