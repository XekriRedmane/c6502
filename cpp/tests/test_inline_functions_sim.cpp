#include <cstddef>
#include <cstdint>
#include <string>
#include <string_view>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

const std::vector<ReturnCase> kCases = {
    // Each argument's side effects happen once, in order, before the
    // body, which reads its parameter twice.
    {"argument_side_effects", R"c(
        unsigned char log[4];
        unsigned char n;
        static unsigned char note(unsigned char v) { log[n++] = v; return v; }
        static int pair(int a, int b) { return a * 10 + b + a; }
        int main(void) {
            int r = pair(note(3), note(5));
            return r * 100 + log[0] * 10 + log[1] + n * 1000;
        }
    )c",
     2000 + 3800 + 30 + 5},
    // Several returns, used in an expression and in tail position.
    {"returns", R"c(
        static int sign(int x) {
            if (x < 0) return -1;
            if (x == 0) return 0;
            return 1;
        }
        static int tail(int x) { return sign(x - 5); }
        int main(void) {
            return (sign(-7) + 2) * 100 + (sign(0) + 2) * 10
                + sign(9) + tail(2) * 1000;
        }
    )c",
     -1000 + 100 + 20 + 1},
    // A void function with an early return, and a pointer result read
    // through, as Ali Baba's next_string is.
    {"void_and_pointer", R"c(
        unsigned char text[] = { 2, 'a', 'b', 3, 'c', 'd', 'e', 1, 'f' };
        unsigned char g;
        static void bump(unsigned char by) { if (by == 0) return; g += by; }
        static const unsigned char *next(const unsigned char *s) {
            return s + s[0] + 1;
        }
        int main(void) {
            const unsigned char *m = text;
            for (unsigned char i = 0; i < 2; i++) m = next(m);
            bump(0);
            bump(4);
            bump(5);
            return m[1] + g * 1000;
        }
    )c",
     'f' + 9000},
    // A copy inside a loop: each pass gets the parameter's new value,
    // and a local of the copy starts from its initializer each time.
    {"in_a_loop", R"c(
        static unsigned int tri(unsigned char k) {
            unsigned int s = 0;
            while (k) s += k--;
            return s;
        }
        int main(void) {
            unsigned int t = 0;
            for (unsigned char i = 1; i <= 4; i++) t += tri(i);
            return t;
        }
    )c",
     1 + 3 + 6 + 10},
    // A very small function whose calls in loops are inlined and whose
    // calls outside them stay, so that the program runs both the copies
    // and the function.
    {"tiny_in_loops", R"c(
        #include <stdint.h>
        uint8_t screen[4][8];
        uint8_t LO[4];
        uint8_t HI[4];
        static uint8_t *row_at(uint8_t s) { return (uint8_t *)(LO[s] | HI[s] << 8); }
        void fill(uint8_t v) {
            for (uint8_t s = 0; s < 4; s++) row_at(s)[s] = v + s;
        }
        void put(uint8_t s, uint8_t x, uint8_t v) { row_at(s)[x] = v; }
        uint8_t get(uint8_t s, uint8_t x) { return row_at(s)[x]; }
        int main(void) {
            for (uint8_t s = 0; s < 4; s++) {
                LO[s] = (uint8_t)(uintptr_t)screen[s];
                HI[s] = (uint8_t)((uintptr_t)screen[s] >> 8);
            }
            fill(10);
            put(2, 7, 99);
            return screen[0][0] + screen[1][1] + screen[3][3] + get(2, 7) * 100;
        }
    )c",
     10 + 11 + 13 + 9900},
    // Volatile reads in the body happen once per call.
    {"volatile", R"c(
        volatile unsigned char port;
        unsigned char reads;
        static unsigned char get(void) { reads++; return port; }
        int main(void) {
            port = 7;
            unsigned char a = get();
            unsigned char b = get();
            return a + b + reads * 100;
        }
    )c",
     214},
    // Nested candidates, with a wide and a floating parameter.
    {"nested", R"c(
        static long sq(long x) { return x * x; }
        static long sum_sq(long a, long b) { return sq(a) + sq(b); }
        static int trunc(double d) { return (int)d; }
        int main(void) {
            return (int)(sum_sq(3, 4) + sum_sq(100, 200) / 1000) + trunc(2.75);
        }
    )c",
     25 + 50 + 2},
    // Each call's constant arguments fold into its inlined copy's indexes.
    {"constant_arguments", R"c(
        unsigned char tiles[0x200];
        static void swap(unsigned int a, unsigned int b) {
            unsigned char t = tiles[a];
            tiles[a] = tiles[b];
            tiles[b] = t;
        }
        int main(void) {
            for (unsigned int i = 0; i < 0x200; i++) tiles[i] = i;
            swap(0x69, 0xC9);
            swap(0x12C, 0x18C);
            swap(0xD9, 0x139);
            swap(0xD8, 0x138);
            return tiles[0x69] + tiles[0xC9] * 2 + tiles[0x12C] * 4 + tiles[0x18C] * 8
                + tiles[0xD9] + tiles[0x139] + tiles[0xD8] + tiles[0x138];
        }
    )c",
     0xC9 + 0x69 * 2 + 0x8C * 4 + 0x2C * 8 + 0x39 + 0xD9 + 0x38 + 0xD8}};
