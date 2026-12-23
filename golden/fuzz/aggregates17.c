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
[[c6502::zeropage]] uint32_t gl = 0x89ABCDEFUL;
[[c6502::zeropage]] union U gu = {.l = 77};
float gf = 2.5f;
double gd = -7.75;
extern struct S nod[4];
struct S nod[4] = {{1, 2, {3, 4, 5, 6}, {7, 8}, {.l = 9}, &nod[1]}, {11, 300, {1}, {2, 600}, {.b = {1, 2, 3, 4}}, &nod[2]}, {.x = &nod[3]}, {.a = 255, .x = &nod[0]}};
[[c6502::zeropage]] struct S *gp = &nod[2];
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
void f0(uint8_t *, uint16_t), f1(uint8_t *, uint16_t);
void (*const ft[4])(uint8_t *, uint16_t) = {f0, f1, f1, f0};
void f0(uint8_t * a0, uint16_t a1) {
  tt[(g0 + 1) & 3].s = tt[(uint8_t)(z0 >> 1) & 3].s;
  tt[2] = tt[z0 & 3];
}
void f1(uint8_t * a0, uint16_t a1) {
  for (uint8_t i1 = 0; i1 != 1; i1++) { { uint8_t *c2 = by + 7; uint8_t **pp3 = &c2; uint8_t i4 = 4; do { *++*pp3 = (uint8_t)((uint8_t)((*a0) + 127) + gu.b[1]); mm[0] = mm[(uint8_t)(z0 >> 1) & 1]; } while (--i4); g1 += (uint16_t)(c2 - by); } if ((uint16_t)((uint16_t)(a1 - mm[z0 & 1].w) | gp->x->w) >= (uint16_t)((uint16_t)(z1 + z1) ^ (uint16_t)(a1 + a1))) break; }
  { volatile uint32_t *vp5 = &vl; g0 += (uint8_t)*vp5; *vp5 = gu.l; *vp5 = (uint32_t)(*vp5 - *vp5); if (*vp5 & 1) g1++;  }
  struct T v6 = tt[z0 & 3];
}
[[c6502::preserves_x, c6502::preserves_y]] uint8_t f2(uint8_t * a0, struct N a1) {
  f1(zp, (uint16_t)(!z1 ? gp->x->w : a1.w));
  switch ((uint8_t)(z0 & 3)) { case 0: { ; } break; case 1: { { volatile uint16_t *vp7 = &vw; *vp7 = (uint16_t)(*vp7 - *vp7); g0 += (uint8_t)*vp7; *vp7 += 32767u; g0 += (uint8_t)*vp7;  } } break; case 2: { (*a0) <<= 7; } break; case 3: { if (zp != a0) tt[(z0 + 1) & 3].v[(z0 + 1) & 1] = (*a0); } break; case 4: { switch ((uint8_t)((*a0) & 7)) { case 0: { { volatile uint8_t *vp8 = vb; if (*vp8 & 1) g1++;  } } break; case 1: { if (nod[g0 & 3].u.s > (int16_t)g1) { for (uint8_t i9 = 0; i9 < 1; i9++) { gu.s = (int16_t)(uint16_t)(gp->n.w ^ gp->w); } } else { uint8_t v10 = (*a0); m2[2][z0 & 3] = 128; } } break; default: { { struct T *p11 = tt; for (uint8_t i17 = 4; i17; i17--, p11++) { { uint8_t *c13 = by + 8; uint8_t **pp14 = &c13; uint8_t i15 = 2; do { *(*pp14)++ += (uint8_t)((uint8_t)~128 | p11->k); gp->u.s = (int16_t)((uint16_t)gp->u.s + (uint16_t)(z1 >> 2)); } while (--i15); g1 += (uint16_t)(c13 - by); } --nod[g0 & 3].w; { volatile uint8_t *vp16 = vb; g0 += (uint8_t)vp16[(z0 + 1) & 1];  } } } } } } break; case 5: { { uint8_t n20 = 0; while (sb[n20]) n20++; char *q18 = sb, *w19 = sb + n20; while (q18 < w19) { char c = *--w19; *w19 = *q18; *q18++ = c; } } } break; default: { if (gp != gp) return (uint8_t)((uint8_t)((uint16_t)a1.a * 128u) >> 5); } }
  if (nod[3].u.s > (int16_t)32768u) nod[3].x->x->b[(uint8_t)(g0 >> 1) & 3] = (uint8_t)~gp->n.a;
  return (uint8_t)((uint8_t)(gp->u.b[(uint8_t)(g0 >> 1) & 3] / (1 | 1)) % (254 | 1));
}
struct M f3(int16_t a0, union U a1) {
  switch ((uint16_t)(256u & 7)) { case 0: { { uint8_t *c21 = by + 6; uint8_t **pp22 = &c21; uint8_t i23 = 3; do { (*pp22)[1] = **pp22; *pp22 += 1; { uint8_t *q24 = by + 3; uint8_t n26 = 8; const uint8_t *w25 = by; do { *q24++ = *w25++ ^ 2; } while (--n26); } } while (--i23); g1 += (uint16_t)(c21 - by); } } [[fallthrough]]; case 1: { { struct S **pp27 = &ps[0]; struct S *t = *pp27; *pp27 = ps[0]; ps[0] = t; do { gp->x->a &= (uint8_t)((uint16_t)(uint8_t)((uint8_t)(by[(g0 + 1) & 15] ^ (*pp27)->u.b[2]) + tt[3].v[(uint8_t)(g0 >> 1) & 1]) * 7u); } while (0); } } break; case 2: { for (uint8_t i28 = 2; i28-- != 0; ) { g0 <<= 6; if ((uint16_t)(nod[(uint8_t)(z0 >> 1) & 3].x->w ^ (uint16_t)(g1 | nod[1].w)) > z1) { switch ((uint16_t)((uint16_t)(z1 & (uint16_t)(255u + (uint16_t)((uint16_t)32767u * 256u))) & 15)) { case 0: { gp->x->a = a1.b[z0 & 3]; } break; case 1: { ++gu.b[1]; } [[fallthrough]]; case 2: { ; } [[fallthrough]]; default: { ++g1; } } { struct T *p29 = tt, *e30 = &tt[4]; do { gp->u.w[1] >>= 7; } while (++p29 != e30); } } else { *gp = nod[i28 & 3]; gp->b[(z0 + 1) & 3] = (uint8_t)((int16_t)z1 >= (int16_t)a1.w[0] ? gp->b[i28 & 3] : 3); } tt[(uint8_t)(g0 >> 1) & 3].s = tt[1].s; } } break; case 3: { uint8_t v31 = by[(z0 + 1) & 15]; } [[fallthrough]]; case 4: { z1 = (uint16_t)(gp->n.w - (uint16_t)((uint16_t)(g1 - 257u) + 4418u)); } break; default: { nod[3] = nod[3]; } }
  { struct S **pp32 = &ps[(uint8_t)(z0 >> 1) & 1]; struct S *t = *pp32; *pp32 = ps[0]; ps[0] = t; do { { volatile uint32_t *vp33 = &vl; --*vp33;  } if (gl > (uint32_t)(gp->u.l & nod[3].u.l)) continue; } while (0); }
  a1.b[(uint8_t)(g0 >> 1) & 3] = (uint8_t)~a1.b[(uint8_t)(z0 >> 1) & 3];
  return (struct M){.w = 32768u, .c[1] = (uint8_t)(gp->n.a - nod[(uint8_t)(g0 >> 1) & 3].x->a)};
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
  ft[z0 & 3](&g0, (uint16_t)(z1 ^ gp->u.w[0])); mix(g0); mix(g1);
  f1(&by[g0 & 15], (uint16_t)(gp->u.w[g0 & 1] - wt[0])); mix(g0); mix(g1);
  if ((uint8_t)f2(&z0, (struct N){(*zp), gp->n.w})) g0++; mix(g0); mix(g1);
  g1 += f3(nod[(g0 + 1) & 3].u.s, (union U){.f = -0.25f}).w; mix(g0); mix(g1);
  ft[3](&by[10], wt[z0 & 3]); mix(g0); mix(g1);
  f1(&z0, (uint16_t)~32767u); mix(g0); mix(g1);
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f2(&z0, (struct N){gp->x->a, gp->u.w[(z0 + 1) & 1]})); mix(g0); mix(g1);
  g1 += f3(gp->u.s, gu).c[1]; mix(g0); mix(g1);
  }
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
