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
[[c6502::preserves_y]] uint8_t f0(uint8_t a, uint8_t b) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  i1 = 2;
  do {
    --i1;
    if (m0 < 0x80) {
      if (a) continue;
      if (g1 != 9) return 0;
    }
    buf[i1] = b;
    if (!i1) {
      if (!5) break;
      if (g1 == 0x20) break;
    } else {
      buf[a & 7] = m0;
      if (b == t0) {
        if (g1 > 3) return g2;
        g0 = t0;
      } else {
        if (m1 == t0) goto out;
      }
    }
  } while (i1 != 0);
  i1 = (uint8_t)(0x20 - g1);
  for (i2 = 0; i2 < 4; i2++) {
    m1 = b;
    m0 = b;
    s = t0;
    t0 = i1;
    i1 = s;
  }
  out: return 0;
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  mix(f0(0, 0));
  if (f0(0, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(f0(0, 9));
  if (f0(0, 9)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  for (uint8_t i = 0; i < 40; i++) mix(buf[i]);
  for (uint16_t i = 48; i < 0x0A00; i += 256) mix(buf[i]);
  return acc & 0x7FFF;
}
