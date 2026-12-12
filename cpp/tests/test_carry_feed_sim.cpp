#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string>
#include <utility>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

// The program's sums, with each carry kept in the flag under -O.
const char* const kSource = R"c(
#include <stdint.h>
#include <stdbool.h>
static uint8_t st[16];
static uint8_t box_right, box_top;
static void box(uint8_t px) {
    uint16_t sum = px + 9 + (px >= 10);
    box_right = (uint8_t)sum;
    bool carry = sum > 0xFF;
    box_top = px - 4 - !carry;
}
static uint8_t chain(void) {
    uint8_t sum = st[15];
    uint8_t carry = 0;
    for (int8_t i = 14; i >= 0; i--) {
        uint16_t s = sum + st[i] + carry;
        sum = (uint8_t)s;
        carry = s >> 8;
        st[i] = sum;
    }
    return sum;
}
static uint8_t add_ge(uint8_t a, uint8_t b) { return a + 7 + (b >= 10); }
static uint8_t sub_lt(uint8_t a, uint8_t b) { return a - (b < 10); }
static uint8_t high_added(uint8_t a, uint8_t b, uint8_t c) {
    uint16_t s = a + b;
    return c + (uint8_t)(s >> 8) + (uint8_t)s;
}
uint16_t main(void) {
    static const uint8_t vs[] = {0, 1, 9, 10, 11, 0x7F, 0x80, 0xF5, 0xF6, 0xF7, 0xFE, 0xFF};
    uint16_t h = 0;
    for (uint8_t i = 0; i < 12; i++) {
        box(vs[i]);
        h = h * 31 + box_right;
        h = h * 31 + box_top;
        for (uint8_t j = 0; j < 12; j++) {
            h = h * 7 + add_ge(vs[i], vs[j]) + sub_lt(vs[i], vs[j]);
            h = h * 3 + high_added(vs[i], vs[j], vs[11 - j]);
        }
    }
    for (uint8_t i = 0; i < 16; i++) st[i] = vs[i % 12] ^ i;
    for (uint8_t k = 0; k < 5; k++) h = h * 13 + chain();
    return h;
}
)c";

std::uint32_t expected() {
  const std::uint8_t vs[] = {0, 1, 9, 10, 11, 0x7F, 0x80, 0xF5, 0xF6, 0xF7, 0xFE, 0xFF};
  std::uint16_t h = 0;
  for (int i = 0; i < 12; i++) {
    const std::uint8_t px = vs[i];
    const unsigned sum = px + 9u + (px >= 10 ? 1u : 0u);
    const std::uint8_t right = static_cast<std::uint8_t>(sum);
    const bool carry = sum > 0xFF;
    const std::uint8_t top = static_cast<std::uint8_t>(px - 4 - (carry ? 0 : 1));
    h = static_cast<std::uint16_t>(h * 31 + right);
    h = static_cast<std::uint16_t>(h * 31 + top);
    for (int j = 0; j < 12; j++) {
      const std::uint8_t a = vs[i], b = vs[j], c = vs[11 - j];
      const std::uint8_t add_ge = static_cast<std::uint8_t>(a + 7 + (b >= 10 ? 1 : 0));
      const std::uint8_t sub_lt = static_cast<std::uint8_t>(a - (b < 10 ? 1 : 0));
      h = static_cast<std::uint16_t>(h * 7 + add_ge + sub_lt);
      const unsigned s = a + b;
      const std::uint8_t high = static_cast<std::uint8_t>(c + (s >> 8) + (s & 0xFF));
      h = static_cast<std::uint16_t>(h * 3 + high);
    }
  }
  std::uint8_t st[16];
  for (int i = 0; i < 16; i++) st[i] = static_cast<std::uint8_t>(vs[i % 12] ^ i);
  for (int k = 0; k < 5; k++) {
    std::uint8_t sum = st[15];
    std::uint8_t carry = 0;
    for (int i = 14; i >= 0; i--) {
      const unsigned s = sum + st[i] + carry;
      sum = static_cast<std::uint8_t>(s);
      carry = static_cast<std::uint8_t>(s >> 8);
      st[i] = sum;
    }
    h = static_cast<std::uint16_t>(h * 13 + sum);
  }
  return h;
}

}  // namespace

TEST_CASE("carry_feed sim: each sum with its carry kept in the flag gives its value") {
  const std::uint32_t want = expected();
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(kSource, optimize).run().return_int() == want);
  }
}