TEST_CASE("inline_functions: programs") {
  for (const auto& [name, src, expected] : kCases) {
    for (bool optimize : {false, true}) {
      INFO("case=" << name << " optimize=" << optimize);
      auto result = build_sim(src, optimize).run();
      CHECK_FALSE(result.timed_out);
      CHECK(result.return_int_signed() == expected);
    }
  }
}

// Each call's copy is costed with the call's constant arguments folded
// in. With constant arguments, every copy of swap is four absolute loads
// and stores, and all four calls are inlined. With variable arguments,
// every copy computes its addresses at run time, and the calls stay.
TEST_CASE("inline_functions: constant arguments fold in a call's cost") {
  const std::string swap = R"c(
    unsigned char tiles[0x200];
    static void swap(unsigned int a, unsigned int b) {
        unsigned char t = tiles[a];
        tiles[a] = tiles[b];
        tiles[b] = t;
    }
  )c";
  const std::string constants = codegen(swap + R"c(
    void frame(void) {
        swap(0x69, 0xC9);
        swap(0x12C, 0x18C);
        swap(0xD9, 0x139);
        swap(0xD8, 0x138);
    }
  )c", true);
  CHECK_FALSE(search(R"(JSR\s+swap\b)", constants));
  const std::string variables = codegen(swap + R"c(
    void frame(unsigned int a, unsigned int b, unsigned int c, unsigned int d) {
        swap(a, b);
        swap(c, d);
        swap(a, c);
        swap(b, d);
    }
  )c", true);
  CHECK(search(R"(JSR\s+swap\b)", variables));
}

// A function placed in a section, as Ultima I's hgr1_line is, is inlined
// into a caller in the same section. A caller in another section, or in
// no section, keeps the call, since the copy would put the function's
// code where its section doesn't place it.
TEST_CASE("inline_functions: a function in a section inlines only into its section") {
  const std::string line = R"c(
    #include <stdint.h>
    uint8_t HGR[0x2000];
    uint8_t out;
    [[c6502::section(".text.high")]] static uint8_t *line_at(uint8_t line) {
        return HGR + (line & 7) * 0x400 + (line >> 3 & 7) * 0x80 + (line >> 6) * 0x28;
    }
  )c";
  for (const char* section : {"\".text.high\"", "\".text.low\""}) {
    INFO("section=" << section);
    const std::string src = line + "[[c6502::section(" + section + R"c()]] void draw(void) {
        for (uint8_t l = 0; l < 192; l++) out ^= *line_at(l);
    }
    )c";
    const bool same = std::string(section) == "\".text.high\"";
    CHECK(search(R"(JSR\s+line_at\b)", codegen(src, true)) != same);
  }
  CHECK(search(R"(JSR\s+line_at\b)", codegen(line + R"c(
    void draw(void) {
        for (uint8_t l = 0; l < 192; l++) out ^= *line_at(l);
    }
  )c", true)));
}

// A pointer argument that is a local's address is costed as the address
// of an object, so that the callee's reads and writes through it are
// absolute accesses of the local.
// Costed through an unknown pointer, the two copies of `place` cost more
// than the calls.
const char* const kPlace = R"c(
    #include <stdint.h>
    struct cell { uint8_t x; uint8_t y; };
    uint8_t MAP[16][16];
    uint8_t seed = 77;
    static uint8_t rnd(void) { seed = (uint8_t)(seed * 5 + 3); return seed; }
    static void place(struct cell *at, uint8_t v) {
        at->y = v & 0x0F;
        at->x = (v >> 4) & 0x0F;
        at->x ^= at->y;
        at->y += at->x;
    }
    uint8_t find(void) {
        struct cell at;
        uint8_t tries = 0;
        do {
            place(&at, rnd());
            if (MAP[at.y & 15][at.x] == 3) break;
        } while (--tries != 0);
        return at.x;
    }
    uint8_t spawn(uint8_t terrain) {
        struct cell at;
        for (uint8_t n = 0; n < 200; n++) {
            place(&at, rnd());
            if (MAP[at.y & 15][at.x] != terrain) continue;
            if (at.x < 5) return at.y;
        }
        return 0xFF;
    }
)c";

