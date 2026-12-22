#include <stdint.h>
uint8_t g0 = 1, g1, buf[8];
uint8_t h(uint8_t a) { return a + g0; }
uint8_t f0(uint8_t p) {
  uint8_t a = 0, b = 0, c = 1, d = p;
  uint8_t fuel = 28;
 l0:
  if (!--fuel) return a;
  b = 0xFF;
  if (b >= 0xFF) goto l2;
  goto l1;
 l1:
  if (!--fuel) return a;
  a = 2;
  b ^= 1;
  b = b;
 l2:
  if (!--fuel) return a;
  b = a;
  b--;
  a ^= 1;
  if (a != 0x80) goto l0;
  if (a >= a) goto l0;
  goto l2;
  goto l1;
}
uint8_t f1(uint8_t p) {
  uint8_t a = 0x80, b = 2, c = 0xFF, d = p;
 l0:
  g0 = 0;
  if (c < a) goto l3;
  if (c != 0x80) goto l1;
  goto l2;
 l1:
  if (c != a) goto l1;
  if (a < a) goto l1;
  goto l3;
 l2:
  g1 = b;
  c = g0;
 l3:
 l4:
  goto l1;
}
uint8_t f2(uint8_t p) {
  uint8_t a = 0x80, b = 0xFF, c = 1, d = p;
  uint8_t fuel = 28;
 l0:
  if (!--fuel) return a;
  b = g0;
  b = a;
  b = a;
 l1:
  if (!--fuel) return b;
  b++;
  if (a != 0) goto l1;
  if (b >= a) goto l0;
 l2:
  if (!--fuel) return b;
  b = 0xFF;
  a = 0x80;
 l3:
  if (!--fuel) return a;
  b = g0;
  if (a == 1) goto l1;
  goto l3;
  return a;
}
unsigned acc = 1;
void mix(uint8_t v) { acc = acc * 5 + v + (acc >> 9); }
int main(void) {
  mix(f0(0));
  mix(g0);
  mix(g1);
  mix(f2(0));
  mix(g0);
  mix(g1);
  mix(f0(0x80));
  mix(g0);
  mix(g1);
  mix(f2(0xFF));
  mix(g0);
  mix(g1);
  for (uint8_t i = 0; i < 8; i++) mix(buf[i]);
  return acc & 0x7FFF;
}
