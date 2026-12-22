#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1;
uint8_t g1 = 7, g2;
static uint8_t m0 = 3;
static uint8_t m1 = 0;
uint8_t buf[40];
uint16_t w0, w1 = 0x1234;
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
[[c6502::preserves_y]] static bool f0(uint8_t a) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t t1 = 2;
  uint8_t *p = buf + 13;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  s = t0;
  t0 = a;
  a = s;
  i1 = (uint8_t)((t0 & 7) + 1);
  do {
    --i1;
    i2 = 0;
    do {
      --t0;
    } while (++i2 < 2);
  } while (i1 != 0);
  g0 = t1;
  buf[t1 & 31] = t1;
  return (9) >> (t1 & 7);
}
[[c6502::preserves_x, c6502::preserves_y]] int8_t f1(uint8_t a, uint8_t b) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t i3 = 0;
  uint8_t i4 = 0;
  uint8_t i5 = 0;
  i3 = 0;
  do {
    w1 += 1;
    i4 = 0;
    do {
      if (m0) {
        buf[a & 31] = 0;
      } else {
        w0 = w1 ^ 0x0100;
      }
      w0 = w1 | 0x0200;
    } while (++i4 < 5);
    if (i3 >= (uint8_t)(t0 | b)) continue;
    if (i4) {
      if (g2 < 0x20) return i4;
    }
  } while (++i3 < 8);
  i5 = 9;
  while (i5) {
    --i5;
    if (a) return 0 >> ((uint8_t)(i5 ^ t0) & 7);
    switch (b & 7) {
      case 0: buf[i5] = m1;
      break;
      case 1: g2 = i5;
      break;
      case 2: if (g1 == 9) {
        a = a;
      }
      break;
      case 3: if (a == 2) {
        buf[i5 & 31] = m0;
      }
      break;
      case 4: b = 0x20;
      break;
      case 5: g0 = i5;
      return 0;
      case 6: if (!m0) {
        g0 = 1;
      }
      break;
      default: a = 0x7F;
    }
    g0 = i5;
    g0 = b;
  }
  if (b) {
    g2 = 0;
    m1 = b;
  } else {
    b = 45;
  }
  return 0 >> (195 & 7);
}
uint8_t f2(uint8_t a, uint8_t b) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t *p = buf + 19;
  uint8_t i6 = 0;
  uint8_t i7 = 0;
  uint8_t i8 = 0;
  g2 = b;
  i6 = 8;
  for (;;) {
    if (i6 == 1) break;
    for (i7 = 0; i7 < 5; i7++) {
      m1 = b;
      m1 = b;
      if (!0x20) return h0((uint8_t)(m1 | 0x80));
      g0 = i7;
    }
    i6--;
  }
  i8 = 9;
  if (m1 == i8) goto mid8;
  do {
    if (g2 > m1) {
      if (m0 != (uint8_t)(0x7F - 0)) return buf[b & 31];
      buf[i8 & 31] = (uint8_t)(0 & (uint8_t)(9 & 2));
    }
    mid8: m1 = t0;
  } while (--i8);
  return (t0) >> (b & 7);
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  mix(f0(0x80));
  if (f0(0x80)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(0xFF, 0));
  if (f1(0xFF, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f2(0xFF, 9));
  if (f2(0xFF, 9)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f0(0x20));
  if (f0(0x20)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(9, 0));
  if (f1(9, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f2(180, 0));
  if (f2(180, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  return acc & 0x7FFF;
}
