#include <stdint.h>
#include <stdbool.h>
struct S {
uint8_t a;
uint16_t b;
int8_t c;
uint8_t d[4];
};
[[c6502::zeropage]] uint8_t g0 = 1;
[[c6502::zeropage]] static uint8_t g1 = 7;
uint8_t g2;
uint8_t gc = 5;
[[c6502::zeropage]] uint16_t gw = 0x102;
int8_t sg = -3;
uint16_t w0 = 0x1234;
[[c6502::zeropage]] static uint16_t w1 = 0xFF;
struct S s0 = {1, 0x4567, -2, {1, 2, 3, 4}};
struct S sa[4];
uint8_t buf[64];
uint16_t wa[16];
int16_t ia[8];
[[c6502::preserves_x, c6502::preserves_y]] uint8_t h0(void) {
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
[[c6502::preserves_x]] static int8_t f0(uint16_t a0) {
uint8_t b0 = 0;
uint8_t tb = 0;
uint16_t tw = 0;
uint16_t x0 = w0;
uint16_t x1 = 1u;
uint8_t *bp = &g2;
int8_t k1 = 0;
if (!b0) {
++x0;
b0 = (uint8_t)(g1 | b0);
} k1 = 2;
do {
++b0;
if (((uint8_t)k1 ^ b0) & 0x80) {
ia[(uint8_t)k1 & 7] = (int16_t)x1;
} buf[(uint8_t)k1 & 31] |= (uint8_t)(s0.d[1] ^ 7);
b0 = 0xFF;
k1--;
} while (k1 >= 0);
if (b0) {
x0 = 0x8000u;
} if (2 > 7) {
sa[b0 & 3].b = (uint16_t)((uint16_t)(x1 + w0) & (uint16_t)g0);
} return 0;
}
uint8_t f1(void) {
uint8_t b0 = 0;
uint8_t tb = 0;
uint16_t tw = 0;
uint16_t x0 = 1u;
uint16_t x1 = 0xFF00u;
uint8_t b1 = s0.d[1];
uint8_t *bp = &sa[1].d[2];
uint8_t i2 = 0;
if ((int16_t)w0 > (int8_t)b1) {
h0();
} else {
tw = x0 + x1;
x0 = x1;
x1 = tw;
} i2 = 0;
while (i2 < 2) {
i2++;
if (i2 <= 1) continue;
if (s0.b > sa[i2 & 3].b) return 1;
buf[b1 & 31] = s0.a;
if ((uint8_t)(gc | 0x7F) != 0) return 1;
} if (!171) {
++x0;
} else {
x0 = (uint16_t)(w1 & w0);
} return 1;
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
  mixw((uint16_t)f0(0x100u));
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
  mixw((uint16_t)f1());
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
  mixw((uint16_t)f0(1u));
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
  mixw((uint16_t)f1());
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
