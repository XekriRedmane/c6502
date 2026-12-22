#include <stdint.h>
#include <stdbool.h>
uint8_t g0 = 1;
uint8_t g1 = 7, g2;
[[c6502::zeropage]] static uint8_t m0 = 3;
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
[[c6502::preserves_x]] bool f0(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t *p = &t0;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  if (g0 == b) {
    if (g1 == 5) {
      w1 += 1;
      g0 = a;
    }
    ++m1;
  }
  i1 = (uint8_t)((a & 7) + 1);
  if (t0 != 0x20) goto mid1;
  do {
    i2 = 2;
    for (;;) {
      if (i2 == 1) break;
      --b;
      c = m1;
      g0 = 0;
      i2--;
    }
    g0 = *p;
    mid1: --m1;
  } while (--i1);
  return t0;
}
[[c6502::preserves_x]] uint8_t f1(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t i3 = 0;
  uint8_t i4 = 0;
  i3 = (uint8_t)((a & 7) + 1);
  while (i3) {
    --i3;
    m0 = 3;
    m1 = 0;
    w1 += i3;
  }
  i3 = 0;
  if (0) {
    i4 = 1;
    for (;;) {
      if (i4 == 0) return h0(i3);
      m0 = b;
      i4--;
    }
  }
  return (uint8_t)(b - (uint8_t)(b + c));
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  mix(f0(9, 0, 5));
  if (f0(9, 0, 5)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(0x20, 0x80, 0x80));
  if (f1(0x20, 0x80, 0x80)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f0(0x20, 9, 3));
  if (f0(0x20, 9, 3)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(0x20, 1, 9));
  if (f1(0x20, 1, 9)) mix(1);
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
