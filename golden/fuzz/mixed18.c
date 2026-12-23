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
static uint8_t g0 = 25;
[[c6502::zeropage]] uint8_t g1 = 63;
static uint8_t g2 = 37;
static uint16_t w0 = 25;
[[c6502::zeropage]] static uint16_t w1 = 15;
[[c6502::zeropage]] uint32_t l0 = 86;
B24 b0 = 21;
static int8_t s0 = 94;
[[c6502::zeropage]] int16_t s1 = 64;
[[c6502::zeropage]] static struct P9 e0 = {96, 63, 27, 91, 38};
struct P3 e1 = {43, 51};
[[c6502::zeropage]] static struct P2 e2 = {51, 68};
[[c6502::zeropage]] static uint64_t q0 = 73;
volatile static uint8_t vg = 76;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
struct P2 f0(struct P2 p0, uint8_t p1) {
uint8_t v0 = (uint8_t)((uint8_t)e2.b | e0.b);
uint8_t *q = &v0;
uint8_t i2 = 0;
if (((uint8_t)(g0 ^ e2.b) & 4) || (g0)) {
(*q) &= (uint8_t)vg;
} else {
if ((uint8_t)((uint8_t)(ae[p1 & 1].a - e2.b) - (uint8_t)((int8_t)74 ? a1[6] : p1)) < 255) {
++g0;
{ int8_t t1 = e0.n; e0.n = e0.n; e0.n = t1; }
}
e0 = (*(ae + (v0 & 1)));
}
p1 &= 240;
for (i2 = 0; i2 <= 2; i2++) {
++p0.b;
if (e0.n == ae[v0 & 1].n) {
if ((uint8_t)((uint16_t)(uint8_t)(p0.a == 16 ? p0.a : 16) * (uint16_t)2) < as[0].a) return e2;
} else {
++e0.a;
}
}
ae[v0 & 1].b = (uint8_t)((uint8_t)((uint8_t)(vg + ae[0].b) ^ (uint8_t)ae[i2 & 1].b) >> 3);
out: return (struct P2){i2, (uint8_t)3};
}

static struct P2 f1(struct P2 p0, uint8_t p1) {
uint8_t v0 = (uint8_t)(uint8_t)(a0[g0 & 15] >> 7);
uint8_t i3 = 0;
int16_t i5 = 0;
i3 = 255;
do {
e0 = (*(ae + (i3 & 1)));
switch ((uint8_t)((uint8_t)(uint8_t)p0.a & 15)) {
case 0: ae[g1 & 1].n = e0.n; break;
case 1: e0.w = e1.w; 
case 2: { int8_t t4 = ae[0].n; ae[0].n = ae[0].n; ae[0].n = t4; } return e2;
}
i3++;
} while (i3);
for (i5 = 7; i5; i5--) {
--g2;
if ((uint8_t)((uint8_t)(g2 + 3) - 128) < 127) {
e0.b = (uint8_t)(1 & 60);
}
}
p1 = (uint8_t)((uint8_t)(uint8_t)(v0 & e2.a) ^ e2.a);
return e2;
}

static struct P2 f2(struct P2 p0, uint8_t p1) {
uint8_t v0 = (uint8_t)s0;
uint8_t v1 = p1;
uint8_t i6 = 0;
ae[g2 & 1].n = (int8_t)p0.a;
aw[vg & 7] = (uint16_t)(257u + (uint16_t)(uint8_t)(ae[g1 & 1].b & a1[p1 & 7]));
for (i6 = 4; i6; i6--) {
e2 = e2;
}
ae[1].a = p1;
out: return (struct P2){(uint8_t)~105, (uint8_t)(as[i6 & 3].a | 7)};
}

struct P2 f3(struct P2 p0, uint8_t p1) {
struct P2 v0 = (struct P2){a0[8], 3};
struct P3 v1 = (struct P3){p0.a, 32767u};
struct P3 *q = &v1;
uint16_t i7 = 0;
uint8_t i9 = 0;
e0.b = v0.a;
for (i7 = 254; i7 < 260; i7++) {
if (v0.a > (uint8_t)(v1.a - (uint8_t)((uint16_t)g0 * (uint16_t)86))) {
v0.a = vg;
if (133 > 127) {
p0 = (struct P2){(uint8_t)(as[vg & 3].a + g1), p1};
}
} else {
a0[g2 & 15] = 16;
{ int8_t t8 = s0; s0 = s0; s0 = t8; }
}
}
for (i9 = 253; i9; i9++) {
switch (i9) {
case 1: { uint8_t t10 = e2.a; e2.a = p0.a; p0.a = t10; } break;
case 2: { uint32_t t11 = ae[g0 & 1].l; ae[g0 & 1].l = e0.l; e0.l = t11; } break;
case 3: q = &e1; break;
case 4: vg |= (uint8_t)((uint8_t)p0.a + ae[w0 & 1].a); break;
case 5: e0.n = s0;
s0 = ae[w1 & 1].n; break;
case 6: e1.a = (uint8_t)(v0.a >> 7); 
default: ++p1;
}
switch ((uint8_t)((uint8_t)(uint16_t)p1 & 15)) {
case 0: { int8_t t12 = s0; s0 = ae[w0 & 1].n; ae[w0 & 1].n = t12; } return (struct P2){255, g0};
case 2: e1 = (struct P3){(uint8_t)q->a, (uint16_t)(e0.w ^ w1)}; break;
case 3: v0.b += 173; break;
case 4: if (60 & 4) {
e0.w = (uint16_t)(uint8_t)(g2 & vg);
ae[g2 & 1].b -= (uint8_t)(e0.n > e0.n ? (uint8_t)(ae[0].a ^ g1) : (uint8_t)(v1.a / (184 | 1)));
} break;
case 5: if (e0.n != s0) {
e0.n = (int8_t)(uint8_t)(i9 - e2.b);
} else {
v0 = e2;
} break;
case 6: p1 &= 128; break;
case 7: s0 = ae[1].n; return e2;
case 8: q0 = (uint64_t)(q0 / ((uint64_t)305419896UL | 1)); 
default: ae[vg & 1].n = s0;
}
}
ae[p1 & 1].a = (uint8_t)((uint8_t)1 + 195);
return v0;
}

