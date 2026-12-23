// Tests of `value_range::possible_bits` and its transfer functions
// (src/passes/optimization/value_range.h). A transfer function is sound
// when every value its operands' masks allow gives a result inside the
// result's mask. Each byte function is checked on every pair of byte
// values with masks of exactly those values, and is checked to be
// monotone on every pair of byte masks, which together cover every pair
// of masks and every value they allow.
#include <cstdint>
#include <functional>
#include <optional>
#include <random>
#include <string>

#include "asdl/runtime.h"
#include "doctest.h"
#include "passes/optimization/framework.h"
#include "passes/optimization/value_range.h"

namespace {

namespace ir = ::c6502::tac_ast;
namespace c99 = ::c6502::c99_ast;
namespace bits = ::c6502::passes::value_range::bits;
using namespace ::c6502::passes;
using Mask = std::uint64_t;
using Binary = std::function<Mask(Mask, Mask)>;

// Checks that `f` covers `op` on every pair of bytes and is monotone in
// each operand over every pair of byte masks. Returns the number of
// failures.
int check_byte_binary(const Binary& f, const std::function<Mask(Mask, Mask)>& op) {
  int failures = 0;
  for (Mask a = 0; a < 256; ++a) {
    for (Mask b = 0; b < 256; ++b) {
      const Mask m = f(a, b);
      if ((op(a, b) & 0xFF & ~m) != 0 || (m & ~Mask{0xFF}) != 0) {
        ++failures;
      }
      for (int i = 0; i < 8; ++i) {
        const Mask bit = Mask{1} << i;
        if ((m & ~f(a | bit, b)) != 0 || (m & ~f(a, b | bit)) != 0) {
          ++failures;
        }
      }
    }
  }
  return failures;
}

// Returns a random value whose ones are among those of `mask`.
Mask subset(Mask mask, std::mt19937_64& rng) { return mask & rng(); }

Symbol local(c99::Type_data_type t) { return Symbol{.type = std::move(t), .attrs = LocalAttr{}}; }

// Returns `possible_bits` of the Var `name` in a function of `body`,
// where `b`, `c`, `n`, `m`, and `k` are bytes, `s` is a signed byte, `i`
// and `j` are `int`, and every other name is an `unsigned int`.
std::optional<Mask> mask_of(const std::string& body, const char* name) {
  SymbolTable symbols{{"b", local(c99::UChar{})}, {"c", local(c99::UChar{})},
                      {"s", local(c99::SChar{})}, {"n", local(c99::UChar{})},
                      {"m", local(c99::UChar{})}, {"k", local(c99::UChar{})},
                      {"i", local(c99::Int{})},   {"j", local(c99::Int{})}};
  for (const char* w : {"ze", "zc", "t", "u", "v", "w", "r", "p"}) {
    symbols.insert_or_assign(w, local(c99::UInt{}));
  }
  NameSet ssa;
  for (const auto& [n, _] : symbols) {
    ssa.insert(n);
  }
  const auto fn = std::get<ir::Function>(c6502::asdl::load<ir::Type_top_level>(
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Var(\"b\") Var(\"ze\"))\n"
      "  ZeroExtend(Var(\"c\") Var(\"zc\"))\n" +
      body + "  Ret(Var(\"r\"))\n])\n"));
  const auto def_idx = framework::build_def_idx(fn.instructions);
  const value_range::DefOf def_of = [&](const ir::Var& v) -> const ir::Type_instruction* {
    const auto it = def_idx.find(v.name);
    return it == def_idx.end() ? nullptr : &fn.instructions[it->second];
  };
  return value_range::possible_bits(ir::Var{.name = name}, def_of, &symbols, &ssa);
}

}  // namespace

TEST_CASE("possible_bits: add covers every pair of bytes and is monotone") {
  CHECK(check_byte_binary([](Mask a, Mask b) { return bits::add(a, b, 8); },
                          [](Mask a, Mask b) { return a + b; }) == 0);
}

TEST_CASE("possible_bits: multiply covers every pair of bytes and is monotone") {
  CHECK(check_byte_binary([](Mask a, Mask b) { return bits::multiply(a, b, 8); },
                          [](Mask a, Mask b) { return a * b; }) == 0);
}

TEST_CASE("possible_bits: a subtract of a constant covers every pair of bytes") {
  // `a - k` is taken as `a + (-k)`, so the add's mask of the negated
  // constant has to cover the difference.
  int failures = 0;
  for (Mask a = 0; a < 256; ++a) {
    for (Mask k = 0; k < 256; ++k) {
      if ((((a - k) & 0xFF) & ~bits::add(a, (0 - k) & 0xFF, 8)) != 0) {
        ++failures;
      }
    }
  }
  CHECK(failures == 0);
}

TEST_CASE("possible_bits: shifts cover every byte and count, and are monotone") {
  int failures = 0;
  for (Mask a = 0; a < 256; ++a) {
    for (int k = 0; k < 10; ++k) {
      const Mask left = bits::shift_left(a, k, 8);
      const Mask right = bits::shift_right(a, k, 8, false);
      const Mask arith = bits::shift_right(a, k, 8, true);
      if (k < 8) {
        const auto sa = static_cast<std::int8_t>(a);
        if ((((a << k) & 0xFF) & ~left) != 0 || ((a >> k) & ~right) != 0 ||
            ((static_cast<Mask>(static_cast<std::uint8_t>(sa >> k))) & ~arith) != 0) {
          ++failures;
        }
      } else if (left != 0xFF || right != 0xFF || arith != 0xFF) {
        ++failures;
      }
      for (int i = 0; i < 8; ++i) {
        const Mask more = a | (Mask{1} << i);
        if ((left & ~bits::shift_left(more, k, 8)) != 0 ||
            (right & ~bits::shift_right(more, k, 8, false)) != 0 ||
            (arith & ~bits::shift_right(more, k, 8, true)) != 0) {
          ++failures;
        }
      }
    }
  }
  CHECK(failures == 0);
}

TEST_CASE("possible_bits: extends cover every byte and are monotone") {
  int failures = 0;
  for (Mask a = 0; a < 256; ++a) {
    const Mask sext = static_cast<std::uint16_t>(static_cast<std::int16_t>(static_cast<std::int8_t>(a)));
    if ((a & ~bits::extend(a, 8, 16, false)) != 0 || (sext & ~bits::extend(a, 8, 16, true)) != 0) {
      ++failures;
    }
    for (int i = 0; i < 8; ++i) {
      const Mask more = a | (Mask{1} << i);
      for (const bool sign : {false, true}) {
        if ((bits::extend(a, 8, 16, sign) & ~bits::extend(more, 8, 16, sign)) != 0) {
          ++failures;
        }
      }
    }
  }
  CHECK(failures == 0);
  CHECK(bits::extend(0x80, 8, 16, true) == 0xFF80);
  CHECK(bits::extend(0x7F, 8, 16, true) == 0x7F);
}

TEST_CASE("possible_bits: an interval's mask covers each of its values") {
  int failures = 0;
  for (int lo = 0; lo < 256; ++lo) {
    for (int hi = lo; hi < 256; ++hi) {
      const Mask m = bits::of_interval(value_range::Interval{lo, hi}, 8);
      for (int v = lo; v <= hi; ++v) {
        if ((static_cast<Mask>(v) & ~m) != 0) {
          ++failures;
        }
      }
      // No bit above hi's highest one.
      if (m > 2 * static_cast<Mask>(hi)) {
        ++failures;
      }
    }
  }
  CHECK(failures == 0);
  CHECK(bits::of_interval(value_range::Interval{-1, 3}, 8) == 0xFF);
  CHECK(bits::of_interval(value_range::Interval{0, 0x78}, 8) == 0x7F);
}

// The byte cases above are exhaustive. Wider operands are sampled, with
// values drawn from inside random masks.
TEST_CASE("possible_bits: add and multiply cover random 16- and 32-bit values") {
  std::mt19937_64 rng(1234);
  int failures = 0;
  for (const int width : {16, 32}) {
    const Mask top = bits::all(width);
    for (int round = 0; round < 20000; ++round) {
      // Masks of few bits are where a wrong rule shows, so each mask
      // keeps about a quarter of the bits.
      const Mask ma = rng() & rng() & top;
      const Mask mb = rng() & rng() & top;
      const Mask sum = bits::add(ma, mb, width);
      const Mask product = bits::multiply(ma, mb, width);
      for (int k = 0; k < 8; ++k) {
        const Mask a = subset(ma, rng);
        const Mask b = subset(mb, rng);
        if ((((a + b) & top) & ~sum) != 0 || (((a * b) & top) & ~product) != 0) {
          ++failures;
        }
      }
    }
  }
  CHECK(failures == 0);
}

TEST_CASE("possible_bits: disjoint operands add without carries") {
  CHECK(bits::add(0x80, 0x78, 8) == 0xF8);
  CHECK(bits::add(0x380, 0x1C00, 16) == 0x1F80);
  // Bit 3 may be one in both, so a carry may reach bits 4 to 6.
  CHECK(bits::add(0x18, 0x08, 8) == 0x38);
}

TEST_CASE("possible_bits: the fields of a hi-res line address") {
  // (b & 7) * 0x400 + (b >> 3 & 7) * 0x80 + (b >> 6) * 0x28, with a
  // shift for each multiply by a power of two.
  const std::string body =
      "  Binary(BitwiseAnd Var(\"b\") Constant(ConstUChar(7)) Var(\"n\"))\n"
      "  ZeroExtend(Var(\"n\") Var(\"t\"))\n"
      "  Binary(LeftShift Var(\"t\") Constant(ConstInt(10)) Var(\"u\"))\n"
      "  Binary(RightShift Var(\"b\") Constant(ConstUChar(3)) Var(\"m\"))\n"
      "  Binary(BitwiseAnd Var(\"m\") Constant(ConstUChar(7)) Var(\"k\"))\n"
      "  ZeroExtend(Var(\"k\") Var(\"v\"))\n"
      "  Binary(LeftShift Var(\"v\") Constant(ConstInt(7)) Var(\"p\"))\n"
      "  Binary(RightShift Var(\"ze\") Constant(ConstInt(6)) Var(\"w\"))\n"
      "  Binary(Multiply Var(\"w\") Constant(ConstUInt(40)) Var(\"r\"))\n";
  CHECK(mask_of(body, "u") == Mask{0x1C00});
  CHECK(mask_of(body, "p") == Mask{0x380});
  CHECK(mask_of(body, "r") == Mask{0x78});
}

TEST_CASE("possible_bits: a signed shift copies a sign that may be one") {
  const std::string body =
      "  SignExtend(Var(\"s\") Var(\"i\"))\n"
      "  Binary(RightShift Var(\"i\") Constant(ConstInt(4)) Var(\"j\"))\n"
      "  Binary(BitwiseAnd Var(\"j\") Constant(ConstInt(255)) Var(\"r\"))\n";
  CHECK(mask_of(body, "i") == Mask{0xFFFF});
  CHECK(mask_of(body, "j") == Mask{0xFFFF});
  CHECK(mask_of(body, "r") == Mask{0xFF});
}

TEST_CASE("possible_bits: a loop's Phi takes every bit of its arguments") {
  // t is 1 at entry and t + 2 around the loop. The mask of t + 2 reads
  // t while the walk is already in it, and so takes t as every bit.
  const std::string body =
      "  Label(\"top\")\n"
      "  Phi(Var(\"t\") [PhiArg(\"entry\" Constant(ConstUInt(1))) PhiArg(\"top\" Var(\"u\"))])\n"
      "  Binary(Add Var(\"t\") Constant(ConstUInt(2)) Var(\"u\"))\n"
      "  JumpIfCmp(LessThan Var(\"u\") Constant(ConstUInt(100)) \"top\")\n";
  CHECK(mask_of(body, "t") == Mask{0xFFFF});
}

TEST_CASE("possible_bits: a range narrows the bits of a remainder") {
  const std::string body =
      "  Binary(Modulo Var(\"ze\") Constant(ConstUInt(10)) Var(\"t\"))\n"
      "  Binary(LeftShift Var(\"t\") Constant(ConstInt(4)) Var(\"r\"))\n";
  CHECK(mask_of(body, "t") == Mask{0xF});
  CHECK(mask_of(body, "r") == Mask{0xF0});
}