// A `ckd_add` whose second operand is a constant plus a compare, which
// -O compiles to the compare and one `ADC` of the constant. The carry
// or overflow out of that `ADC` is the result of `ckd_add`.
TEST_CASE("carry_feed sim: ckd_add of a constant plus a compare reports its overflow") {
  const std::string source = R"c(
#include <stdckdint.h>
#include <stdint.h>
#include <stdbool.h>
uint8_t r;
int8_t sr;
uint16_t add9(uint8_t x) { bool c = ckd_add(&r, x, 9 + (x >= 10)); return c << 8 | r; }
uint16_t add254(uint8_t x, uint8_t y) { bool c = ckd_add(&r, x, (y >= 10) + 254); return c << 8 | r; }
uint16_t add126(int8_t x, uint8_t y) {
    bool c = ckd_add(&sr, x, 126 + (y >= 10));
    return c << 8 | (uint8_t)sr;
}
uint16_t main(void) {
    static const uint8_t vs[] = {0, 1, 9, 10, 11, 0x7E, 0x7F, 0x80, 0x81, 0xF5, 0xF6, 0xFE, 0xFF};
    uint16_t h = 0;
    for (uint8_t i = 0; i < 13; i++) {
        h = h * 31 + add9(vs[i]);
        for (uint8_t j = 0; j < 13; j++) {
            h = h * 7 + add254(vs[i], vs[j]);
            h = h * 3 + add126((int8_t)vs[i], vs[j]);
        }
    }
    return h;
}
)c";
  const std::uint8_t vs[] = {0, 1, 9, 10, 11, 0x7E, 0x7F, 0x80, 0x81, 0xF5, 0xF6, 0xFE, 0xFF};
  std::uint16_t h = 0;
  for (const std::uint8_t x : vs) {
    const unsigned s9 = x + 9u + (x >= 10 ? 1u : 0u);
    h = static_cast<std::uint16_t>(h * 31 + ((s9 > 0xFF ? 1u : 0u) << 8 | (s9 & 0xFF)));
    for (const std::uint8_t y : vs) {
      const unsigned s254 = x + 254u + (y >= 10 ? 1u : 0u);
      h = static_cast<std::uint16_t>(h * 7 + ((s254 > 0xFF ? 1u : 0u) << 8 | (s254 & 0xFF)));
      const int s126 = static_cast<std::int8_t>(x) + 126 + (y >= 10 ? 1 : 0);
      const unsigned over = s126 > 127 ? 1u : 0u;
      h = static_cast<std::uint16_t>(h * 3 + (over << 8 | (static_cast<unsigned>(s126) & 0xFF)));
    }
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(source, optimize).run().return_int() == h);
  }
  const std::string text = codegen(source, Pipeline::kOptimized);
  CHECK(text.find("ADC   #$09") != std::string::npos);
  CHECK(text.find("ADC   #$FE") != std::string::npos);
  CHECK(text.find("ADC   #$7E") != std::string::npos);
  CHECK(text.find("ADC   #$00") == std::string::npos);
}

// The shallow loop of a Bresenham line, whose 9-bit `err + dy` is
// compared with `dx` by the add's carry, run for slopes whose sums
// cross 255.
TEST_CASE("carry_feed sim: a 9-bit sum compared with a byte steps where it should") {
  const std::string source = R"c(
#include <stdint.h>
uint8_t ys;
uint16_t hash;
void line(uint8_t dx, uint8_t dy) {
    uint8_t err = dx >> 1;
    uint8_t count = dx;
    do {
        uint16_t sum = err + dy;
        err = (uint8_t)sum;
        if (sum >= dx) {
            err = (uint8_t)(sum - dx);
            ys++;
        }
        hash = (uint16_t)(hash * 3 + err);
    } while (--count);
}
int main(void) {
    line(200, 199);
    line(250, 7);
    line(140, 139);
    line(9, 3);
    return (hash ^ ys) & 0x7FFF;
}
)c";
  std::uint16_t hash = 0;
  std::uint8_t ys = 0;
  const std::pair<int, int> lines[] = {{200, 199}, {250, 7}, {140, 139}, {9, 3}};
  for (const auto& [dx, dy] : lines) {
    std::uint8_t err = static_cast<std::uint8_t>(dx >> 1);
    std::uint8_t count = static_cast<std::uint8_t>(dx);
    do {
      const unsigned sum = err + dy;
      err = static_cast<std::uint8_t>(sum);
      if (sum >= static_cast<unsigned>(dx)) {
        err = static_cast<std::uint8_t>(sum - dx);
        ys++;
      }
      hash = static_cast<std::uint16_t>(hash * 3 + err);
    } while (--count);
  }
  const int want = (hash ^ ys) & 0x7FFF;
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(source, optimize).run().return_int() == want);
  }
  CHECK(codegen(source, Pipeline::kOptimized).find(".ninebit@") != std::string::npos);
}