TEST_CASE("inline_functions: a local's address as an argument") {
  CHECK_FALSE(search(R"(JSR\s+place\b)", codegen(kPlace, true)));
  const auto [a, b] = both_paths(std::string(kPlace) + R"c(
    int main(void) {
        for (uint8_t r = 0; r < 16; r++)
            for (uint8_t c = 0; c < 16; c++) MAP[r][c] = (uint8_t)((r * 3 + c) & 7);
        uint8_t x = find();
        return x + spawn(5) * 16;
    }
  )c");
  CHECK(a == b);
}

// `row_at` is a very small leaf, as Ultima I's hgr1_row is. Its body
// costs 10 units, and a copy grows the code by 17 of the model's bytes
// over its call, so inlining every call of it doesn't pay.
const char* const kRowAt = R"c(
    #include <stdint.h>
    extern const uint8_t LO[192];
    extern const uint8_t HI[192];
    static uint8_t *row_at(uint8_t s) { return (uint8_t *)(LO[s] | HI[s] << 8); }
)c";

// Returns how many times `fn` of `asm_text` calls `callee`.
std::size_t calls_in(const std::string& asm_text, std::string_view fn, std::string_view callee) {
  std::size_t n = 0;
  for (const std::string& line : function_body(asm_text, fn)) {
    n += line == "JSR " + std::string(callee) ? 1 : 0;
  }
  return n;
}

TEST_CASE("inline_functions: a very small function's calls in loops are inlined") {
  const std::string looped = codegen(std::string(kRowAt) + R"c(
    void fill(uint8_t v) { for (uint8_t s = 0; s < 192; s++) *row_at(s) = v; }
    void flip(void) { for (uint8_t s = 0; s < 192; s++) *row_at(s) ^= 0x7F; }
  )c", true);
  CHECK_FALSE(search(R"(JSR\s+row_at\b)", looped));
  CHECK_FALSE(search(R"((^|\n)row_at:)", looped));

  // The same calls outside a loop are judged by bytes alone, and stay.
  const std::string straight = codegen(std::string(kRowAt) + R"c(
    void put(uint8_t s, uint8_t v) { *row_at(s) = v; }
    void toggle(uint8_t s) { *row_at(s) ^= 0x7F; }
  )c", true);
  CHECK(calls_in(straight, "put", "row_at") == 1);
  CHECK(calls_in(straight, "toggle", "row_at") == 1);

  // With both, only the call in the loop is inlined, and the function
  // stays for the others.
  const std::string mixed = codegen(std::string(kRowAt) + R"c(
    void fill(uint8_t v) { for (uint8_t s = 0; s < 192; s++) *row_at(s) = v; }
    void put(uint8_t s, uint8_t v) { *row_at(s) = v; }
    void toggle(uint8_t s) { *row_at(s) ^= 0x7F; }
  )c", true);
  CHECK(calls_in(mixed, "fill", "row_at") == 0);
  CHECK(calls_in(mixed, "put", "row_at") == 1);
  CHECK(calls_in(mixed, "toggle", "row_at") == 1);
}

// `row_at2` costs 11 units, one more than `kTinyBodyCost`, and its calls
// in loops stay. Its second argument makes the call 2 bytes larger, so
// a copy would add 18 bytes, which `kLoopSiteBytes` allows, and only the
// body's size keeps the calls.
TEST_CASE("inline_functions: a function just over the size limit stays a call in a loop") {
  const std::string src = R"c(
    #include <stdint.h>
    extern const uint8_t LO[192];
    extern const uint8_t HI[192];
    static uint8_t *row_at2(uint8_t s, uint8_t k) { return (uint8_t *)((LO[s] ^ k) | HI[s] << 8); }
    void fill(uint8_t v, uint8_t k) { for (uint8_t s = 0; s < 192; s++) *row_at2(s, k) = v; }
    void flip(uint8_t k) { for (uint8_t s = 0; s < 192; s++) *row_at2(s, k) ^= 0x7F; }
  )c";
  const std::string text = codegen(src, true);
  CHECK(calls_in(text, "fill", "row_at2") == 1);
  CHECK(calls_in(text, "flip", "row_at2") == 1);
}

