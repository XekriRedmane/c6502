// C23's checked integer arithmetic, `ckd_add`, `ckd_sub`, and `ckd_mul`
// (include/stdckdint.h, docs/language.md).
#include <cstdint>
#include <cstdio>
#include <iterator>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#include "asdl/runtime.h"
#include "compile_case.h"
#include "doctest.h"
#include "sim/runtime.h"
#include "sim_case.h"

namespace c6502::suite {

namespace {

using Int = asdl::Int;

struct IntType {
  std::string_view name;
  int bytes;
  bool is_signed;
  Int min() const { return is_signed ? -(Int(1) << (8 * bytes - 1)) : Int(0); }
  Int max() const {
    return is_signed ? (Int(1) << (8 * bytes - 1)) - 1 : (Int(1) << (8 * bytes)) - 1;
  }
};

const IntType kTypes[] = {
    {"signed char", 1, true}, {"unsigned char", 1, false}, {"short", 2, true},
    {"unsigned short", 2, false}, {"int", 2, true},        {"unsigned int", 2, false},
    {"long", 4, true},        {"unsigned long", 4, false}, {"long long", 8, true},
    {"unsigned long long", 8, false},
};

// Returns `v`'s low bytes read as a value of `t`.
Int wrap(Int v, const IntType& t) {
  const Int span = Int(1) << (8 * t.bytes);
  Int u = v & (span - 1);
  if (t.is_signed && u > t.max()) {
    u -= span;
  }
  return u;
}

// Returns a constant of type `t` holding `v`, written as its bits.
std::string literal(Int v, const IntType& t) {
  const auto bits = static_cast<std::uint64_t>(wrap(v, t) & ((Int(1) << 64) - 1));
  char text[40];
  std::snprintf(text, sizeof text, "0x%llXULL", static_cast<unsigned long long>(bits));
  return "(" + std::string(t.name) + ")" + text;
}

struct Expected {
  Int result;
  bool overflow;
};

Expected exact(char op, Int a, Int b, const IntType& r) {
  Int e = 0;
  if (op == '*') {
    const Int ma = a < 0 ? -a : a;
    const Int mb = b < 0 ? -b : b;
    if (ma != 0 && mb > (Int(1) << 64) / ma) {
      // Past 2^64, which no type holds. The low 64 bits are the
      // product of the operands' 64-bit two's complements.
      const auto low = static_cast<std::uint64_t>(a) * static_cast<std::uint64_t>(b);
      return {wrap(Int(low), r), true};
    }
    e = a * b;
  } else {
    e = op == '+' ? a + b : a - b;
  }
  return {wrap(e, r), e < r.min() || e > r.max()};
}

Int pick(std::mt19937_64& rng, const IntType& t) {
  switch (rng() % 8) {
    case 0: return t.min();
    case 1: return t.max();
    case 2: return 0;
    case 3: return t.is_signed ? Int(-1) : Int(1);
    case 4: return t.min() + 1;
    case 5: return t.max() - 1;
    case 6: return Int(static_cast<std::int64_t>(rng() % 200)) - (t.is_signed ? 100 : 0);
    default: return wrap(Int(rng()), t);
  }
}

// A program of `count` checked operations on random operand and result
// types, from seed `seed`. Each operation is a function that returns 0
// when the flag and the stored result are as expected, and `main`
// returns 1 plus the index of the first that isn't, or 0. Half the
// operands are volatile, so that `-O` folds none of those.
std::string mixed_program(std::uint64_t seed, int count) {
  std::mt19937_64 rng(seed);
  std::string decls = "#include <stdckdint.h>\n";
  std::string body = "int main(void) {\n";
  for (int k = 0; k < count; ++k) {
    const IntType& r = kTypes[rng() % std::size(kTypes)];
    const IntType& ta = kTypes[rng() % std::size(kTypes)];
    const IntType& tb = kTypes[rng() % std::size(kTypes)];
    const char op = "+-*"[rng() % 3];
    const Int a = pick(rng, ta);
    const Int b = pick(rng, tb);
    const Expected want = exact(op, a, b, r);
    const std::string id = std::to_string(k);
    const std::string vol = k % 2 == 0 ? "volatile " : "";
    const std::string fn = op == '+' ? "ckd_add" : op == '-' ? "ckd_sub" : "ckd_mul";
    decls += vol + std::string(ta.name) + " a" + id + " = " + literal(a, ta) + ";\n";
    decls += vol + std::string(tb.name) + " b" + id + " = " + literal(b, tb) + ";\n";
    decls += std::string(r.name) + " r" + id + ";\n";
    decls += "int t" + id + "(void) {\n    bool f = " + fn + "(&r" + id + ", a" + id + ", b" + id +
             ");\n    return (f != " + (want.overflow ? "1" : "0") + ") | ((r" + id +
             " != " + literal(want.result, r) + ") << 1);\n}\n";
    body += "    if (t" + id + "()) return " + std::to_string(k + 1) + ";\n";
  }
  return decls + body + "    return 0;\n}\n";
}

std::string function_text(const std::string& asm_text, std::string_view name) {
  std::string out;
  for (const std::string& line : function_body(asm_text, name)) {
    out += line + "\n";
  }
  return out;
}

void check_runs(const std::string& source, std::int64_t expected) {
  INFO(source);
  CHECK(run_program(source) == Int(expected));
  for (const Pipeline pipeline : kBothPipelines) {
    INFO(pipeline);
    sim::Simulation s = build_sim(source, pipeline);
    const sim::SimResult r = s.run(100'000'000);
    REQUIRE_FALSE(r.timed_out);
    CHECK(r.return_int() == expected);
  }
}

}  // namespace

TEST_CASE("ckd: random operand and result types give the exact result and flag") {
  // Twenty checks keep the unoptimized program, whose 64-bit operations
  // take hundreds of bytes each, below the soft stack at $7FFF.
  for (const std::uint64_t seed : {1, 2, 3, 4, 5, 6, 7, 8}) {
    INFO("seed " << seed);
    check_runs(mixed_program(seed, 20), 0);
  }
}

TEST_CASE("ckd: two constants fold to the stored result and the flag") {
  const std::string source = R"(
#include <stdckdint.h>
signed char s;
unsigned long long u;
long long w;
int main(void) {
    int out = 0;
    if (!ckd_add(&s, 100, 28)) out |= 1;
    if (s != -128) out |= 2;
    if (ckd_sub(&u, 5, 5)) out |= 4;
    if (!ckd_mul(&w, 0x7FFFFFFFFFFFFFFFLL, -2)) out |= 8;
    if (w != 2) out |= 16;
    return out;
}
)";
  check_runs(source, 0);
}

