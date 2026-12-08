// Byte-indexed accesses to static arrays of structs (`LDA o+m,X`) and
// link-time address arithmetic (`#<(o+k)`) give the values computed
// here in both pipelines.
#include <cstdint>
#include <string>
#include <tuple>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

const std::string kRecs = R"c(
struct rec { unsigned char t[5]; unsigned int w; unsigned char a; };
struct rec r[4] = {
    {{1, 2, 3, 4, 5}, 1000, 7},
    {{6, 7, 8, 9, 10}, 2000, 8},
    {{11, 12, 13, 14, 15}, 3000, 9},
    {{16, 17, 18, 19, 20}, 4000, 10},
};
)c";
std::string codegen_o(const std::string& src) { return codegen(src, Pipeline::kOptimized); }

void check(const auto& src, const auto& expected) {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto got = build_sim(src, optimize).run().return_int();
    CHECK(got == (expected & 0xFFFF));
  }
}

TEST_CASE("static_indexed_access: member reads") {
  auto src = kRecs + R"c(
        unsigned char a(unsigned char i) { return r[i].a; }
        unsigned int w(unsigned char i) { return r[i].w; }
        unsigned char t(unsigned char i, unsigned char j) {
            return r[i].t[j];
        }
        int main(void) {
            return a(3) + a(0) + w(2) + t(1, 4) + t(3, 0);
        }
        )c";
  check(src, 10 + 7 + 3000 + 10 + 16);
  auto body = between(codegen_o(src), "\na:\n", "\nw:\n");
  CHECK(contains(body, "r+7,X"));
  CHECK(!contains(replace_all(replace_all(body, "#<", ""), "#>", ""), "("));
}

TEST_CASE("static_indexed_access: member writes") {
  auto src = kRecs + R"c(
        void put(unsigned char i, unsigned char v, unsigned int x) {
            r[i].a = v;
            r[i].w = x;
        }
        int main(void) {
            put(2, 99, 12345);
            put(0, 1, 2);
            return r[2].a + r[2].w + r[0].a + r[0].w + r[1].a;
        }
        )c";
  check(src, 99 + 12345 + 1 + 2 + 8);
}

TEST_CASE("static_indexed_access: address of member") {
  auto src = kRecs + R"c(
        unsigned char deref(const unsigned char *p) { return *p; }
        int main(void) {
            unsigned char s = 0;
            for (unsigned char i = 0; i < 4; i++) s += deref(&r[i].a);
            return s + deref(&r[2].t[3]);
        }
        )c";
  check(src, 7 + 8 + 9 + 10 + 14);
}

TEST_CASE("static_indexed_access: constant address folds") {
  auto src = kRecs + R"c(
        unsigned char deref(const unsigned char *p) { return *p; }
        int main(void) { return deref(&r[2].a); }
        )c";
  check(src, 9);
  CHECK(contains(codegen_o(src), "#<(r+23)"));
}

TEST_CASE("static_indexed_access: index types and sizes") {
  // An int index into a small array, and an array too big for
  // byte offsets (the 16-bit path).
  std::string src = R"c(
        unsigned int small[10] = {0, 10, 20, 30, 40, 50, 60, 70, 80, 90};
        unsigned int big[200];
        unsigned int f(int i) { return small[i]; }
        unsigned int g(unsigned char i) { return big[i]; }
        int main(void) {
            big[150] = 7; big[3] = 5;
            return f(9) + f(0) + g(150) + g(3);
        }
        )c";
  check(src, 90 + 0 + 7 + 5);
}

TEST_CASE("static_indexed_access: constant added to index") {
  // `t[x + 1]` reads `t+1,X`, and `w[x + 1]` reads `w+2,Y` and
  // `w+3,Y`, since the high byte of the result goes to X. `(uint8_t)(x + 1)` wraps at 255, so `u` keeps the
  // add.
  std::string src = R"c(
        unsigned char t[8] = {1, 2, 3, 4, 5, 6, 7, 8};
        unsigned int w[4] = {100, 200, 300, 400};
        unsigned char s[4];
        unsigned char f(unsigned char x) { return t[x + 1] + t[2 + x]; }
        unsigned int g(unsigned char x) { return w[x + 1]; }
        void h(unsigned char x, unsigned char v) { s[x + 1] = v; }
        unsigned char u(unsigned char x) {
            return t[(unsigned char)(x + 1)];
        }
        int main(void) {
            h(2, 9);
            return f(0) + f(5) + g(2) + s[3] + u(255) + u(6);
        }
        )c";
  check(src, 2 + 3 + (7 + 8) + 400 + 9 + 1 + 8);
  auto asm_of = codegen_o(src);
  auto f = between(asm_of, "\nf:\n", "\ng:\n");
  CHECK(contains(f, "t+1,X"));
  CHECK(contains(f, "t+2,"));
  auto g = between(asm_of, "\ng:\n", "\nh:\n");
  CHECK(contains(g, "w+2,Y"));
  CHECK(contains(g, "w+3,Y"));
  auto h = between(asm_of, "\nh:\n", "\nu:\n");
  CHECK(contains(h, "s+1,X"));
  auto u = between(asm_of, "\nu:\n", "\nmain:\n");
  CHECK(!contains(u, "t+1,"));
}

