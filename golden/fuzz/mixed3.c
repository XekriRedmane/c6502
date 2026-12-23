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
[[c6502::zeropage]] uint8_t g0 = 60;
[[c6502::zeropage]] static uint8_t g1 = 1;
uint8_t g2 = 70;
static uint16_t w0 = 91;
[[c6502::zeropage]] static uint16_t w1 = 107;
uint32_t l0 = 81;
B24 b0 = 81;
[[c6502::zeropage]] int8_t s0 = 49;
[[c6502::zeropage]] int16_t s1 = 99;
struct P9 e0 = {97, 75, 5, 38, 99};
static struct P3 e1 = {60, 76};
[[c6502::zeropage]] static struct P2 e2 = {54, 50};
volatile static uint8_t vg = 112;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
struct P2 f0(void) {
uint16_t v0 = (uint16_t)~w1;
uint16_t v1 = ae[g2 & 1].w;
uint8_t i3 = 0;
if ((uint8_t)((uint8_t)(e2.a - ae[1].b) | (uint8_t)(ae[g1 & 1].b + g1)) >= 44) {
switch ((uint8_t)((uint8_t)(g1 + (uint8_t)ae[v0 & 1].b) & 15)) {
case 0: { int8_t t1 = s0; s0 = ae[g1 & 1].n; ae[g1 & 1].n = t1; } break;
case 1: e2.b = e0.a; return e2;
case 2: s0 = (int8_t)g2; break;
case 3: e2 = e2; break;
case 4: s0 = ae[vg & 1].n; break;
case 5: ae[g2 & 1].n = (int8_t)(uint8_t)(uint8_t)~g2; 
}
if ((uint8_t)(127 + (uint8_t)~ae[vg & 1].b)) {
a0[g2 & 15] = a1[w1 & 7];
if ((uint8_t)~3 >= 186) {
e2 = e2;
e0 = e0;
}
}
}
{ int8_t t2 = s0; s0 = s0; s0 = t2; }
for (i3 = 0; i3 != 8; i3 += 2) {
{ uint8_t t4 = e0.a; e0.a = ae[i3 & 1].b; ae[i3 & 1].b = t4; }
switch ((uint8_t)(e2.b & 15)) {
case 251: e2 = (struct P2){(uint8_t)e0.a, e0.a}; break;
case 252: { uint8_t t5 = a0[i3 & 15]; a0[i3 & 15] = e0.b; e0.b = t5; } break;
default: ++g2;
}
}
{ uint8_t t6 = g1; g1 = e2.b; e2.b = t6; }
return (struct P2){(uint8_t)as[i3 & 3].a, e2.b};
}

static struct P2 f1(void) {
uint8_t v0 = 2;
uint8_t *q = &v0;
uint16_t i7 = 0;
q = &g1;
i7 = 253;
do {
if (!1) {
(*q) += (*q);
} else {
{ int8_t t8 = e0.n; e0.n = s0; s0 = t8; }
}
switch ((uint8_t)((uint8_t)~v0 & 15)) {
case 1: v0 = a0[vg & 15]; break;
case 3: e1.a &= (uint8_t)((int8_t)e1.a < (int8_t)a1[3] ? 127 : (uint8_t)(v0 + g0)); break;
case 4: e2 = e2; break;
case 5: { int8_t t9 = ae[g0 & 1].n; ae[g0 & 1].n = ae[g0 & 1].n; ae[g0 & 1].n = t9; }
ae[w1 & 1].b = (uint8_t)(uint8_t)(g2 & 0x40 ? a0[g1 & 15] : (uint8_t)(a1[7] ^ v0)); break;
case 6: { int8_t t10 = s0; s0 = e0.n; e0.n = t10; }
if (ae[v0 & 1].b != 155) {
e0.a = 226;
e1 = e1;
} break;
default: ae[v0 & 1].b += v0;
}
i7++;
} while (i7 < 260);
e1 = e1;
return e2;
}

static struct P2 f2(void) {
struct P3 v0 = e1;
struct P3 *q = &v0;
uint32_t i11 = 0;
B12 i12 = 0;
e2 = (struct P2){e2.a, 193};
for (i11 = 0; i11 != 320; i11 += 0x40) {
s0 = (int8_t)(uint8_t)(uint8_t)g0;
for (i12 = 0; i12 != 7; i12++) {
--as[g2 & 3].a;
}
}
e1 = (*(as + (g1 & 3)));
return (struct P2){e0.a, 7};
}

struct P2 f3(void) {
uint8_t v0 = (uint8_t)(g2 & (uint8_t)(a1[vg & 7] >> (g0 & 7)));
uint8_t v1 = (uint8_t)((uint8_t)(e0.a >> (v0 & 7)) & (uint8_t)(e2.a ^ e2.a));
B24 i13 = 0;
if ((uint8_t)((uint8_t)(g1 >> 3) ^ (uint8_t)(ae[v0 & 1].b | v1)) < 7) {
e0 = (*(ae + (1)));
}
for (i13 = 262; i13 > 0xFE; i13--) {
{ int8_t t14 = ae[0].n; ae[0].n = e0.n; e0.n = t14; }
}
{ int8_t t15 = e0.n; e0.n = s0; s0 = t15; }
out: return e2;
}

static struct P2 (*const tab[4])(void) = {f0, f1, f2, f3};

static uint8_t f4(uint8_t p0, struct P3 * p1) {
uint8_t v0 = p1->a;
struct P9 v1 = (struct P9){21, (uint32_t)(ae[p0 & 1].l & l0), (int8_t)e2.b, 255u, v0};
B12 i16 = 0;
B24 i17 = 0;
if (!p0) return (uint8_t)s1;
for (i16 = 0; i16 != 1; i16++) {
if ((!ae[vg & 1].n) || (!(uint8_t)e0.a)) {
p1->a += as[p0 & 3].a;
}
}
i17 = 257;
while (i17 < 260) {
i17++;
if (60402u < 2u) {
ae[g0 & 1].n = (int8_t)(uint8_t)e0.b;
}
}
w0 = (uint16_t)((uint16_t)~w1 ^ (uint16_t)e1.a);
g1 = f4((uint8_t)(p0 - 1), &as[v0 & 3]);
e2 = e2;
out: return g0;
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
{ struct P2 r0 = f0(); mix((uint8_t)r0.a); mix((uint8_t)r0.b); }
{ struct P2 r1 = f1(); mix((uint8_t)r1.a); mix((uint8_t)r1.b); }
{ struct P2 r2 = f2(); mix((uint8_t)r2.a); mix((uint8_t)r2.b); }
{ struct P2 r3 = f3(); mix((uint8_t)r3.a); mix((uint8_t)r3.b); }
dumpg();
{ uint8_t r4 = f4(2, &e1); mix((uint8_t)r4); }
{ struct P2 r5 = f0(); mix((uint8_t)r5.a); mix((uint8_t)r5.b); }
dumpg();
{ struct P2 r6 = f1(); mix((uint8_t)r6.a); mix((uint8_t)r6.b); }
dumpg();
{ struct P2 r7 = f2(); mix((uint8_t)r7.a); mix((uint8_t)r7.b); }
{ struct P2 r8 = f3(); mix((uint8_t)r8.a); mix((uint8_t)r8.b); }
dumpg();
{ uint8_t r9 = f4(1, &e1); mix((uint8_t)r9); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