// A loop that calls another function each pass spends that function's
// time as well, and a loop that holds a `keep` loop is timed on purpose,
// so `in_loops` counts neither.
TEST_CASE("inline_functions: a loop that calls another function, or holds a keep loop, keeps the call") {
  const std::string calling = codegen(std::string(kRowAt) + R"c(
    void tick(void);
    void fill(uint8_t v) { for (uint8_t s = 0; s < 192; s++) { *row_at(s) = v; tick(); } }
    void flip(void) { for (uint8_t s = 0; s < 192; s++) { *row_at(s) ^= 0x7F; tick(); } }
  )c", true);
  CHECK(calls_in(calling, "fill", "row_at") == 1);
  CHECK(calls_in(calling, "flip", "row_at") == 1);
  const std::string timed = codegen(std::string(kRowAt) + R"c(
    void fill(uint8_t v) {
        for (uint8_t s = 0; s < 192; s++) {
            [[c6502::keep]] for (uint8_t d = 40; --d;) {
            }
            *row_at(s) = v;
        }
    }
    void flip(void) {
        for (uint8_t s = 0; s < 192; s++) {
            [[c6502::keep]] for (uint8_t d = 40; --d;) {
            }
            *row_at(s) ^= 0x7F;
        }
    }
  )c", true);
  CHECK(calls_in(timed, "fill", "row_at") == 1);
  CHECK(calls_in(timed, "flip", "row_at") == 1);
}

// `step` costs less than `row_at`, but it takes no parameter, so a copy
// has no argument moves to save, and its calls in loops stay.
TEST_CASE("inline_functions: a very small function with no parameters stays a call in a loop") {
  const std::string text = codegen(R"c(
    #include <stdint.h>
    uint8_t sa, sb;
    uint8_t out[64];
    static uint8_t step(void) {
        uint8_t a = sa + 9 + sb;
        sb = sa;
        sa = a;
        return a;
    }
    void fill(void) { for (uint8_t s = 0; s < 64; s++) out[s] = step(); }
    void mix(void) { for (uint8_t s = 0; s < 64; s++) out[s] ^= step(); }
    uint8_t one(void) { return step(); }
  )c", true);
  CHECK(calls_in(text, "fill", "step") == 1);
  CHECK(calls_in(text, "mix", "step") == 1);
}

// `spin` loops, but its first `goto` enters the loop in the middle, so
// the loop has no single header and isn't a natural loop.
TEST_CASE("inline_functions: a very small function with a goto loop stays a call in a loop") {
  const std::string text = codegen(R"c(
    #include <stdint.h>
    extern uint8_t out[64];
    static uint8_t spin(uint8_t n) {
        if (n & 1) goto in;
    top:
        n--;
    in:
        n--;
        if (n & 6) goto top;
        return n;
    }
    void fill(void) { for (uint8_t s = 0; s < 64; s++) out[s] = spin(s); }
    void mix(void) { for (uint8_t s = 0; s < 64; s++) out[s] ^= spin(s); }
  )c", true);
  CHECK(calls_in(text, "fill", "spin") == 1);
  CHECK(calls_in(text, "mix", "spin") == 1);
}

// At 17 bytes a copy, a caller takes two copies within its 48 bytes
// (`kLoopCallerBytes`) and keeps its third call, and a unit takes five
// within its 96 (`kLoopUnitBytes`) and keeps its sixth.
TEST_CASE("inline_functions: the bytes that copies in loops add are bounded") {
  const std::string caller = codegen(std::string(kRowAt) + R"c(
    void three(uint8_t v) {
        for (uint8_t s = 0; s < 64; s++) *row_at(s) = v;
        for (uint8_t s = 64; s < 128; s++) *row_at(s) ^= v;
        for (uint8_t s = 128; s < 192; s++) *row_at(s) |= v;
    }
  )c", true);
  CHECK(calls_in(caller, "three", "row_at") == 1);
  std::string six = kRowAt;
  for (int k = 0; k < 6; ++k) {
    six += cat("void f", k, "(uint8_t v) { for (uint8_t s = 0; s < 192; s++) *row_at(s) ^= v + ", k, "; }\n");
  }
  const std::string unit = codegen(six, true);
  std::size_t calls = 0;
  for (int k = 0; k < 6; ++k) {
    calls += calls_in(unit, cat("f", k), "row_at");
  }
  CHECK(calls == 1);
}

}  // namespace
}  // namespace c6502::suite
