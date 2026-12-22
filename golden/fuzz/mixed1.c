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
uint8_t g0 = 32;
static uint8_t g1 = 97;
static uint8_t g2 = 83;
static uint16_t w0 = 12;
static uint16_t w1 = 114;
uint32_t l0 = 77;
[[c6502::zeropage]] static B24 b0 = 57;
[[c6502::zeropage]] int8_t s0 = 102;
[[c6502::zeropage]] static int16_t s1 = 13;
static struct P9 e0 = {2, 3, 83, 69, 1};
[[c6502::zeropage]] struct P3 e1 = {27, 54};
[[c6502::zeropage]] static struct P2 e2 = {28, 97};
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
bool f0(uint8_t * p0, int8_t p1) {
uint16_t v0 = 54304u;
uint16_t i1 = 0;
if ((uint8_t)(uint8_t)(7 - e1.a) >= 7) {
--aw[g1 & 7];
} else {
--v0;
}
al[g2 & 3] = (uint32_t)((uint32_t)(e0.w == 2u ? (uint32_t)(e0.l ^ e0.l) : ae[g1 & 1].l) | (uint32_t)((uint32_t)(int8_t)a0[v0 & 15] >> (2 & 7)));
for (i1 = 252; i1 < 260; i1++) {
{ uint8_t t2 = (*p0); (*p0) = ae[0].b; ae[0].b = t2; }
e0.l = l0;
}
e2.a &= (uint8_t)e2.a;
return (e2.a == g2);
}

struct P3 f1(int8_t p0) {
B40 v0 = (B40)(uint8_t)e2.b;
int8_t v1 = (int8_t)g0;
uint8_t *q = &g0;
int16_t i3 = 0;
g1 = (uint8_t)((uint8_t)ae[g2 & 1].a + (uint8_t)(uint8_t)ae[g1 & 1].a);
i3 = 1;
while (i3 >= 0) {
i3--;
q = q;
a0[g1 & 15] = 144;
}
{ int8_t t4 = ae[g2 & 1].n; ae[g2 & 1].n = s0; s0 = t4; }
return as[g1 & 3];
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
{ bool r0 = f0(&g1, e0.n); mix((uint8_t)r0); }
{ struct P3 r1 = f1(ae[0].n); mix((uint8_t)r1.a); mixw((uint16_t)r1.w); }
dumpg();
{ bool r2 = f0(&g0, (int8_t)ae[g1 & 1].a); mix((uint8_t)r2); }
dumpg();
{ struct P3 r3 = f1(ae[g1 & 1].n); mix((uint8_t)r3.a); mixw((uint16_t)r3.w); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
