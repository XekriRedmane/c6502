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
uint8_t g0 = 116;
uint8_t g1 = 7;
[[c6502::zeropage]] uint8_t g2 = 47;
static uint16_t w0 = 43;
[[c6502::zeropage]] static uint16_t w1 = 45;
static uint32_t l0 = 33;
B24 b0 = 119;
static int8_t s0 = 102;
static int16_t s1 = 39;
static struct P9 e0 = {73, 58, 53, 62, 10};
[[c6502::zeropage]] static struct P3 e1 = {46, 56};
[[c6502::zeropage]] static struct P2 e2 = {82, 57};
uint64_t q0 = 62;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
uint16_t f0(struct P2 p0, struct P2 p1) {
uint8_t v0 = a0[g2 & 15];
uint32_t i2 = 0;
switch ((uint8_t)(p1.a >= ae[v0 & 1].b ? (uint8_t)((uint16_t)e0.a * (uint16_t)7) : p0.a)) {
case 250: ++v0;
if (e2.b < 16) {
q0 = (uint64_t)(q0 & (uint64_t)305419896UL);
s0 = e0.n;
} break;
case 251: e0 = (*(ae + (g2 & 1))); break;
case 252: p0 = p0;
{ uint8_t t1 = e2.a; e2.a = v0; v0 = t1; } break;
}
for (i2 = 251; i2 < 260; i2++) {
s0 = (int8_t)162;
}
e2 = p1;
return (uint16_t)122;
}

static uint16_t f1(struct P2 p0, struct P2 p1) {
uint32_t v0 = (uint32_t)(uint16_t)(int16_t)ae[g0 & 1].w;
uint8_t i3 = 0;
if ((uint8_t)(p0.a + (uint8_t)((uint16_t)e1.a * (uint16_t)g2)) != 2) {
e2.a = (uint8_t)((uint8_t)(uint8_t)(p0.b + p0.a) ^ p1.a);
ae[g1 & 1].w = (uint16_t)(ae[g2 & 1].w - 2906u);
}
i3 = 0;
do {
if ((uint8_t)(i3 >> 3) < 7) {
e2.a = ae[i3 & 1].b;
}
i3++;
} while (i3 < 3);
p0 = p0;
out: return ae[g0 & 1].w;
}

uint16_t f2(struct P2 p0, struct P2 p1) {
int8_t v0 = e0.n;
uint16_t v1 = (uint16_t)(e1.w & (uint16_t)~aw[g0 & 7]);
B12 i4 = 0;
if (g2 != 255) {
s1 = (int16_t)59496u;
}
ae[v1 & 1].l = (uint32_t)e2.b;
for (i4 = 0; i4 != 4; i4++) {
if (254 != 118) break;
}
a1[g2 & 7] = g0;
return (uint16_t)~w0;
}

static uint16_t f3(struct P2 p0, struct P2 p1) {
uint8_t v0 = (uint8_t)(2 + (uint8_t)e1.a);
uint8_t i7 = 0;
switch (p0.a) {
case 0: ae[v0 & 1].a = (uint8_t)((uint8_t)((uint8_t)(3 >> 7) ^ (uint8_t)(((uint64_t)3 >> 8 * (uint8_t)((e2.a & 7) & 7)) & 112u)) ^ e0.b); return 39875u;
case 1: if (g2 & 1) {
e2 = p0;
p0.a = (uint8_t)((uint8_t)(e2.a < e2.b ? ae[v0 & 1].b : (uint8_t)((uint8_t)(v0 >> (p1.a & 7)) ^ (uint8_t)(uint8_t)(l0 >> 2 * (uint8_t)((p1.a & 7) & 7)))) - (uint8_t)~(uint8_t)(2 - p1.b));
} break;
case 2: { uint8_t t5 = p1.b; p1.b = e1.a; e1.a = t5; } break;
case 3: e2 = p0; break;
case 4: if ((int8_t)a1[w1 & 7] != e0.n) {
p1 = p1;
e0 = e0;
} else {
{ uint8_t t6 = v0; v0 = v0; v0 = t6; }
p1.b = (uint8_t)((uint8_t)(3 + (uint8_t)g0) & (uint8_t)(254 ^ p1.a));
} 
case 5: e0 = (*(ae + (g0 & 1))); 
case 7: e1 = (*(as + (g1 & 3))); 
}
ae[g2 & 1].b |= (uint8_t)((uint8_t)(int8_t)e2.b + p1.b);
i7 = 6;
while (i7 != 0xFF) {
i7--;
if (g1) {
if ((uint8_t)((uint8_t)(a0[v0 & 15] & g1) | p0.a) & 0x80) break;
if (((int8_t)i7 < (int8_t)g2) || ((int8_t)i7 >= (int8_t)v0)) {
e0 = (*(ae + (1)));
a1[v0 & 7] -= p1.b;
}
}
}
ae[g0 & 1].n = ae[i7 & 1].n;
out: return w0;
}

static uint16_t (*const tab[4])(struct P2, struct P2) = {f0, f1, f2, f3};

void f4(uint8_t p0, uint8_t p1) {
uint8_t v0 = e2.a;
uint8_t i8 = 0;
if (!p0) return;
e1 = e1;
for (i8 = 0; i8 <= 1; i8++) {
if (e0.n >= (int8_t)g1) {
{ int8_t t9 = s0; s0 = s0; s0 = t9; }
if ((int8_t)(uint8_t)~p0 < (int8_t)(uint8_t)(as[g0 & 3].a - i8)) break;
}
a0[i8 & 15] = 16;
}
e2 = e2;
f4((uint8_t)(p0 - 1), e2.b);
e2 = e2;
return;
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
{ uint16_t r0 = f0(e2, e2); mixw((uint16_t)r0); }
dumpg();
{ uint16_t r1 = f1((struct P2){(uint8_t)(e1.a + a1[w0 & 7]), g1}, e2); mixw((uint16_t)r1); }
dumpg();
{ uint16_t r2 = f2((struct P2){g1, 0}, e2); mixw((uint16_t)r2); }
{ uint16_t r3 = f3(e2, e2); mixw((uint16_t)r3); }
f4(1, 14);
{ uint16_t r5 = f0(e2, e2); mixw((uint16_t)r5); }
dumpg();
{ uint16_t r6 = f1(e2, e2); mixw((uint16_t)r6); }
{ uint16_t r7 = f2(e2, e2); mixw((uint16_t)r7); }
dumpg();
{ uint16_t r8 = f3((struct P2){20, (uint8_t)g1}, e2); mixw((uint16_t)r8); }
f4(0, (uint8_t)(as[g0 & 3].a | a0[g2 & 15]));
dumpg();
return acc & 0x7FFF;
}
