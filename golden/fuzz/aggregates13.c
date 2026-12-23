#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
union U { uint32_t l; uint16_t w[2]; uint8_t b[4]; int16_t s; float f; };
union D { double d; uint32_t l[2]; uint8_t b[8]; };
struct N { uint8_t a; uint16_t w; };
struct S { uint8_t a; uint16_t w; uint8_t b[4]; struct N n; union U u; struct S *x; };
struct T { uint8_t k; int8_t s; uint8_t v[2]; };
struct M { uint8_t c[4]; uint16_t w; };
[[c6502::zeropage]] uint8_t g0 = 3;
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
[[c6502::zeropage]] volatile uint32_t vl = 0x10000UL;
uint8_t f0(struct N, uint8_t, struct S *), f1(struct N, uint8_t, struct S *);
uint8_t (*const ft[4])(struct N, uint8_t, struct S *) = {f0, f1, f1, f0};
uint8_t f0(struct N a0, uint8_t a1, struct S * a2) {
  uint8_t *ap1 = (uint8_t *)&a0;
  { struct S *p2 = nod, *e3 = &nod[4]; do { { uint8_t *c4 = by + 5; uint8_t **pp5 = &c4; uint8_t i6 = 7; do { (*pp5)[1] = **pp5; *pp5 += 1; { uint8_t (*row)[4] = &m2[(uint8_t)(a1 >> 1) & 3]; (*row)[(uint8_t)(a1 >> 1) & 3] += g0; } } while (--i6); g1 += (uint16_t)(c4 - by); } ++a2->x->w; if (32767u > (uint16_t)(uint16_t)(a2->n.w & 65535u)) break; } while (++p2 != e3); }
  tt[(uint8_t)(z0 >> 1) & 3] = tt[(a1 + 1) & 3];
  for (uint8_t i7 = 2; i7-- != 0; ) { if ((uint8_t)~254 < a2->a) a2->n.a = a1; if ((int32_t)gl == (int32_t)(uint32_t)z1) { if (a2->u.l) return a2->a; } else { a2->b[(uint8_t)(a1 >> 1) & 3] = (uint8_t)(a0.a ^ (uint8_t)(a1 & (uint8_t)(gp->x->x->b[a1 & 3] - i7))); (*zp) = 4; { struct T *p8 = tt + 4; while (p8 != tt) { p8--; { volatile uint32_t *vp10 = &vl; *vp10 ^= gp->u.l; if (*vp10 & 1) g1++; *vp10 += 2202794332UL;  } { uint8_t n13 = 0; while (sb[n13]) n13++; char *q11 = sb, *w12 = sb + n13; while (q11 < w12) { char c = *--w12; *w12 = *q11; *q11++ = c; } } a2->u.s = (int16_t)((uint16_t)a2->u.s + z1); } } } }
  return (uint8_t)(a2->b[(uint8_t)(a1 >> 1) & 3] - (uint8_t)~gp->x->a);
}
uint8_t f1(struct N a0, uint8_t a1, struct S * a2) {
  uint8_t *ap14 = (uint8_t *)&a0 + 1;
  if (!(int32_t)(uint32_t)f0((struct N){2, 257u}, 4, gp)) a2->n.a = (uint8_t)tt[(a1 + 1) & 3].s;
  return (uint8_t)(a1 / (127 | 1));
}
struct N f2(uint8_t a0, uint16_t * a1) {
  a0 &= 3;
  if (a0) { g1 += f2((uint8_t)(a0 - 1), a1).w; }
  { struct T *p15 = tt; for (uint8_t i27 = 4; i27; i27--, p15++) { { struct M *p17 = mm; for (uint8_t i22 = 2; i22; i22--, p17++) { { uint8_t n21 = 0; while (buf[n21]) n21++; char *q19 = buf, *w20 = buf + n21; while (q19 < w20) { char c = *--w20; *w20 = *q19; *q19++ = c; } } } } for (uint16_t i23 = 5; i23-- != 0; ) { for (struct T *p24 = tt; p24 != tt + 4; p24++) { union U v26 = gu; if ((uint8_t)(gp->b[z0 & 3] | a0) != (uint8_t)p24->s) break; } } if (gp == gp) continue; } }
  switch ((uint8_t)(127 & 3)) { case 0: { if ((int32_t)(uint32_t)(gl + gl) > (int32_t)gl) { for (uint16_t i28 = 0; i28 != 1; i28++) { uint16_t *v29 = &g1; } } } break; case 1: { gp->x->w = (uint16_t)((uint16_t)((uint16_t)(*a1) & (uint16_t)(32767u + gp->n.w)) + (uint16_t)(65535u + gu.w[a0 & 1])); } break; default: { for (struct S **pp30 = ps; pp30 < ps + 3; pp30++) { { uint8_t *q31 = by + 16; uint8_t n33 = 16; const uint8_t *w32 = by; do { *q31++ = *w32++ ^ 128; } while (--n33); } } } }
  return (struct N){(uint8_t)(*zp), (uint16_t)(gp->n.w - gp->x->w)};
}
[[c6502::preserves_y]] uint8_t f3(uint8_t a0) {
  for (uint8_t i34 = 0; i34 < 1; i34++) { { uint16_t i35 = 0; while (i35 < 8) { m2[3][(a0 + 1) & 3] = 7; { uint16_t n38 = 1u; char *q36 = sb + 11; *q36 = 0; do { *--q36 = '0' + n38 % 10; } while (n38 /= 10); g0 += *q36; } if (!(uint8_t)((uint8_t)(a0 + g0) & g0)) { gp->x->a = z0; { uint8_t n41 = 0; const char *q39 = sb; while (*q39++) n41++; if (n41) g0++; } }; i35++; } } uint8_t v42 = 15; }
  for (char *q43 = sb; *q43; q43++) if (*q43 >= 'a' && *q43 <= 'z') *q43 -= 32;
  return gp->u.b[(uint8_t)(z0 >> 1) & 3];
}
static uint16_t f4(uint8_t a0, struct M a1, uint8_t a2) {
  a0 &= 3;
  if (a0) { g0 = (uint8_t)(g0 * 3u + (uint8_t)f4((uint8_t)(a0 - 1), a1, 127)); }
  uint8_t *ap46 = (uint8_t *)&a1;
  zp = ap46;
  mm[a0 & 1].w >>= 3;
  { uint16_t rr = gp->u.w[(a2 + 1) & 1]; zp = by; return rr; }
}
uint8_t * f5(uint8_t a0, uint16_t * a1) {
  { struct S **pp47 = &ps[(a0 + 1) & 1]; struct S *t = *pp47; *pp47 = ps[0]; ps[0] = t; do { { uint8_t *c48 = by + 5; uint8_t **pp49 = &c48; uint8_t i50 = 6; do { *++*pp49 = 3; uint8_t v51 = (uint8_t)((uint8_t)(a0 & (*pp47)->a) | 0); } while (--i50); g1 += (uint16_t)(c48 - by); } { uint16_t i52 = 5; do { gp->u.s = (*pp47)->u.s; { struct T *p53 = tt + 4; while (p53 != tt) { p53--; { struct T *p55 = tt, *e56 = &tt[4]; do { ++(*pp47)->a; } while (++p55 != e56); } { uint8_t i57 = 8; do { p53->v[a0 & 1] |= (uint8_t)(i57 - (*pp47)->x->a); (*pp47)->a = (uint8_t)((*pp47)->x->x->b[2] ? (*pp47)->n.a : (uint8_t)((*pp47)->x->x->b[(uint8_t)(g0 >> 1) & 3] ^ (uint8_t)((*pp47)->x->a ^ (*pp47)->n.a))); } while (--i57); } uint8_t v58 = (uint8_t)((uint8_t)((*pp47)->x->a ^ nod[(uint8_t)(g0 >> 1) & 3].x->a) & (uint8_t)(mm[a0 & 1].c[(z0 + 1) & 3] << 6)); } } } while (--i52); } } while (0); }
  { volatile uint8_t *vp59 = vb; vp59[(a0 + 1) & 1] += g0; vp59[(a0 + 1) & 1] = (uint8_t)(*vp59 - vp59[(a0 + 1) & 1]); *vp59 = by[13]; if (vp59[(a0 + 1) & 1] & 1) g1++;  }
  gu.w[(uint8_t)(a0 >> 1) & 1] += (uint16_t)((uint16_t)(uint16_t)(gp->x->w % (6439u | 1)) * 257u);
  for (char *q60 = sb; *q60; q60++) if (*q60 >= 'a' && *q60 <= 'z') *q60 -= 32;
  return &nod[(uint8_t)(z0 >> 1) & 3].a;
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
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f0(f2(i, &wt[(uint8_t)(z0 >> 1) & 3]), z0, gp)); mix(g0); mix(g1);
  if ((uint8_t)f1(f2(by[6], &wt[0]), z0, &nod[(uint8_t)(z0 >> 1) & 3])) g0++; mix(g0); mix(g1);
  g1 += f2(z0, &g1).a; mix(g0); mix(g1);
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f3((uint8_t)(gp->u.b[2] - g0))); mix(g0); mix(g1);
  g1 ^= (uint8_t)f4(i, (struct M){.w = z1, .c[1] = gp->b[(i + 1) & 3]}, gp->u.b[3]); mix(g0); mix(g1);
  *f5(gp->x->a, &z1) += 3; mix(g0); mix(g1);
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f0(f2(gp->u.b[(i + 1) & 3], &z1), (uint8_t)(by[1] ^ (*zp)), gp)); mix(g0); mix(g1);
  g0 = (uint8_t)(g0 * 3u + (uint8_t)ft[(z0 + 1) & 3](f2((*zp), &g1), (uint8_t)(z0 + g0), gp)); mix(g0); mix(g1);
  g1 += f2((*zp), &z1).a; mix(g0); mix(g1);
  if ((uint8_t)f3(gu.b[(uint8_t)(z0 >> 1) & 3])) g0++; mix(g0); mix(g1);
  g0 += (uint8_t)f4(7, mm[0], (uint8_t)(g0 - gp->a)); mix(g0); mix(g1);
  *f5(gp->a, &wt[(i + 1) & 3]) += 3; mix(g0); mix(g1);
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
