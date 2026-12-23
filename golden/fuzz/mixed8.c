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
uint8_t g0 = 90;
uint8_t g1 = 17;
[[c6502::zeropage]] static uint8_t g2 = 26;
[[c6502::zeropage]] static uint16_t w0 = 3;
static uint16_t w1 = 58;
uint32_t l0 = 73;
static B24 b0 = 11;
int8_t s0 = 97;
[[c6502::zeropage]] static int16_t s1 = 34;
struct P9 e0 = {48, 92, 14, 84, 33};
static struct P3 e1 = {49, 79};
static struct P2 e2 = {84, 7};
uint64_t q0 = 88;
volatile uint8_t vg = 115;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static struct P3 f0(void) {
int8_t v0 = (int8_t)(uint8_t)(g2 + g2);
uint8_t v1 = 128;
volatile uint8_t vv = v1;
B24 i1 = 0;
e1 = (struct P3){(uint8_t)(B40)((B40)305419896UL - (B40)3558142558UL), (uint16_t)(w1 + aw[w1 & 7])};
i1 = 260;
do {
switch (g0) {
case 0: e2.b = (uint8_t)((uint8_t)((uint8_t)(0 + a1[v1 & 7]) - (uint8_t)(vv & e0.b)) + (uint8_t)((uint8_t)(e1.a - vg) & 3)); break;
case 1: ae[v1 & 1].n = v0; 
case 2: e1.w = aw[5];
if ((B12)246UL != (B12)((B12)((B12)e2.b - (B12)((B12)256UL - (B12)1UL)) & (B12)((B12)v0 | (B12)a0[g2 & 15]))) {
{ int8_t t2 = s0; s0 = v0; v0 = t2; }
e2 = e2;
} else {
a0[7] &= (uint8_t)((uint8_t)(e2.a - vg) >> (vv & 7));
} break;
case 3: e1.a = (uint8_t)((uint8_t)(a1[w0 & 7] & (uint8_t)(e2.b ^ e0.b)) | e1.a); break;
case 4: ae[w0 & 1].a &= (uint8_t)~(uint8_t)(vg - g0); break;
case 5: e2 = e2; 
case 6: e2 = e2; return as[3];
case 7: ae[v1 & 1].b = e0.a;
e0 = e0; break;
default: v0 = (int8_t)(uint8_t)((uint8_t)(0 & 4 ? ae[w0 & 1].b : v1) >> 3);
}
i1--;
} while (i1 > 0xFE);
e2.b = 1;
return (struct P3){(uint8_t)(as[g2 & 3].a & 79), e1.w};
}

static uint16_t f1(uint8_t p0, struct P9 * p1) {
int8_t v0 = s0;
B24 i3 = 0;
e0.b = (uint8_t)(uint8_t)((uint8_t)((uint8_t)(p0 >> 7) >> 1) ^ (uint8_t)(((uint64_t)(uint8_t)(p0 >> 7) >> 8 * (uint8_t)((g0 & 7) & 7)) & 31u));
ae[1].n = ae[p0 & 1].n;
for (i3 = 0; i3 != 320; i3 += 0x40) {
if (((uint8_t)(0 - g2) & 0x40) || ((uint8_t)(g0 - 2) < g2)) {
++p0;
switch (16) {
case 250: e2.a = as[g2 & 3].a; break;
case 251: e1 = (*(as + (vg & 3))); break;
case 252: e2.b = (uint8_t)(16 >> 2); break;
default: e1 = e1;
}
} else {
if ((uint8_t)(2 + p0)) {
e2 = e2;
} else {
e2.b -= (uint8_t)(uint8_t)(g1 + 33);
}
}
e0 = *p1;
}
ae[vg & 1].w = (uint16_t)((uint16_t)(uint8_t)(g2 + g2) - (uint16_t)(aw[g1 & 7] & as[p0 & 3].w));
return (uint16_t)(uint8_t)(ae[p0 & 1].b >> 5);
}

[[c6502::preserves_x, c6502::preserves_y]] bool f2(uint8_t * p0) {
uint8_t v0 = (uint8_t)((uint8_t)(ae[g1 & 1].b + g2) + (uint8_t)~a1[vg & 7]);
uint8_t v1 = (uint8_t)(g2 | (uint8_t)(ae[g0 & 1].b + 16));
uint8_t *q = &v1;
uint8_t i6 = 0;
if ((uint16_t)((uint16_t)((uint16_t)(w0 + w0) >> (v1 & 7)) ^ (uint16_t)((l0 >> 2 * (uint8_t)((v1 & 7) & 7)) & 3u)) == 32767u) {
as[g1 & 3].a &= 156;
if ((uint8_t)((uint8_t)~v0 >> 2) < 1) {
e0 = e0;
if (e0.a == 3) {
{ int8_t t4 = s0; s0 = e0.n; e0.n = t4; }
}
}
} else {
if ((uint8_t)(127 + e0.a) >= (uint8_t)(uint8_t)(as[v1 & 3].a & (*p0))) {
e0 = e0;
ae[g0 & 1].n = s0;
} else {
e0.n = e0.n;
{ int8_t t5 = e0.n; e0.n = e0.n; e0.n = t5; }
}
e0 = (struct P9){(uint8_t)(a0[g1 & 15] & v1), al[v0 & 3], s0, (uint16_t)(ae[vg & 1].w ^ e0.w), (uint8_t)e0.n};
}
i6 = 7;
do {
e0.n = (int8_t)(uint8_t)(v0 & 1 ? i6 : (uint8_t)(g1 == 16 ? e0.b : a1[w0 & 7]));
e0 = (*(ae + (i6 & 1)));
i6--;
} while (i6);
v1 = 1;
out: return (v1 > 187);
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
{ struct P3 r0 = f0(); mix((uint8_t)r0.a); mixw((uint16_t)r0.w); }
dumpg();
{ uint16_t r1 = f1(128, &e0); mixw((uint16_t)r1); }
{ bool r2 = f2(&g2); mix((uint8_t)r2); }
dumpg();
{ struct P3 r3 = f0(); mix((uint8_t)r3.a); mixw((uint16_t)r3.w); }
dumpg();
{ uint16_t r4 = f1((uint8_t)(g0 - e0.a), &ae[g1 & 1]); mixw((uint16_t)r4); }
{ bool r5 = f2(&a0[4]); mix((uint8_t)r5); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