// A constant plus a carry, or plus its complement, added to or
// subtracted from a byte, with the carry out of an add. The functions
// with k = 255 or 127 read the borrow or overflow that a fold to
// `SBC #k` or `ADC #k` would change, and `box` is Ultima I's mon_spawn,
// whose carry also passes over the clamp of `top`. The operands give
// both values of the carry.
TEST_CASE("carry_feed sim: a constant plus a carry is added or subtracted with the carry in") {
  const std::string source = R"c(
#include <stdckdint.h>
#include <stdint.h>
#include <stdbool.h>
uint8_t r, r2;
int8_t sr;
uint16_t sub_k(uint8_t x, uint8_t y) { bool c = ckd_add(&r, x, y); return (uint8_t)(y - (4 + !c)); }
uint16_t sub_k_c(uint8_t x, uint8_t y) { bool c = ckd_add(&r, x, y); return (uint8_t)(y - 4 - !c); }
uint16_t ckd_k(uint8_t x, uint8_t y) {
    bool c = ckd_add(&r, x, y);
    bool b = ckd_sub(&r2, y, 4 + !c);
    return b << 8 | r2;
}
uint16_t ckd_255(uint8_t x, uint8_t y) {
    bool c = ckd_add(&r, x, y);
    bool b = ckd_sub(&r2, y, 255 + !c);
    return b << 8 | r2;
}
uint16_t ckd_s127(uint8_t x, uint8_t y) {
    bool c = ckd_add(&r, x, y);
    bool v = ckd_sub(&sr, (int8_t)y, 127 + !c);
    return v << 8 | (uint8_t)sr;
}
uint16_t ckd_s126(uint8_t x, uint8_t y) {
    bool c = ckd_add(&r, x, y);
    bool v = ckd_sub(&sr, (int8_t)y, 126 + !c);
    return v << 8 | (uint8_t)sr;
}
uint16_t add_k(uint8_t x, uint8_t y) { bool c = ckd_add(&r, x, y); return (uint8_t)(y + 4 + c); }
uint16_t ckd_add_s127(uint8_t x, uint8_t y) {
    bool c = ckd_add(&r, x, y);
    bool v = ckd_add(&sr, (int8_t)y, 127 + c);
    return v << 8 | (uint8_t)sr;
}
uint16_t sub_wide(uint8_t x, uint16_t y) {
    bool c = ckd_add(&r, x, (uint8_t)y);
    return y - (4 + !c);
}
uint16_t box(uint8_t px, uint8_t py) {
    uint8_t right;
    bool carry = ckd_add(&right, px, 9 + (px >= 10));
    uint8_t top;
    carry = !ckd_sub(&top, py, 4 + !carry);
    if ((int8_t)top < 0)
        top = 0;
    uint8_t bottom = py + 4 + carry;
    return (bottom << 8 | top) ^ right;
}
uint16_t main(void) {
    static const uint8_t vs[] = {0, 1, 3, 4, 5, 9, 10, 0x7E, 0x7F, 0x80, 0x81, 0x83, 0x84,
                                 0xFB, 0xFC, 0xFE, 0xFF};
    uint16_t h = 0;
    for (uint8_t i = 0; i < 17; i++) {
        for (uint8_t j = 0; j < 17; j++) {
            uint8_t x = vs[i], y = vs[j];
            h = h * 31 + sub_k(x, y);
            h = h * 31 + sub_k_c(x, y);
            h = h * 31 + ckd_k(x, y);
            h = h * 31 + ckd_255(x, y);
            h = h * 31 + ckd_s127(x, y);
            h = h * 31 + ckd_s126(x, y);
            h = h * 31 + add_k(x, y);
            h = h * 31 + ckd_add_s127(x, y);
            h = h * 31 + sub_wide(x, (uint16_t)(y << 8 | x));
            h = h * 31 + box(x, y);
        }
    }
    return h;
}
)c";
  const std::uint8_t vs[] = {0,    1,    3,    4,    5,    9,    10,   0x7E, 0x7F,
                             0x80, 0x81, 0x83, 0x84, 0xFB, 0xFC, 0xFE, 0xFF};
  // A byte and a flag as the functions return them.
  const auto pair = [](bool flag, int value) {
    return static_cast<unsigned>((flag ? 0x100 : 0) | (value & 0xFF));
  };
  const auto out_of_int8 = [](int v) { return v < -128 || v > 127; };
  std::uint16_t h = 0;
  const auto mix = [&h](unsigned v) { h = static_cast<std::uint16_t>(h * 31 + v); };
  for (const std::uint8_t x : vs) {
    for (const std::uint8_t y : vs) {
      const int c = x + y > 0xFF ? 1 : 0;
      const int sy = static_cast<std::int8_t>(y);
      mix((y - 4 - (1 - c)) & 0xFF);
      mix((y - 4 - (1 - c)) & 0xFF);
      mix(pair(y - (4 + 1 - c) < 0, y - (4 + 1 - c)));
      mix(pair(y - (255 + 1 - c) < 0, y - (255 + 1 - c)));
      mix(pair(out_of_int8(sy - (127 + 1 - c)), sy - (127 + 1 - c)));
      mix(pair(out_of_int8(sy - (126 + 1 - c)), sy - (126 + 1 - c)));
      mix((y + 4 + c) & 0xFF);
      mix(pair(out_of_int8(sy + 127 + c), sy + 127 + c));
      const unsigned w = static_cast<unsigned>(y << 8 | x);
      const int cw = x + (w & 0xFF) > 0xFF ? 1 : 0;
      mix((w - (4 + 1 - cw)) & 0xFFFF);
      const int sum = x + 9 + (x >= 10 ? 1 : 0);
      const int diff = y - (4 + (sum > 0xFF ? 0 : 1));
      int top = diff & 0xFF;
      if (top >= 0x80) top = 0;
      const int bottom = (y + 4 + (diff < 0 ? 0 : 1)) & 0xFF;
      mix(static_cast<unsigned>((bottom << 8 | top) ^ (sum & 0xFF)));
    }
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(source, optimize).run().return_int() == h);
  }
  const std::string text = codegen(source, Pipeline::kOptimized);
  CHECK(text.find("SBC   #$7E") != std::string::npos);
  const std::size_t at = text.find("\nbox:");
  REQUIRE(at != std::string::npos);
  const std::string box = text.substr(at, text.find("RTS", at) - at);
  CHECK(box.find("SBC   #$04") != std::string::npos);
  CHECK(box.find("ADC   #$04") != std::string::npos);
  CHECK(box.find("ROL") == std::string::npos);
}