TEST_CASE("ckd: an add whose operands fit the result branches on the carry") {
  // 9 + (x >= 10) is 9 or 10, which an unsigned char holds, so the add
  // is one ADC whose carry is the flag, which the `if` reads with a BCC.
  const std::string source = R"(
#include <stdckdint.h>
unsigned char x, r, hits;
void step(void) {
    if (ckd_add(&r, x, 9 + (x >= 10)))
        hits++;
}
int main(void) {
    x = 250;
    step();
    x = 3;
    step();
    return hits * 16 + r;
}
)";
  const std::string text = function_text(codegen(source, Pipeline::kOptimized), "step");
  CHECK(contains(text, "BCC"));
  CHECK_FALSE(contains(text, "ROL"));
  check_runs(source, 16 + 12);
}

TEST_CASE("ckd: a signed add of 1 keeps the overflow that INC would lose") {
  // INC sets no V, so the ADC that sets the flag stays.
  const std::string source = R"(
#include <stdckdint.h>
signed char g = 127;
bool bump(void) { return ckd_add(&g, g, 1); }
int main(void) {
    int out = 0;
    if (!bump()) out |= 1;
    if (g != -128) out |= 2;
    if (bump()) out |= 4;
    if (g != -127) out |= 8;
    return out;
}
)";
  CHECK(contains(function_text(codegen(source, Pipeline::kOptimized), "bump"), "ADC"));
  check_runs(source, 0);
}

