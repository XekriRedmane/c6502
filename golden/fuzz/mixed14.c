#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1, g1 = 7, t[16];
uint16_t w0 = 300;
uint8_t *ptr = t;
uint8_t z0 = 3;
[[c6502::preserves_x]] uint8_t f0(uint16_t p0, uint16_t p1, uint16_t p2) {
  uint8_t v0 = g1;
  uint8_t v1 = (uint8_t)((uint8_t)255 - (uint8_t)255);
p2 = p1;
return v1;
}
[[c6502::preserves_x]] uint8_t f1(uint8_t p0, uint16_t p1) {
g1 += p0;
t[1 & 15]++;
p0 = p0;
p0 = p0;
return p0;
}
static bool f2(uint8_t p0, uint16_t p1, int8_t p2, uint32_t p3, uint8_t p4) {
  uint8_t v0 = p0;
  uint8_t v1 = (uint8_t)p4;
p4 = (p4 & 7) + 1;
do {
v0 = f0(0u, p1, p1);
if (p1 == (uint16_t)p0) {
g1 ^= p4;
v1 = (uint8_t)((uint8_t)v0 + (uint8_t)3);
}
p4--;
} while (p4);
p3 = 1UL;
p3 = p3;
v1 = p4;
return v1 != v1;
}
[[c6502::preserves_x]] static bool f3(uint16_t p0, uint32_t p1, uint32_t p2, uint8_t p3) {
p1 = p1;
return 0x100u == (uint16_t)((uint16_t)(uint16_t)((uint16_t)p0 + (uint16_t)p0) + (uint16_t)(uint16_t)((uint16_t)0x0303u - (uint16_t)0x100u));
}
[[c6502::preserves_x]] static uint8_t f4(uint8_t p0, uint16_t p1, uint8_t p2, uint16_t p3) {
  uint8_t v0 = (uint8_t)p0;
  uint8_t v1 = t[(uint8_t)p2 & 15];
  uint8_t c1 = 0;
--p0;
p2 = (uint8_t)((uint8_t)t[(uint8_t)7 & 15] + (uint8_t)(uint8_t)((uint8_t)v1 ^ (uint8_t)g1));
if (-1 >= -1) {
c1 = (uint8_t)(p2 & 7) + 1;
do {
g1 += (uint8_t)((uint8_t)p0 - (uint8_t)(uint8_t)(p3 >> 8));
--p3;
c1--;
} while (c1);
v1 = v1;
}
return c1;
}
static uint8_t f5(int8_t p0, uint16_t p1, uint8_t p2, uint8_t p3) {
  uint8_t v0 = z0;
  uint16_t v1 = (uint16_t)((uint16_t)p1 - (uint16_t)w0);
p2 = (p2 & 7) + 1;
do {
v0 = (v0 & 7) + 1;
do {
p1 = (uint16_t)((uint16_t)p1 & (uint16_t)v1);
p0 = p0;
v0--;
} while (v0);
if (7 == v0) {
p3 = t[(uint8_t)1 & 15];
f1((uint8_t)((uint8_t)p3 | (uint8_t)p3), w0);
f1((uint8_t)((uint8_t)p3 | (uint8_t)p3), w0);
}
p2--;
} while (p2);
if (p3 < p2) {
f1(p2, p1);
p0 = p0;
}
v1 = (uint16_t)((uint16_t)v1 ^ (uint16_t)(uint16_t)p2);
return 255;
}
[[c6502::preserves_x]] static uint8_t f6(uint8_t p0, uint32_t p1, uint16_t p2) {
p2 = 0x0303u;
p1 = (uint32_t)((uint32_t)p1 - (uint32_t)p1);
return p0;
}
uint16_t acc = 1;
void mix(uint16_t v) { acc = (uint16_t)(acc * 5u + v + (acc >> 9)); }
int main(void) {
  mix((uint16_t)f3((uint16_t)((uint16_t)w0 ^ (uint16_t)(uint16_t)((uint16_t)0x100u ^ (uint16_t)w0)), (uint32_t)((uint32_t)1UL - (uint32_t)(uint32_t)((uint32_t)0x01020304UL + (uint32_t)0x01020304UL)), 0x01020304UL, (uint8_t)((uint8_t)t[(uint8_t)g1 & 15] ^ (uint8_t)z0)));
  mix((uint16_t)f3((uint16_t)((uint16_t)w0 ^ (uint16_t)(uint16_t)((uint16_t)0x100u ^ (uint16_t)w0)), (uint32_t)((uint32_t)1UL - (uint32_t)(uint32_t)((uint32_t)0x01020304UL + (uint32_t)0x01020304UL)), 0x01020304UL, (uint8_t)((uint8_t)t[(uint8_t)g1 & 15] ^ (uint8_t)z0)));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix((uint16_t)f1((uint8_t)g0, 0u));
  mix((uint16_t)f1((uint8_t)g0, 0u));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix((uint16_t)f1(3, 0x0303u));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix(g0); mix(g1); mix(z0);
  for (uint8_t i = 0; i < 16; i++) mix(t[i]);
  return acc & 0x7FFF;
}
