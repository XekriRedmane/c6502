// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
void f0(uint32_t p0, uint8_t p1);
uint8_t f3(void);
int8_t f1(const uint8_t p0 [[c6502::in_a]], uint8_t p1) {
    uint8_t *l0 = &arr[1];
    l0[3] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l0[3] | (uint16_t)(uint8_t)z8) * (uint16_t)(uint8_t)((uint16_t)(uint8_t)l0[2] / ((uint16_t)(uint8_t)p0 | 1u)));
    f0(0xFFFFFFFFUL, p1);
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0[1]);
}
static uint32_t f2(uint32_t p0) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 << ((uint16_t)(uint8_t)0 & 15u)) | (uint16_t)(uint8_t)p0);
    uint8_t l1 = (((int16_t)65535u != (int16_t)g8) ? (uint8_t)((uint16_t)(uint8_t)l0 ^ (uint16_t)(uint8_t)p0) : (uint8_t)((uint16_t)(uint8_t)l0 / ((uint16_t)(uint8_t)arr[g8 & 7] | 1u)));
    uint8_t l2 = (uint8_t)l1;
    g8 ^= (uint8_t)f1((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l2 ^ (uint16_t)(uint8_t)g8) / ((uint16_t)(uint8_t)l0 | 1u)), (uint8_t)arr[g8 & 7]);
    if ((((int8_t)l2 < (int8_t)0) ? (uint16_t)p0 : (uint16_t)p0) < (uint16_t)32768u) { l1 = (uint8_t)((uint16_t)l1 - (uint16_t)f1(l0, l0)); } else { l1 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)l1 * (uint16_t)(uint8_t)l1) + (uint16_t)(uint8_t)((uint16_t)(uint8_t)l2 * (uint16_t)(uint8_t)255)); }
    l1 = (uint8_t)((uint16_t)l1 + (uint16_t)f1((uint8_t)g32, l1));
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)l0 + (uint32_t)l1 + (uint32_t)l2);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    { uint32_t t = f2((uint32_t)((uint32_t)(uint32_t)((uint32_t)65535UL << ((uint32_t)1UL & 31u)) ^ (uint32_t)(uint32_t)arr[g8 & 7])); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f2((uint32_t)arr[g8 & 7]); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    mix((uint16_t)f3());
    mix((uint16_t)f3());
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
void f0(uint32_t p0, uint8_t p1) {
    uint8_t l0 = (uint8_t)127;
    uint8_t *l1 = &arr[2];
    int16_t l2 = (int16_t)((uint16_t)(((uint32_t)p1 >= (uint32_t)p1) ? (int16_t)256u : (int16_t)z8) | (uint16_t)(int16_t)((uint16_t)(int16_t)32767u - (uint16_t)(int16_t)g8));
    g8 = (uint8_t)((uint16_t)(uint8_t)200 - (uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 | (uint16_t)(uint8_t)arr[g8 & 7]));
    g32 = (((uint32_t)l0 == (uint32_t)l2) ? (uint32_t)((uint32_t)(uint32_t)l2 | (uint32_t)(uint32_t)z8) : (uint32_t)((uint32_t)(uint32_t)z8 / ((uint32_t)(uint32_t)l0 | 1u)));
    for (uint8_t i0 = 0; i0 < 3; i0++) { g8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 + (uint16_t)(uint8_t)127) / ((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0 / ((uint16_t)(uint8_t)127 | 1u)) | 1u)); }
    g8 = (uint8_t)((uint16_t)(uint8_t)p1 / ((uint16_t)(uint8_t)g16 | 1u));
    for (uint8_t i1 = 0; i1 < 3; i1++) { g32 = (uint32_t)((uint32_t)(uint32_t)l0 + (uint32_t)(uint32_t)((uint32_t)(uint32_t)i1 & (uint32_t)(uint32_t)l2)); }
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)l0 ^ (uint16_t)l1[0] ^ (uint16_t)l2;
}
uint8_t f3(void) {
    uint8_t *l0 = &arr[4];
    uint8_t l1 = (uint8_t)((uint16_t)(uint8_t)l0[2] - (uint16_t)(uint8_t)l0[1]);
    l1 = (uint8_t)g8;
    l0[0] = (uint8_t)255;
    return (uint8_t)((uint16_t)0 + (uint16_t)l0[1] + (uint16_t)l1);
}
