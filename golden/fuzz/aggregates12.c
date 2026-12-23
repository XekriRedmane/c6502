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
union U gu = {.l = 77};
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
struct T f0(uint8_t a0, uint32_t a1, uint16_t a2) {
  a0 &= 3;
  if (a0) { g1 += f0((uint8_t)(a0 - 1), a1, mm[(uint8_t)(z0 >> 1) & 1].w).v[0]; }
  union U v1 = (union U){.l = (uint32_t)(0UL ^ nod[(uint8_t)(a0 >> 1) & 3].u.l)};
  { volatile uint8_t *vp2 = &vb[1]; --*vp2; vp2[g0 & 1] += 4; vp2[g0 & 1] = (uint8_t)((uint8_t)~22 - 3);  }
  for (char *q3 = buf; *q3; q3++) if (*q3 >= 'a' && *q3 <= 'z') *q3 -= 32;
  if (!tt[(uint8_t)(z0 >> 1) & 3].s) gp->x->a = a0;
  return (struct T){a0, .v = {(uint8_t)mm[(g0 + 1) & 1].w}};
}
union U f1(struct N a0, int8_t a1, uint8_t a2) {
  { uint8_t n8 = 0; const char *q6 = msg; while (*q6++) n8++; if (n8) g0++; }
  union D v9 = {.d = gd};
  { volatile uint8_t *vp10 = &vb[1]; vp10[0] = gu.b[1]; vp10[0] = (uint8_t)((uint16_t)(uint8_t)((uint16_t)(uint8_t)(by[(uint8_t)(a2 >> 1) & 15] % (4 | 1)) * 254u) * 0u);  }
  return gu;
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
  g1 += f0(gu.b[(g0 + 1) & 3], (uint32_t)(gl % (2022658280UL | 1)), 5435u).v[0]; mix(g0); mix(g1);
  g1 += f1((struct N){2, 256u}, (int8_t)g0, (uint8_t)(i - 219)).b[1]; mix(g0); mix(g1);
  g1 += f0((*zp), (uint32_t)~gl, (uint16_t)nod[z0 & 3].a).v[0]; mix(g0); mix(g1);
  g1 += f1((struct N){gp->a, gp->x->w}, (int8_t)by[3], (uint8_t)(tt[(z0 + 1) & 3].s ? i : gp->x->a)).l; mix(g0); mix(g1);
  }
  sum_scalars(); sum_rest();
  return h & 0x7FFF;
}
