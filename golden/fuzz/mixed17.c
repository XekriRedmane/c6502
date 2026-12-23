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
uint8_t g0 = 37;
[[c6502::zeropage]] static uint8_t g1 = 90;
uint8_t g2 = 117;
static uint16_t w0 = 49;
static uint16_t w1 = 110;
[[c6502::zeropage]] static uint32_t l0 = 108;
B24 b0 = 70;
int8_t s0 = 104;
int16_t s1 = 112;
static struct P9 e0 = {69, 15, 91, 81, 8};
static struct P3 e1 = {10, 64};
[[c6502::zeropage]] static struct P2 e2 = {76, 18};
[[c6502::zeropage]] volatile static uint8_t vg = 117;
uint8_t a0[16];
uint8_t a1[8];
uint16_t aw[8];
uint32_t al[4];
struct P3 as[4];
struct P9 ae[2];
static uint32_t f0(void) {
uint32_t v0 = l0;
uint32_t v1 = (uint32_t)(al[g1 & 3] | al[vg & 3]);
uint8_t *q = &g0;
uint8_t i1 = 0;
int8_t i3 = 0;
i1 = 5;
do {
--l0;
i1--;
} while (i1);
{ uint32_t t2 = al[g0 & 3]; al[g0 & 3] = l0; l0 = t2; }
for (i3 = 7; i3; i3--) {
--v1;
}
e1.w = (uint16_t)((uint16_t)(B24)1135969UL ^ (uint16_t)((uint16_t)~as[vg & 3].w | (uint16_t)a0[i1 & 15]));
return (uint32_t)((uint32_t)19088743UL + (uint32_t)((uint32_t)256UL - v1));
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
{ uint32_t r0 = f0(); mixl((uint32_t)r0); }
{ uint32_t r1 = f0(); mixl((uint32_t)r1); }
dumpg();
dumpg();
return acc & 0x7FFF;
}
