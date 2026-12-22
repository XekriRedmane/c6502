#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1;
uint8_t g1 = 7, g2;
static uint8_t m0 = 3;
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
[[c6502::preserves_y]] int8_t f0(void) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 1;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 0;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  for (i1 = 0; i1 < 1; i1++) {
    if (t0 == 0) {
      g0 = t1;
      if ((uint16_t)r < 0x5700) r += 0x0100;
    }
    t1 = (uint8_t)(m1 + (uint8_t)(2 + 0xFF));
    p[i1] = t1;
    if (m0 == t0) {
      if (i1 >= 0x80) {
        if (i1 > m0) return i1;
        m1 = i1;
      }
      if (i1 != p[t1 & 7]) continue;
    }
  }
  for (i2 = 0; i2 < 6; i2++) {
    --t0;
    p[i2] = (uint8_t)(i2 & i2);
    for (i3 = 0; i3 < 6; i3++) {
      t1 = i3;
      if (i1 != i3) {
        if (p[i2 & 7]) return h1();
        if (i1 == 81) {
          g2 = 9;
          g2 = 1;
        } else {
          buf[t1 & 7] = 0xFF;
        }
      }
      p[i2] = t1;
      t1 = 5;
    }
    buf[t1 & 7] = (uint8_t)(g0 + g2);
  }
  if (t0 == 9) {
    {
      q = (uint8_t *)((uint16_t)r ^ 0x0200);
      *r = t0;
      *q = g1;
    }
  }
  return 0;
}
int8_t f1(void) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i4 = 0;
  uint8_t i5 = 0;
  if (t0) {
    if (m0 != g1) {
      --m1;
      g1 = t0;
    }
    if (t0) {
      --g2;
      g1 = t0;
    }
  }
  i4 = 0;
  do {
    buf[i4] = 0x7F;
  } while (++i4 < 6);
  for (i5 = 0; i5 < 2; i5++) {
    g1 = 0;
    if (i4 == 0) {
      m1 = i5;
    }
    g0 = 0;
    if ((uint16_t)r < 0x5700) r += 0x0100;
  }
  return h1();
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
