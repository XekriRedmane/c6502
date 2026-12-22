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
void f0(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t t1 = 9;
  uint8_t *r = buf + 48;
  uint8_t *q = r;
  uint8_t i1 = 0;
  for (i1 = 0; i1 < 3; i1++) {
    if (c) return;
    m1 = buf[i1 & 31];
    if (b >= (uint8_t)(m1 | i1)) {
      a = m0;
    }
    t1 = 1;
  }
  {
    q = (uint8_t *)((uint16_t)r ^ 0x0200);
    *r = t0;
    *q = g1;
  }
  {
    h1();
    return;
  }
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  for (uint16_t i = 0; i < 0x0A00; i++) buf[i] = 0;
  f0(3, 0x7F, 0x20);
  mix(0);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  f0(5, 5, 13);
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
