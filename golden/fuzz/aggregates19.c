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
[[c6502::zeropage]] float gf = 2.5f;
double gd = -7.75;
extern struct S nod[4];
struct S nod[4] = {{1, 2, {3, 4, 5, 6}, {7, 8}, {.l = 9}, &nod[1]}, {11, 300, {1}, {2, 600}, {.b = {1, 2, 3, 4}}, &nod[2]}, {.x = &nod[3]}, {.a = 255, .x = &nod[0]}};
[[c6502::zeropage]] struct S *gp = &nod[2];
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
[[c6502::zeropage]] volatile uint16_t vw = 9;
volatile uint32_t vl = 0x10000UL;
static uint8_t f0(uint16_t a0, uint8_t a1, union U a2) {
  mm[1] = (struct M){.w = (uint16_t)(0u == 65535u ? a0 : nod[(a1 + 1) & 3].x->w), .c[1] = (uint8_t)(a1 - 15)};
  return (uint8_t)(0 & (uint8_t)(by[(z0 + 1) & 15] - gu.b[a1 & 3]));
}
uint8_t * f1(uint8_t a0, struct S * a1, uint8_t * a2, float a3) {
  a0 &= 3;
  if (((a1->x->a < (uint8_t)(a1->x->a + gp->a)) && (a1->u.s < gu.s))) (*zp) = a1->x->x->b[(uint8_t)(z0 >> 1) & 3];
  for (struct M *p1 = mm; p1 < mm + 2; p1++) { for (struct S **pp3 = ps; pp3 < ps + 3; pp3++) { { volatile uint16_t *vp4 = &vw; g0 += (uint8_t)*vp4; if (*vp4 & 1) g1++;  } } tt[1] = (struct T){a1->a, .v = {(uint8_t)(g0 ^ a1->x->x->b[0])}}; }
  tt[(uint8_t)(a0 >> 1) & 3].s = (int8_t)((uint8_t)tt[(uint8_t)(a0 >> 1) & 3].s + gp->x->a);
  if (a0) { *f1((uint8_t)(a0 - 1), a1, &g0, -0.25f) += 3; }
  return &by[z0 & 15];
}
static void f2(uint16_t a0) {
  struct T v5 = tt[2];
  { const char *q6 = sb, *w7 = msg; while (*q6 && *q6 == *w7) { q6++; w7++; } g1 ^= (uint8_t)(*q6 - *w7); }
  { struct S *p9 = nod + 4; while (p9 != nod) { p9--; p9->b[(uint8_t)(z0 >> 1) & 3] = tt[1].v[(uint8_t)(g0 >> 1) & 1]; if (256u == 32767u) { ; { struct T *p11 = tt + 4; while (p11 != tt) { p11--; p11->v[(uint8_t)(z0 >> 1) & 1] = (uint8_t)(v5.k + p9->b[(uint8_t)(g0 >> 1) & 3]); } } } if (gu.s >= (int16_t)(uint16_t)(g1 + p9->x->w)) { gu.s = (int16_t)((uint16_t)gu.s + (uint16_t)f0(65535u, (uint8_t)(gu.b[(uint8_t)(z0 >> 1) & 3] & p9->a), (union U){.l = (uint32_t)(p9->u.l | nod[(g0 + 1) & 3].u.l)})); { struct T *p13 = tt + 4; while (p13 != tt) { p13--; mm[(g0 + 1) & 1] = (struct M){.w = (uint16_t)(a0 - gp->n.w), .c[1] = (uint8_t)(gp->u.b[0] + v5.v[1])}; struct M v15 = mm[(g0 + 1) & 1]; for (uint8_t i16 = 0; i16 < 1; i16++) { p9->u.s = p9->u.s; if (p13 == p13) continue; } } } } else { { uint8_t n19 = 0; while (buf[n19]) n19++; char *q17 = buf, *w18 = buf + n19; while (q17 < w18) { char c = *--w18; *w18 = *q17; *q17++ = c; } } } } }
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
  if ((uint8_t)f0(32767u, (uint8_t)~i, (union U){.l = gp->u.l})) g0++; mix(g0); mix(g1);
  *f1((uint8_t)(0 ^ gp->x->a), gp, &z0, 1.5f) += 3; mix(g0); mix(g1);
  f2((uint16_t)(wt[3] - gp->w)); mix(g0); mix(g1);
  if ((uint8_t)f0(mm[1].w, (uint8_t)(tt[3].k / (127 | 1)), (union U){.f = gf})) g0++; mix(g0); mix(g1);
  *f1(gp->b[0], &nod[(uint8_t)(g0 >> 1) & 3], &gp->b[2], 3e7f) += 3; mix(g0); mix(g1);
  f2((uint16_t)(gp->n.w - 256u)); mix(g0); mix(g1);
  }
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
