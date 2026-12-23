#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef unsigned _BitInt(12) B12;
typedef unsigned _BitInt(24) B24;
typedef unsigned _BitInt(40) B40;
typedef _BitInt(20) I20;
struct P1 { uint8_t a; };
struct P2 { uint8_t a; uint8_t b; };
struct P3 { uint8_t a; uint16_t w; };
struct P4 { uint16_t w; uint16_t v; };
struct P6 { uint32_t l; uint16_t w; };
struct P9 { uint8_t a; uint32_t l; int8_t n; uint16_t w; uint8_t b; };
[[c6502::zeropage]] uint8_t g0 = 107;
uint8_t g1 = 99;
[[c6502::zeropage]] uint8_t g2 = 6;
static uint16_t w0 = 47;
uint16_t w1 = 48;
[[c6502::zeropage]] uint32_t l0 = 31;
[[c6502::zeropage]] static B24 b0 = 27;
static int8_t s0 = 23;
int16_t s1 = 97;
struct P9 e0 = {79, 79, 56, 16, 16};
struct P3 e1 = {26, 99};
static struct P2 e2 = {21, 37};
uint64_t q0 = 69;
volatile uint8_t vg = 88;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static uint16_t f0(int32_t p0) {
uint8_t v0 = e2.b;
volatile uint8_t vv = e0.b;
uint16_t i2 = 0;
uint32_t i3 = 0;
uint16_t i4 = 0;
switch ((uint8_t)(171 & 15)) {
case 1: { int8_t t1 = s0; s0 = ae[vg & 1].n; ae[vg & 1].n = t1; } 
case 2: q0 = (uint64_t)(q0 & (uint64_t)((uint64_t)4294967295UL ^ (uint64_t)ae[g2 & 1].l)); break;
case 4: ae[vg & 1].l = (uint32_t)((uint32_t)((uint32_t)(ae[w1 & 1].l - (uint32_t)1UL) | e0.l) << ((uint8_t)(B24)255UL & 7)); break;
case 5: p0 = p0; break;
case 6: q0 -= q0; break;
}
for (i2 = 254; i2 < 260; i2++) {
i3 = 251;
while (i3 < 260) {
i3++;
if (p0 <= (int32_t)(uint32_t)16777215UL) {
b0 |= (B24)256UL;
}
}
i4 = 1;
do {
e1 = e1;
{ uint32_t t5 = ae[w1 & 1].l; ae[w1 & 1].l = l0; l0 = t5; }
i4--;
} while (i4);
}
e0 = (*(ae + (g1 & 1)));
return (uint16_t)s1;
}

uint8_t f1(uint8_t p0) {
uint16_t v0 = (uint16_t)(w0 ^ (uint16_t)(aw[w1 & 7] - as[p0 & 3].w));
uint8_t i6 = 0;
if (!p0) return g2;
e0.l += (uint32_t)336767715UL;
e1 = (struct P3){(uint8_t)(234 - 43), e0.w};
for (i6 = 129; i6 >= 0x80; i6--) {
if (255 > 154) {
++g0;
} else {
++q0;
}
ae[i6 & 1].n = (int8_t)2;
}
{ uint16_t t7 = ae[g0 & 1].w; ae[g0 & 1].w = v0; v0 = t7; }
g2 = f1((uint8_t)(p0 - 1));
e1 = (*(as + (2)));
return e0.a;
}
uint16_t acc = 1;
void mix(uint8_t v) { acc = (uint16_t)(acc * 5u + v + (acc >> 9)); }
void mixw(uint16_t v) { mix((uint8_t)v); mix((uint8_t)(v >> 8)); }
void mixl(uint32_t v) { mixw((uint16_t)v); mixw((uint16_t)(v >> 16)); }
void dumpg(void) {
mix((uint8_t)g0);
mix((uint8_t)g1);
mix((uint8_t)g2);
mixw((uint16_t)w0);
mixw((uint16_t)w1);
mixl((uint32_t)l0);
mixl((uint32_t)b0);
mix((uint8_t)s0);
mixw((uint16_t)s1);
mix((uint8_t)e0.a); mixl((uint32_t)e0.l); mix((uint8_t)e0.n); mixw((uint16_t)e0.w); mix((uint8_t)e0.b);
mix((uint8_t)e1.a); mixw((uint16_t)e1.w);
mix((uint8_t)e2.a); mix((uint8_t)e2.b);
mixl((uint32_t)q0); mixl((uint32_t)(q0 >> 16));
mix((uint8_t)vg);
for (uint8_t i = 0; i < 16; i++) { mix((uint8_t)a0[i]); }
for (uint8_t i = 0; i < 8; i++) { mix((uint8_t)a1[i]); }
for (uint8_t i = 0; i < 8; i++) { mixw((uint16_t)aw[i]); }
for (uint8_t i = 0; i < 4; i++) { mixl((uint32_t)al[i]); }
for (uint8_t i = 0; i < 4; i++) { mix((uint8_t)as[i].a); mixw((uint16_t)as[i].w); }
for (uint8_t i = 0; i < 2; i++) { mix((uint8_t)ae[i].a); mixl((uint32_t)ae[i].l); mix((uint8_t)ae[i].n); mixw((uint16_t)ae[i].w); mix((uint8_t)ae[i].b); }
}
int main(void) {
{ uint16_t r0 = f0((int32_t)(uint32_t)256UL); mixw((uint16_t)r0); }
dumpg();
{ uint8_t r1 = f1(3); mix((uint8_t)r1); }
{ uint16_t r2 = f0((int32_t)ae[w0 & 1].l); mixw((uint16_t)r2); }
{ uint8_t r3 = f1(0); mix((uint8_t)r3); }
dumpg();
return acc & 0x7FFF;
}
