#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1, g1 = 7, t[16];
uint16_t w0 = 300;
uint8_t *ptr = t;
uint8_t z0 = 3;
void f0(uint8_t p0, uint32_t p1) {
  uint8_t v0 = 255;
  uint8_t v1 = (uint8_t)((uint8_t)t[(uint8_t)255 & 15] - (uint8_t)(uint8_t)((uint8_t)1 + (uint8_t)g1));
if (0 >= (int8_t)v1) {
if (p0 != v0) {
v1 = v0;
g1 ^= z0;
}
if (p0 == v0) {
v0 = (uint8_t)((uint8_t)v0 & (uint8_t)p0);
t[p0 & 15]++;
} else {
v1 = p0;
}
}
g0 ^= v1;
p0 = v0;
v1 = t[(uint8_t)v0 & 15];
}
uint8_t f1(uint8_t p0, uint32_t p1, uint16_t p2) {
  uint16_t v0 = 0x0303u;
  uint8_t v1 = p0;
p2 = w0;
f0(255, p1);
return (uint8_t)((uint8_t)p0 & (uint8_t)t[(uint8_t)p0 & 15]);
}
void f2(uint16_t p0, uint16_t p1, uint16_t p2, uint8_t p3, int8_t p4) {
  uint8_t v0 = z0;
  uint8_t v1 = p3;
t[v0 & 15]++;
p1 = p0;
v0 = (uint8_t)(p0 >> 8);
}
[[c6502::preserves_x]] static void f3(uint8_t p0) {
p0 = p0;
}
[[c6502::preserves_y]] void f4(int8_t p0, uint16_t p1) {
  uint8_t v0 = 1;
  uint8_t v1 = 7;
f3(v0);
f3(z0);
}
uint16_t f5(uint8_t p0) {
  uint8_t v0 = p0;
  uint8_t v1 = 7;
v0 = p0;
f0((uint8_t)p0, 0x01020304UL);
p0 = p0;
v0 = (uint8_t)((uint8_t)(uint8_t)((uint8_t)p0 + (uint8_t)255) + (uint8_t)1);
return 0x100u;
}
static uint8_t f6(uint16_t p0, uint8_t p1, uint8_t p2, uint8_t p3) {
  uint8_t v0 = p2;
--p0;
p0 = f5((uint8_t)p1);
p3 = t[(uint8_t)v0 & 15];
v0 = (uint8_t)((uint8_t)v0 - (uint8_t)(uint8_t)(p0 >> 8));
return f1(v0, 1UL, (uint16_t)((uint16_t)1u | (uint16_t)p0));
}
uint16_t acc = 1;
void mix(uint16_t v) { acc = (uint16_t)(acc * 5u + v + (acc >> 9)); }
int main(void) {
  mix((uint16_t)f6(1u, (uint8_t)((uint8_t)(uint8_t)((uint8_t)g1 | (uint8_t)z0) | (uint8_t)z0), 3, g1));
  mix(g0); mix(g1); mix(z0); mix(w0);
  f0(t[(uint8_t)z0 & 15], 0x10000UL);
  f3(z0);
  f3(z0);
  mix(g0); mix(g1); mix(z0); mix(w0);
  f2(0x0303u, (uint16_t)((uint16_t)(uint16_t)((uint16_t)1u - (uint16_t)w0) ^ (uint16_t)(uint16_t)((uint16_t)0x0303u & (uint16_t)0u)), 1u, g0, 2);
  f2(0x0303u, (uint16_t)((uint16_t)(uint16_t)((uint16_t)1u - (uint16_t)w0) ^ (uint16_t)(uint16_t)((uint16_t)0x0303u & (uint16_t)0u)), 1u, g0, 2);
  mix(g0); mix(g1); mix(z0); mix(w0);
  f2(0u, w0, 0x0303u, (uint8_t)((uint8_t)7 & (uint8_t)g0), -1);
  mix(g0); mix(g1); mix(z0); mix(w0);
  mix(g0); mix(g1); mix(z0);
  for (uint8_t i = 0; i < 16; i++) mix(t[i]);
  return acc & 0x7FFF;
}