static struct P2 (*const tab[4])(struct P2, uint8_t) = {f0, f1, f2, f3};

static bool f4(uint8_t p0, uint8_t p1, uint8_t p2, uint8_t p3) {
uint8_t v0 = (uint8_t)((uint8_t)(p1 + e0.a) - (uint8_t)(as[g1 & 3].a ^ e0.b));
uint8_t *q = &p1;
uint8_t i13 = 0;
if (!p0) return (e0.a & 0x80);
if (ae[p2 & 1].n < (int8_t)e1.a) {
tab[(uint8_t)(254 + as[p1 & 3].a) & 3](e2, p2);
}
for (i13 = 0; i13 <= 2; i13++) {
if (255 >= 2) {
if (!(uint16_t)(aw[i13 & 7] | (uint16_t)(w0 >> (g1 & 7)))) break;
} else {
if (s0) break;
}
}
s1 = (int16_t)0u;
f4((uint8_t)(p0 - 1), (uint8_t)(p0 | 142), (uint8_t)(e0.b - i13), 2);
q = &g2;
return (ae[0].a == p0);
}

static struct P4 f5(uint8_t p0, int8_t p1) {
struct P4 v0 = (struct P4){e0.w, (uint16_t)(aw[p0 & 7] + w0)};
int8_t i14 = 0;
uint64_t i15 = 0;
if (!p0) return v0;
--vg;
for (i14 = 7; i14 >= 0; i14--) {
i15 = 4;
while (i15) {
i15--;
a1[vg & 7] |= (uint8_t)~1;
}
}
e0.b = (uint8_t)(int8_t)g0;
v0 = f5((uint8_t)(p0 - 1), ae[0].n);
--e2.a;
return v0;
}

static uint32_t f6(uint8_t p0) {
B12 v0 = (B12)(uint8_t)(e2.b - a1[w0 & 7]);
int16_t i17 = 0;
if (!p0) return (uint32_t)((uint32_t)(e0.l & l0) + al[g2 & 3]);
if (ae[vg & 1].n >= ae[g1 & 1].n) {
e0 = e0;
if (e2.a == p0) {
e0.l = (uint32_t)((uint32_t)b0 & (uint32_t)255UL);
}
}
if ((uint8_t)((uint8_t)(g0 - e2.b) % (0 | 1)) & 4) {
e1 = (struct P3){ae[g1 & 1].b, (uint16_t)(w1 - aw[6])};
{ int8_t t16 = s0; s0 = e0.n; e0.n = t16; }
}
i17 = 5;
while (i17 >= 0) {
i17--;
g2 -= g2;
}
f5(1, (int8_t)128);
l0 = f6((uint8_t)(p0 - 1));
g0 = (uint8_t)((uint8_t)((uint8_t)(as[w0 & 3].a >> 3) - (uint8_t)(g1 & e2.b)) ^ (uint8_t)((uint16_t)(uint8_t)(g0 >> 2) * (uint16_t)3));
return (uint32_t)(l0 + (uint32_t)(e0.l << 2));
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
{ struct P2 r0 = f0((struct P2){(uint8_t)(g0 - 128), (uint8_t)(g1 - ae[0].b)}, a1[g1 & 7]); mix((uint8_t)r0.a); mix((uint8_t)r0.b); }
{ struct P2 r1 = f1(e2, (uint8_t)e2.a); mix((uint8_t)r1.a); mix((uint8_t)r1.b); }
dumpg();
{ struct P2 r2 = f2(e2, a1[g0 & 7]); mix((uint8_t)r2.a); mix((uint8_t)r2.b); }
{ struct P2 r3 = f3(e2, g1); mix((uint8_t)r3.a); mix((uint8_t)r3.b); }
dumpg();
{ bool r4 = f4(1, (uint8_t)((uint16_t)g2 * (uint16_t)0), (uint8_t)(e0.b / (2 | 1)), (uint8_t)(e0.a + ae[vg & 1].b)); mix((uint8_t)r4); }
{ struct P4 r5 = f5(1, s0); mixw((uint16_t)r5.w); mixw((uint16_t)r5.v); }
{ uint32_t r6 = f6(2); mixl((uint32_t)r6); }
{ struct P2 r7 = f0(e2, e2.a); mix((uint8_t)r7.a); mix((uint8_t)r7.b); }
{ struct P2 r8 = f1(e2, (uint8_t)(e0.b + ae[g0 & 1].b)); mix((uint8_t)r8.a); mix((uint8_t)r8.b); }
{ struct P2 r9 = f2(e2, (uint8_t)(16 - ae[w1 & 1].b)); mix((uint8_t)r9.a); mix((uint8_t)r9.b); }
{ struct P2 r10 = f3(e2, (uint8_t)(26 | e0.a)); mix((uint8_t)r10.a); mix((uint8_t)r10.b); }
dumpg();
{ bool r11 = f4(4, 255, ae[g1 & 1].a, (uint8_t)s1); mix((uint8_t)r11); }
dumpg();
{ struct P4 r12 = f5(1, (int8_t)vg); mixw((uint16_t)r12.w); mixw((uint16_t)r12.v); }
dumpg();
{ uint32_t r13 = f6(2); mixl((uint32_t)r13); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
