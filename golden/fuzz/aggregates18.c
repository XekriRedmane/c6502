#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
union U { uint32_t l; uint16_t w[2]; uint8_t b[4]; int16_t s; float f; };
union D { double d; uint32_t l[2]; uint8_t b[8]; };
struct N { uint8_t a; uint16_t w; };
struct S { uint8_t a; uint16_t w; uint8_t b[4]; struct N n; union U u; struct S *x; };
struct T { uint8_t k; int8_t s; uint8_t v[2]; };
struct M { uint8_t c[4]; uint16_t w; };
uint8_t g0 = 3;
uint16_t g1 = 700;
[[c6502::zeropage]] uint8_t z0 = 9;
[[c6502::zeropage]] uint16_t z1 = 0x1234;
uint32_t gl = 0x89ABCDEFUL;
[[c6502::zeropage]] union U gu = {.l = 77};
float gf = 2.5f;
double gd = -7.75;
extern struct S nod[4];
struct S nod[4] = {{1, 2, {3, 4, 5, 6}, {7, 8}, {.l = 9}, &nod[1]}, {11, 300, {1}, {2, 600}, {.b = {1, 2, 3, 4}}, &nod[2]}, {.x = &nod[3]}, {.a = 255, .x = &nod[0]}};
struct S *gp = &nod[2];
struct S *ps[3] = {&nod[2], &nod[0], &nod[1]};
struct T tt[4] = {{1, -1, {2, 3}}, {4, 5}, {.s = -128}};
struct M mm[2] = {{{1, 2, 3, 4}, 5}, {{9}, 1000}};
uint8_t by[40] = {1, 2, 3, 250, 128};
uint16_t wt[4] = {1, 256, 0xFFFF, 0x80};
uint8_t m2[4][4];
[[c6502::zeropage]] uint8_t *zp = by;
char buf[16] = "Hello, wor";
char sb[16] = "help";
const char msg[] = "some text z";
volatile uint8_t vb[3] = {1, 2, 3};
volatile uint16_t vw = 9;
[[c6502::zeropage]] volatile uint32_t vl = 0x10000UL;
uint16_t f0(struct M a0, uint8_t a1, uint32_t a2) {
  uint8_t *ap1 = (uint8_t *)&a0;
  zp = ap1;
  mm[1] = (struct M){.w = nod[(uint8_t)(a1 >> 1) & 3].u.w[(a1 + 1) & 1], .c[1] = (uint8_t)(g0 | gp->b[(uint8_t)(a1 >> 1) & 3])};
  gp->a &= (uint8_t)((uint8_t)(z0 + (uint8_t)((*zp) + a1)) - gu.b[a1 & 3]);
  { uint16_t rr = 257u; zp = by; return rr; }
}
[[c6502::preserves_x]] void f1(uint8_t a0) {
  if (((!z0) || (!gp->b[a0 & 3]))) { { uint8_t *q2 = by + 16; uint8_t n4 = 5; const uint8_t *w3 = by; do { *q2++ = *w3++ ^ 15; } while (--n4); } }
  ;
  if (127 != (uint8_t)((uint8_t)1u & 7)) gp->n.a = 2;
}
static uint8_t f2(uint8_t a0, struct S * a1) {
  a0 &= 3;
  if (a0) { if ((uint8_t)f2((uint8_t)(a0 - 1), &nod[a0 & 3])) g0++; }
  { uint8_t n7 = 127; for (uint8_t *q5 = by; q5 < by + 32; q5 += 2) q5[1] = *q5 ^ n7; }
  return z0;
}
uint16_t h;
static void mix(uint16_t v) { h = (uint16_t)((h << 5 | h >> 11) ^ v) + 1; }
static void sum_scalars(void) {
  mix(z0); mix(z1); mix((uint16_t)gl); mix((uint16_t)(gl >> 16)); mix(gu.w[0]); mix(gu.w[1]); mix(vw); mix((uint16_t)vl); mix((uint16_t)(vl >> 16));
}
static void sum_node(uint8_t k) {
  mix(nod[k].a); mix(nod[k].w); mix(nod[k].b[k]); mix(nod[k].b[0]); mix(nod[k].n.a); mix(nod[k].n.w); mix(nod[k].u.w[0]); mix(nod[k].u.w[1]); mix((uint16_t)(nod[k].x - nod));
}
static void sum_tables(uint8_t k) {
  mix(tt[k].k); mix((uint8_t)tt[k].s); mix(tt[k].v[1]); mix(wt[k]); mix(m2[k][k]); mix(m2[k][1]); mix(mm[k & 1].w); mix(mm[k & 1].c[k]); mix(vb[k & 1]);
}
static void sum_rest(void) {
  for (uint8_t k = 0; k < 4; k++) { sum_node(k); sum_tables(k); }
  for (uint8_t k = 0; k < 40; k++) mix(by[k]);
  for (uint8_t k = 0; k < 16; k++) { mix((uint8_t)buf[k]); mix((uint8_t)sb[k]); }
  mix((uint16_t)(zp == by)); mix((uint16_t)(gp - nod));
  union U t; t.f = gf; mix(t.w[0]); mix(t.w[1]);
}
int main(void) {
  uint8_t i = 1;
  g0 += (uint8_t)f0(mm[i & 1], (uint8_t)(z0 >> 7), gu.l); mix(g0); mix(g1);
  f1(128); mix(g0); mix(g1);
  g1 ^= (uint8_t)f2((uint8_t)tt[2].s, gp); mix(g0); mix(g1);
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f0((struct M){.w = gp->x->w, .c[1] = (*zp)}, (uint8_t)(tt[(uint8_t)(i >> 1) & 3].k ^ z0), gp->u.l)); mix(g0); mix(g1);
  f1((uint8_t)(gp->u.b[(uint8_t)(z0 >> 1) & 3] + i)); mix(g0); mix(g1);
  g0 += (uint8_t)f2((uint8_t)((*zp) ^ gp->a), gp); mix(g0); mix(g1);
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
