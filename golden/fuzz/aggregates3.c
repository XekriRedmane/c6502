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
[[c6502::zeropage]] uint16_t wt[4] = {1, 256, 0xFFFF, 0x80};
uint8_t m2[4][4];
[[c6502::zeropage]] uint8_t *zp = by;
char buf[16] = "Hello, wor";
char sb[16] = "help";
const char msg[] = "some text z";
volatile uint8_t vb[3] = {1, 2, 3};
volatile uint16_t vw = 9;
volatile uint32_t vl = 0x10000UL;
union U f0(uint16_t a0, struct N a1) {
  uint8_t *ap1 = (uint8_t *)&a1;
  zp = ap1;
  for (uint8_t i2 = 0; i2 != 1; i2++) { uint8_t *v3 = ap1; gu.w[1] <<= 6; }
  { union U rr = (union U){.l = gu.l}; zp = by; return rr; }
}
struct N f1(uint8_t a0, uint8_t a1, union U * a2, union U * a3) {
  if (gp == gp) a0 = (uint8_t)~gp->x->a;
  for (uint8_t (*row)[4] = m2; row < m2 + 4; row++) for (uint8_t j = 0; j < 4; j++) (*row)[j] ^= (uint8_t)(j + (uint8_t)~z0);
  return (struct N){(uint8_t)(2 <= 4 ? 1 : g0), (uint16_t)(g1 + gp->w)};
}
static uint16_t f2(struct S * a0, struct S * a1, uint16_t a2) {
  switch ((uint8_t)(a1->b[3] & 15)) { case 0: { { struct M *p4 = mm; for (uint8_t i7 = 2; i7; i7--, p4++) { { uint16_t i6 = 0; while (i6 < 5) { --gp->u.w[(g0 + 1) & 1]; switch ((uint16_t)((uint16_t)((uint16_t)((uint16_t)(a0->n.w + 32767u) + (uint16_t)tt[(uint8_t)(g0 >> 1) & 3].s) << 4) & 7)) { case 0: { a0->n.a = a0->b[2]; } break; case 1: { gp->x->w ^= a1->n.w; } break; case 2: { a1->x->a = gp->x->x->b[(uint8_t)(z0 >> 1) & 3]; } break; case 3: { gp->u.w[(uint8_t)(z0 >> 1) & 1] >>= 3; } break; case 4: { tt[(g0 + 1) & 3].v[g0 & 1] &= (uint8_t)(a0->u.b[(uint8_t)(g0 >> 1) & 3] ^ 3); } break; default: { wt[2] &= a0->x->w; } } if ((uint16_t)256u == a2) ;; i6++; } } tt[2].s = (int8_t)(uint8_t)((uint8_t)(a1->u.b[(uint8_t)(g0 >> 1) & 3] << 2) & (uint8_t)(7 << 1)); if (nod[(uint8_t)(z0 >> 1) & 3].u.s) continue; } } } break; case 1: { if (!a2) { a0->x->a ^= a0->a; { uint8_t *c8 = by + 1; uint8_t **pp9 = &c8; uint8_t i10 = 7; do { (*pp9)[1] = **pp9; *pp9 += 1; gu = (union U){.f = 1.5f}; } while (--i10); g1 += (uint16_t)(c8 - by); } { struct S *p11 = nod, *e12 = &nod[4]; do { uint8_t v13 = (uint8_t)(a1->x->a - (uint8_t)~gp->n.a); if ((uint8_t)~254 != v13) { p11->x->w ^= (uint16_t)a1->b[(uint8_t)(g0 >> 1) & 3]; gp->u.s = (int16_t)wt[g0 & 3]; } } while (++p11 != e12); } } } [[fallthrough]]; case 2: { g1 += f0(a0->n.w, f1((uint8_t)(128 << 7), 4, &gu, &gu)).w[0]; } break; case 3: { a0->x->w = a0->w; } break; default: { a0->w >>= 1; } }
  { struct T *p14 = tt; for (uint8_t i23 = 4; i23; i23--, p14++) { { struct S *p16 = nod + 4; while (p16 != nod) { p16--; { struct S **pp18 = &ps[0]; struct S *t = *pp18; *pp18 = ps[0]; ps[0] = t; do { if ((uint8_t)~(*pp18)->b[(uint8_t)(z0 >> 1) & 3]) { mm[(uint8_t)(g0 >> 1) & 1].c[(g0 + 1) & 3] = (uint8_t)(z0 + (uint8_t)(p16->u.b[(uint8_t)(g0 >> 1) & 3] << 3)); gp->x->a += (uint8_t)(uint8_t)(p16->x->a << 6); } else { p16->u.b[(z0 + 1) & 3] = (uint8_t)((uint8_t)((uint8_t)((*pp18)->n.a / (0 | 1)) + p16->n.a) + gp->a); --z0; } uint8_t v19 = (uint8_t)((uint8_t)(2 != 4 ? p16->u.b[3] : (*pp18)->u.b[(uint8_t)(z0 >> 1) & 3]) ^ p16->n.a); } while (0); } } } { char *q20 = buf; const char *w21 = msg; while ((*q20++ = *w21++)); } if ((uint16_t)p14->s >= (uint16_t)((uint16_t)(z1 ^ a0->n.w) | (uint16_t)(3812u >> 4))) continue; } }
  for (char *q24 = buf; *q24; q24++) if (*q24 >= 'a' && *q24 <= 'z') *q24 -= 32;
  ((uint8_t)(a0->a / (254 | 1)) ? a0 : a1)->u.b[g0 & 3] ^= z0;
  return a2;
}
static uint8_t f3(uint16_t a0, uint16_t a1, uint16_t a2) {
  for (uint8_t i27 = 0; i27 != 8; i27++) { union D v28 = {.d = gd}; gp->u.s = (int16_t)(uint16_t)((uint16_t)(uint16_t)tt[z0 & 3].s * 55875u); ; }
  for (struct S **pp29 = ps; pp29 < ps + 3; pp29++) { if ((int32_t)gl <= (int32_t)2426834329UL) { mm[z0 & 1].c[(z0 + 1) & 3] |= (uint8_t)((*pp29)->a << 2); { uint8_t (*row)[4] = &m2[(z0 + 1) & 3]; (*row)[z0 & 3] += (uint8_t)mm[1].w; } for (char *q30 = buf; *q30; q30++) if (*q30 >= 'a' && *q30 <= 'z') *q30 -= 32; } else { float v33 = 3e7f; { volatile uint8_t *vp34 = vb; vp34[(z0 + 1) & 1] = (*pp29)->a; if (vp34[(z0 + 1) & 1] & 1) g1++;  } } }
  if (tt[(uint8_t)(g0 >> 1) & 3].s != (int8_t)(uint8_t)(tt[(uint8_t)(g0 >> 1) & 3].v[0] - gp->b[1])) { g1 += f0((uint16_t)((uint16_t)(a1 + wt[g0 & 3]) - (uint16_t)(nod[(g0 + 1) & 3].n.w | z1)), f1((uint8_t)(z0 | z0), (uint8_t)nod[(g0 + 1) & 3].u.s, &gu, &gu)).l; }
  return mm[g0 & 1].c[1];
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
  g1 += f0(gp->u.w[1], f1(g0, tt[g0 & 3].v[(g0 + 1) & 1], &gu, &gu)).l; mix(g0); mix(g1);
  g1 += f1((uint8_t)(by[(uint8_t)(g0 >> 1) & 15] + g0), 15, &gu, &gu).a; mix(g0); mix(g1);
  g0 += (uint8_t)f2(gp, gp, (uint16_t)(255u & nod[(uint8_t)(g0 >> 1) & 3].u.w[1])); mix(g0); mix(g1);
  if ((uint8_t)f3((uint16_t)(g1 | g1), z1, gu.w[(z0 + 1) & 1])) g0++; mix(g0); mix(g1);
  g1 += f0(65535u, f1(nod[0].x->x->b[z0 & 3], gp->b[z0 & 3], &gu, &gu)).w[0]; mix(g0); mix(g1);
  g1 += f1(g0, (uint8_t)(254 - gp->x->x->b[g0 & 3]), &gu, &gu).w; mix(g0); mix(g1);
  g1 ^= (uint8_t)f2(&nod[(uint8_t)(i >> 1) & 3], gp, 32767u); mix(g0); mix(g1);
  g0 += (uint8_t)f3(z1, mm[(uint8_t)(i >> 1) & 1].w, (uint16_t)(gp->w | 256u)); mix(g0); mix(g1);
  }
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
