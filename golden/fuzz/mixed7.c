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
uint8_t g0 = 9;
uint8_t g1 = 74;
[[c6502::zeropage]] uint8_t g2 = 27;
static uint16_t w0 = 55;
uint16_t w1 = 30;
[[c6502::zeropage]] uint32_t l0 = 54;
[[c6502::zeropage]] B24 b0 = 15;
[[c6502::zeropage]] int8_t s0 = 80;
[[c6502::zeropage]] static int16_t s1 = 74;
static struct P9 e0 = {28, 5, 71, 17, 37};
static struct P3 e1 = {69, 15};
[[c6502::zeropage]] struct P2 e2 = {87, 23};
[[c6502::zeropage]] volatile uint8_t vg = 73;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static void f0(void) {
uint8_t v0 = (uint8_t)e0.n;
B24 i1 = 0;
switch ((uint8_t)(e0.b & 15)) {
case 1: e2 = e2; break;
case 2: s1 = (int16_t)(uint16_t)(as[w0 & 3].w | (uint16_t)(w0 - 255u)); break;
case 3: ++e1.a; break;
case 4: e2.b = (uint8_t)((uint8_t)((uint8_t)(vg & 4 ? 16 : (uint8_t)~v0) >> (e2.b & 7)) ^ (uint8_t)((l0 >> 2 * (uint8_t)((e2.b & 7) & 7)) & 15u)); break;
case 5: e1 = e1; 
case 6: e1 = e1; break;
case 7: as[g2 & 3].a = (uint8_t)(128 ^ (uint8_t)(uint8_t)(v0 + as[w1 & 3].a)); return;
case 8: e2 = e2; break;
default: e0.b |= as[v0 & 3].a;
}
if (!(uint8_t)(ae[v0 & 1].a + (uint8_t)~ae[1].a)) {
e1.a = (uint8_t)e1.w;
switch ((uint8_t)((uint8_t)(e0.a - (uint8_t)e1.a) & 15)) {
case 250: e0.a = (uint8_t)~(uint8_t)(e0.n ? e0.b : (uint8_t)(e0.a - 254)); break;
case 252: al[g1 & 3] &= l0; break;
case 253: s1 = s1; break;
case 254: e1.a = 1; break;
}
}
for (i1 = 255; i1 < 260; i1++) {
s0 = s0;
g1 = (uint8_t)(211 - 2);
}
{ uint8_t t2 = g2; g2 = g0; g0 = t2; }
return;
}

static void f1(void) {
struct P9 v0 = (*(ae + (g0 & 1)));
uint32_t v1 = (uint32_t)((uint32_t)e0.n ^ (uint32_t)(ae[g1 & 1].l - v0.l));
struct P9 *q = &v0;
int8_t i3 = 0;
uint8_t i5 = 0;
i3 = -6;
while (i3 < 2) {
i3++;
switch ((uint8_t)((uint8_t)(ae[g0 & 1].b >> (a0[w1 & 15] & 7)) & (uint8_t)~e2.a)) {
case 250: --e2.a;
e1 = (struct P3){(uint8_t)(66 - g0), 32768u}; 
case 251: q->a = (uint8_t)((uint8_t)(3 + (uint8_t)~113) - e0.a); break;
case 252: { int8_t t4 = v0.n; v0.n = e0.n; e0.n = t4; } break;
case 253: q = &ae[g1 & 1]; 
case 254: e2 = e2; break;
case 255: e0.b = 253; return;
case 0: e2.b ^= 0; break;
case 1: a1[3] = (uint8_t)(uint8_t)(a0[w0 & 15] - e2.b); break;
}
}
i5 = 0;
do {
q = &ae[i5 & 1];
i5 += 2;
} while (i5 != 14);
e1.a = (uint8_t)((uint8_t)(uint8_t)(v0.a >> 5) | (uint8_t)((uint8_t)(a0[w0 & 15] >> 2) >> 6));
return;
}

