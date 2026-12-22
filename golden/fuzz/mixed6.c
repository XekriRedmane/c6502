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
uint8_t g0 = 4;
static uint8_t g1 = 84;
[[c6502::zeropage]] static uint8_t g2 = 47;
static uint16_t w0 = 34;
static uint16_t w1 = 93;
[[c6502::zeropage]] uint32_t l0 = 69;
static B24 b0 = 72;
[[c6502::zeropage]] int8_t s0 = 102;
int16_t s1 = 42;
struct P9 e0 = {52, 32, 56, 89, 12};
[[c6502::zeropage]] struct P3 e1 = {81, 37};
static struct P2 e2 = {75, 25};
volatile uint8_t vg = 119;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
struct P2 f0(void) {
uint64_t v0 = (uint64_t)((uint64_t)b0 - (uint64_t)((uint64_t)((uint64_t)1941255843UL ? (uint64_t)1849828289UL : (uint64_t)2147483648UL) % ((uint64_t)255UL | 1)));
uint32_t v1 = al[g2 & 3];
B24 i1 = 0;
aw[0] |= as[g0 & 3].w;
for (i1 = 259; i1 > 0xFE; i1--) {
l0 = (uint32_t)(uint32_t)(ae[g2 & 1].l - (uint32_t)(l0 | (uint32_t)255UL));
}
al[g2 & 3] = (uint32_t)v0;
out: return e2;
}

static struct P3 f1(uint16_t * p0, uint8_t * p1) {
uint8_t v0 = 0;
struct P6 v1 = (struct P6){(uint32_t)al[g1 & 3], (uint16_t)((*p0) - 255u)};
uint8_t i2 = 0;
e2.a -= 254;
e0 = e0;
i2 = 134;
do {
as[g2 & 3].w = (uint16_t)~(uint16_t)~5209u;
i2--;
} while (i2 >= 0x80);
ae[i2 & 1].l = l0;
return e1;
}

struct P2 f2(uint32_t p0) {
struct P3 v0 = f1(&aw[g0 & 7], &g2);
struct P3 *q = &v0;
B12 i3 = 0;
B12 i4 = 0;
if ((uint64_t)((uint64_t)65535u | (uint64_t)((uint64_t)(uint32_t)0UL + (uint64_t)((uint64_t)65536UL << 5))) < (uint64_t)305419896UL) {
a0[w0 & 15] = ae[g1 & 1].b;
if ((int32_t)(uint32_t)(l0 > ae[w0 & 1].l ? e0.l : al[g2 & 3])) {
e0.l = (uint32_t)305419896UL;
}
} else {
e0.l = (uint32_t)((uint32_t)((uint32_t)1061945263UL & (uint32_t)(e0.l ^ ae[g0 & 1].l)) | (uint32_t)305419896UL);
q = &e1;
}
--b0;
for (i3 = 0; i3 != 4; i3++) {
i4 = 0;
do {
if ((int32_t)(uint32_t)~l0 <= (int32_t)ae[g2 & 1].l) {
e1 = f1(&aw[g0 & 7], &g0);
} else {
q = q;
}
if (e0.l < (uint32_t)255UL) {
l0 = (uint32_t)((uint32_t)(B40)((B40)e0.l + (B40)ae[g0 & 1].a) + (uint32_t)(l0 | (uint32_t)((uint32_t)p0 * (uint32_t)(uint32_t)16777215UL)));
if ((e1.a & 0x80) || ((B24)al[w0 & 3] <= (B24)256UL)) break;
}
i4++;
} while (i4 != 4);
}
l0 = l0;
return e2;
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
dumpg();
{ struct P3 r1 = f1(&w0, &g1); mix((uint8_t)r1.a); mixw((uint16_t)r1.w); }
{ struct P2 r2 = f2((uint32_t)305419896UL); mix((uint8_t)r2.a); mix((uint8_t)r2.b); }
{ struct P2 r3 = f0(); mix((uint8_t)r3.a); mix((uint8_t)r3.b); }
dumpg();
{ struct P3 r4 = f1(&aw[g1 & 7], &a0[vg & 15]); mix((uint8_t)r4.a); mixw((uint16_t)r4.w); }
dumpg();
{ struct P2 r5 = f2(ae[w1 & 1].l); mix((uint8_t)r5.a); mix((uint8_t)r5.b); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
