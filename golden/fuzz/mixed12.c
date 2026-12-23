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
static uint8_t g0 = 18;
static uint8_t g1 = 47;
static uint8_t g2 = 82;
[[c6502::zeropage]] uint16_t w0 = 110;
[[c6502::zeropage]] uint16_t w1 = 0;
uint32_t l0 = 47;
B24 b0 = 115;
int8_t s0 = 73;
static int16_t s1 = 65;
[[c6502::zeropage]] struct P9 e0 = {51, 11, 2, 7, 84};
struct P3 e1 = {54, 56};
[[c6502::zeropage]] static struct P2 e2 = {54, 17};
[[c6502::zeropage]] uint64_t q0 = 71;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
struct P2 f0(void) {
uint16_t v0 = (uint16_t)257u;
uint16_t v1 = ae[v0 & 1].w;
uint16_t *q = &v1;
B12 i1 = 0;
q = q;
e1 = (struct P3){(uint8_t)e0.l, (uint16_t)(257u & (*q))};
for (i1 = 0; i1 != 7; i1++) {
s1 = (int16_t)v0;
if ((uint16_t)((uint16_t)(65535u | (*q)) - (*q)) < v0) break;
}
++e0.b;
return e2;
}

static struct P1 f1(struct P9 * p0, uint16_t p1, int16_t p2) {
int16_t v0 = p2;
uint16_t *q = &p1;
uint16_t i2 = 0;
if ((255 & 0x80) && ((*q) < 32767u)) {
p2 = (int16_t)e1.w;
p0->a += (uint8_t)(g1 + (uint8_t)as[g2 & 3].a);
}
e0 = e0;
for (i2 = 3; i2; i2--) {
as[w1 & 3].w = (uint16_t)((uint16_t)((uint16_t)(e0.w >> (3 & 7)) + (uint16_t)(ae[1].w ^ e1.w)) - (uint16_t)((uint16_t)((uint16_t)i2 * (uint16_t)32767u) + (uint16_t)~i2));
}
e1 = e1;
out: return (struct P1){e2.a};
}

struct P3 f2(uint16_t p0, uint16_t p1) {
int16_t v0 = s1;
uint16_t v1 = (uint16_t)((uint16_t)(v0 > s1 ? 47296u : ae[g0 & 1].w) | w0);
uint8_t i3 = 0;
if (254 & 0x80) {
e0.n = s0;
--w0;
}
if (v1 <= 1u) {
as[g1 & 3].w = (uint16_t)v0;
} else {
b0 ^= (B24)e1.w;
++ae[g0 & 1].w;
}
for (i3 = 7; i3 != 0xFF; i3--) {
v0 = v0;
if (255 >= (uint8_t)(p1 != e0.w ? 2 : (uint8_t)(i3 >> (ae[i3 & 1].a & 7)))) break;
}
{ uint16_t t4 = e1.w; e1.w = as[g0 & 3].w; as[g0 & 3].w = t4; }
out: return e1;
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
{ struct P2 r0 = f0(); mix((uint8_t)r0.a); mix((uint8_t)r0.b); }
dumpg();
{ struct P1 r1 = f1(&ae[1], (uint16_t)g1, s1); mix((uint8_t)r1.a); }
{ struct P3 r2 = f2((uint16_t)as[g1 & 3].a, (uint16_t)e1.w); mix((uint8_t)r2.a); mixw((uint16_t)r2.w); }
{ struct P2 r3 = f0(); mix((uint8_t)r3.a); mix((uint8_t)r3.b); }
dumpg();
{ struct P1 r4 = f1(&e0, e0.w, s1); mix((uint8_t)r4.a); }
{ struct P3 r5 = f2((uint16_t)(as[g2 & 3].w + 1u), (uint16_t)(256u ^ 256u)); mix((uint8_t)r5.a); mixw((uint16_t)r5.w); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
