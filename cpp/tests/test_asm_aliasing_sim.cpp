#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("asm_aliasing sim: two pointers to one buffer") {
  // Under -O `p[i]` and `q[i]` are `(zp),Y` through two bases, and the
  // read through `p` after the store through `q` must see the 9.
  // (1 + 2 + 3 + 4) + 4 * 9 = 46.
  const char* src = R"c(
        unsigned char buf[4];
        unsigned char g(unsigned char *p, unsigned char *q) {
            unsigned char s = 0;
            for (unsigned char i = 0; i < 4; i++) {
                p[i] = i + 1;
                s += q[i];
                q[i] = 9;
                s += p[i];
            }
            return s;
        }
        int main(void) { return g(buf, buf); }
    )c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 46);
  }
}

TEST_CASE("asm_aliasing sim: a member of a struct parameter written through its address") {
  // Under -O the write of `p.b` goes through the parameter's address,
  // which names `__zpabi_inc__p_0+2`, and the copy into `g` reads
  // `__zpabi_inc__p_2`. The two name one byte, and the write used to
  // be dropped as a dead store to a different one, and the carry into
  // `p.a`'s high byte with it. (0x00FF + 1) + (2 + 1) * 1000 = 3256.
  const char* src = R"c(
        struct s { int a; int b; };
        struct s g;
        void inc(struct s p) {
            p.a = p.a + 1;
            p.b = p.b + 1;
            g = p;
        }
        int main(void) {
            struct s v = {0xFF, 2};
            inc(v);
            return g.a + g.b * 1000;
        }
    )c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 3256);
  }
}

}  // namespace c6502::suite
