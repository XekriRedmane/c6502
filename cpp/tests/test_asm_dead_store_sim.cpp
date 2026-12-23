#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("asm_dead_store sim: a pointer kept in numbered zero-page bytes") {
  // A function without a private pool keeps a pointer in numbered
  // zero-page bytes, `ZP(addr)`. A load through it reads both bytes,
  // though the bytes the load reaches can't be in the pool. The stores
  // of a pointer an indirect call returned were dropped, and `pick()[0]`
  // read through whatever the bytes held.
  const char* src = R"c(
            unsigned char table[8] = {10, 20, 30, 40, 50, 60, 70, 80};
            static unsigned char *last(void) { return &table[7]; }
            static unsigned char *(*pick)(void) = last;
            int main(void) { unsigned char *c = pick(); return *c; }
        )c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 80);
  }
}

TEST_CASE("asm_dead_store sim: a tail call keeps the stores to an address-taken local") {
  // A `JMP` to another function (a tail call) leaves the function's own
  // `__local_*` bytes dead, except one whose address the function takes,
  // since the callee may have been given it. Before this, `return
  // sum(a, 3);` with a local array `a` lost the stores that fill `a`,
  // and `sum` read whatever was there.
  const char* src = R"c(unsigned char sum(unsigned char *a, unsigned char n) {
    unsigned char s = 0; while (n--) s += a[n]; return s; }
unsigned char wrap(void) {
    unsigned char a[3]; a[0] = 4; a[1] = 5; a[2] = 6;
    return sum(a, 3); }
int main(void) { return wrap(); }
)c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 15);
  }
}

TEST_CASE("asm_dead_store sim: DPTR set before a call and used after it") {
  // f1 sets DPTR to `vp3 + 1`, calls f0, and stores through DPTR. The
  // store of DPTR before the call went because DPTR dies at a call, and
  // the one after it because f0's summary left DPTR alone, so f1 stored
  // through whatever DPTR held.
  const char* src = R"c(
#include <stdint.h>
union U { uint32_t l; uint16_t w[2]; uint8_t b[4]; float f; };
struct N { uint8_t a; uint16_t w; };
struct S { uint8_t a; uint16_t w; uint8_t b[4]; struct N n; union U u; struct S *x; };
uint8_t g0 = 0;
extern struct S nod[4];
struct S nod[4] = {{1, 2, {3, 4, 5, 6}, {7, 8}, {.l = 9}, &nod[1]},
                   {11, 300, {1}, {2, 600}, {.b = {1, 2, 3, 4}}, &nod[2]},
                   {.x = &nod[3]},
                   {.a = 255, .x = &nod[0]}};
struct S *gp = &nod[2];
uint8_t vb[3] = {1, 2, 3};
uint16_t f0(struct N a0, uint16_t a1, uint32_t a2) { return 0; }
uint16_t f1(union U a0, float a1, uint16_t a2) {
  uint8_t *vp3 = &vb[1];
  vp3[1] ^= f0((struct N){g0, a2}, gp->u.w[0], 0);
  gp->u.l--;
  return 0;
}
uint16_t h;
void mix(uint16_t v) { h = (h ^ v) + 1; }
int main(void) {
  for (uint8_t i = 0; i < 3; i++) g0 = f1((union U){.f = 1.5f}, 3e7f, 32767u);
  for (uint8_t k = 0; k < 4; k++) mix(nod[k].u.w[1]);
  return h;
}
)c";
  CHECK(both_paths(src) == PipelineReturns{-1026, -1026});
}

}  // namespace c6502::suite
