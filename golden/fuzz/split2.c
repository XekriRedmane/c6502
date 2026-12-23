// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint16_t f2(uint32_t p0, int8_t p1);
uint32_t f3(uint32_t p0, uint16_t p1, uint32_t p2);
uint8_t f0(int16_t p0, uint8_t p1, uint8_t p2, int16_t p3) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)128 << ((uint16_t)(uint8_t)p3 & 15u)) | (uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 * (uint16_t)(uint8_t)2));
    uint32_t l1 = 0xFFFFFFFFUL;
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)32767u + (uint16_t)(uint16_t)256u) | (uint16_t)(uint16_t)g32);
    g8 = (uint8_t)((uint16_t)(uint8_t)p1 * (uint16_t)(((uint8_t)p0 < (uint8_t)p2) ? (uint8_t)0 : (uint8_t)p1));
    g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] + (uint16_t)(uint16_t)p0) * (uint16_t)(uint16_t)arr[3]);
    p2 = (uint8_t)p3;
    if ((uint32_t)((uint32_t)0xFFFFFFFFUL >> ((uint32_t)0UL & 31u)) < (uint32_t)p3) { p1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p2 / ((uint16_t)(uint8_t)z8 | 1u)) & (uint16_t)(uint8_t)((uint16_t)(uint8_t)0 + (uint16_t)(uint8_t)p1)); } else { l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 * (uint16_t)(uint8_t)l0) << ((uint16_t)(uint8_t)128 & 15u)); }
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)p3 + (uint16_t)l0 + (uint16_t)l1);
}
int16_t f1(void) {
    uint8_t l0 = (uint8_t)g16;
    uint8_t *l1 = &arr[0];
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f0((int16_t)l0, l0, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)7 | (uint16_t)(uint8_t)l0) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)2 ^ (uint16_t)(uint8_t)z8)), (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)l1[2] << ((uint16_t)(int16_t)g8 & 15u)) & (uint16_t)(int16_t)0u)));
    l0 = (uint8_t)((uint16_t)l0 ^ (uint16_t)f0((int16_t)l1[0], l0, l0, (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)l0 - (uint16_t)(int16_t)l1[3]) & (uint16_t)(int16_t)((uint16_t)(int16_t)arr[g8 & 7] ^ (uint16_t)(int16_t)g32))));
    z8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1[3] * (uint16_t)(uint8_t)l1[3]) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 & (uint16_t)(uint8_t)l0));
    return (int16_t)((uint16_t)0 + (uint16_t)l0 + (uint16_t)l1[1]);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f2((((uint32_t)vv >= 0xFFFFFFFFUL) ? (uint32_t)((uint32_t)(uint32_t)g32 | (uint32_t)(uint32_t)g8) : (uint32_t)((uint32_t)(uint32_t)z8 & (uint32_t)(uint32_t)z8)), (int8_t)((uint16_t)(int8_t)z8 + (uint16_t)(int8_t)((uint16_t)(int8_t)g32 / ((uint16_t)(int8_t)z8 | 1u)))));
    mix((uint16_t)f2(65536UL, (int8_t)7));
    { uint32_t t = f3((uint32_t)g8, (uint16_t)g8, (uint32_t)g8); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f3((uint32_t)((uint32_t)(uint32_t)((uint32_t)1UL + (uint32_t)(uint32_t)vv) / ((uint32_t)(uint32_t)arr[g8 & 7] | 1u)), (uint16_t)z8, (uint32_t)z8); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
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
uint8_t f0(int16_t p0, uint8_t p1, uint8_t p2, int16_t p3);
int16_t f1(void);
uint16_t f2(uint32_t p0, const int8_t p1) {
    int16_t l0 = (((uint32_t)arr[3] >= (uint32_t)p0) ? (int16_t)((uint16_t)(int16_t)p0 & (uint16_t)(int16_t)32767u) : (int16_t)p0);
    p0 = (uint32_t)((uint32_t)(((uint32_t)l0 >= (uint32_t)p1) ? (uint32_t)g16 : (uint32_t)arr[g8 & 7]) + (uint32_t)(uint32_t)((uint32_t)(uint32_t)z8 * (uint32_t)(uint32_t)arr[3]));
    p0 = (uint32_t)((uint32_t)65536UL & (uint32_t)(((uint16_t)32768u < (uint16_t)1u) ? (uint32_t)p1 : 65536UL));
    p0 = 0x12345678UL;
    g16 ^= (uint16_t)f0(l0, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[g8 & 7] | (uint16_t)(uint8_t)p1) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)255 / ((uint16_t)(uint8_t)255 | 1u))), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)g32 ^ (uint16_t)(uint8_t)200) << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)2 ^ (uint16_t)(uint8_t)p1) & 15u)), l0);
    p0 = (uint32_t)((uint32_t)p0 - (uint32_t)f1());
    return (uint16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0);
}
uint32_t f3(uint32_t p0, uint16_t p1, uint32_t p2) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 ^ (uint16_t)(uint8_t)arr[g8 & 7]) - (uint16_t)(uint8_t)((uint16_t)(uint8_t)1 | (uint16_t)(uint8_t)p2));
    int16_t l1 = (int16_t)l0;
    if ((uint8_t)200 < (uint8_t)((uint16_t)(uint8_t)p2 >> ((uint16_t)(uint8_t)l0 & 15u))) { g16 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)32767u - (uint16_t)(uint16_t)65535u) >> ((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 * (uint16_t)(uint16_t)l1) & 15u)); } else { g32 = (uint32_t)vv; }
    if ((int8_t)((uint16_t)(int8_t)127 * (uint16_t)(int8_t)g8) >= (int8_t)((uint16_t)(int8_t)p2 ^ (uint16_t)(int8_t)p1)) { p1 = (((int8_t)p2 >= (int8_t)p1) ? (uint16_t)p0 : (uint16_t)((uint16_t)(uint16_t)32768u << ((uint16_t)(uint16_t)l1 & 15u))); } else { l0 = (uint8_t)p2; }
    l1 = (int16_t)((uint16_t)l1 + (uint16_t)f0(l1, (uint8_t)0, (uint8_t)l0, (int16_t)arr[g8 & 7]));
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2 + (uint32_t)l0 + (uint32_t)l1);
}
