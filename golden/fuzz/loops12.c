#include <stdint.h>
uint8_t g0 = 1, g1, buf[8];
uint8_t h(uint8_t a) { return a + g0; }
uint8_t f0(uint8_t p) {
  uint8_t a = 1, b = 0xFF, c = 0, d = p;
  uint8_t fuel = 37;
 l0:
  if (!--fuel) return b;
  b ^= 1;
  g0 = 1;
  c = 0x80;
 l1:
  if (!--fuel) return b;
  b--;
  return a;
 l2:
  if (!--fuel) return a;
  c = g0;
  a = 0;
  if (c != 1) goto l3;
  if (b == b) goto l1;
  return c;
 l3:
  if (!--fuel) return c;
  c = 0x80;
  return a;
 l4:
  if (!--fuel) return b;
  g0 = 0xFF;
  g0 = 0xFF;
  c = 0;
 l5:
  if (!--fuel) return c;
  buf[b & 7] = c;
  g1 = b;
  goto l2;
 l6:
  if (!--fuel) return b;
  g0 = 0x80;
  a = 0xFF;
  if (a == 0xFF) goto l5;
  goto l3;
  goto l1;
}
uint8_t f1(uint8_t p) {
  uint8_t a = 0, b = 2, c = 0, d = p;
  uint8_t fuel = 39;
 l0:
  if (!--fuel) return b;
  buf[b & 7] = a;
  buf[b & 7] = a;
  if (b >= 0xFF) goto l2;
 l1:
  if (!--fuel) return b;
  a ^= 1;
  if (b != 1) goto l2;
  if (a == 2) goto l1;
  goto l0;
 l2:
  if (!--fuel) return a;
  buf[a & 7] = a;
  return a;
}
uint8_t f2(uint8_t p) {
  uint8_t a = 0xFF, b = 2, c = 2, d = p;
 l0:
  b ^= 1;
  g0 = 0;
  buf[c & 7] = d;
  if (b < d) goto l1;
  if (a == 0) goto l0;
  return c;
 l1:
  b--;
  b = g0;
  d = 0x80;
  if (c == b) goto l1;
  if (a >= 0xFF) goto l2;
  return c;
 l2:
  b = 1;
  a = 0;
  d = h(b);
  if (a < 0xFF) goto l1;
  goto l2;
  for (;;) ;
}
unsigned acc = 1;
void mix(uint8_t v) { acc = acc * 5 + v + (acc >> 9); }
int main(void) {
  mix(f0(0x80));
  mix(g0);
  mix(g1);
  mix(f1(0x80));
  mix(g0);
  mix(g1);
  mix(f0(0));
  mix(g0);
  mix(g1);
  mix(f1(1));
  mix(g0);
  mix(g1);
  for (uint8_t i = 0; i < 8; i++) mix(buf[i]);
  return acc & 0x7FFF;
}
