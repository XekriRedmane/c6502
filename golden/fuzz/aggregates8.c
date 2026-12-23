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
[[c6502::zeropage]] uint16_t g1 = 700;
[[c6502::zeropage]] uint8_t z0 = 9;
[[c6502::zeropage]] uint16_t z1 = 0x1234;
uint32_t gl = 0x89ABCDEFUL;
union U gu = {.l = 77};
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
volatile uint32_t vl = 0x10000UL;
static struct M f0(uint8_t a0, uint8_t * a1, union U a2, uint16_t a3, int16_t a4) {
  a0 &= 3;
  if (a0) { g1 += f0((uint8_t)(a0 - 1), &z0, (union U){.l = 0UL}, 9865u, (int16_t)38059u).c[1]; }
  { volatile uint8_t *vp1 = vb; (vp1[(g0 + 1) & 1])++; *vp1 ^= z0; g0 += (uint8_t)vp1[(g0 + 1) & 1]; vp1[(g0 + 1) & 1] = 15;  }
  return mm[z0 & 1];
}
static void f1(uint8_t a0) {
  a0 &= 3;
  tt[a0 & 3] = tt[(a0 + 1) & 3];
  { struct M *p2 = mm, *e3 = &mm[2]; do { struct M v4 = (struct M){.w = gp->n.w, .c[1] = (uint8_t)(3 + p2->c[(a0 + 1) & 3])}; if ((uint32_t)(gl & (uint32_t)~gl)) gp->n.a = g0; gp->u.s = (int16_t)((uint16_t)gp->u.s + (uint16_t)((uint16_t)(mm[(z0 + 1) & 1].w >> 7) - gp->w)); } while (++p2 != e3); }
  if (zp != zp) gp->u.b[3] = (uint8_t)((uint8_t)((uint16_t)(uint8_t)(127 | (*zp)) * 2u) - (uint8_t)63832u);
  if (a0) { f1((uint8_t)(a0 - 1)); }
  g1 += f0((*zp), &g0, (union U){.f = -0.25f}, z1, gp->u.s).w;
}
static void f2(uint8_t a0, uint8_t * a1, uint8_t a2, uint8_t a3, uint8_t a4) {
  switch ((uint16_t)((uint16_t)(!a0 ? (uint16_t)tt[(uint8_t)(g0 >> 1) & 3].s : z1) & 3)) { case 0: { uint16_t v5 = z1; } [[fallthrough]]; case 1: { g1 += f0(255, &a4, gu, (uint16_t)((uint16_t)(uint16_t)(z1 & g1) * 257u), (int16_t)gp->w).c[1]; } break; case 2: { for (uint8_t i6 = 0; i6 < 1; i6++) { for (struct S *p7 = nod; p7 != nod + 4; p7++) { { const char *q9 = buf, *w10 = buf; while (*q9 && *q9 == *w10) { q9++; w10++; } g0 = (uint8_t)(g0 * 3u + (uint8_t)(*q9 - *w10)); } p7->x->w |= (uint16_t)z0; if ((uint16_t)~gp->w) continue; } if (a0 > (uint8_t)~2) continue; } } break; default: { g1 -= (uint16_t)(uint32_t)(1UL - (uint32_t)nod[(a3 + 1) & 3].w); } }
  a2 >>= 5;
  switch ((uint8_t)(1 & 3)) { case 0: { { volatile uint8_t *vp12 = &vb[1]; *vp12 += (uint8_t)((uint8_t)((uint8_t)(g0 - 4) - (*a1)) - (*zp)); --*vp12; vp12[a2 & 1] += (uint8_t)((uint8_t)(uint16_t)(wt[(a4 + 1) & 3] - mm[1].w) & (uint8_t)~a2); (vp12[a2 & 1])++;  } } break; case 1: { if (gu.w[(uint8_t)(z0 >> 1) & 1] > g1) { g1 += f0(a3, &a4, gu, (uint16_t)(z1 | gp->x->w), gp->u.s).w; } else { if (!tt[a4 & 3].s) z0 = a0; for (struct S **pp13 = ps; pp13 < ps + 3; pp13++) { { volatile uint32_t *vp14 = &vl; *vp14 = (uint32_t)(*vp14 - *vp14);  } struct N v15 = (struct N){a2, g1}; for (struct S *p16 = nod; p16 != nod + 4; p16++) { p16->u.s = (int16_t)((uint16_t)p16->u.s + 0u); a3 = (uint8_t)tt[1].s; } } for (uint8_t (*row)[4] = m2; row < m2 + 4; row++) for (uint8_t j = 0; j < 4; j++) (*row)[j] ^= (uint8_t)(j + (uint8_t)(15 - 2)); } } break; default: { { uint8_t n20 = a4; for (uint8_t *q18 = by; q18 < by + 32; q18 += 2) q18[1] = *q18 ^ n20; } } }
  { struct S *p21 = nod + 4; while (p21 != nod) { p21--; f1((uint8_t)(a0 ^ 7)); { char *q23 = sb; const char *w24 = msg; while ((*q23++ = *w24++)); } } }
}
uint8_t * f3(uint8_t a0) {
  m2[g0 & 3][(a0 + 1) & 3] = nod[2].n.a;
  tt[(a0 + 1) & 3].s = (int8_t)((uint8_t)tt[(a0 + 1) & 3].s + (uint8_t)((uint8_t)((uint8_t)gp->u.w[z0 & 1] - (uint8_t)(gp->a + a0)) + (uint8_t)(1 - 15)));
  if ((uint8_t)~(uint8_t)(nod[(g0 + 1) & 3].a - gp->n.a) <= 3) (*zp) = (uint8_t)((uint8_t)gu.s ^ 7);
  return &by[15];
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
  g1 += f0(nod[g0 & 3].a, zp, (union U){.l = gl}, gp->x->w, gp->u.s).w; mix(g0); mix(g1);
  f1((uint8_t)(mm[1].c[g0 & 3] ^ gp->x->x->b[3])); mix(g0); mix(g1);
  f2(g0, zp, (uint8_t)(gp->x->x->b[i & 3] - gp->x->x->b[z0 & 3]), nod[z0 & 3].u.b[(i + 1) & 3], (uint8_t)tt[i & 3].s); mix(g0); mix(g1);
  *f3(gp->x->x->b[(uint8_t)(z0 >> 1) & 3]) += 3; mix(g0); mix(g1);
  g1 += f0((uint8_t)(gp->u.b[0] + g0), zp, (union U){.l = gl}, (uint16_t)~256u, gp->u.s).w; mix(g0); mix(g1);
  f1((*zp)); mix(g0); mix(g1);
  f2(mm[1].c[0], &z0, z0, gp->u.b[(g0 + 1) & 3], 143); mix(g0); mix(g1);
  *f3(4) += 3; mix(g0); mix(g1);
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
