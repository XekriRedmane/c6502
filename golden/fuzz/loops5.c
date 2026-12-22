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
static int8_t f0(void) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  buf[t0 & 31] = 2;
  i1 = 3;
  do {
    --i1;
    if (i1 == 0) return h0((uint8_t)(i1 - g1));
    t0 = 1;
    w0 = w1 + 0x0200;
    switch (t0 & 7) {
      case 0: m1 = i1;
      break;
      case 1: buf[i1 & 31] = i1;
      break;
      case 2: g2 = 0xFF;
      return h1();
      case 3: t0 = i1;
      break;
      case 4: g2 = (uint8_t)(g2 & (uint8_t)(t0 ^ i1));
      break;
      default: g1 = i1;
    }
  } while (i1 != 0);
  if (!0) {
    m0 = 0x20;
    if (m1 > 0) {
      t0 = g1;
    } else {
      ++g1;
    }
  }
  if (!t0) {
    t0 = i1;
    i2 = 0;
    do {
      g2 = (uint8_t)(0x20 - (uint8_t)(3 ^ t0));
    } while (++i2 < 3);
  } else {
    if (g2 > t0) {
      g2 = i2;
      t0 = g1;
    }
    i3 = (uint8_t)((t0 & 7) + 1);
    for (;;) {
      if (i3 == 0) return t0;
      ++t0;
      if (i3 == 9) {
        if (i3) {
          w0 = w1 ^ 0x0400;
        }
      }
      buf[i3 & 31] = 0xFF;
      i3--;
    }
    i3 = g2;
  }
  return (uint8_t)(buf[i2 & 31] + (uint8_t)(t0 | m1));
}
uint8_t f1(uint8_t a, uint8_t b) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 0x20;
  uint8_t *p = &m0;
  uint8_t i4 = 0;
  uint8_t i5 = 0;
  uint8_t i6 = 0;
  i4 = (uint8_t)((a & 7) + 1);
  for (;;) {
    if (i4 == 1) break;
    b = m1;
    buf[t0 & 31] = i4;
    i4--;
  }
  i5 = 3;
  if (!2) goto mid5;
  do {
    m1 = a;
    g0 = 5;
    *p = 0;
    mid5: g2 = 2;
  } while (--i5);
  i6 = (uint8_t)((t0 & 7) + 1);
  while (i6) {
    --i6;
    buf[a & 31] = i5;
  }
  if (!a) {
    if (m1 >= buf[t1 & 31]) {
      w0 = w1 ^ 0x0400;
      --a;
    }
  }
  return h1();
}
bool f2(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t i7 = 0;
  uint8_t i8 = 0;
  for (i7 = 0; i7 < 2; i7++) {
    a = m0;
    m0 = a;
  }
  i7 = a;
  m0 = b;
  if (c != 0x20) {
    i8 = 2;
    do {
      if (c >= 0x80) break;
      buf[c & 7] = (uint8_t)(c - i7);
      i7 = 120;
    } while (--i8);
  }
  return h1();
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  mix(f0());
  if (f0()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(0xFF, 174));
  if (f1(0xFF, 174)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f2(0x80, 63, 9));
  if (f2(0x80, 63, 9)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f0());
  if (f0()) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(9, 3));
  if (f1(9, 3)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f2(0x20, 196, 77));
  if (f2(0x20, 196, 77)) mix(1);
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
