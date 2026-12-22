#include <stdint.h>
uint8_t g0 = 1, g1, buf[8];
uint8_t h(uint8_t a) { return a + g0; }
uint8_t f0(uint8_t p) {
  uint8_t a = 0x80, b = 0, c = 0xFF, d = p;
 l0:
  c = 1;
  goto l6;
 l1:
  b = h(a);
  if (a == 0xFF) goto l3;
  if (b != b) goto l1;
 l2:
 l3:
  a++;
  a = 1;
  a++;
  goto l1;
 l4:
  a--;
  if (b == a) goto l3;
  goto l1;
 l5:
  buf[a & 7] = b;
  g0 = 0;
  if (c < 1) goto l2;
  if (b < c) goto l5;
  goto l3;
 l6:
  c++;
  g1 = a;
  buf[a & 7] = b;
  return b;
  for (;;) ;
}
uint8_t f1(uint8_t p) {
  uint8_t a = 0, b = 1, c = 0x80, d = p;
 l0:
  a--;
  if (c < d) goto l1;
 l1:
  if (c < 0) goto l1;
  if (a != a) goto l1;
  goto l1;
}
uint8_t f2(uint8_t p) {
  uint8_t a = 2, b = 2, c = 2, d = p;
 l0:
  a++;
  if (a >= 1) goto l5;
  if (a == 0x80) goto l4;
 l1:
 l2:
  a ^= 1;
  a++;
 l3:
  if (a != 1) goto l5;
  return a;
 l4:
  a++;
  buf[a & 7] = a;
  a = g0;
  if (a >= 0x80) goto l1;
 l5:
  buf[a & 7] = a;
  g1 = a;
  a = g0;
  goto l4;
  for (;;) ;
}
unsigned acc = 1;
void mix(uint8_t v) { acc = acc * 5 + v + (acc >> 9); }
int main(void) {
  for (uint8_t i = 0; i < 8; i++) mix(buf[i]);
  return acc & 0x7FFF;
}
