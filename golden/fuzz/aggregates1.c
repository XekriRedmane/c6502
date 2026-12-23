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
[[c6502::zeropage]] uint32_t gl = 0x89ABCDEFUL;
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
uint16_t f0(struct N, uint8_t), f1(struct N, uint8_t);
uint16_t (*const ft[4])(struct N, uint8_t) = {f0, f1, f1, f0};
uint16_t f0(struct N a0, uint8_t a1) {
  switch ((uint8_t)(254 & 7)) { case 0: { { struct S *p1 = nod, *e2 = &nod[4]; do { uint16_t v3 = (uint16_t)((uint16_t)257u - (uint16_t)(gu.w[1] + g1)); p1->u.s = (int16_t)(uint16_t)(g1 | (uint16_t)((uint16_t)v3 * 256u)); } while (++p1 != e2); } } break; case 1: { { int8_t i4 = 3; do { if ((uint16_t)(uint16_t)(gp->u.w[(uint8_t)(a1 >> 1) & 1] >> 7)) { { uint16_t n7 = 5381; for (const char *q5 = buf; *q5; ) n7 = n7 * 33u ^ (uint8_t)*q5++; g1 += n7; } if ((uint32_t)(32767u >= gp->x->w ? 4294967295UL : gu.l)) { gp->a += (uint8_t)~(uint8_t)gp->u.s; gp->w -= (uint16_t)(gp->x->w - gp->x->w); } { struct T *p8 = tt, *e9 = &tt[4]; do { z0 = (uint8_t)((uint8_t)((uint16_t)4 * 1u) - 4); } while (++p8 != e9); } } { uint8_t i10 = 0; while (i10 < 3) { { uint8_t *c11 = by + 2; uint8_t **pp12 = &c11; uint8_t i13 = 2; do { (*pp12)[1] = **pp12; *pp12 += 1; tt[2].s = (int8_t)((uint8_t)tt[2].s + (**pp12)); if ((uint8_t)((uint8_t)(gu.b[(a1 + 1) & 3] - z0) & 255) >= gp->n.a) ; } while (--i13); g1 += (uint16_t)(c11 - by); } { struct M *p14 = mm + 2; while (p14 != mm) { p14--; ; } } gp->x->w += 26726u; if (zp == zp) ;; i10++; } } } while (--i4); } } break; case 2: { if (gp != gp) gp->x->a = (uint8_t)(gu.b[(uint8_t)(a1 >> 1) & 3] & (uint8_t)~(uint8_t)~a1); } [[fallthrough]]; case 3: { { uint8_t *c16 = by + 2; uint8_t **pp17 = &c16; uint8_t i18 = 3; do { (*pp17)[1] = **pp17; *pp17 += 1; ; if (a1) break; } while (--i18); g1 += (uint16_t)(c16 - by); } } [[fallthrough]]; case 4: { { const char *q19 = sb, *w20 = sb; while (*q19 && *q19 == *w20) { q19++; w20++; } g1 ^= (uint8_t)(*q19 - *w20); } } break; case 5: { gp->b[(a1 + 1) & 3] >>= 3; } break; default: { { volatile uint32_t *vp22 = &vl; *vp22 ^= nod[z0 & 3].u.l; if (*vp22 & 1) g1++;  } } }
  return (uint16_t)(int8_t)a0.a;
}
uint16_t f1(struct N a0, uint8_t a1) {
  { struct T *p23 = tt; for (uint8_t i27 = 4; i27; i27--, p23++) { a0 = a0; { struct S **pp25 = &ps[(a1 + 1) & 1]; struct S *t = *pp25; *pp25 = ps[0]; ps[0] = t; do { struct M v26 = mm[(uint8_t)(a1 >> 1) & 1]; if (!(int32_t)(uint32_t)(gp->u.l + 4294967295UL)) break; } while (0); } } }
  return wt[z0 & 3];
}
uint8_t f2(uint16_t * a0, struct S * a1) {
  if ((uint8_t)ft[2]((struct N){(uint8_t)(65535u <= 65535u ? gp->x->x->b[z0 & 3] : a1->x->a), (*a0)}, (uint8_t)ft[(uint8_t)(g0 >> 1) & 3]((struct N){a1->x->a, gp->x->w}, a1->n.a))) g0++;
  for (struct M *p28 = mm; p28 != mm + 2; p28++) { { volatile uint8_t *vp30 = vb; if (vp30[(g0 + 1) & 1] & 1) g1++; vp30[(g0 + 1) & 1] ^= gp->n.a; --vp30[(g0 + 1) & 1]; vp30[(g0 + 1) & 1] ^= (uint8_t)((uint8_t)(z0 == g0 ? (uint8_t)(a1->u.b[2] | gp->a) : gp->a) | (uint8_t)(3 - gp->b[0]));  } }
  tt[2].s = (int8_t)((uint8_t)tt[2].s + (uint8_t)((uint8_t)(2 & a1->a) + (uint8_t)(int32_t)nod[2].u.l));
  return (uint8_t)(gp->a & (uint8_t)ft[1]((struct N){1, 32767u}, mm[0].c[3]));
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
  for (uint8_t i = 0; i < 3; i++) {
  g0 += (uint8_t)f0((struct N){gu.b[2], g1}, z0); mix(g0); mix(g1);
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f1((struct N){g0, mm[(uint8_t)(z0 >> 1) & 1].w}, (uint8_t)(i ^ gp->b[(uint8_t)(z0 >> 1) & 3]))); mix(g0); mix(g1);
  g0 += (uint8_t)f2(&z1, gp); mix(g0); mix(g1);
  g0 += (uint8_t)f0((struct N){z0, nod[(z0 + 1) & 3].u.w[(uint8_t)(i >> 1) & 1]}, gu.b[(uint8_t)(g0 >> 1) & 3]); mix(g0); mix(g1);
  g1 ^= (uint8_t)f1((struct N){i, 255u}, tt[3].v[(g0 + 1) & 1]); mix(g0); mix(g1);
  if ((uint8_t)f2(&g1, gp)) g0++; mix(g0); mix(g1);
  }
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
