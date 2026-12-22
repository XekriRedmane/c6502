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
static uint8_t g0 = 65;
static uint8_t g1 = 117;
uint8_t g2 = 45;
[[c6502::zeropage]] static uint16_t w0 = 17;
uint16_t w1 = 96;
[[c6502::zeropage]] static uint32_t l0 = 102;
[[c6502::zeropage]] B24 b0 = 90;
int8_t s0 = 12;
[[c6502::zeropage]] static int16_t s1 = 42;
[[c6502::zeropage]] struct P9 e0 = {12, 45, 55, 40, 78};
[[c6502::zeropage]] static struct P3 e1 = {61, 56};
struct P2 e2 = {70, 1};
[[c6502::zeropage]] volatile static uint8_t vg = 107;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static uint8_t f0(uint16_t p0, uint8_t p1) {
struct P2 v0 = e2;
B24 i1 = 0;
uint8_t i2 = 0;
p0 = 257u;
if (s1 == s1) {
if ((uint8_t)e0.n & 0x40) {
g1 += g0;
--w1;
}
} else {
if (65535u != (uint16_t)(32767u - 256u)) {
e2.a = 3;
s1 = s1;
}
e0.w ^= 1u;
}
for (i1 = 261; i1 > 0xFE; i1--) {
if ((B40)((B40)0u - (B40)e1.a)) continue;
for (i2 = 0; i2 <= 2; i2++) {
if (!s1) {
aw[i2 & 7] = 30456u;
p0 = 1u;
} else {
if ((uint16_t)((uint16_t)(w0 - as[i2 & 3].w) + (uint16_t)(as[p1 & 3].w - as[w0 & 3].w)) != 32767u) {
if (!(uint16_t)((uint16_t)(ae[0].w + e0.w) + (uint16_t)(w1 | w0))) return 1;
s1 = s1;
}
{ uint16_t t3 = aw[p1 & 7]; aw[p1 & 7] = p0; p0 = t3; }
}
}
}
as[i2 & 3].w = (uint16_t)((uint16_t)(aw[vg & 7] << (v0.b & 7)) ^ (uint16_t)(uint8_t)(a0[g2 & 15] | v0.a));
out: return (uint8_t)(e0.b % (0 | 1));
}

uint16_t f1(int8_t p0) {
struct P6 v0 = (struct P6){l0, (uint16_t)(ae[g0 & 1].w & as[3].w)};
uint8_t i4 = 0;
e2 = e2;
s1 = s1;
for (i4 = 251; i4; i4++) {
v0.l = (uint32_t)~(uint32_t)16777215UL;
s1 = s1;
}
ae[w1 & 1].w ^= (uint16_t)((uint16_t)~w1 >> (g1 & 7));
return f0((uint16_t)(ae[i4 & 1].w + 32768u), (uint8_t)e0.w);
}

static bool f2(uint16_t p0, struct P3 p1) {
int16_t v0 = (int16_t)(uint16_t)(ae[vg & 1].w << (g2 & 7));
B24 i5 = 0;
uint8_t i6 = 0;
for (i5 = 261; i5 > 0xFE; i5--) {
p1 = p1;
e1 = e1;
}
for (i6 = 6; i6 != 0xFF; i6--) {
switch ((uint8_t)v0) {
case 0: p1.w = 41040u; break;
case 1: e0.l = (uint32_t)((uint32_t)((uint32_t)256UL + (uint32_t)(ae[vg & 1].l >> 5)) << ((uint8_t)(int16_t)aw[i6 & 7] & 7)); break;
case 2: s1 = (int16_t)3618u; break;
case 3: w0 = (uint16_t)(w1 << (187 & 7)); return (v0 <= (int16_t)e1.w);
case 4: e1 = (*(as + (2))); break;
case 5: v0 = (int16_t)(uint16_t)(e1.w >> 8);
if (!(int16_t)(uint16_t)i5) {
++vg;
{ int16_t t7 = s1; s1 = v0; v0 = t7; }
} break;
}
}
s1 = (int16_t)as[3].w;
out: return (e1.w == w0);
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
mix((uint8_t)vg);
for (uint8_t i = 0; i < 16; i++) { mix((uint8_t)a0[i]); }
for (uint8_t i = 0; i < 8; i++) { mix((uint8_t)a1[i]); }
for (uint8_t i = 0; i < 8; i++) { mixw((uint16_t)aw[i]); }
for (uint8_t i = 0; i < 4; i++) { mixl((uint32_t)al[i]); }
for (uint8_t i = 0; i < 4; i++) { mix((uint8_t)as[i].a); mixw((uint16_t)as[i].w); }
for (uint8_t i = 0; i < 2; i++) { mix((uint8_t)ae[i].a); mixl((uint32_t)ae[i].l); mix((uint8_t)ae[i].n); mixw((uint16_t)ae[i].w); mix((uint8_t)ae[i].b); }
}
int main(void) {
{ uint8_t r0 = f0((uint16_t)~e1.w, (uint8_t)~128); mix((uint8_t)r0); }
{ uint16_t r1 = f1((int8_t)e2.a); mixw((uint16_t)r1); }
dumpg();
{ bool r2 = f2(1000u, e1); mix((uint8_t)r2); }
dumpg();
{ uint8_t r3 = f0(33197u, vg); mix((uint8_t)r3); }
dumpg();
{ uint16_t r4 = f1(ae[1].n); mixw((uint16_t)r4); }
{ bool r5 = f2((uint16_t)(e0.w - 32767u), e1); mix((uint8_t)r5); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
