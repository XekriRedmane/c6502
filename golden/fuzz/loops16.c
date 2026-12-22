#include <stdint.h>
#include <stdbool.h>
[[c6502::zeropage]] uint8_t g0 = 1;
uint8_t g1 = 7, g2;
[[c6502::zeropage]] static uint8_t m0 = 3;
static uint8_t m1 = 0;
#define buf ((uint8_t *)0x5000)
uint8_t h0(uint8_t q) {
  uint8_t s = 0, i = 4;
  do {
    s += g0;
    s ^= m0;
    buf[(q + i) & 31] += s;
  } while (--i);
  return s + g1;
}
uint8_t h1(void) {
  return g0 ^ g2 ^ m1;
}
[[c6502::preserves_x, c6502::preserves_y]] uint8_t f0(void) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 7;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  t0 = 0x7F;
  i1 = 5;
  do {
    --i1;
    g2 = i1;
  } while (i1 != 0);
  if (!g1) {
    i2 = 5;
    while (i2) {
      --i2;
      if (!9) return 0 >> (0 & 7);
    }
    if (t0 >= 9) {
      --t0;
    } else {
      buf[t0 & 31] = 0;
    }
  }
  return h1();
}
[[c6502::preserves_y]] char f1(void) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 2;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 18;
  uint8_t i3 = 0;
  i3 = (uint8_t)((t1 & 7) + 1);
  if (i3) goto mid3;
  do {
    g2 = 0x80;
    mid3: if ((uint16_t)r < 0x5700) r += 0x0100;
  } while (--i3);
  i3 = 0;
  if (g1) {
    buf[t1 & 31] = m0;
  }
  return 0;
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  mix(f0());
  if (f0()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1());
  if (f1()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f0());
  if (f0()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1());
  if (f1()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  for (uint16_t i = 48; i < 0x0A00; i += 256) mix(buf[i]);
  return acc & 0x7FFF;
}
