// c6502-unit
#include <stdint.h>
uint8_t g8 = 3;
uint16_t g16 = 700;
uint32_t g32 = 0x89ABCDEFUL;
[[c6502::zeropage]] uint8_t z8 = 200;
volatile uint8_t vv = 9;
uint8_t arr[8] = {1, 2, 3, 250, 128, 9, 77, 5};
uint8_t f1(void);
[[c6502::preserves_x, c6502::preserves_y]] uint8_t f2(uint8_t p0, uint16_t p1);
uint8_t f0(uint8_t *p0) {
    uint8_t l0 = (uint8_t)vv;
    z8 = (uint8_t)1;
    g8 = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)p0[1] / ((uint16_t)(uint8_t)g8 | 1u)) & (uint16_t)(uint8_t)l0);
    return (uint8_t)((uint16_t)0 + (uint16_t)p0[1] + (uint16_t)l0);
}
uint32_t f3(uint32_t p0, int8_t p1) {
    int8_t l0 = (int8_t)2;
    int8_t l1 = (int8_t)((uint16_t)(int8_t)p1 ^ (uint16_t)(int8_t)255);
    uint16_t l2 = (uint16_t)((uint16_t)(uint16_t)256u << ((uint16_t)(uint16_t)g32 & 15u));
    l1 = (((int16_t)p1 != (int16_t)256u) ? (((int16_t)arr[3] >= (int16_t)256u) ? (int8_t)200 : (int8_t)l0) : (int8_t)l0);
    if ((uint8_t)((uint16_t)(uint8_t)p1 - (uint16_t)(uint8_t)2) == (uint8_t)((uint16_t)(uint8_t)l2 / ((uint16_t)(uint8_t)l2 | 1u))) { l2 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[g8 & 7] / ((uint16_t)(uint16_t)p0 | 1u)) * (uint16_t)(uint16_t)l1); } else { l2 = (uint16_t)((uint16_t)l2 ^ (uint16_t)f1()); }
    l2 = (uint16_t)((uint16_t)l2 ^ (uint16_t)f1());
    return (uint32_t)((uint32_t)0 + (uint32_t)p0 + (uint32_t)p1 + (uint32_t)l0 + (uint32_t)l1 + (uint32_t)l2);
}
static uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((uint16_t)(h << 5 | h >> 11) ^ v) + 1; }
int main(void) {
    mix((uint16_t)f2((uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)vv >> ((uint16_t)(uint8_t)g8 & 15u)) * (uint16_t)(uint8_t)g8), (uint16_t)((uint16_t)(uint16_t)vv + (uint16_t)(uint16_t)((uint16_t)(uint16_t)vv - (uint16_t)(uint16_t)1u))));
    mix((uint16_t)f2((uint8_t)0, (uint16_t)((uint16_t)(uint16_t)z8 - (uint16_t)(uint16_t)((uint16_t)(uint16_t)arr[3] / ((uint16_t)(uint16_t)g16 | 1u)))));
    { uint32_t t = f3((((uint32_t)arr[g8 & 7] < (uint32_t)g8) ? ((0x12345678UL == 0xFFFFFFFFUL) ? 0xFFFFFFFFUL : (uint32_t)arr[g8 & 7]) : (uint32_t)g16), (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)arr[3] - (uint16_t)(int8_t)g32) + (uint16_t)(int8_t)g8)); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
    { uint32_t t = f3((uint32_t)g16, (int8_t)z8); mix((uint16_t)t); mix((uint16_t)(t >> 16)); }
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
uint8_t f0(uint8_t *p0);
uint8_t f1(void) {
    uint32_t l0 = (uint32_t)((uint32_t)(uint32_t)((uint32_t)(uint32_t)g16 * (uint32_t)(uint32_t)z8) / ((uint32_t)(uint32_t)arr[3] | 1u));
    uint8_t *l1 = &arr[0];
    g8 = ((65536UL >= (uint32_t)l0) ? (uint8_t)l1[3] : (uint8_t)l0);
    if ((uint8_t)((uint16_t)(uint8_t)l0 * (uint16_t)(uint8_t)vv) != (uint8_t)((uint16_t)(uint8_t)l1[3] | (uint16_t)(uint8_t)g32)) { vv = (uint8_t)l1[2]; } else { l0 = (uint32_t)((uint32_t)l0 - (uint32_t)f0(&arr[2])); }
    return (uint8_t)((uint16_t)0 + (uint16_t)l0 + (uint16_t)l1[1]);
}
[[c6502::preserves_x, c6502::preserves_y]] uint8_t f2(uint8_t p0, uint16_t p1) {
    uint16_t l0 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)g8 << ((uint16_t)(uint16_t)z8 & 15u)) >> ((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 << ((uint16_t)(uint16_t)vv & 15u)) & 15u));
    int8_t l1 = (int8_t)2;
    p1 = (uint16_t)((uint16_t)(uint16_t)((uint16_t)(uint16_t)p1 + (uint16_t)(uint16_t)arr[3]) | (uint16_t)(((int16_t)l0 >= (int16_t)l1) ? (uint16_t)arr[g8 & 7] : (uint16_t)32767u));
    p0 = (uint8_t)p0;
    l1 = (int8_t)((uint16_t)(int8_t)((uint16_t)(int8_t)p0 << ((uint16_t)(int8_t)p1 & 15u)) + (uint16_t)(int8_t)((uint16_t)(int8_t)l1 & (uint16_t)(int8_t)p1));
    z8 = (((uint8_t)l0 != (uint8_t)200) ? (uint8_t)0 : (uint8_t)((uint16_t)(uint8_t)g8 & (uint16_t)(uint8_t)255));
    for (uint8_t i0 = 0; i0 < 2; i0++) { l1 = (int8_t)((uint16_t)l1 ^ (uint16_t)f1()); }
    return (uint8_t)((uint16_t)0 + (uint16_t)p0 + (uint16_t)p1 + (uint16_t)l0 + (uint16_t)l1);
}
