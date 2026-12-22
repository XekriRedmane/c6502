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
uint8_t f0(void) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 17;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  i1 = 7;
  if (i1 > 0x20) goto mid1;
  do {
    g0 = i1;
    i2 = 2;
    do {
      --i2;
      buf[i1 & 31] = (uint8_t)(g0 & 5);
      if (i1 >= 0) return 1;
      g0 = 0x20;
    } while (i2 != 0);
    mid1: p[t0 & 7] = m0;
  } while (--i1);
  i3 = (uint8_t)((t0 & 7) + 1);
  do {
    ++t0;
  } while (--i3);
  m1 = i1;
  return 1;
}
[[c6502::preserves_y]] uint8_t f1(uint8_t a, uint8_t b) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 0xFF;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 19;
  uint8_t i4 = 0;
  uint8_t i5 = 0;
  if (g1 != g2) {
    m0 = t1;
  } else {
    m0 = a;
  }
  i4 = 9;
  while (i4) {
    --i4;
    if (buf[t0 & 31]) break;
    if (!0) return h0(t1);
    if (i4 == 2) {
      --a;
    } else {
      if (g0 == buf[i4 & 31]) break;
      s = t1;
      t1 = t0;
      t0 = s;
    }
  }
  i4 = b;
  g1 = buf[b & 31];
  i5 = (uint8_t)((t1 & 7) + 1);
  do {
    m1 = 0x7F;
    p[i5] = b;
    p[t0 & 7] = 0;
    if (a > 0) break;
  } while (--i5);
  i5 = 3;
  return i4;
}
uint8_t f2(void) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t t1 = 0;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 19;
  uint8_t i6 = 0;
  uint8_t i7 = 0;
  for (i6 = 0; i6 < 2; i6++) {
    buf[t0 & 7] = g2;
  }
  if (i6 >= 1) {
    g0 = 0;
    g2 = t0;
  }
  for (i7 = 0; i7 < 9; i7++) {
    if (!t1) return f0();
    g2 = 0;
  }
  return i6;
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
  mix(f1(3, 5));
  if (f1(3, 5)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f2());
  if (f2()) mix(1);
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
  mix(f1(2, 0));
  if (f1(2, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f2());
  if (f2()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  for (uint16_t i = 48; i < 0x0A00; i += 256) mix(buf[i]);
  return acc & 0x7FFF;
}
