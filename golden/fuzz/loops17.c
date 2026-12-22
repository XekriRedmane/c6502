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
[[c6502::preserves_x, c6502::preserves_y]] uint8_t f0(uint8_t a) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t *p = buf + 0;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  uint8_t i3 = 0;
  if (m0 == (uint8_t)(0 & a)) {
    p[a & 7] = g0;
  }
  i1 = 0;
  do {
    p[i1] = buf[i1 & 31];
    if (g1 < 0x7F) return p[t0 & 7];
    if (m1 != 141) break;
  } while (++i1 < 2);
  i2 = (uint8_t)((t0 & 7) + 1);
  if (2) goto mid2;
  do {
    if (g0 == 9) {
      g0 = 9;
    }
    m0 = i2;
    if (t0 < 2) goto out;
    mid2: s = t0;
    t0 = 0;
    g2 = s;
  } while (--i2);
  i3 = 2;
  for (;;) {
    if (i3 == 0) break;
    p[i3] = 0x7F;
    i3--;
  }
  out: return 1;
}
static int8_t f1(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t t1 = 3;
  uint8_t i4 = 0;
  if (c < t1) {
    g1 = c;
    buf[a & 31] = b;
  }
  i4 = 0;
  do {
    g0 = t0;
    if (g0 != 0) {
      if (a > 2) return 0;
      ++m0;
    }
  } while (++i4 < 9);
  i4 = t0;
  return h0(a);
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  mix(f0(3));
  if (f0(3)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(0x7F, 5, 0));
  if (f1(0x7F, 5, 0)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f0(3));
  if (f0(3)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(0xFF, 0, 2));
  if (f1(0xFF, 0, 2)) mix(1);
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
