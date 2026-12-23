#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1, g1 = 7, t[16];
uint16_t w0 = 300;
uint8_t *ptr = t;
[[c6502::zeropage]] uint8_t z0 = 3;
static void f0(uint16_t p0, uint8_t p1, uint8_t p2, uint8_t p3) {
  uint8_t v0 = (uint8_t)((uint8_t)p3 | (uint8_t)(uint8_t)p3);
  uint8_t v1 = (uint8_t)((uint8_t)p1 - (uint8_t)p1);
if ((int8_t)((uint8_t)0 ^ (uint8_t)(int8_t)((uint8_t)-1 + (uint8_t)2)) == 0) {
v0 = p2;
++p1;
}
}
uint8_t f1(uint8_t p0, uint32_t p1, uint8_t p2, uint32_t p3, uint8_t p4, uint8_t p5) {
p4 = 3;
return (uint8_t)((uint8_t)(uint8_t)((uint8_t)p5 - (uint8_t)p0) ^ (uint8_t)t[(uint8_t)1 & 15]);
}
[[c6502::preserves_x]] static void f2(uint32_t p0, uint8_t p1, uint8_t p2) {
  uint8_t v0 = p1;
  uint8_t v1 = p2;
if (0x100u < (uint16_t)((uint16_t)0u - (uint16_t)0x0303u)) {
--p1;
f1(p2, p0, (uint8_t)((uint8_t)0 - (uint8_t)(uint8_t)p2), (uint32_t)((uint32_t)p0 & (uint32_t)0x01020304UL), 1, (uint8_t)v0);
} else {
v1 = f1(p1, p0, p1, p0, t[(uint8_t)v1 & 15], v1);
}
p0 = (uint32_t)((uint32_t)p0 | (uint32_t)p0);
v1 = (v1 & 7) + 1;
do {
z0 = (uint8_t)((uint8_t)(uint8_t)v1 - (uint8_t)(uint8_t)((uint8_t)v1 - (uint8_t)p1));
p2 = f1(p1, p0, 3, p0, z0, v0);
v1--;
} while (v1);
}
[[c6502::preserves_x]] bool f3(uint16_t p0, uint8_t p1) {
  uint8_t c1 = 0;
  uint8_t c2 = 0;
c1 = 1;
do {
c2 = (uint8_t)(p1 & 7) + 1;
do {
p0 = p0;
g1 ^= 0;
c2--;
} while (c2);
p0 = 0x0303u;
c1--;
} while (c1);
g1 ^= 7;
return p0 != (uint16_t)((uint16_t)(uint16_t)c2 ^ (uint16_t)(uint16_t)((uint16_t)p0 & (uint16_t)p0));
}
[[c6502::preserves_y]] static bool f4(uint32_t p0, uint8_t p1, uint8_t p2, uint16_t p3, uint16_t p4) {
  uint16_t v0 = (uint16_t)((uint16_t)p4 - (uint16_t)p3);
  uint8_t c1 = 0;
  uint8_t c2 = 0;
p2 = 7;
c1 = (uint8_t)(p2 & 7) + 1;
do {
if (g1 == c1) {
z0 = (uint8_t)p2;
p1 = p2;
} else {
p1 = g1;
}
c2 = (uint8_t)(t[(uint8_t)g0 & 15] & 7) + 1;
do {
f1(0, p0, (uint8_t)((uint8_t)(uint8_t)p4 | (uint8_t)p2), p0, (uint8_t)(v0 >> 8), c1);
f1(0, p0, (uint8_t)((uint8_t)(uint8_t)p4 | (uint8_t)p2), p0, (uint8_t)(v0 >> 8), c1);
v0 = (uint16_t)c2;
c2--;
} while (c2);
c1--;
} while (c1);
p2 = (uint8_t)((uint8_t)p2 | (uint8_t)p1);
return p4 >= (uint16_t)((uint16_t)p4 & (uint16_t)0u);
}
static uint8_t f5(uint16_t p0, uint8_t p1, int8_t p2, uint8_t p3) {
  uint16_t v0 = p0;
  uint8_t v1 = p1;
  uint8_t c1 = 0;
p1 = p3;
p3 = t[(uint8_t)p3 & 15];
c1 = 1;
do {
if ((int8_t)((uint8_t)p2 - (uint8_t)p2) != (int8_t)c1) {
f0(0x0303u, v1, 7, 255);
f0(0x0303u, v1, 7, 255);
g1 ^= v1;
} else {
v1 = v1;
}
--p3;
c1--;
} while (c1);
return p1;
}
uint8_t f6(uint8_t p0, uint8_t p1) {
  uint16_t v0 = 0u;
if (p0 == g1) {
--p0;
v0 = v0;
} else {
*ptr += p0;
}
p1 = t[(uint8_t)7 & 15];
g0 ^= (uint8_t)((uint8_t)t[(uint8_t)3 & 15] ^ (uint8_t)p0);
p0 = p0;
return (uint8_t)((uint8_t)(uint8_t)((uint8_t)p0 - (uint8_t)p0) | (uint8_t)p0);
}
uint16_t acc = 1;
void mix(uint16_t v) { acc = (uint16_t)(acc * 5u + v + (acc >> 9)); }
int main(void) {
  mix((uint16_t)f3(w0, 3));
  mix((uint16_t)f3(w0, 3));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix((uint16_t)f5((uint16_t)g0, g0, -1, (uint8_t)g0));
  mix((uint16_t)f5((uint16_t)g0, g0, -1, (uint8_t)g0));
  mix((uint16_t)f1(3, 0x10000UL, 255, (uint32_t)((uint32_t)0x01020304UL + (uint32_t)(uint32_t)((uint32_t)0x01020304UL - (uint32_t)0x01020304UL)), g0, (uint8_t)((uint8_t)0 + (uint8_t)7)));
  mix((uint16_t)f1(3, 0x10000UL, 255, (uint32_t)((uint32_t)0x01020304UL + (uint32_t)(uint32_t)((uint32_t)0x01020304UL - (uint32_t)0x01020304UL)), g0, (uint8_t)((uint8_t)0 + (uint8_t)7)));
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix(g0); mix(g1); mix(z0);
  for (uint8_t i = 0; i < 16; i++) mix(t[i]);
  return acc & 0x7FFF;
}
