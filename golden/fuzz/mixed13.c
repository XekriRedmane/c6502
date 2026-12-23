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
uint8_t g0 = 83;
[[c6502::zeropage]] uint8_t g1 = 18;
[[c6502::zeropage]] uint8_t g2 = 93;
uint16_t w0 = 9;
[[c6502::zeropage]] uint16_t w1 = 37;
uint32_t l0 = 16;
B24 b0 = 106;
static int8_t s0 = 111;
static int16_t s1 = 95;
static struct P9 e0 = {32, 45, 29, 62, 96};
[[c6502::zeropage]] static struct P3 e1 = {46, 55};
[[c6502::zeropage]] static struct P2 e2 = {15, 44};
[[c6502::zeropage]] uint64_t q0 = 57;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static uint16_t f0(uint8_t p0) {
int8_t v0 = (int8_t)(uint8_t)p0;
uint8_t v1 = a1[g0 & 7];
uint8_t i3 = 0;
if ((uint8_t)(0 + ae[g1 & 1].b) >= e0.a) {
al[p0 & 3] -= (uint32_t)(78 <= g0 ? (uint32_t)4294967295UL : (uint32_t)305419896UL);
switch ((uint8_t)((uint8_t)v1 & 15)) {
case 250: ++p0; break;
case 251: s0 = s0; break;
case 252: { int8_t t1 = e0.n; e0.n = v0; v0 = t1; }
g1 = e2.b; break;
default: ++ae[v1 & 1].a;
}
} else {
if (g2 > 2) {
{ int8_t t2 = ae[v1 & 1].n; ae[v1 & 1].n = v0; v0 = t2; }
if (0 > (uint8_t)(g0 & a0[p0 & 15])) {
--e2.b;
}
}
}
for (i3 = 131; i3 >= 0x80; i3--) {
switch ((uint8_t)((uint8_t)((uint8_t)(e1.a >> (e2.a & 7)) ^ (uint8_t)((b0 >> 8 * (uint8_t)((e2.a & 7) & 1)) & 112u)) & 15)) {
case 250: e2 = e2; 
case 251: e0 = (struct P9){(uint8_t)((uint8_t)(ae[i3 & 1].b >> (e2.a & 7)) ^ (uint8_t)(uint8_t)(q0 >> 1 * (uint8_t)((e2.a & 7) & 7))), (uint32_t)(l0 + l0), (int8_t)e1.a, as[1].w, (uint8_t)(142 | i3)}; break;
case 252: ++al[g1 & 3]; break;
case 253: { uint8_t t4 = e0.a; e0.a = v1; v1 = t4; } break;
case 254: { uint8_t t5 = v1; v1 = g1; g1 = t5; } break;
}
e0.a = (uint8_t)(a0[p0 & 15] + (uint8_t)(v1 + (uint8_t)(i3 & g1)));
}
{ int8_t t6 = e0.n; e0.n = v0; v0 = t6; }
return 48382u;
}

static uint8_t f1(uint8_t p0, uint8_t p1, struct P9 * p2) {
int8_t v0 = p2->n;
uint8_t *q = &p1;
int8_t i7 = 0;
e1 = (*(as + (g2 & 3)));
for (i7 = -2; i7 < 2; i7++) {
p1 = (uint8_t)~(uint8_t)(g2 - (uint8_t)(ae[1].a + as[w0 & 3].a));
}
e2.b = 180;
return (uint8_t)~(uint8_t)(7 & 0);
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
for (uint8_t i = 0; i < 16; i++) { mix((uint8_t)a0[i]); }
for (uint8_t i = 0; i < 8; i++) { mix((uint8_t)a1[i]); }
for (uint8_t i = 0; i < 8; i++) { mixw((uint16_t)aw[i]); }
for (uint8_t i = 0; i < 4; i++) { mixl((uint32_t)al[i]); }
for (uint8_t i = 0; i < 4; i++) { mix((uint8_t)as[i].a); mixw((uint16_t)as[i].w); }
for (uint8_t i = 0; i < 2; i++) { mix((uint8_t)ae[i].a); mixl((uint32_t)ae[i].l); mix((uint8_t)ae[i].n); mixw((uint16_t)ae[i].w); mix((uint8_t)ae[i].b); }
}
int main(void) {
{ uint16_t r0 = f0(as[g1 & 3].a); mixw((uint16_t)r0); }
dumpg();
{ uint8_t r1 = f1(3, ae[g0 & 1].b, &ae[g2 & 1]); mix((uint8_t)r1); }
{ uint16_t r2 = f0((uint8_t)(e0.a + e1.a)); mixw((uint16_t)r2); }
dumpg();
{ uint8_t r3 = f1((uint8_t)(128 + e0.b), (uint8_t)((uint16_t)128 * (uint16_t)103), &ae[g1 & 1]); mix((uint8_t)r3); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
