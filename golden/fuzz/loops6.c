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
void f0(void) {
  uint8_t t0 = g1;
  uint8_t s;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  m1 = t0;
  i1 = 9;
  do {
    --i1;
    ++t0;
  } while (i1 != 0);
  i1 = buf[i1 & 31];
  i2 = 4;
  do {
    m0 = i1;
    w0 = w1 | 0x0200;
    m1 = i1;
  } while (--i2);
  return;
}
[[c6502::preserves_y]] static int8_t f1(uint8_t a, uint8_t b) {
  uint8_t t0 = 0;
  uint8_t s;
  uint8_t t1 = 0x7F;
  uint8_t *p = buf + 16;
  uint8_t i3 = 0;
  uint8_t i4 = 0;
  uint8_t i5 = 0;
  i3 = 1;
  for (;;) {
    if (i3 == 1) return h1();
    if (a > 5) {
      m0 = p[i3 & 7];
    }
    s = t1;
    t1 = m0;
    g0 = s;
    if (!b) {
      if (!buf[b & 31]) {
        buf[t1 & 7] = (uint8_t)(t0 & i3);
        m0 = t0;
      } else {
        w1 += t1;
      }
    }
    i3--;
  }
  i4 = (uint8_t)((t1 & 7) + 1);
  for (;;) {
    if (i4 == 0) break;
    for (i5 = 0; i5 < 2; i5++) {
      p[t1 & 7] = 0;
      s = t1;
      t1 = a;
      a = s;
      g1 = t0;
    }
    i5 = a;
    g0 = b;
    m0 = 2;
    i4--;
  }
  i4 = b;
  return m0;
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  f0();
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(0x7F, 149));
  if (f1(0x7F, 149)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  f0();
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f1(2, 0));
  if (f1(2, 0)) mix(1);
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
