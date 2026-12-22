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
[[c6502::preserves_y]] uint8_t f0(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t t1 = 9;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i1 = 0;
  i1 = (uint8_t)((a & 7) + 1);
  do {
    --i1;
    buf[i1 & 31] = b;
    ++g0;
    if (g0 != 1) return 0 >> (t0 & 7);
  } while (i1 != 0);
  i1 = t0;
  --g2;
  a = 5;
  return h1();
}
int8_t f1(void) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t t1 = 5;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = &t0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  if (!(uint8_t)(0 + 0)) {
    m0 = 0;
  }
  for (i2 = 0; i2 < 4; i2++) {
    *p = (uint8_t)(0x7F + t0);
  }
  i2 = g0;
  if (t1 < 1) {
    i3 = 6;
    do {
      --i3;
      *p = *p;
      if (!0xFF) {
        if (i2 > m0) continue;
      }
      m0 = 1;
      if (g2 == 0) {
        if (m0 == g1) {
          if (t0 >= 0x20) return 0;
        } else {
          m1 = i3;
        }
      }
    } while (i3 != 0);
  }
  switch (t0 & 7) {
    case 0: g0 = i2;
    case 1: if (t0) {
      if ((uint16_t)r < 0x5700) r += 0x0100;
    } else {
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
      s = i2;
      i2 = t0;
      t0 = s;
    }
    case 2: *p = t0;
    break;
    case 3: if (g0 < 0x7F) {
      ++m1;
      g0 = i2;
    } else {
      i2 = g0;
    }
    break;
    case 4: if (!0x80) {
      g1 = i2;
      s = t1;
      t1 = m1;
      g2 = s;
    } else {
      ++g0;
    }
    return h0(1);
    case 5: buf[t1 & 7] = i3;
    break;
    default: --m1;
  }
  return f0(g2, m1, 9);
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  mix(f0(0, 0x80, 0));
  if (f0(0, 0x80, 0)) mix(1);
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
  mix(f0(0x80, 3, 0x80));
  if (f0(0x80, 3, 0x80)) mix(1);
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
