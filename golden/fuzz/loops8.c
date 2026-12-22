#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1;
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
[[c6502::preserves_y]] void f0(void) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  i1 = 0;
  do {
    {
      q = (uint8_t *)((uint16_t)r ^ 0x0200);
      *r = t0;
      *q = g1;
    }
    i2 = (uint8_t)((i1 & 7) + 1);
    while (i2) {
      --i2;
      buf[t0 & 7] = t0;
      g0 = i2;
    }
    buf[t0 & 7] = t0;
    t0 = t0;
  } while (++i1 < 8);
  i3 = 8;
  for (;;) {
    if (i3 == 1) break;
    m1 = i3;
    m1 = i3;
    ++g2;
    i3--;
  }
  i3 = g2;
  {
    h1();
    return;
  }
}
static bool f1(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 0;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 5;
  uint8_t i4 = 0;
  i4 = (uint8_t)((t0 & 7) + 1);
  while (i4) {
    --i4;
    m0 = t0;
    if (!0) return b;
    p[i4] = 1;
  }
  i4 = m1;
  return g2;
}
static void f2(uint8_t a) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t t1 = 0x7F;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 10;
  uint8_t i5 = 0;
  uint8_t i6 = 0;
  if (m1 != t0) {
    if (t1 > a) {
      --g1;
      if (t0 == 11) {
        p[t1 & 7] = t1;
        p[t1 & 7] = 0xFF;
      }
    } else {
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
      if ((uint16_t)r < 0x5700) r += 0x0100;
    }
  }
  i5 = 4;
  do {
    buf[t1 & 7] = t1;
    g2 = 0x7F;
    if (m0 >= i5) {
      g2 = a;
      if (i5 >= i5) continue;
    }
  } while (--i5);
  if (g1 > 0x20) {
    if (i5 == 0) {
      if (g2 != t0) {
        a = 0x80;
      }
      g2 = a;
    }
    g1 = 0;
  }
  for (i6 = 0; i6 < 6; i6++) {
    m0 = (uint8_t)(g1 | 0);
    g2 = a;
  }
  {
    h0(0);
    return;
  }
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  f0();
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1(2, 0xFF, 0));
  if (f1(2, 0xFF, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  f2(0);
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  f0();
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f1(0xFF, 3, 0));
  if (f1(0xFF, 3, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  f2(9);
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  for (uint16_t i = 48; i < 0x0A00; i += 256) mix(buf[i]);
  return acc & 0x7FFF;
}
