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
[[c6502::zeropage]] volatile uint8_t vb[3] = {1, 2, 3};
volatile uint16_t vw = 9;
volatile uint32_t vl = 0x10000UL;
uint16_t f0(struct M a0) {
  tt[3].s = (int8_t)(uint8_t)((uint16_t)gp->u.b[g0 & 3] * 4u);
  nod[(uint8_t)(g0 >> 1) & 3].a = gp->n.a;
  for (uint16_t i1 = 0; i1 != 3; i1++) { tt[2] = tt[(uint8_t)(g0 >> 1) & 3]; for (struct S **pp2 = ps; pp2 < ps + 3; pp2++) { { uint8_t n5 = 0; while (buf[n5]) n5++; char *q3 = buf, *w4 = buf + n5; while (q3 < w4) { char c = *--w4; *w4 = *q3; *q3++ = c; } } nod[(g0 + 1) & 3].u.s = (int16_t)((uint16_t)nod[(g0 + 1) & 3].u.s + (uint16_t)((uint16_t)((uint16_t)(*pp2)->w - (uint16_t)~257u) ^ (uint16_t)~(uint16_t)(mm[0].w >> 1))); (*pp2)->u.l = gp->u.l; if ((uint8_t)((*pp2)->b[(g0 + 1) & 3] > 254 ? z0 : gp->a) <= (uint8_t)((uint16_t)3 * 255u)) break; } }
  for (char *q6 = sb; *q6; q6++) if (*q6 >= 'a' && *q6 <= 'z') *q6 -= 32;
  return 61851u;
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
  if ((uint8_t)f0((struct M){.w = g1, .c[1] = tt[(g0 + 1) & 3].k})) g0++; mix(g0); mix(g1);
  g0 += (uint8_t)f0((struct M){.w = 257u, .c[1] = nod[3].x->x->b[g0 & 3]}); mix(g0); mix(g1);
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