// `x - (k + (y >= n))` and the forms like it, which -O compiles to the
// compare turned around and `SBC #k`, or to `EOR #$FF; ADC #k; EOR
// #$FF`. Each form is run with y in a parameter, which arrives in X,
// and with x and y in globals, for constants n at the ends of the byte
// and constants k whose sum with the carry wraps.
TEST_CASE("carry_feed sim: a constant plus a compare is subtracted with the carry in") {
  struct Form {
    const char* body;  // `$x`, `$y`, `$k`, and `$n` are replaced
    int k;
    int n;
  };
  const Form forms[] = {
      {"return (uint8_t)($x - ($k + ($y >= $n)));", 9, 10},
      {"return (uint8_t)($x - ($k + ($y >= $n)));", 0, 1},
      {"return (uint8_t)($x - ($k + ($y >= $n)));", 9, 255},
      {"return (uint8_t)($x - ($k + ($y >= $n)));", 127, 10},
      {"return (uint8_t)($x - ($k + ($y >= $n)));", 255, 10},
      {"return (uint8_t)($x - ($k + ($y >= $n)));", 9, 0},
      {"return (uint8_t)($x - ($k + ($y < $n)));", 9, 10},
      {"return (uint8_t)($x - ($k + ($y < $n)));", 9, 1},
      {"return (uint8_t)($x - ($k + ($y < $n)));", 9, 255},
      {"return (uint8_t)($x - $k - ($y >= $n));", 9, 10},
      {"return (uint8_t)($x - ($k + ($y > $n)));", 9, 9},
      {"return (uint8_t)($x - ($k + ($y > $n)));", 9, 254},
      {"return (uint8_t)($x - ($k + ($y > $n)));", 9, 255},
      {"return (uint8_t)($x - ($k + ($y <= $n)));", 9, 9},
      {"return (uint8_t)($x - ($k + ($y <= $n)));", 9, 0},
      {"bool b = ckd_sub(&r, $x, $k + ($y >= $n)); return b << 8 | r;", 9, 10},
      {"bool b = ckd_sub(&r, $x, $k + ($y >= $n)); return b << 8 | r;", 255, 10},
      {"bool b = ckd_sub(&r, $x, $k + ($y >= $n)); return b << 8 | r;", 0, 128},
      {"bool b = ckd_sub(&r, $x, $k + ($y < $n)); return b << 8 | r;", 9, 10},
      {"bool v = ckd_sub(&sr, (int8_t)$x, $k + ($y >= $n)); return v << 8 | (uint8_t)sr;", 9,
       10},
      {"bool v = ckd_sub(&sr, (int8_t)$x, $k + ($y >= $n)); return v << 8 | (uint8_t)sr;", 127,
       10},
      {"bool v = ckd_sub(&sr, (int8_t)$x, $k + ($y >= $n)); return v << 8 | (uint8_t)sr;", 126,
       10},
      {"return (uint8_t)($x + ($k + ($y < $n)));", 9, 10},
      {"return (uint8_t)($x - $k - ($y < $n));", 9, 10},
      {"return (uint8_t)($x - $k - ($y >= $n));", 0, 1},
      {"return (uint8_t)($x - $k - ($y >= $n));", 255, 10},
      {"return (uint8_t)($x - $k - ($y >= $n));", 127, 255},
      {"return (uint8_t)($x - $k - ($y > $n));", 128, 0},
      {"return (uint8_t)($x + $k - ($y >= $n));", 9, 10},
      {"return (uint8_t)($x - $k + ($y >= $n));", 9, 10},
      {"return (uint8_t)($x + $k + ($y >= $n));", 9, 10},
      {"return (uint8_t)($x - $k + ($y < $n));", 1, 10},
  };
  const auto subst = [](std::string s, const std::string& x, const std::string& y, int k, int n) {
    const std::pair<std::string, std::string> subs[] = {
        {"$x", x}, {"$y", y}, {"$k", std::to_string(k)}, {"$n", std::to_string(n)}};
    for (const auto& [from, to] : subs) {
      for (std::size_t at = s.find(from); at != std::string::npos; at = s.find(from, at)) {
        s.replace(at, from.size(), to);
        at += to.size();
      }
    }
    return s;
  };
  std::string source = R"c(
#include <stdckdint.h>
#include <stdint.h>
#include <stdbool.h>
uint8_t r, gx, gy;
int8_t sr;
)c";
  // Each form's two functions are called from a function of their own,
  // which keeps the frame of the unoptimized `main` in range.
  std::string calls;
  for (std::size_t f = 0; f < std::size(forms); ++f) {
    const auto& form = forms[f];
    const std::string id = std::to_string(f);
    source += "uint16_t p" + id + "(uint8_t x, uint8_t y) { " +
              subst(form.body, "x", "y", form.k, form.n) + " }\n";
    source += "uint16_t g" + id + "(void) { " + subst(form.body, "gx", "gy", form.k, form.n) +
              " }\n";
    source += "uint16_t c" + id + "(uint16_t h, uint8_t x, uint8_t y) {\n" +
              "    gx = x;\n    gy = y;\n    h = h * 31 + p" + id + "(x, y);\n" +
              "    return h * 31 + g" + id + "();\n}\n";
    calls += "            h = c" + id + "(h, x, y);\n";
  }
  source += R"c(
