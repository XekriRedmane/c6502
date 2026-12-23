// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint32_t f5(const int16_t p0, uint32_t p1, const uint32_t p2);
int8_t f0(uint8_t p0 [[c6502::in_x]], uint8_t p1) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)p0 << ((uint16_t)(uint8_t)arr[g8 & 7] & 15u));
    uint8_t l1 = (uint8_t)p1;
    l1 = (uint8_t)((uint16_t)(((int8_t)l0 == (int8_t)128) ? (uint8_t)p1 : (uint8_t)p0) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)l0));
    g16 = (uint16_t)((uint16_t)(uint16_t)p0 + (uint16_t)(uint16_t)((uint16_t)(uint16_t)0u * (uint16_t)(uint16_t)g32));
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1);
}
int16_t f1(uint16_t p0, int16_t p1, uint16_t p2) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p0 & (uint16_t)(uint16_t)p0) * (uint16_t)(uint16_t)((uint16_t)(uint16_t)p0 ^ (uint16_t)(uint16_t)p1));
    if ((uint16_t)((uint16_t)(uint16_t)p2 >> ((uint16_t)(uint16_t)32768u & 15u)) >= (uint16_t)((uint16_t)(uint16_t)g8 | (uint16_t)(uint16_t)p1)) { p1 = (int16_t)arr[g8 & 7]; } else { l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)g32 + (uint16_t)(uint16_t)l0) / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)g16 >> ((uint16_t)(uint16_t)255u & 15u)) | 1u)); }
    g32 ^= (uint32_t)f0((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 - (uint16_t)(uint8_t)p0) >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)1 >> ((uint16_t)(uint8_t)200 & 15u)) & 15u)), (uint8_t)((uint16_t)(uint8_t)g32 << ((uint16_t)(uint8_t)((uint16_t)(uint8_t)255 / ((uint16_t)(uint8_t)p0 | 1u)) & 15u)));
    p1 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)p2 * (uint16_t)(int16_t)l0) + (uint16_t)(int16_t)((uint16_t)(int16_t)p1 + (uint16_t)(int16_t)32768u));
    return (int16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
static uint8_t f2(uint8_t p0) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)1u & (uint16_t)(uint16_t)1000u) ^ (uint16_t)(uint16_t)((uint16_t)(uint16_t)p0 ^ (uint16_t)(uint16_t)p0));
    p0 = (uint8_t)((uint16_t)(uint8_t)l0 | (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 + (uint16_t)(uint8_t)0));
    l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)z8 ^ (uint16_t)(uint16_t)p0) / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)g16 * (uint16_t)(uint16_t)arr[3]) | 1u));
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)l0);
}
void f4(void) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 & (uint16_t)(uint8_t)arr[g8 & 7]) * (uint16_t)(((uint8_t)arr[3] < (uint8_t)arr[g8 & 7]) ? (uint8_t)arr[g8 & 7] : (uint8_t)vv));
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0 * (uint16_t)(uint8_t)l0) ^ (uint16_t)(uint8_t)((uint16_t)(uint8_t)g16 + (uint16_t)(uint8_t)l0));
    int8_t l2 = (int8_t)((uint16_t)(int8_t)arr[3] ^ (uint16_t)(int8_t)((uint16_t)(int8_t)g8 / ((uint16_t)(int8_t)7 | 1u)));
    if ((((int8_t)l0 >= (int8_t)z8) ? (int8_t)0 : (int8_t)0) != (int8_t)((uint16_t)(int8_t)arr[g8 & 7] - (uint16_t)(int8_t)2)) { g32 = (uint32_t)g16; } else { l2 = (int8_t)l2; }
    g16 ^= (uint16_t)f1((uint16_t)l2, (int16_t)l0, (uint16_t)g32);
    g16 += (uint16_t)0 ^ (uint16_t)l0 ^ (uint16_t)l1 ^ (uint16_t)l2;
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    f4();
    f4();
    { uint32_t t = f5((int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)g16 ^ (uint16_t)(int16_t)g8) * (uint16_t)(int16_t)((uint16_t)(int16_t)1u & (uint16_t)(int16_t)arr[g8 & 7])), (uint32_t)((uint32_t)(uint32_t)arr[3] / ((uint32_t)(((uint8_t)g8 != (uint8_t)arr[3]) ? (uint32_t)arr[3] : 0UL) | 1u)), (uint32_t)arr[3]); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f5((int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)g16 | (uint16_t)(int16_t)32767u) | (uint16_t)(int16_t)vv), (uint32_t)g8, (uint32_t)((uint32_t)(uint32_t)g32 & (uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 | (uint32_t)(uint32_t)g32))); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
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
int8_t f0(uint8_t p0 [[c6502::in_x]], uint8_t p1);
int16_t f1(uint16_t p0, int16_t p1, uint16_t p2);
void f4(void);
void f3(uint16_t p0, const uint32_t p1) {
    uint16_t l0 = (uint16_t)1u;
    uint8_t *l1 = &arr[1];
    uint16_t l2 = (uint16_t)p0;
    if ((uint8_t)((uint16_t)(uint8_t)l2 / ((uint16_t)(uint8_t)g8 | 1u)) != (uint8_t)((uint16_t)(uint8_t)l1[1] * (uint16_t)(uint8_t)127)) { l2 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)g32 | (uint16_t)(uint16_t)vv) - (uint16_t)(((int8_t)l2 == (int8_t)l1[0]) ? (uint16_t)l1[2] : (uint16_t)p0)); } else { if ((int16_t)((uint16_t)(int16_t)l0 | (uint16_t)(int16_t)z8) != (int16_t)((uint16_t)(int16_t)l0 * (uint16_t)(int16_t)l1[2])) { p0 = (uint16_t)((uint16_t)p0 ^ (uint16_t)f0((uint8_t)p0, (((int8_t)vv < (int8_t)l0) ? (uint8_t)l0 : (uint8_t)((uint16_t)(uint8_t)p1 | (uint16_t)(uint8_t)1)))); } else { p0 = (uint16_t)((uint16_t)p0 - (uint16_t)f1(p0, (int16_t)((uint16_t)(int16_t)p1 + (uint16_t)(int16_t)((uint16_t)(int16_t)p0 - (uint16_t)(int16_t)1u)), (uint16_t)((uint16_t)(uint16_t)z8 / ((uint16_t)(uint16_t)((uint16_t)(uint16_t)65535u >> ((uint16_t)(uint16_t)arr[3] & 15u)) | 1u)))); } }
    if ((uint8_t)((uint16_t)(uint8_t)l1[0] | (uint16_t)(uint8_t)l2) >= (uint8_t)128) { p0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] >> ((uint16_t)(uint16_t)l1[2] & 15u)) >> ((uint16_t)(uint16_t)l2 & 15u)); } else { if ((uint16_t)l2 < (uint16_t)((uint16_t)(uint16_t)l2 >> ((uint16_t)(uint16_t)p1 & 15u))) { l1[0] = (uint8_t)g16; } else { g32 = (uint32_t)((uint32_t)(uint32_t)l2 / ((uint32_t)(uint32_t)((uint32_t)(uint32_t)p0 | (uint32_t)65535UL) | 1u)); } }
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)l0 ^ (uint16_t)l1[0] ^ (uint16_t)l2;
}
uint32_t f5(int16_t p0, uint32_t p1, uint32_t p2) {
    int16_t l0 = (int16_t)((uint16_t)(int16_t)65535u / ((uint16_t)(int16_t)((uint16_t)(int16_t)z8 - (uint16_t)(int16_t)32768u) | 1u));
    f4();
    if ((uint8_t)g8 >= (uint8_t)vv) { p1 = (uint32_t)((uint32_t)p1 + (uint32_t)f0((uint8_t)((uint16_t)(uint8_t)p1 * (uint16_t)(uint8_t)((uint16_t)(uint8_t)g16 - (uint16_t)(uint8_t)p2)), (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)vv >> ((uint16_t)(uint8_t)p2 & 15u)) * (uint16_t)(uint8_t)p1))); } else { p1 = (((uint32_t)l0 == (uint32_t)l0) ? (uint32_t)vv : (uint32_t)((uint32_t)(uint32_t)p0 / ((uint32_t)(uint32_t)p1 | 1u))); }
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)p2 + (uint32_t)l0);
}