TEST_CASE("static_indexed_access: small 2-D and 3-D arrays") {
  // C, S, and W span at most 255 bytes, so `o[r][c]` uses `o,X` with
  // the row's offset and the column summed in a byte. E spans 256
  // bytes, so `c99_to_tac` scales its row index in 16 bits (one past
  // its end is offset 256), and the pass leaves it to the pointer. P is
  // 300 bytes and keeps the pointer too.
  std::string src = R"c(
        #include <stdint.h>
        uint8_t C[11][3];
        uint8_t S[7][14][2];
        uint16_t W[4][8];
        uint8_t E[2][128];
        uint8_t P[3][100];
        uint8_t screen[3];
        void row(uint8_t r) {
            for (uint8_t c = 0; c < 3; c++) screen[c] = C[r][c];
        }
        uint8_t strip(uint8_t f, uint8_t line, uint8_t col) {
            return S[f][line - 0x95][col - 7];
        }
        uint16_t word(uint8_t r, uint8_t c) { return W[r][c]; }
        void put(uint8_t r, uint8_t c, uint8_t v) { C[r][c + 1] = v; }
        uint8_t edge(uint8_t r, uint8_t c) { return E[r][c]; }
        uint8_t big(uint8_t r, uint8_t c) { return P[r][c]; }
        int main(void) {
            for (uint8_t i = 0; i < 33; i++) ((uint8_t *)C)[i] = i;
            S[6][13][1] = 77;
            S[2][5][0] = 9;
            W[3][7] = 1234;
            E[1][127] = 55;
            P[2][99] = 66;
            row(10);
            put(4, 1, 99);
            return screen[0] + screen[2] + strip(6, 0x95 + 13, 8) + strip(2, 0x95 + 5, 7)
                + word(3, 7) + C[4][2] + edge(1, 127) + big(2, 99);
        }
        )c";
  check(src, 30 + 32 + 77 + 9 + 1234 + 99 + 55 + 66);
  auto asm_of = codegen_o(src);
  for (const char* name : {"row", "strip", "word", "put"}) {
    INFO(name);
    auto body = between(asm_of, std::string("\n") + name + ":\n", "RTS");
    CHECK(!contains(replace_all(replace_all(body, "#<", ""), "#>", ""), "("));
  }
  CHECK(contains(between(asm_of, "\nbig:\n", "RTS"), "),Y"));
}

// The load and the store of `g[y][x] |= b` share one byte sum of the
// row offset and the column, and so do the four accesses of `both`.
// The row offset, `(((y << 2) + y) << 1) + y`, takes the other two
// CLCs.
TEST_CASE("static_indexed_access: read-modify-write shares the index") {
  auto src = R"c(
        unsigned char g[11][11], h[11][11];
        void set(unsigned char y, unsigned char x, unsigned char b) { g[y][x] |= b; }
        void both(unsigned char y, unsigned char x, unsigned char b) {
            g[y][x] ^= b;
            h[y][x] |= b;
        }
        int main(void) {
            set(3, 4, 5);
            set(3, 4, 0x10);
            set(10, 10, 7);
            both(10, 10, 3);
            both(2, 9, 40);
            both(2, 9, 2);
            return g[3][4] + g[10][10] + h[10][10] + g[2][9] + h[2][9];
        }
        )c";
  check(src, 0x15 + 4 + 3 + 42 + 42);
  auto asm_of = codegen_o(src);
  for (const char* name : {"set", "both"}) {
    INFO(name);
    auto body = between(asm_of, std::string("\n") + name + ":\n", "RTS");
    CHECK(count(body, "CLC") == 3);
  }
}

}  // namespace
}  // namespace c6502::suite
