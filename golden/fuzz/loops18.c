#include <stdint.h>
#include <stdbool.h>
struct S {
uint8_t a;
uint16_t b;
int8_t c;
uint8_t d[4];
};
uint8_t g0 = 1;
static uint8_t g1 = 7;
uint8_t g2;
[[c6502::zeropage]] uint8_t gc = 5;
[[c6502::zeropage]] uint16_t gw = 0x102;
int8_t sg = -3;
uint16_t w0 = 0x1234;
static uint16_t w1 = 0xFF;
struct S s0 = {1, 0x4567, -2, {1, 2, 3, 4}};
struct S sa[4];
uint8_t buf[64];
uint16_t wa[16];
int16_t ia[8];
[[c6502::preserves_x]] uint8_t h0(void) {
g1 += gc;
w0 += gw;
return g0;
}
static uint16_t h1(uint16_t v) {
uint16_t t = 0;
for (uint8_t i = 3;
i;
i--) {
t += v ^ wa[i];
wa[i] = t;
} g0 ^= gc;
return t;
}
uint16_t f0(uint8_t a0, uint8_t a1, uint8_t a2) {
uint8_t b0 = 0;
uint8_t tb = 0;
uint16_t tw = 0;
uint16_t x0 = w0;
uint16_t x1 = 0xFF00u;
uint8_t b1 = a0;
uint8_t *bp = &g2;
uint8_t *p1 = buf;
 p1 = buf;
while (p1 < buf + 24) {
x1 = x1;
++x1;
p1 += 4;
} sa[a2 & 3].b -= x0;
--a0;
return 0;
}
uint8_t f1(uint16_t a0, uint16_t a1, uint16_t a2) {
uint8_t b0 = 7;
uint8_t tb = 0;
uint16_t tw = 0;
uint16_t x0 = 1u;
uint16_t x1 = 1u;
uint8_t *bp = &b0;
int16_t l2 = 0;
w1 = a2;
l2 = 259;
while (l2 > 250) {
a2 = (uint16_t)b0;
--b0;
if (((uint8_t)(a2 >> 8) ^ 3) & 0x80) break;
l2 -= 3;
}  return 0;
}
unsigned acc = 1;
void mix(uint8_t v) {
acc = acc * 5 + v + (acc >> 9);
}
void mixw(uint16_t v) {
mix((uint8_t)v);
mix((uint8_t)(v >> 8));
}
int main(void) {
  mixw((uint16_t)f0(7, 0x20, 0x80));
  mix(g0);
mix(g1);
mix(g2);
mix(gc);
mixw(gw);
mix((uint8_t)sg);
mixw(w0);
mixw(w1);
  mix(s0.a);
mixw(s0.b);
mix((uint8_t)s0.c);
mix(s0.d[1]);
  mixw((uint16_t)f1(0u, 0xFFFFu, 0x7FFFu));
  mix(g0);
mix(g1);
mix(g2);
mix(gc);
mixw(gw);
mix((uint8_t)sg);
mixw(w0);
mixw(w1);
  mix(s0.a);
mixw(s0.b);
mix((uint8_t)s0.c);
mix(s0.d[1]);
  mixw((uint16_t)f0(3, 2, 1));
  mix(g0);
mix(g1);
mix(g2);
mix(gc);
mixw(gw);
mix((uint8_t)sg);
mixw(w0);
mixw(w1);
  mix(s0.a);
mixw(s0.b);
mix((uint8_t)s0.c);
mix(s0.d[1]);
  mixw((uint16_t)f1(0xFFu, 1u, 0x8000u));
  mix(g0);
mix(g1);
mix(g2);
mix(gc);
mixw(gw);
mix((uint8_t)sg);
mixw(w0);
mixw(w1);
  mix(s0.a);
mixw(s0.b);
mix((uint8_t)s0.c);
mix(s0.d[1]);
  for (uint8_t i = 0;
i < 64;
i++) mix(buf[i]);
  for (uint8_t i = 0;
i < 16;
i++) mixw(wa[i]);
  for (uint8_t i = 0;
i < 8;
i++) mixw((uint16_t)ia[i]);
  for (uint8_t i = 0;
i < 4;
i++) {
mix(sa[i].a);
mixw(sa[i].b);
mix(sa[i].d[2]);
}
  return acc & 0x7FFF;
}
