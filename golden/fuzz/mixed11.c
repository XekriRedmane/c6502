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
static uint8_t g1 = 102;
[[c6502::zeropage]] uint8_t g2 = 78;
static uint16_t w0 = 57;
uint16_t w1 = 11;
[[c6502::zeropage]] static uint32_t l0 = 50;
[[c6502::zeropage]] B24 b0 = 94;
[[c6502::zeropage]] int8_t s0 = 1;
int16_t s1 = 4;
static struct P9 e0 = {76, 3, 99, 59, 41};
[[c6502::zeropage]] struct P3 e1 = {25, 66};
[[c6502::zeropage]] struct P2 e2 = {37, 63};
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static void f0(uint16_t p0) {
uint16_t v0 = 1u;
uint16_t v1 = (uint16_t)(255u + (uint16_t)(as[g2 & 3].w + aw[6]));
uint8_t i1 = 0;
--v0;
for (i1 = 0; i1 <= 7; i1++) {
p0 = (uint16_t)s1;
}
{ uint32_t t2 = e0.l; e0.l = e0.l; e0.l = t2; }
return;
}

void f1(uint16_t p0) {
int16_t v0 = (int16_t)aw[7];
uint16_t *q = &p0;
B12 i3 = 0;
--ae[g0 & 1].w;
e2.a = (uint8_t)(uint16_t)(int16_t)(*q);
for (i3 = 0; i3 != 6; i3++) {
{ int16_t t4 = s1; s1 = s1; s1 = t4; }
aw[g2 & 7] = e0.w;
}
p0 |= (uint16_t)(e0.w + (uint16_t)(ae[0].w << (g2 & 7)));
out: return;
}

static void f2(uint16_t p0) {
uint8_t v0 = (uint8_t)(e0.w >= 32768u ? (uint8_t)(a0[g2 & 15] >> 2) : (uint8_t)(e1.a + e2.a));
int16_t i5 = 0;
as[v0 & 3].w ^= (uint16_t)((uint16_t)~w0 | (uint16_t)(19940u - e0.w));
i5 = -1;
do {
if ((uint8_t)((uint8_t)(e2.b - e0.b) + (uint8_t)(v0 + 0)) & 0x40) {
as[g1 & 3].w = as[w0 & 3].w;
if (255u != 13906u) {
al[p0 & 3] = (uint32_t)(uint16_t)(p0 + (uint16_t)(ae[g2 & 1].w ^ 0u));
if (g0 & 0x80) return;
}
}
i5++;
} while (i5 < 2);
e1 = (struct P3){ae[g1 & 1].a, (uint16_t)(int16_t)p0};
return;
}

static void f3(uint16_t p0) {
int16_t v0 = s1;
uint16_t v1 = 1u;
uint8_t i6 = 0;
int8_t i8 = 0;
for (i6 = 3; i6; i6--) {
switch ((uint8_t)((uint8_t)(254 - 255) & 15)) {
case 1: ae[g1 & 1].w = (uint16_t)((uint16_t)((uint16_t)(v1 - 0u) & aw[i6 & 7]) << ((uint8_t)((uint8_t)(127 >> 6) ^ (uint8_t)((l0 >> 2 * (uint8_t)((e2.a & 7) & 7)) & 1u)) & 7)); break;
case 2: v0 = (int16_t)(uint16_t)(18658u ^ (uint16_t)(w1 | v1)); return;
case 3: --e0.w; break;
case 4: v1 &= w1; break;
case 6: { int16_t t7 = v0; v0 = s1; s1 = t7; } break;
default: --e0.w;
}
++aw[w1 & 7];
}
e0 = (struct P9){(uint8_t)v1, (uint32_t)((uint32_t)19088743UL & (uint32_t)65536UL), ae[g0 & 1].n, (uint16_t)ae[i6 & 1].l, (uint8_t)v0};
for (i8 = -4; i8; i8++) {
if ((int16_t)(uint16_t)(p0 + p0) == s1) {
v1 = 2u;
}
}
v0 = (int16_t)(uint16_t)((uint16_t)(v1 + w1) - 255u);
return;
}

static void (*const tab[4])(uint16_t) = {f0, f1, f2, f3};

