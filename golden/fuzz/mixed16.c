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
uint8_t g0 = 57;
static uint8_t g1 = 109;
uint8_t g2 = 81;
static uint16_t w0 = 37;
uint16_t w1 = 85;
[[c6502::zeropage]] static uint32_t l0 = 77;
B24 b0 = 101;
[[c6502::zeropage]] int8_t s0 = 32;
int16_t s1 = 103;
struct P9 e0 = {58, 76, 80, 90, 37};
static struct P3 e1 = {46, 33};
static struct P2 e2 = {44, 63};
[[c6502::zeropage]] volatile uint8_t vg = 82;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static uint8_t f0(void) {
uint8_t v0 = g0;
int8_t v1 = (int8_t)7;
B24 i2 = 0;
if (s0 < ae[w1 & 1].n) {
if (vg & 1) {
{ int8_t t1 = v1; v1 = v1; v1 = t1; }
} else {
g2 |= a1[g2 & 7];
}
}
for (i2 = 254; i2 < 260; i2++) {
if ((uint8_t)((uint8_t)((uint16_t)1 * (uint16_t)e0.a) + a1[w0 & 7]) <= 75) {
v1 = ae[g1 & 1].n;
} else {
if (s1 > s1) {
e2.b = (uint8_t)((uint8_t)(vg + (uint8_t)(e0.b | vg)) % (228 | 1));
} else {
ae[v0 & 1].b = a0[v0 & 15];
e1 = (*(as + (v0 & 3)));
}
++e0.a;
}
}
++g2;
out: return (uint8_t)((uint8_t)(e0.b ^ a0[15]) ^ (uint8_t)(v0 - 3));
}

uint16_t f1(uint8_t p0, B12 p1, uint8_t p2) {
uint8_t v0 = (uint8_t)((uint8_t)(128 ^ vg) - (uint8_t)81);
uint32_t v1 = (uint32_t)3931869520UL;
uint8_t *q = &p2;
int8_t i3 = 0;
uint16_t i4 = 0;
if (!p0) return (uint16_t)((uint16_t)e0.n - e1.w);
i3 = 5;
do {
s0 = i3;
(*q) = vg;
i3--;
} while (i3);
if (g2 & 0x40) {
if (v0 < (uint8_t)((uint8_t)vg & (uint8_t)(!e2.a ? e0.a : a1[v0 & 7]))) {
w0 &= (uint16_t)((uint16_t)(ae[w0 & 1].w | 52426u) ^ 256u);
} else {
if (i3 != ae[v0 & 1].n) {
--e0.b;
f0();
}
}
} else {
s0 = i3;
if (i3 == (int8_t)(uint8_t)(p0 / (127 | 1))) {
if (!(int8_t)v0) {
f0();
}
g2 = f0();
} else {
q = &a1[v0 & 7];
}
}
i4 = 256;
do {
s0 = i3;
i4++;
} while (i4 < 260);
{ uint8_t t5 = g0; g0 = a0[p0 & 15]; a0[p0 & 15] = t5; }
w1 = f1((uint8_t)(p0 - 1), (B12)(p1 ^ (B12)1UL), p2);
e0 = (struct P9){(uint8_t)as[p0 & 3].a, (uint32_t)(e0.l + v1), (int8_t)7, aw[v0 & 7], 3};
out: return (uint16_t)((uint16_t)(255u >> 1) ^ (uint16_t)(((uint16_t)255u >> 8 * (uint8_t)((127 & 7) & 1)) & 504u));
}

static struct P6 f2(uint8_t p0, uint8_t p1, struct P9 * p2) {
int8_t v0 = ae[p1 & 1].n;
uint8_t *q = &p1;
uint8_t i6 = 0;
if (!(uint8_t)((uint8_t)~255 & vg)) {
e1.a = (uint8_t)s1;
}
i6 = 4;
while (i6 != 0xFF) {
i6--;
{ int8_t t7 = v0; v0 = s0; s0 = t7; }
p2->a = 135;
}
f0();
return (struct P6){(uint32_t)(al[i6 & 3] - l0), (uint16_t)(65535u + aw[g1 & 7])};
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
{ uint8_t r0 = f0(); mix((uint8_t)r0); }
dumpg();
{ uint16_t r1 = f1(4, (B12)65535UL, (uint8_t)(e2.b + as[g2 & 3].a)); mixw((uint16_t)r1); }
{ struct P6 r2 = f2((uint8_t)a1[g0 & 7], (uint8_t)(g1 + e0.a), &e0); mixl((uint32_t)r2.l); mixw((uint16_t)r2.w); }
{ uint8_t r3 = f0(); mix((uint8_t)r3); }
dumpg();
{ uint16_t r4 = f1(3, (B12)((B12)((B12)305419896UL | (B12)3029UL) & (B12)4294967295UL), 3); mixw((uint16_t)r4); }
{ struct P6 r5 = f2((uint8_t)((uint8_t)(ae[1].b >> 1) ^ (uint8_t)(uint8_t)((B40)ae[1].b >> 2 * (uint8_t)((a0[w0 & 15] & 7) & 7))), e1.a, &ae[g2 & 1]); mixl((uint32_t)r5.l); mixw((uint16_t)r5.w); }
dumpg();
return acc & 0x7FFF;
}
