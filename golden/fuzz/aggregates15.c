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
[[c6502::zeropage]] volatile uint8_t vb[3] = {1, 2, 3};
volatile uint16_t vw = 9;
volatile uint32_t vl = 0x10000UL;
uint32_t f0(uint16_t a0, int8_t a1, uint16_t a2, uint16_t a3) {
  mm[1] = mm[(z0 + 1) & 1];
  gu.b[(z0 + 1) & 3] &= (uint8_t)(z0 << 5);
  { volatile uint32_t *vp1 = &vl; if (*vp1 & 1) g1++;  }
  if ((uint16_t)~(uint16_t)(gp->u.w[g0 & 1] ^ 32768u) != 57626u) g0 = gu.b[(z0 + 1) & 3];
  return (uint32_t)g0;
}
union U f1(struct S * a0, uint16_t * a1) {
  (*zp) += (uint8_t)(a0->n.a + (uint8_t)(127 & (uint8_t)(gu.b[0] >> 5)));
  return gu;
}
uint8_t * f2(uint16_t a0, float a1) {
  uint8_t *ap2 = (uint8_t *)&a0 + 1;
  switch ((uint16_t)((uint16_t)((uint16_t)(gp->n.w + z1) + (uint16_t)((uint16_t)((uint16_t)mm[(g0 + 1) & 1].w * 65535u) + (uint16_t)(z1 - 255u))) & 3)) { case 0: { { uint8_t *c3 = by + 7; uint8_t **pp4 = &c3; uint8_t i5 = 1; do { g0 ^= *(*pp4)++; for (struct S *p6 = nod; p6 != nod + 4; p6++) { { char *q8 = buf; const char *w9 = sb; while ((*q8++ = *w9++)); } } if ((((int32_t)gl <= (int32_t)gu.l) || (((gp->n.w > a0) || ((int32_t)1UL > (int32_t)65536UL))))) break; } while (--i5); g1 += (uint16_t)(c3 - by); } } break; case 1: { for (uint16_t i11 = 0; i11 != 8; i11++) { { volatile uint8_t *vp12 = &vb[1]; *vp12 = (*zp); *vp12 ^= (uint8_t)(gp->a + (uint8_t)(128 + (uint8_t)(*ap2))); *vp12 = (uint8_t)((uint8_t)((uint8_t)(!0u ? tt[(z0 + 1) & 3].v[(uint8_t)(g0 >> 1) & 1] : gp->x->a) + 7) | nod[3].x->x->b[0]);  } uint32_t v13 = gl; } } [[fallthrough]]; case 2: { struct M v14 = (struct M){.w = 255u, .c[1] = (uint8_t)~(*ap2)}; } break; case 3: { tt[(z0 + 1) & 3].s = (int8_t)(uint8_t)((uint8_t)~by[(z0 + 1) & 15] - (*ap2)); } [[fallthrough]]; case 4: { { volatile uint16_t *vp15 = &vw; *vp15 ^= (uint16_t)(uint16_t)(uint8_t)(gp->b[(uint8_t)(z0 >> 1) & 3] | z0);  } } [[fallthrough]]; case 5: { for (uint8_t i16 = 7; i16-- != 0; ) { tt[g0 & 3].s = tt[i16 & 3].s; } } break; default: { a0 -= (uint16_t)(0u ^ a0); } }
  for (struct S **pp17 = ps; pp17 < ps + 3; pp17++) { tt[3].s = (int8_t)((uint8_t)tt[3].s + (*zp)); struct T v18 = tt[g0 & 3]; (*pp17)->x->x->b[2] = (*pp17)->u.b[1]; }
  *gp = nod[0];
  for (uint8_t i19 = 2; i19-- != 0; ) { if ((int32_t)gl > (int32_t)(uint32_t)(gp->u.l + gp->u.l)) { tt[2] = (struct T){(uint8_t)(32768u <= 257u ? z0 : 255), .v = {(uint8_t)~gp->u.b[1]}}; gu.l = (uint32_t)(z0 != tt[i19 & 3].v[1] ? (uint32_t)(gl ^ gl) : nod[(z0 + 1) & 3].u.l); } else { for (char *q20 = sb; *q20; q20++) if (*q20 >= 'a' && *q20 <= 'z') *q20 -= 32; ++gu.b[z0 & 3]; for (char *q23 = buf; *q23; q23++) if (*q23 >= 'a' && *q23 <= 'z') *q23 -= 32; } }
  return &nod[2].a;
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
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f0((uint16_t)(z1 & mm[i & 1].w), tt[1].s, (uint16_t)(z1 % (256u | 1)), (uint16_t)(z1 << 4))); mix(g0); mix(g1);
  g1 += f1(gp, &z1).l; mix(g0); mix(g1);
  *f2(wt[g0 & 3], gf) += 3; mix(g0); mix(g1);
  g1 ^= (uint8_t)f0((uint16_t)(z1 - gp->x->w), tt[1].s, (uint16_t)~g1, g1); mix(g0); mix(g1);
  g1 += f1(&nod[3], &wt[2]).b[1]; mix(g0); mix(g1);
  *f2(gp->n.w, -0.25f) += 3; mix(g0); mix(g1);
  }
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
