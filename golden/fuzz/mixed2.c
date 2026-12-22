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
static uint8_t g0 = 94;
uint8_t g1 = 77;
[[c6502::zeropage]] uint8_t g2 = 4;
static uint16_t w0 = 81;
[[c6502::zeropage]] static uint16_t w1 = 110;
[[c6502::zeropage]] static uint32_t l0 = 119;
[[c6502::zeropage]] B24 b0 = 34;
static int8_t s0 = 46;
static int16_t s1 = 116;
struct P9 e0 = {67, 21, 71, 22, 30};
struct P3 e1 = {22, 41};
static struct P2 e2 = {65, 65};
[[c6502::zeropage]] uint64_t q0 = 86;
volatile static uint8_t vg = 101;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
uint32_t f0(uint32_t p0, int32_t p1) {
uint32_t v0 = (uint32_t)((uint32_t)((uint32_t)l0 * (uint32_t)p0) | (uint32_t)aw[w0 & 7]);
B40 v1 = (B40)((B40)((B40)((B40)16777215UL - (B40)16777215UL) - (B40)((B40)774917280UL - (B40)4294967295UL)) ^ (B40)((B40)((B40)256UL ^ (B40)2700847984UL) ^ (B40)p0));
uint8_t i1 = 0;
s1 = s1;
switch ((uint8_t)(0 & 15)) {
case 250: as[0].w = w1; break;
case 251: ++vg; break;
case 252: e0.l &= (uint32_t)3728757472UL; break;
case 253: e1.w = (uint16_t)((uint16_t)(e0.a & 0x80 ? (uint16_t)(w1 + aw[w0 & 7]) : e1.w) & w1); break;
case 254: e1 = e1; break;
default: e2.b = a1[g0 & 7];
}
i1 = 0;
do {
switch ((uint8_t)((uint8_t)(3 + (uint8_t)a0[1]) & 15)) {
case 250: aw[g1 & 7] = 255u; break;
case 251: e1 = (*(as + (i1 & 3))); break;
case 252: p1 = p1; break;
case 253: e2 = e2; break;
case 254: ae[g2 & 1].a = (uint8_t)(g2 >> 5); break;
case 255: e0 = (*(ae + (i1 & 1)));
b0 &= (B24)(255u <= 62415u ? b0 : (B24)7933315UL); break;
default: --g0;
}
p1 = p1;
i1++;
} while (i1 <= 5);
{ uint8_t t2 = g1; g1 = e2.a; e2.a = t2; }
return (uint32_t)((uint32_t)(e0.l + ae[g0 & 1].l) | (uint32_t)(ae[i1 & 1].l - ae[1].l));
}

static struct P2 f1(struct P1 p0) {
int8_t v0 = s0;
uint16_t v1 = (uint16_t)((uint16_t)(65535u - as[3].w) - as[g0 & 3].w);
volatile uint8_t vv = (uint8_t)(e2.b ^ (uint8_t)(ae[g2 & 1].w != 256u ? (uint8_t)s0 : (uint8_t)(a0[6] >> 6)));
uint16_t *q = &v1;
uint8_t i6 = 0;
B12 i7 = 0;
if (g2 & 4) {
e2 = e2;
e2.b &= (uint8_t)(vv + (uint8_t)(ae[v1 & 1].a & g2));
} else {
{ int8_t t3 = v0; v0 = v0; v0 = t3; }
switch ((uint8_t)(128 & 15)) {
case 1: s1 = s1; break;
case 2: b0 = (B24)19088743UL; break;
case 3: { int8_t t4 = ae[g1 & 1].n; ae[g1 & 1].n = ae[g1 & 1].n; ae[g1 & 1].n = t4; } break;
}
}
if (127 & 4) {
if ((uint8_t)((uint8_t)(vv + vg) & (uint8_t)ae[vv & 1].l) == (uint8_t)(e2.a | (uint8_t)(p0.a + a1[g1 & 7]))) {
if ((int32_t)(uint32_t)255UL != (int32_t)(uint32_t)v1) {
b0 = (B24)(b0 >> ((uint8_t)(g2 & 0x80 ? e0.b : 0) & 7));
{ uint16_t t5 = w1; w1 = v1; v1 = t5; }
}
if (g2 <= 255) {
p0 = p0;
} else {
p0.a = (uint8_t)(uint8_t)(175 / (1 | 1));
e1.a = (uint8_t)((uint8_t)((uint8_t)(vg ^ 38) + (uint8_t)((uint16_t)g2 * (uint16_t)e0.a)) ^ (uint8_t)(16 / (16 | 1)));
}
}
} else {
if (((uint8_t)(a1[vv & 7] | e0.a) & 0x80) && (7 < (uint8_t)((uint16_t)as[g0 & 3].a * (uint16_t)254))) {
if ((uint8_t)(ae[g2 & 1].a >> 1) <= 189) {
e2 = (struct P2){2, 128};
s1 = s1;
} else {
++w0;
b0 = (B24)((B24)13863826UL + b0);
}
e1 = (struct P3){1, (uint16_t)(aw[w1 & 7] + e1.w)};
}
--b0;
}
for (i6 = 7; i6; i6--) {
i7 = 0;
while (i7 != 4) {
i7++;
f0((uint32_t)(ae[vv & 1].l ^ (uint32_t)0UL), (int32_t)al[g1 & 3]);
}
}
{ uint8_t t8 = e0.a; e0.a = g0; g0 = t8; }
return e2;
}

static uint64_t f2(B40 p0) {
uint8_t v0 = (uint8_t)((uint8_t)e1.w - (uint8_t)(g0 | 16));
uint8_t v1 = 1;
uint8_t i9 = 0;
s1 = (int16_t)(uint16_t)(w1 ^ (uint16_t)(255u - aw[4]));
if ((uint8_t)((uint32_t)0UL < ae[v0 & 1].l ? (uint8_t)~16 : (uint8_t)(g0 - e0.b)) & 0x80) {
--p0;
if (((int8_t)e1.a <= (int8_t)e0.b) && ((uint8_t)v1 & 1)) {
v1 &= (uint8_t)((uint8_t)(v0 & g2) + (uint8_t)(e0.b + v0));
} else {
s0 = (int8_t)ae[w1 & 1].a;
e0 = e0;
}
} else {
ae[1].a = (uint8_t)((uint8_t)(int32_t)ae[v1 & 1].l + vg);
}
i9 = 3;
while (i9) {
i9--;
e2.b = (uint8_t)(uint8_t)s1;
e0.n = e0.n;
}
f1((struct P1){e1.a});
return (uint64_t)4294967295UL;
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
{ uint32_t r0 = f0((uint32_t)(ae[w1 & 1].l << 6), (int32_t)e0.l); mixl((uint32_t)r0); }
dumpg();
{ struct P2 r1 = f1((struct P1){(uint8_t)(2 | e0.a)}); mix((uint8_t)r1.a); mix((uint8_t)r1.b); }
dumpg();
{ uint64_t r2 = f2((B40)(int16_t)as[2].w); mixl((uint32_t)r2); mixl((uint32_t)(r2 >> 16)); }
dumpg();
{ uint32_t r3 = f0((uint32_t)(e0.l - e0.l), (int32_t)al[g1 & 3]); mixl((uint32_t)r3); }
{ struct P2 r4 = f1((struct P1){(uint8_t)((uint16_t)e2.b * (uint16_t)127)}); mix((uint8_t)r4.a); mix((uint8_t)r4.b); }
dumpg();
{ uint64_t r5 = f2((B40)as[g0 & 3].w); mixl((uint32_t)r5); mixl((uint32_t)(r5 >> 16)); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
