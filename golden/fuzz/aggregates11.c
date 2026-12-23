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
volatile uint8_t vb[3] = {1, 2, 3};
[[c6502::zeropage]] volatile uint16_t vw = 9;
volatile uint32_t vl = 0x10000UL;
void f0(uint8_t, struct N, uint8_t *), f1(uint8_t, struct N, uint8_t *);
void (*const ft[4])(uint8_t, struct N, uint8_t *) = {f0, f1, f1, f0};
void f0(uint8_t a0, struct N a1, uint8_t * a2) {
  *gp = *gp;
}
void f1(uint8_t a0, struct N a1, uint8_t * a2) {
  { volatile uint32_t *vp1 = &vl; g0 += (uint8_t)*vp1; --*vp1; if (*vp1 & 1) g1++;  }
}
static void f2(uint8_t a0) {
  switch ((uint8_t)((uint8_t)((uint8_t)~(uint8_t)(15 % (3 | 1)) - (uint8_t)(4 - (uint8_t)(1018040742UL >= 65536UL ? g0 : a0))) & 3)) { case 0: { { uint16_t n4 = 5381; for (const char *q2 = msg; *q2; ) n4 = n4 * 33u ^ (uint8_t)*q2++; g1 += n4; } } break; case 1: { { volatile uint32_t *vp5 = &vl; *vp5 += (uint32_t)~(uint32_t)((uint32_t)(gl & 1UL) + (uint32_t)gp->w); *vp5 += (uint32_t)((uint32_t)(nod[a0 & 3].u.l + (uint32_t)gp->b[2]) | 0UL); g0 += (uint8_t)*vp5;  } } [[fallthrough]]; case 2: { (*zp) = (uint8_t)(a0 + (uint8_t)(uint8_t)(z0 + a0)); } [[fallthrough]]; case 3: { f1(a0, (struct N){a0, (uint16_t)(nod[(a0 + 1) & 3].u.w[g0 & 1] + 32768u)}, &z0); } [[fallthrough]]; default: { if (!(uint16_t)4) gu.b[(uint8_t)(a0 >> 1) & 3] = (uint8_t)((uint8_t)((uint8_t)(2 <= 160 ? g0 : gp->b[3]) >> 2) << 1); } }
  for (char *q6 = sb; *q6; q6++) if (*q6 >= 'a' && *q6 <= 'z') *q6 -= 32;
  if (((gp == gp) && (a0 < (uint8_t)((uint16_t)a0 * 0u)))) { if (((gp->w <= (uint16_t)(gp->w + mm[a0 & 1].w)) || (gp->u.b[(uint8_t)(g0 >> 1) & 3] < (uint8_t)~(*zp)))) { { uint8_t (*row)[4] = &m2[(a0 + 1) & 3]; (*row)[2] += (uint8_t)((uint8_t)(mm[(g0 + 1) & 1].c[a0 & 3] & g0) + (uint8_t)~(uint8_t)(7 & a0)); } ft[3](3, (struct N){(uint8_t)(a0 + g0), 255u}, zp); } a0 = (uint8_t)(32767u > 255u ? 127 : (uint8_t)(254 ^ gp->n.a)); { uint8_t n11 = 0; while (sb[n11]) n11++; char *q9 = sb, *w10 = sb + n11; while (q9 < w10) { char c = *--w10; *w10 = *q9; *q9++ = c; } } } else { for (struct S *p12 = nod; p12 < nod + 4; p12++) { if (256u < (uint16_t)(p12->n.w + (uint16_t)(gp->n.w >> 6))) { p12->n.w = (uint16_t)((uint16_t)(p12->w ^ z1) & (uint16_t)((uint16_t)p12->a & p12->n.w)); tt[0].s = tt[(uint8_t)(a0 >> 1) & 3].s; } p12->u.s = nod[a0 & 3].u.s; gp->u.s = nod[1].u.s; } mm[(uint8_t)(a0 >> 1) & 1] = (struct M){.w = 257u, .c[1] = gp->n.a}; gp->u.w[(g0 + 1) & 1] <<= 1; }
  { uint8_t n16 = 0; while (sb[n16]) n16++; char *q14 = sb, *w15 = sb + n16; while (q14 < w15) { char c = *--w15; *w15 = *q14; *q14++ = c; } }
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
  f0((uint8_t)(!0UL ? g0 : z0), (struct N){z0, gp->n.w}, &gp->b[3]); mix(g0); mix(g1);
  f1((uint8_t)(gp->x->x->b[z0 & 3] & 0), (struct N){by[(g0 + 1) & 15], g1}, &gp->b[2]); mix(g0); mix(g1);
  f2(gu.b[g0 & 3]); mix(g0); mix(g1);
  f0((uint8_t)(gp->u.b[g0 & 3] - by[z0 & 15]), (struct N){0, z1}, &g0); mix(g0); mix(g1);
  ft[(i + 1) & 3]((*zp), (struct N){by[13], z1}, &by[(z0 + 1) & 15]); mix(g0); mix(g1);
  f2((uint8_t)~i); mix(g0); mix(g1);
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
