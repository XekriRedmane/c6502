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
static uint8_t g0 = 26;
static uint8_t g1 = 105;
[[c6502::zeropage]] uint8_t g2 = 103;
static uint16_t w0 = 66;
uint16_t w1 = 9;
[[c6502::zeropage]] uint32_t l0 = 46;
B24 b0 = 110;
[[c6502::zeropage]] static int8_t s0 = 45;
static int16_t s1 = 36;
struct P9 e0 = {22, 87, 38, 84, 46};
static struct P3 e1 = {98, 30};
[[c6502::zeropage]] struct P2 e2 = {48, 5};
uint64_t q0 = 17;
volatile static uint8_t vg = 68;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
B24 f0(int32_t p0, B24 p1) {
int32_t v0 = (int32_t)(uint32_t)(l0 - ae[vg & 1].l);
B24 i1 = 0;
switch ((uint8_t)(ae[vg & 1].b | (uint8_t)(a0[g0 & 15] - vg))) {
case 0: a0[g0 & 15] = 3; break;
case 1: ae[vg & 1].a += a0[vg & 15];
if (e1.a & 0x80) {
g1 = 2;
} else {
e1 = e1;
} break;
case 2: q0 |= q0; 
}
for (i1 = 3; i1; i1--) {
{ B24 t2 = p1; p1 = b0; b0 = t2; }
}
++ae[1].l;
return (B24)(uint8_t)((uint8_t)(a1[vg & 7] >> 6) ^ (uint8_t)(((uint16_t)a1[vg & 7] >> 2 * (uint8_t)((e1.a & 7) & 7)) & 504u));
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
{ B24 r0 = f0((int32_t)l0, (B24)(b0 - (B24)1UL)); mixl((uint32_t)r0); }
dumpg();
{ B24 r1 = f0((int32_t)al[g2 & 3], (B24)65535UL); mixl((uint32_t)r1); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
