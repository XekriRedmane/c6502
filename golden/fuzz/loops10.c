#include <stdint.h>
#include <stdbool.h>
[[c6502::zeropage]] uint8_t g0 = 1;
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
static char f0(uint8_t a, uint8_t b, uint8_t c) {
  uint8_t t0 = 7;
  uint8_t s;
  uint8_t *p = buf + 16;
  uint8_t i1 = 0;
  uint8_t i2 = 0;
  i1 = 4;
  do {
    if (i1 < g1) break;
    b = b;
    a = b;
  } while (--i1);
  i2 = 4;
  if (m0 >= buf[b & 31]) goto mid2;
  do {
    g1 = a;
    if (m0 < 0) return h1();
    g1 = t0;
    mid2: g1 = c;
  } while (--i2);
  return h1();
}
unsigned acc = 1;
void mix(uint8_t v) {
  acc = acc * 5 + v + (acc >> 9);
}
int main(void) {
  mix(f0(0, 2, 0x80));
  if (f0(0, 2, 0x80)) mix(1);
  mix(g0);
  mix(g1);
  mix(g2);
  mix(m0);
  mix(m1);
  mix(w0);
  mix(w0 >> 8);
  mix(w1);
  mix(f0(0, 9, 3));
  if (f0(0, 9, 3)) mix(1);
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