void f2(void) {
int8_t v0 = (int8_t)g1;
uint8_t v1 = (uint8_t)((uint8_t)~e0.b ^ g1);
int16_t i6 = 0;
uint8_t i7 = 0;
B24 i8 = 0;
for (i6 = -2; i6; i6++) {
if ((uint8_t)(254 & 7) != (uint8_t)((uint8_t)(v1 - 7) & (uint8_t)(g1 ^ e0.b))) {
--g2;
e0.a = (uint8_t)((uint16_t)(uint8_t)((uint8_t)((uint8_t)(a1[vg & 7] >> (81 & 7)) ^ (uint8_t)(((uint32_t)a1[vg & 7] >> 1 * (uint8_t)((81 & 7) & 7)) & 1u)) & ae[g2 & 1].b) * (uint16_t)e2.a);
}
a0[v1 & 15] = (uint8_t)((uint8_t)(g0 % (108 | 1)) + g0);
}
i7 = 251;
while (i7) {
i7++;
for (i8 = 262; i8 > 0xFE; i8--) {
if (!vg) {
if (128 != 127) {
a0[12] |= (uint8_t)((uint8_t)(ae[0].b + ae[g2 & 1].a) & (uint8_t)i7);
ae[g0 & 1].b = (uint8_t)((uint8_t)((uint8_t)((uint16_t)a0[i7 & 15] * (uint16_t)(uint8_t)(i7 - e0.a)) >> ((uint8_t)(25 + v1) & 7)) ^ (uint8_t)(((B24)(uint8_t)((uint16_t)a0[i7 & 15] * (uint16_t)(uint8_t)(i7 - e0.a)) >> 4 * (uint8_t)(((uint8_t)(25 + v1) & 7) & 3)) & 504u));
} else {
as[g0 & 3].a = (uint8_t)((uint8_t)((uint8_t)(e0.a - vg) >> (g2 & 7)) | 128);
e2.b = 254;
}
}
}
}
e0 = (struct P9){16, (uint32_t)(l0 | (uint32_t)305419896UL), (int8_t)v1, (uint16_t)s0, 88};
out: return;
}

void f3(void) {
uint8_t v0 = (uint8_t)(e0.b & 62);
uint8_t v1 = (uint8_t)(uint8_t)(a1[v0 & 7] + g0);
uint8_t *q = &v1;
uint16_t i9 = 0;
e1 = (*(as + (g0 & 3)));
if ((v1 > (uint8_t)~e1.a) || ((int8_t)a1[g2 & 7] == s0)) {
e2 = e2;
}
i9 = 0;
do {
g1 = (uint8_t)((uint8_t)((uint8_t)vg ^ (uint8_t)(ae[i9 & 1].b | g0)) ^ 230);
i9 += 0x40;
} while (i9 != 384);
e0 = e0;
out: return;
}

static void (*const tab[4])(void) = {f0, f1, f2, f3};

static int16_t f4(uint16_t p0) {
struct P3 v0 = (struct P3){181, ae[g1 & 1].w};
uint16_t *q = &p0;
uint8_t i10 = 0;
B24 i11 = 0;
if (128) {
--al[2];
}
for (i10 = 0; i10 != 12; i10 += 2) {
--e2.b;
}
for (i11 = 0; i11 != 64; i11 += 0x40) {
switch ((uint8_t)(a0[w0 & 15] & 15)) {
case 0: if (!(uint8_t)(148 ^ 1)) {
e2 = e2;
g2 = i10;
}
{ uint8_t t12 = e2.a; e2.a = v0.a; v0.a = t12; } break;
case 1: ++e2.b; break;
case 3: tab[ae[g1 & 1].a & 3](); return (int16_t)(uint16_t)(as[i10 & 3].w + (*q));
case 4: g2 = v0.a; 
}
}
a1[vg & 7] = (uint8_t)(i10 < vg ? (uint8_t)(B24)~b0 : (uint8_t)v0.a);
return (int16_t)w0;
}

int16_t f5(B24 p0, uint8_t p1, uint8_t p2) {
uint8_t v0 = e2.b;
uint16_t i14 = 0;
switch ((uint8_t)(g2 & 15)) {
case 250: ae[w1 & 1].n = (int8_t)e1.a; 
case 251: { uint8_t t13 = p2; p2 = e1.a; e1.a = t13; } break;
case 252: f0(); break;
case 253: e1 = e1; break;
case 254: g0 = p1; 
}
e0.n = (int8_t)vg;
for (i14 = 262; i14 > 0xFE; i14--) {
f1();
e1.a = p1;
}
ae[w1 & 1].a ^= (uint8_t)((uint8_t)((uint8_t)e1.a >> 7) ^ (uint8_t)(uint8_t)((B40)(uint8_t)e1.a >> 4 * (uint8_t)((g0 & 7) & 7)));
return (int16_t)ae[g0 & 1].w;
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
f0();
dumpg();
f1();
dumpg();
f2();
f3();
dumpg();
{ int16_t r4 = f4(aw[7]); mixw((uint16_t)r4); }
dumpg();
{ int16_t r5 = f5((B24)2147483648UL, 254, e2.b); mixw((uint16_t)r5); }
f0();
f1();
dumpg();
f2();
dumpg();
f3();
{ int16_t r10 = f4((uint16_t)(41721u + aw[g2 & 7])); mixw((uint16_t)r10); }
dumpg();
{ int16_t r11 = f5(b0, (uint8_t)(e0.b >> (200 & 7)), g1); mixw((uint16_t)r11); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