uint16_t main(void) {
    static const uint8_t vs[] = {0, 1, 9, 10, 11, 0x7E, 0x7F, 0x80, 0x81, 0xFE, 0xFF};
    uint16_t h = 0;
    for (uint8_t i = 0; i < 11; i++) {
        for (uint8_t j = 0; j < 11; j++) {
            uint8_t x = vs[i], y = vs[j];
)c" + calls + R"c(
        }
    }
    return h;
}
)c";
  const std::uint8_t vs[] = {0, 1, 9, 10, 11, 0x7E, 0x7F, 0x80, 0x81, 0xFE, 0xFF};
  const auto pair = [](bool flag, int value) {
    return static_cast<unsigned>((flag ? 0x100 : 0) | (value & 0xFF));
  };
  const auto out_of_int8 = [](int v) { return v < -128 || v > 127; };
  // The value form `f` returns for x and y, as C defines it.
  const auto value = [&](std::size_t f, int x, int y) -> unsigned {
    const int k = forms[f].k;
    const int n = forms[f].n;
    const std::string body = forms[f].body;
    int c = 0;
    if (body.find(">= $n") != std::string::npos) c = y >= n;
    if (body.find("< $n") != std::string::npos) c = y < n;
    if (body.find("> $n") != std::string::npos) c = y > n;
    if (body.find("<= $n") != std::string::npos) c = y <= n;
    if (body.find("ckd_sub(&r,") != std::string::npos) {
      return pair(x - (k + c) < 0, x - (k + c));
    }
    if (body.find("ckd_sub(&sr,") != std::string::npos) {
      const int sx = static_cast<std::int8_t>(x);
      return pair(out_of_int8(sx - (k + c)), sx - (k + c));
    }
    if (body.find("$x + ($k") != std::string::npos) return (x + k + c) & 0xFF;
    if (body.find("$x - ($k") != std::string::npos) return (x - k - c) & 0xFF;
    const int sk = body.find("$x + $k") != std::string::npos ? 1 : -1;
    const int sc = body.find("$k + (") != std::string::npos ? 1 : -1;
    return (x + sk * k + sc * c) & 0xFF;
  };
  std::uint16_t h = 0;
  for (const std::uint8_t x : vs) {
    for (const std::uint8_t y : vs) {
      for (std::size_t f = 0; f < std::size(forms); ++f) {
        const unsigned v = value(f, x, y);
        h = static_cast<std::uint16_t>(h * 31 + v);
        h = static_cast<std::uint16_t>(h * 31 + v);
      }
    }
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(source, optimize).run().return_int() == h);
  }
  const std::string text = codegen(source, Pipeline::kOptimized);
  CHECK(text.find("CMP   gy") != std::string::npos);
  CHECK(text.find("EOR   #$FF") != std::string::npos);
}

