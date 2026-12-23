#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1, g1 = 7, t[16];
uint16_t w0 = 300;
uint8_t *ptr = t;
uint8_t z0 = 3;
static uint8_t f0(uint32_t p0, int8_t p1) {
p1 = (int8_t)((uint8_t)(int8_t)(p0 >> 8) ^ (uint8_t)p1);
return t[(uint8_t)0 & 15];
}
void f1(uint16_t p0, uint16_t p1, uint8_t p2, uint16_t p3) {
  uint8_t v0 = p2;
  uint8_t v1 = p2;
v0 = (v0 & 7) + 1;
do {
p3 = p1;
p0 = p1;
v0--;
} while (v0);
}
static uint16_t f2(uint8_t p0, uint8_t p1, uint8_t p2, uint32_t p3) {
  uint16_t v0 = 0x100u;
  uint16_t v1 = 0u;
v0 = 0x0303u;
p0 = p2;
return f0((uint32_t)p2, 0);
}
uint16_t f3(uint8_t p0, int8_t p1, uint16_t p2, uint8_t p3) {
  uint16_t v0 = (uint16_t)((uint16_t)p2 ^ (uint16_t)p2);
if (0x100u < p2) {
p1 = 0;
g1 += p0;
} else {
f1(1u, v0, p3, v0);
}
g0 ^= p3;
p1 = (int8_t)p3;
return f0((uint32_t)((uint32_t)0x10000UL + (uint32_t)0x10000UL), (int8_t)((uint8_t)(int8_t)((uint8_t)p1 ^ (uint8_t)0) & (uint8_t)(int8_t)((uint8_t)p1 - (uint8_t)p1)));
}
[[c6502::preserves_x]] bool f4(uint8_t p0) {
  uint8_t v0 = (uint8_t)p0;
  uint8_t v1 = p0;
f2(v0, (uint8_t)((uint8_t)7 | (uint8_t)(uint8_t)v0), p0, 0x01020304UL);
return v1 == (uint8_t)((uint8_t)v0 + (uint8_t)v1);
}
uint16_t acc = 1;
void mix(uint16_t v) { acc = (uint16_t)(acc * 5u + v + (acc >> 9)); }
int main(void) {
  mix((uint16_t)f2(z0, g0, t[(uint8_t)(uint8_t)g0 & 15], (uint32_t)((uint32_t)1UL | (uint32_t)0x01020304UL)));
  mix((uint16_t)f2(z0, g0, t[(uint8_t)(uint8_t)g0 & 15], (uint32_t)((uint32_t)1UL | (uint32_t)0x01020304UL)));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix((uint16_t)f4((uint8_t)((uint8_t)3 | (uint8_t)z0)));
  mix((uint16_t)f4((uint8_t)((uint8_t)3 | (uint8_t)z0)));
  mix((uint16_t)f2(3, g0, z0, 0x10000UL));
  mix((uint16_t)f2(3, g0, z0, 0x10000UL));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix((uint16_t)f4(3));
  mix((uint16_t)f4(3));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix(g0); mix(g1); mix(z0);
  for (uint8_t i = 0; i < 16; i++) mix(t[i]);
  return acc & 0x7FFF;
}