TEST_CASE("ckd: a result for a variable's address is written to the variable") {
  // `corner` has the shape of mon_spawn in examples/ultima1/out_world.c.
  const std::string source = R"(
#include <stdckdint.h>
volatile unsigned char x = 250, y = 9, h = 0x45;
volatile unsigned int p = 60000, q = 6000;
static unsigned char st;
unsigned char clamp_add(unsigned char a, unsigned char b) {
    unsigned char r;
    return ckd_add(&r, a, b) ? 255 : r;
}
unsigned char clamp_mul(unsigned char a, unsigned char b) {
    unsigned char r;
    return ckd_mul(&r, a, b) ? 255 : r;
}
int corner(unsigned char px, unsigned char py) {
    unsigned char right;
    bool carry = ckd_add(&right, px, 9 + (px >= 10));
    unsigned char top;
    carry = !ckd_sub(&top, py, 4 + !carry);
    return right * 512 + top * 2 + carry;
}
int main(void) {
    unsigned int d;
    long w;
    volatile unsigned char v;
    unsigned char b;
    int out = 0;
    if (clamp_add(x, y) != 255 || clamp_add(y, y) != 18) out |= 1;
    if (clamp_mul(x, y) != 255 || clamp_mul(y, y) != 81) out |= 2;
    if (ckd_sub(&d, p, q) || d != 54000) out |= 4;
    if (!ckd_sub(&d, q, p) || d != 11536) out |= 8;
    if (ckd_add(&w, p, q) || w != 66000) out |= 16;
    if (!ckd_sub(&v, y, x) || v != 15) out |= 32;
    if (!ckd_mul(&st, x, x) || st != 36) out |= 64;
    if (!__c6502_bcd_ckd_add(&b, h, 0x67) || b != 0x12) out |= 128;
    if (corner(y, y) != 18 * 512 + 4 * 2 + 1) out |= 256;
    if (corner(250, 2) != 4 * 512 + 254 * 2 + 0) out |= 512;
    return out;
}
)";
  for (const auto& tl : tac_program(source).program.top_level) {
    if (const auto* fn = std::get_if<tac_ast::Function>(&tl)) {
      INFO(fn->name);
      for (const auto& instr : fn->instructions) {
        CHECK_FALSE(std::holds_alternative<tac_ast::GetAddress>(instr));
      }
    }
  }
  CHECK_FALSE(contains(function_text(codegen(source, Pipeline::kOptimized), "clamp_mul"), "),Y"));
  check_runs(source, 0);
}

TEST_CASE("ckd: the not of a borrow is the carry, with no EOR") {
  // The borrow is the carry inverted, and the `!` inverts it again. In
  // `apart`, the stores of `zz` and `ww` come between the two.
  const std::string source = R"(
#include <stdckdint.h>
unsigned char py = 7, zz, ww, got_t, got_nb;
unsigned char next(unsigned char q) {
    unsigned char top;
    return !ckd_sub(&top, py, q) + top * 2;
}
void use(unsigned char t, unsigned char nb) { got_t = t; got_nb = nb; }
void apart(unsigned char q) {
    unsigned char t;
    bool b = ckd_sub(&t, py, q);
    zz = q;
    ww = t;
    use(t, !b);
}
int main(void) {
    int out = 0;
    if (next(3) != 9) out |= 1;
    if (next(9) != 252) out |= 2;
    apart(2);
    if (got_t != 5 || got_nb != 1 || zz != 2 || ww != 5) out |= 4;
    apart(8);
    if (got_t != 255 || got_nb != 0 || ww != 255) out |= 8;
    return out;
}
)";
  const std::string text = codegen(source, Pipeline::kOptimized);
  CHECK_FALSE(contains(function_text(text, "next"), "EOR   #$01"));
  CHECK_FALSE(contains(function_text(text, "apart"), "EOR   #$01"));
  check_runs(source, 0);
}

TEST_CASE("ckd: an operand made by pointer arithmetic is bounded by its type") {
  // The sum adds 200 ints, 400 bytes, so the first operand is 296, and
  // the difference counts ints, so the second is 128 - 200 = -72.
  // Reading either as integer arithmetic on the addresses gave 96 and
  // 56, which an unsigned char holds, and the add was done in a byte
  // with no carry.
  const std::string source = R"(
#include <stdckdint.h>
volatile unsigned char x = 0;
unsigned char r;
int main(void) {
    int out = 0;
    if (!ckd_add(&r, x, (unsigned)((int *)0x1000 + 200) - 4200u) || r != 40) out |= 1;
    if (!ckd_add(&r, x, (int)((int *)0x1100 - (int *)0x1000) - 200) || r != 184) out |= 2;
    return out;
}
)";
  check_runs(source, 0);
}

TEST_CASE("ckd: the operand and result types are checked") {
  const auto message = [](const std::string& body) {
    return compile_error(Stage::kTac, "#include <stdckdint.h>\n" + body).message;
  };
  CHECK(contains(message("char c; int f(void) { return ckd_add(&c, 1, 2); }"),
                 "argument 1 of ckd_add points to char"));
  CHECK(contains(message("bool b; int f(void) { return ckd_sub(&b, 1, 2); }"),
                 "argument 1 of ckd_sub points to bool"));
  CHECK(contains(message("int r; char c; int f(void) { return ckd_mul(&r, c, 2); }"),
                 "argument 2 of ckd_mul has type char"));
  CHECK(contains(message("int r; _BitInt(7) x; int f(void) { return ckd_add(&r, 1, x); }"),
                 "argument 3 of ckd_add"));
  CHECK(contains(message("const int r; int f(void) { return ckd_add(&r, 1, 2); }"),
                 "points to a const object"));
  CHECK(contains(message("int r; int f(void) { return ckd_add(r, 1, 2); }"),
                 "argument 1 of ckd_add has type int"));
}

}  // namespace c6502::suite