// `x - k - (y >= n)` subtracts k after the compare's carry
// (reassoc_offset.h), so -O compiles it as `x - (k + (y >= n))`, with
// y in X or in Y. In a loop, `x - k` stays hoisted.
TEST_CASE("carry_feed sim: a constant subtracted before a compare's carry is one SBC") {
  const std::string text = codegen(R"c(
#include <stdint.h>
uint8_t t[16];
uint8_t lt_x(uint8_t x, uint8_t y) { return x - 9 - (y < 10); }
uint8_t ge_x(uint8_t x, uint8_t y) { return x - 9 - (y >= 10); }
uint8_t lt_y(uint8_t z, uint8_t x, uint8_t y) { return (uint8_t)(x - 9 - (y < 10)) ^ z; }
uint8_t in_loop(uint8_t x) {
    uint8_t r = 0;
    for (uint8_t i = 0; i < 16; i++) r += x - 3 - (t[i] >= 10);
    return r;
}
)c",
                                   Pipeline::kOptimized);
  const auto body = [&](const std::string& name) {
    const std::size_t at = text.find("\n" + name + ":");
    REQUIRE(at != std::string::npos);
    return text.substr(at, text.find("RTS", at) - at);
  };
  CHECK(body("lt_x").find("CPX   #$0A\n   SBC   #$09\n") != std::string::npos);
  CHECK(body("ge_x").find("CPX   #$0A\n   EOR   #$FF\n   ADC   #$09\n   EOR   #$FF\n") !=
        std::string::npos);
  CHECK(body("lt_y").find("CPY   #$0A\n   TXA\n   SBC   #$09\n") != std::string::npos);
  const std::string loop = body("in_loop");
  const std::size_t head = loop.find("rot@0:");
  REQUIRE(head != std::string::npos);
  CHECK(loop.find("SBC   #$03") < head);
}

