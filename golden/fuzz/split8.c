// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint8_t f0(const uint8_t p0);
int8_t f2(void);
uint32_t f4(const int16_t p0, uint8_t *p1, uint8_t p2, uint8_t *p3);
uint16_t f1(uint32_t p0, const uint32_t p1) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)g16 | (uint16_t)(int8_t)p1);
    uint8_t *l1 = &arr[2];
    uint16_t l2 = (uint16_t)256u;
    l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)2 << ((uint16_t)(int8_t)255 & 15u)) << ((uint16_t)(int8_t)l1[1] & 15u));
    g32 ^= (uint32_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1[3] * (uint16_t)(uint8_t)p0) - (uint16_t)(uint8_t)p0));
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1[1] + (uint16_t)l2);
}
int16_t f3(void) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 + (uint16_t)(uint8_t)g8) >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)128 + (uint16_t)(uint8_t)g8) & 15u));
    l0 = (uint8_t)l0;
    g8 ^= (uint8_t)f2();
    l0 = (uint8_t)l0;
    return (int16_t)((uint16_t)0 + (uint16_t)l0);
}
static uint8_t f5(int16_t p0, uint32_t p1, uint8_t *p2, int16_t p3) {
    int16_t l0 = (int16_t)p1;
    l0 = (int16_t)((uint16_t)l0 ^ (uint16_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)1 >> ((uint16_t)(uint8_t)p3 & 15u)) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)p2[3] + (uint16_t)(uint8_t)p1))));
    for (uint8_t i0 = 0; i0 < 2; i0++) { l0 = (int16_t)((uint16_t)l0 - (uint16_t)f2()); }
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p3 + (uint16_t)(uint16_t)256u) * (uint16_t)(uint16_t)((uint16_t)(uint16_t)65535u | (uint16_t)(uint16_t)32767u));
    g16 = (uint16_t)((uint16_t)(uint16_t)255u ^ (uint16_t)(uint16_t)((uint16_t)(uint16_t)l0 | (uint16_t)(uint16_t)p1));
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2[1] + (uint16_t)p3 + (uint16_t)l0);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    { uint32_t t = f4((int16_t)vv, &arr[1], (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 * (uint16_t)(uint8_t)1) & (uint16_t)(uint8_t)arr[3]), &arr[3]); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f4((int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)256u | (uint16_t)(int16_t)arr[3]) ^ (uint16_t)(int16_t)((uint16_t)(int16_t)vv & (uint16_t)(int16_t)g8)), &arr[0], (uint8_t)((uint16_t)(uint8_t)g8 ^ (uint16_t)(uint8_t)arr[3]), &arr[3]); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    mix((uint16_t)f5((int16_t)((uint16_t)(((uint16_t)z8 < (uint16_t)arr[g8 & 7]) ? (int16_t)g8 : (int16_t)arr[g8 & 7]) | (uint16_t)(int16_t)((uint16_t)(int16_t)vv ^ (uint16_t)(int16_t)g32)), (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 ^ (uint32_t)65535UL) & (uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 & (uint32_t)(uint32_t)arr[g8 & 7])), &arr[2], (int16_t)((uint16_t)(int16_t)arr[3] * (uint16_t)(int16_t)1u)));
    mix((uint16_t)f5((int16_t)g8, (uint32_t)g32, &arr[4], (int16_t)g16));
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
int16_t f3(void);
uint8_t f0(uint8_t p0) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 << ((uint16_t)(uint8_t)p0 & 15u)) / ((uint16_t)(uint8_t)p0 | 1u));
    uint32_t l1 = (uint32_t)p0;
    g16 = (uint16_t)l0;
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 >> ((uint16_t)(uint16_t)g32 & 15u)) | (uint16_t)(uint16_t)arr[g8 & 7]);
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)l0 + (uint16_t)l1);
}
int8_t f2(void) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)7 / ((uint16_t)(uint8_t)z8 | 1u)) & (uint16_t)(uint8_t)((uint16_t)(uint8_t)vv * (uint16_t)(uint8_t)g32));
    uint16_t l1 = (uint16_t)l0;
    int16_t l2 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)1000u ^ (uint16_t)(int16_t)l1) >> ((uint16_t)(int16_t)((uint16_t)(int16_t)256u | (uint16_t)(int16_t)arr[g8 & 7]) & 15u));
    l2 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)1u ^ (uint16_t)(int16_t)l2) - (uint16_t)(((int8_t)g16 != (int8_t)255) ? (int16_t)arr[g8 & 7] : (int16_t)l2));
    g16 ^= (uint16_t)f0(l0);
    g32 ^= (uint32_t)f0((((uint8_t)g32 < (uint8_t)l0) ? (uint8_t)((uint16_t)(uint8_t)l2 << ((uint16_t)(uint8_t)l0 & 15u)) : (uint8_t)((uint16_t)(uint8_t)1 << ((uint16_t)(uint8_t)l2 & 15u))));
    l0 = (uint8_t)l1;
    return (int8_t)((uint16_t)0 + (uint16_t)l0 + (uint16_t)l1 + (uint16_t)l2);
}
uint32_t f4(const int16_t p0, uint8_t *p1, const uint8_t p2, uint8_t *p3) {
    uint8_t *l0 = p3;
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] << ((uint16_t)(uint8_t)l0[1] & 15u)) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 - (uint16_t)(uint8_t)127));
    if ((uint16_t)((uint16_t)(uint16_t)p0 ^ (uint16_t)(uint16_t)g32) >= (uint16_t)((uint16_t)(uint16_t)0u & (uint16_t)(uint16_t)l0[1])) { if ((uint32_t)((uint32_t)0xFFFFFFFFUL + (uint32_t)65535UL) < (((int16_t)arr[3] != (int16_t)arr[3]) ? (uint32_t)p1[1] : (uint32_t)g32)) { g8 ^= (uint8_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1[2] | (uint16_t)(uint8_t)127) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)p3[3] & (uint16_t)(uint8_t)z8))); } else { l0[0] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p3[1] - (uint16_t)(uint8_t)g16) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] - (uint16_t)(uint8_t)p3[2])); } } else { g32 ^= (uint32_t)f3(); }
    vv = (uint8_t)(uint8_t)p0;
    vv = (uint8_t)(uint8_t)arr[3];
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1[1] + (uint32_t)p2 + (uint32_t)p3[1] + (uint32_t)l0[1]);
}
