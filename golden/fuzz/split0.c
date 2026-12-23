// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
void f5(const int16_t p0, uint8_t p1);
void f6(uint16_t p0, uint8_t p1, uint8_t p2);
uint8_t f0(uint16_t p0, const uint8_t p1, int8_t p2) {
    int8_t l0 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)g16 / ((uint16_t)(int8_t)200 | 1u)) | (uint16_t)(int8_t)((uint16_t)(int8_t)arr[3] ^ (uint16_t)(int8_t)1));
    g32 = (uint32_t)((uint32_t)(uint32_t)g8 / ((uint32_t)(uint32_t)((uint32_t)(uint32_t)l0 * (uint32_t)(uint32_t)p1) | 1u));
    p0 = (uint16_t)vv;
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    f5((int16_t)((uint16_t)(int16_t)65535u + (uint16_t)(int16_t)((uint16_t)(int16_t)arr[g8 & 7] ^ (uint16_t)(int16_t)g8)), (uint8_t)g32);
    f5((int16_t)g16, (uint8_t)((uint16_t)(uint8_t)7 / ((uint16_t)(uint8_t)arr[3] | 1u)));
    f6((((uint16_t)z8 < (uint16_t)vv) ? (uint16_t)g32 : (uint16_t)((uint16_t)(uint16_t)g16 ^ (uint16_t)(uint16_t)g32)), (uint8_t)((uint16_t)(uint8_t)1 - (uint16_t)(uint8_t)((uint16_t)(uint8_t)g16 | (uint16_t)(uint8_t)128)), (uint8_t)g32);
    f6((uint16_t)((uint16_t)(uint16_t)g8 & (uint16_t)(uint16_t)((uint16_t)(uint16_t)g32 | (uint16_t)(uint16_t)g16)), (uint8_t)g16, (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)z8 & (uint16_t)(uint8_t)128) + (uint16_t)(uint8_t)z8));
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
uint8_t f2(void);
void f3(void);
int8_t f4(int16_t p0, uint8_t p1, uint8_t p2 [[c6502::in_a]], uint8_t p3) {
    uint16_t l0 = (uint16_t)g16;
    int16_t l1 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)p0 / ((uint16_t)(int16_t)p3 | 1u)) ^ (uint16_t)(int16_t)l0);
    p3 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 + (uint16_t)(uint8_t)p0) - (uint16_t)(uint8_t)((uint16_t)(uint8_t)g8 << ((uint16_t)(uint8_t)l1 & 15u)));
    for (uint8_t i0 = 0; i0 < 2; i0++) { f3(); }
    g16 = (uint16_t)z8;
    f3();
    for (uint8_t i1 = 0; i1 < 3; i1++) { l1 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)256u << ((uint16_t)(int16_t)0u & 15u)) + (uint16_t)(((int16_t)1u != (int16_t)g8) ? (int16_t)0u : (int16_t)255u)); }
    return (int8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)p3 + (uint16_t)l0 + (uint16_t)l1);
}
void f5(int16_t p0, uint8_t p1) {
    uint8_t *l0 = &arr[2];
    l0[2] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p1 / ((uint16_t)(uint8_t)0 | 1u)) >> ((uint16_t)(uint8_t)((uint16_t)(uint8_t)1 ^ (uint16_t)(uint8_t)7) & 15u));
    if ((int16_t)((uint16_t)(int16_t)0u ^ (uint16_t)(int16_t)p0) >= (int16_t)((uint16_t)(int16_t)p1 & (uint16_t)(int16_t)p1)) { p1 = (uint8_t)7; } else { p1 = (uint8_t)((uint16_t)p1 ^ (uint16_t)f2()); }
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)l0[0];
}
void f6(const uint16_t p0, uint8_t p1, uint8_t p2) {
    uint8_t *l0 = &arr[4];
    int16_t l1 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)l0[3] / ((uint16_t)(int16_t)p1 | 1u)) ^ (uint16_t)(int16_t)g16);
    l0[1] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)255 * (uint16_t)(uint8_t)1) + (uint16_t)(((uint8_t)p2 == (uint8_t)p0) ? (uint8_t)p1 : (uint8_t)p2));
    l1 = (int16_t)((uint16_t)(int16_t)((uint16_t)(int16_t)vv >> ((uint16_t)(int16_t)l1 & 15u)) + (uint16_t)(int16_t)((uint16_t)(int16_t)l0[3] + (uint16_t)(int16_t)32768u));
    g16 += (uint16_t)0 ^ (uint16_t)p0 ^ (uint16_t)p1 ^ (uint16_t)p2 ^ (uint16_t)l0[0] ^ (uint16_t)l1;
}
// c6502-unit
#include <stdint.h>
extern uint8_t g8;
extern uint16_t g16;
extern uint32_t g32;
[[c6502::zeropage]] extern uint8_t z8;
extern volatile uint8_t vv;
extern uint8_t arr[8];
uint8_t f0(uint16_t p0, const uint8_t p1, int8_t p2);
int16_t f1(const uint16_t p0, const uint16_t p1, int8_t p2 [[c6502::in_x]]) {
    uint8_t l0 = (uint8_t)p2;
    uint8_t *l1 = &arr[0];
    uint8_t l2 = (uint8_t)p1;
    g8 = (((uint8_t)p2 < (uint8_t)arr[g8 & 7]) ? (uint8_t)p0 : (uint8_t)((uint16_t)(uint8_t)p2 / ((uint16_t)(uint8_t)l1[3] | 1u)));
    l2 = (uint8_t)arr[g8 & 7];
    return (int16_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)p2 + (uint16_t)l0 + (uint16_t)l1[1] + (uint16_t)l2);
}
uint8_t f2(void) {
    uint8_t l0 = (uint8_t)((uint16_t)(uint8_t)vv / ((uint16_t)(uint8_t)((uint16_t)(uint8_t)arr[3] >> ((uint16_t)(uint8_t)vv & 15u)) | 1u));
    g32 = (uint32_t)z8;
    l0 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)255 | (uint16_t)(uint8_t)l0) * (uint16_t)(((uint8_t)g16 < (uint8_t)z8) ? (uint8_t)arr[3] : (uint8_t)arr[g8 & 7]));
    l0 = (uint8_t)200;
    l0 = (uint8_t)l0;
    return (uint8_t)((uint16_t)0 + (uint16_t)l0);
}
void f3(void) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g32 & (uint32_t)(uint32_t)arr[g8 & 7]) >> ((uint32_t)0xFFFFFFFFUL & 31u));
    uint8_t l1 = (((int8_t)l0 != (int8_t)l0) ? (uint8_t)((uint16_t)(uint8_t)l0 - (uint16_t)(uint8_t)1) : (uint8_t)arr[g8 & 7]);
    l0 = (uint32_t)((uint32_t)l0 + (uint32_t)f1((uint16_t)((uint16_t)(uint16_t)l1 / ((uint16_t)(uint16_t)l0 | 1u)), (uint16_t)l1, (int8_t)((uint16_t)(((int16_t)g16 >= (int16_t)l0) ? (int8_t)0 : (int8_t)255) + (uint16_t)(int8_t)l1)));
    l0 = (uint32_t)((uint32_t)l0 - (uint32_t)f0((((uint8_t)g8 != (uint8_t)127) ? (uint16_t)l0 : (uint16_t)l0), (uint8_t)255, (int8_t)128));
    g16 += (uint16_t)0 ^ (uint16_t)l0 ^ (uint16_t)l1;
}