uint8_t f4(struct P4 p0, uint16_t p1) {
uint8_t v0 = 213;
uint8_t i9 = 0;
if (ae[v0 & 1].n >= (int8_t)(uint8_t)(ae[v0 & 1].b | ae[v0 & 1].a)) {
--b0;
e1.w = aw[v0 & 7];
}
s1 = s1;
i9 = 255;
do {
if ((uint16_t)(9824u | (uint16_t)(as[v0 & 3].w ^ 65535u)) > 256u) break;
i9++;
} while (i9);
e1.w += (uint16_t)((uint16_t)e1.w * (uint16_t)(uint16_t)((uint16_t)(w0 >> 5) ^ (uint16_t)(((int32_t)w0 >> 8 * (uint8_t)((v0 & 7) & 3)) & 504u)));
out: return 16;
}

static int8_t f5(B24 p0, uint8_t * p1) {
int32_t v0 = (int32_t)(uint32_t)(al[g2 & 3] + l0);
uint16_t i10 = 0;
uint16_t i11 = 0;
e1.w += 49935u;
if ((uint16_t)(48772u ^ (uint16_t)(e1.w % (1000u | 1))) >= e0.w) {
s1 = s1;
if (e1.w) {
if ((int16_t)(uint16_t)(e1.w << 2) < s1) {
as[g1 & 3].w |= aw[g1 & 7];
tab[(uint8_t)(g0 | a1[g2 & 7]) & 3]((uint16_t)(1u + as[g0 & 3].w));
} else {
a1[w1 & 7] = 2;
}
} else {
w1 = w0;
}
}
for (i10 = 262; i10 > 0xFE; i10--) {
if (s1) break;
for (i11 = 5; i11; i11--) {
aw[g2 & 7] = (uint16_t)((uint16_t)((uint16_t)(w0 + 35559u) >> 3) ^ (uint16_t)((w0 >> 4 * (uint8_t)((128 & 7) & 3)) & 31u));
}
}
--e0.l;
return (int8_t)(uint8_t)i11;
}

bool f6(uint16_t p0, int16_t p1) {
B40 v0 = (B40)(uint16_t)(ae[g0 & 1].w + aw[g1 & 7]);
uint16_t v1 = e0.w;
uint16_t *q = &v1;
int8_t i12 = 0;
as[g2 & 3].w = (uint16_t)((uint16_t)((uint16_t)(32767u - p0) + aw[g2 & 7]) + (uint16_t)(255u | (uint16_t)(e1.w & 51450u)));
w0 = (uint16_t)aw[g0 & 7];
for (i12 = -3; i12 < 2; i12++) {
if (e1.a & 0x40) continue;
}
e0 = e0;
return ((*q) < ae[g0 & 1].w);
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
for (uint8_t i = 0; i < 16; i++) { mix((uint8_t)a0[i]); }
for (uint8_t i = 0; i < 8; i++) { mix((uint8_t)a1[i]); }
for (uint8_t i = 0; i < 8; i++) { mixw((uint16_t)aw[i]); }
for (uint8_t i = 0; i < 4; i++) { mixl((uint32_t)al[i]); }
for (uint8_t i = 0; i < 4; i++) { mix((uint8_t)as[i].a); mixw((uint16_t)as[i].w); }
for (uint8_t i = 0; i < 2; i++) { mix((uint8_t)ae[i].a); mixl((uint32_t)ae[i].l); mix((uint8_t)ae[i].n); mixw((uint16_t)ae[i].w); mix((uint8_t)ae[i].b); }
}
int main(void) {
f0((uint16_t)as[g1 & 3].w);
f1(aw[g1 & 7]);
dumpg();
f2(w0);
dumpg();
f3((uint16_t)s1);
dumpg();
{ uint8_t r4 = f4((struct P4){aw[5], as[2].w}, aw[w0 & 7]); mix((uint8_t)r4); }
{ int8_t r5 = f5((B24)s1, &g0); mix((uint8_t)r5); }
{ bool r6 = f6((uint16_t)(aw[g0 & 7] ^ e1.w), s1); mix((uint8_t)r6); }
dumpg();
f0((uint16_t)(w1 - as[g1 & 3].w));
f1(2u);
dumpg();
f2((uint16_t)(e1.w - 255u));
f3((uint16_t)as[g1 & 3].w);
{ uint8_t r11 = f4((struct P4){(uint16_t)w0, ae[g0 & 1].w}, aw[g2 & 7]); mix((uint8_t)r11); }
{ int8_t r12 = f5((B24)9698089UL, &g0); mix((uint8_t)r12); }
{ bool r13 = f6((uint16_t)(w0 <= 65535u ? w0 : w1), s1); mix((uint8_t)r13); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
