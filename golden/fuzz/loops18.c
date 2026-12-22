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
[[c6502::preserves_x]] uint8_t f0(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t t1 = 2;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 3;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  i1 = (uint8_t)((c & 7) + 1);
  do {
    --i1;
    m0 = p[i1 & 7];
    if (!m0) goto out;
  } while (i1 != 0);
  switch (t0 & 7) {
    case 0: p[c & 7] = c;
    break;
    case 1: g1 = b;
    break;
    case 2: buf[t0 & 31] = i1;
    break;
    case 3: if (m1 < 0) {
      if (m0) {
        m0 = p[t0 & 7];
      }
      if (i1) {
        buf[c & 7] = (uint8_t)(t1 & t1);
        s = t1;
        t1 = t0;
        t0 = s;
      } else {
        m0 = c;
        buf[t0 & 7] = buf[b & 31];
      }
    } else {
      --t0;
    }
    break;
    case 4: if ((uint16_t)r < 0x5700) r += 0x0100;
    return (uint8_t)(0 | 1);
    case 5: if (g2) {
      if (c < 0x20) {
        g0 = c;
        s = a;
        a = t1;
        t1 = s;
      } else {
        m0 = i1;
        --c;
      }
      p[t0 & 7] = a;
    } else {
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
    }
    return h0(0x80);
    default: p[t1 & 7] = t0;
  }
  i2 = 8;
  for (;;) {
    if (i2 == 0) return h0(g2);
    i3 = (uint8_t)((c & 7) + 1);
    do {
      --i3;
      g0 = 2;
      t1 = 9;
      t0 = 3;
    } while (i3 != 0);
    i2--;
  }
  out: return h0(0x20);
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  mix(f0(2, 1, 0));
  if (f0(2, 1, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f0(0, 127, 0xFF));
  if (f0(0, 127, 0xFF)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  for (uint16_t i = 48; i < 0x0A00; i += 256) mix(buf[i]);
  return acc & 0x7FFF;
}