// `s > 0xFF` and `s >= 0x100` of a 16-bit sum of two bytes are both the
// carry out of the low byte's add, which -O leaves in the flag.
TEST_CASE("carry_feed sim: a sum of two bytes compared with 256 is its carry") {
  const std::string source = R"c(
#include <stdint.h>
#include <stdbool.h>
uint8_t lo;
bool over;
void gt(uint8_t a, uint8_t b) { uint16_t s = a + b; lo = (uint8_t)s; over = s > 0xFF; }
void ge(uint8_t a, uint8_t b) { uint16_t s = a + b; lo = (uint8_t)s; over = s >= 0x100; }
uint16_t main(void) {
    static const uint8_t vs[] = {0, 1, 0x7F, 0x80, 0x81, 0xFE, 0xFF};
    uint16_t h = 0;
    for (uint8_t i = 0; i < 7; i++) {
        for (uint8_t j = 0; j < 7; j++) {
            gt(vs[i], vs[j]);
            h = h * 31 + lo + (over << 8);
            ge(vs[i], vs[j]);
            h = h * 31 + lo + (over << 9);
        }
    }
    return h;
}
)c";
  const std::uint8_t vs[] = {0, 1, 0x7F, 0x80, 0x81, 0xFE, 0xFF};
  std::uint16_t h = 0;
  for (const unsigned a : vs) {
    for (const unsigned b : vs) {
      const unsigned s = a + b;
      h = static_cast<std::uint16_t>(h * 31 + (s & 0xFF) + ((s > 0xFF ? 1 : 0) << 8));
      h = static_cast<std::uint16_t>(h * 31 + (s & 0xFF) + ((s >= 0x100 ? 1 : 0) << 9));
    }
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(source, optimize).run().return_int() == h);
  }
  // `ge` may end in a jump to the tail it shares with `gt`, so the two
  // are read as one text.
  const std::string text = codegen(source, Pipeline::kOptimized);
  const std::size_t start = text.find("\ngt:");
  const std::size_t end = text.find("\nmain:");
  REQUIRE(start != std::string::npos);
  REQUIRE(end != std::string::npos);
  const std::string body = text.substr(start, end - start);
  INFO(body);
  CHECK(body.find("SBC") == std::string::npos);
}

// `y < n` compares `n-1 >= y`, and `y > n` compares `y >= n+1`, so a
// constant at either end of the byte's range has no such neighbor.
TEST_CASE("carry_feed sim: a constant plus `y < n` or `y > n` at the ends of the range") {
  const std::string source = R"c(
#include <stdint.h>
uint8_t lt0(uint8_t x, uint8_t y) { return x + 9 + (y < 0); }
uint8_t lt1(uint8_t x, uint8_t y) { return x + 9 + (y < 1); }
uint8_t lt128(uint8_t x, uint8_t y) { return x + 9 + (y < 128); }
uint8_t lt255(uint8_t x, uint8_t y) { return x + 9 + (y < 255); }
uint8_t gt0(uint8_t x, uint8_t y) { return x + 9 + (y > 0); }
uint8_t gt254(uint8_t x, uint8_t y) { return x + 9 + (y > 254); }
uint8_t gt255(uint8_t x, uint8_t y) { return x + 9 + (y > 255); }
uint16_t main(void) {
    static const uint8_t vs[] = {0, 1, 0x7F, 0x80, 0xF7, 0xFE, 0xFF};
    uint16_t h = 0;
    for (uint8_t i = 0; i < 7; i++) {
        for (uint8_t j = 0; j < 7; j++) {
            uint8_t x = vs[i], y = vs[j];
            h = h * 31 + lt0(x, y);
            h = h * 31 + lt1(x, y);
            h = h * 31 + lt128(x, y);
            h = h * 31 + lt255(x, y);
            h = h * 31 + gt0(x, y);
            h = h * 31 + gt254(x, y);
            h = h * 31 + gt255(x, y);
        }
    }
    return h;
}
)c";
  const std::uint8_t vs[] = {0, 1, 0x7F, 0x80, 0xF7, 0xFE, 0xFF};
  std::uint16_t h = 0;
  for (const int x : vs) {
    for (const int y : vs) {
      for (const int c : {y < 0, y < 1, y < 128, y < 255, y > 0, y > 254, y > 255}) {
        h = static_cast<std::uint16_t>(h * 31 + ((x + 9 + c) & 0xFF));
      }
    }
  }
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    CHECK(build_sim(source, optimize).run().return_int() == h);
  }
}

}  // namespace c6502::suite
