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
static void f0(void) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t *p = buf + 1;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  if (g1 != 0x80) {
    g2 = 0xFF;
    if (!g1) {
      if ((uint8_t)(t0 | t0)) {
        p[t0 & 7] = t0;
      } else {
        buf[t0 & 7] = t0;
      }
    }
  } else {
    t0 = g2;
    p[t0 & 7] = (uint8_t)(t0 + m1);
  }
  for (i1 = 0; i1 < 4; i1++) {
    if (i1) {
      if (!0x7F) return;
      if (g1) {
        h0(g0);
        return;
      }
    } else {
      if (i1 < 1) continue;
      if (0) break;
    }
  }
  if (t0) {
    i2 = 0;
    do {
      if (!p[t0 & 7]) goto out;
      g1 = 1;
      m1 = 3;
      if (t0 == 1) break;
    } while (++i2 < 4);
  }
  if (m1 < 1) {
    if (t0 >= g1) {
      t0 = t0;
    }
    i3 = 8;
    if (!0) goto mid3;
    do {
      g1 = i3;
      {
        q = (uint8_t *)((uint16_t)r ^ 0x0200);
        *r = t0;
        *q = g1;
      }
      if (m1 > g0) goto out;
      if (i3) return;
      mid3: g0 = i3;
    } while (--i3);
  } else {
    --m0;
    if (g1 >= 0x7F) {
      buf[t0 & 7] = 1;
      if ((uint16_t)r < 0x5700) r += 0x0100;
    }
  }
  out: {
    h0(g1);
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
  f0();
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
