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
[[c6502::zeropage]] struct T tt[4] = {{1, -1, {2, 3}}, {4, 5}, {.s = -128}};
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
uint8_t f0(struct S *, struct N, struct N), f1(struct S *, struct N, struct N);
uint8_t (*const ft[4])(struct S *, struct N, struct N) = {f0, f1, f1, f0};
uint8_t f0(struct S * a0, struct N a1, struct N a2) {
  { uint8_t n3 = 0; const char *q1 = sb; while (*q1++) n3++; g1 ^= n3; }
  { volatile uint8_t *vp4 = vb; *vp4 = (uint8_t)(*vp4 - vp4[(z0 + 1) & 1]); vp4[(z0 + 1) & 1] = a0->a; (*vp4)++;  }
  gp->n.a = (uint8_t)(int16_t)(uint16_t)(gp->n.w & a0->w);
  return tt[2].k;
}
uint8_t f1(struct S * a0, struct N a1, struct N a2) {
  { uint8_t n7 = 0; const char *q5 = msg; while (*q5++) n7++; g0 = (uint8_t)(g0 * 3u + n7); }
  ((uint8_t)(gp->u.b[g0 & 3] & (uint8_t)(7 + a0->x->a)) > 2 ? a0 : a0)->x->a += (uint8_t)((uint8_t)65535u & (uint8_t)((uint8_t)(g0 >> 5) + 54));
  switch ((uint8_t)((uint8_t)(int8_t)a0->n.a & 15)) { case 0: { (a0 != a0 ? gp : a0)->a += (uint8_t)~90; } [[fallthrough]]; case 1: { if (a0 != gp) return gp->u.b[(g0 + 1) & 3]; } [[fallthrough]]; case 2: { { volatile uint16_t *vp8 = &vw; *vp8 += (uint16_t)(256u >> 7);  } } break; default: { { volatile uint16_t *vp9 = &vw; if (*vp9 & 1) g1++; *vp9 >>= 2; (*vp9)++;  } } }
  return nod[(z0 + 1) & 3].n.a;
}
static uint8_t * f2(uint8_t a0, uint8_t * a1) {
  (*zp) = a0;
  return &by[15];
}
[[c6502::preserves_y]] uint8_t f3(struct T a0, struct S * a1, uint8_t a2, uint16_t a3) {
  { const char *q10 = sb, *w11 = sb; while (*q10 && *q10 == *w11) { q10++; w11++; } if ((uint8_t)(*q10 - *w11)) g0++; }
  return 128;
}
static struct N f4(uint8_t a0, struct N a1) {
  { uint8_t (*row)[4] = &m2[(uint8_t)(a0 >> 1) & 3]; (*row)[a0 & 3] += (uint8_t)(uint16_t)(gu.w[1] - (uint16_t)(127 <= 15 ? gp->u.w[0] : gp->n.w)); }
  { uint8_t n15 = 0; while (sb[n15]) n15++; char *q13 = sb, *w14 = sb + n15; while (q13 < w14) { char c = *--w14; *w14 = *q13; *q13++ = c; } }
  union U v16 = gu;
  struct T v17 = (struct T){a0, .v = {(uint8_t)(3 - g0)}};
  return (struct N){gp->b[(a0 + 1) & 3], (uint16_t)(nod[(uint8_t)(a0 >> 1) & 3].x->w << 2)};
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
  g1 ^= (uint8_t)f0(gp, f4(gp->x->x->b[3], (struct N){254, 58055u}), f4(i, (struct N){254, 1u})); mix(g0); mix(g1);
  g1 ^= (uint8_t)f1(&nod[0], f4(by[(z0 + 1) & 15], (struct N){0, 256u}), f4(gp->x->a, (struct N){128, 1u})); mix(g0); mix(g1);
  *f2(gp->n.a, &z0) += 3; mix(g0); mix(g1);
  g0 = (uint8_t)(g0 * 3u + (uint8_t)f3(tt[g0 & 3], &nod[(uint8_t)(i >> 1) & 3], i, (uint16_t)(int32_t)1UL)); mix(g0); mix(g1);
  g1 += f4(130, f4(gp->a, (struct N){4, 255u})).w; mix(g0); mix(g1);
  g1 ^= (uint8_t)f0(&nod[z0 & 3], f4(i, (struct N){255, 255u}), f4(gp->u.b[0], (struct N){127, 255u})); mix(g0); mix(g1);
  if ((uint8_t)f1(gp, f4(tt[2].v[g0 & 1], (struct N){4, 32767u}), f4(gp->x->a, (struct N){3, 32767u}))) g0++; mix(g0); mix(g1);
  *f2((uint8_t)nod[3].n.w, &g0) += 3; mix(g0); mix(g1);
  if ((uint8_t)f3((struct T){7, .v = {by[4]}}, &nod[g0 & 3], (uint8_t)(by[i & 15] - i), (uint16_t)(gu.w[(z0 + 1) & 1] % (32768u | 1)))) g0++; mix(g0); mix(g1);
  g1 += f4((uint8_t)~z0, f4(i, (struct N){127, 32768u})).w; mix(g0); mix(g1);
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
