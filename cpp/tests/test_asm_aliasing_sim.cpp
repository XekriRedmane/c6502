#include <string>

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
  // `__zpabi_inc__p_0` plus 2, and the copy into `g` reads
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

TEST_CASE("asm_aliasing sim: a counter copied from a byte of an address-taken parameter") {
  // `&v` names only v's first byte, `__zpabi_f__v_0`. slot_coalescing
  // took v's high byte for unreachable by a pointer and gave it to the
  // counter `i`, which copies it, so the loop's `i--` changed `q[1]` and
  // what `look` read. The program returned 22816.
  const char* src = R"c(
        #include <stdint.h>
        uint8_t out[8];
        uint8_t g0 = 1;
        void look(const uint8_t *p) { g0 += p[1]; }
        uint8_t f(uint16_t w, uint16_t v, uint8_t b) {
          uint8_t *q = (uint8_t *)&v;
          uint8_t i = v >> 8;
          uint8_t s = b;
          do {
            out[i & 7] += b;
            s += q[1];
            look(q);
            i--;
          } while (i);
          return s + w;
        }
        int main(void) {
          uint16_t a = f(3, 0x0305u, 1);
          a = a * 7 + f(3, 0x0305u, 2);
          a = a * 7 + f(3, 0x0505u, 2);
          for (uint8_t i = 0; i < 8; i++) a = a * 3 + out[i];
          return (a + g0) & 0x7FFF;
        }
    )c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 11042);
  }
}

TEST_CASE("asm_aliasing sim: a loop counter in the high byte of an address-taken parameter") {
  // `v`'s high byte counts down, and `look` reads it through `at`.
  // counter_to_index_reg, and loop_counter_to_x when `look` keeps only
  // Y, took the byte for private to `f` and counted it in X, so `look`
  // read 9 on every pass. The program returned 7.
  const char* kLook[] = {"[[c6502::preserves_x, c6502::preserves_y]]",
                         "[[c6502::preserves_y]]"};
  for (const char* attrs : kLook) {
    const std::string src = std::string(R"c(
        #include <stdint.h>
        uint8_t s;
        const uint8_t *at;
        )c") + attrs + R"c( void look(void) { s += *at; }
        void f(uint8_t x, uint8_t y, uint16_t w, uint16_t v) {
          at = (uint8_t *)&v + 1;
          v = 0x0500;
          do {
            look();
            v -= 0x100;
          } while (v >> 8);
          s += x ^ y ^ w;
        }
        int main(void) {
          f(3, 5, 1, 9);
          f(3, 2, 1, 9);
          return s;
        }
    )c";
    for (const bool optimize : {false, true}) {
      INFO(attrs << " optimize=" << optimize);
      CHECK(build_sim(src, optimize).run().return_int() == 37);
    }
  }
}

TEST_CASE("asm_aliasing sim: a struct parameter's member read through its first byte") {
  // `p1.w` is read through the parameter's address, which
  // memory_value_propagation turned into `__zpabi_f0__p1_0+1`.
  // slot_coalescing gave `v1.w`'s high byte the slot `p1_1`, which no
  // instruction named after the write of `v1.w`, so `w0` got the high
  // byte of `~39420`, 0x66, in place of 0. The program returned 102.
  const char* src = R"c(
        #include <stdint.h>
        struct P1 { uint8_t a; };
        struct P4 { uint16_t w; uint16_t v; };
        uint16_t w0 = 0;
        uint8_t e0[9];
        uint8_t zb;
        uint8_t *gq = &zb;
        uint8_t f0(struct P1 p0, struct P4 p1) {
          struct P4 v1 = p1;
          uint8_t *q = gq;
          switch (*q) {
          case 4: e0[0] = 1; break;
          default: v1.w = 39420u;
          }
          if (1 != ~v1.w) {
            v1 = p1;
          }
          w0 = p1.w;
          return 0;
        }
        int main(void) {
          f0((struct P1){0}, (struct P4){w0, 52494u});
          return w0 >> 8;
        }
    )c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 0);
  }
}

TEST_CASE("asm_aliasing sim: a store through a struct parameter's first byte") {
  // `p1.w = 0` writes `__zpabi_f0__p1_0+4` and `+5`, and
  // constant_store_order took them for other bytes than `p1_4` and
  // `p1_5`, so it moved the read of `p1_5` for `v1` after the store.
  // The program returned 0.
  const char* src = R"c(
        #include <stdint.h>
        struct P6 { uint32_t l; uint16_t w; };
        int16_t s1 = 0;
        uint16_t aw;
        uint8_t f0(uint8_t *p0, struct P6 p1) {
          struct P6 v0 = p1;
          int16_t v1 = (int16_t)v0.w;
          p1.w = 0;
          s1 = v1;
          aw = !s1 * 120194u;
          return 0;
        }
        uint8_t a1[8];
        int main(void) {
          f0(&a1[7], (struct P6){0, 0xFF51});
          return (uint16_t)s1 >> 8;
        }
    )c";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(src, optimize).run().return_int() == 255);
  }
}

}  // namespace c6502::suite
