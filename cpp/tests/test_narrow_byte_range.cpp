// The lowerings that value_range, narrow_byte_range, and strength
// reduction's rule for a nonnegative signed dividend lead to in
// tac_to_asm (`inline_byte_divide`, `shift_loop`, the calls of
// `umul8x8` and `udivmod_by8`, and the pairing of a divide with a
// remainder).
#include <string>
#include <string_view>

#include "compile_case.h"
#include "doctest.h"
#include "stage_case.h"

namespace {

namespace suite = c6502::suite;

// Returns the `-S` text of `fn` from the newline before its label up to
// the end of the line before the next function's label.
std::string body(const std::string& text, std::string_view fn) {
  const std::string label = "\n" + std::string(fn) + ":";
  const std::size_t at = text.find(label);
  REQUIRE(at != std::string::npos);
  const std::string rest = text.substr(at);
  const std::size_t next = rest.find(":\n   SUBROUTINE", fn.size() + 3);
  if (next == std::string::npos) return rest;
  return rest.substr(0, rest.rfind('\n', next - 1));
}

}  // namespace

TEST_CASE("narrow_byte_range: a byte divided by a constant is inline") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint8_t f(uint8_t x) { return x / 20; }\n",
                                            true),
                             "f");
  CHECK(suite::contains(b, "SBC   #$14"));
  CHECK_FALSE(suite::contains(b, "JSR"));
  CHECK_FALSE(suite::contains(b, "JMP"));
}

TEST_CASE("narrow_byte_range: a byte's / and % share one loop") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint16_t f(uint8_t x) { uint8_t c = x % 20;"
                                            " uint8_t r = x / 20; return c | (uint16_t)r << 8; }\n",
                                            true),
                             "f");
  CHECK(suite::count(b, "SBC   #$14") == 1);
  CHECK(suite::contains(b, "ADC   #$14"));
}

TEST_CASE("narrow_byte_range: a word's / and % share one call") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint16_t q;\n"
                                            "uint16_t f(uint16_t v, uint16_t p) "
                                            "{ q = v / p; v %= p; return v; }\n",
                                            true),
                             "f");
  CHECK(suite::count(b, "udivmod16") == 1);
}

TEST_CASE("narrow_byte_range: a word divided by a constant byte calls udivmod_by8") {
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                              "uint16_t f(uint16_t x) { return x / 7; }\n",
                                              optimize),
                               "f");
    CHECK(suite::contains(b, "LDX   #$01"));
    CHECK(suite::contains(b, "LDA   #$07"));
    CHECK(suite::contains(b, "JSR   udivmod_by8"));
    CHECK_FALSE(suite::contains(b, "udivmod16"));
  }
}

TEST_CASE("narrow_byte_range: a word's / and % by a constant byte share one call") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint16_t q;\n"
                                            "uint16_t f(uint16_t v) { q = v / 10; v %= 10; return v; }\n",
                                            true),
                             "f");
  CHECK(suite::count(b, "udivmod_by8") == 1);
}

TEST_CASE("narrow_byte_range: a long divided by a constant byte calls udivmod_by8") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint32_t f(uint32_t x) { return x % 200; }\n",
                                            true),
                             "f");
  CHECK(suite::contains(b, "LDX   #$03"));
  CHECK(suite::contains(b, "LDA   #$C8"));
  CHECK(suite::contains(b, "JSR   udivmod_by8"));
  CHECK_FALSE(suite::contains(b, "udivmod32"));
}

TEST_CASE("narrow_byte_range: shifts by a variable are loops") {
  const std::string src =
      "#include <stdint.h>\n"
      "unsigned int f(unsigned int x, uint8_t n) { return x << n; }\n"
      "int g(int x, uint8_t n) { return x >> n; }\n"
      "uint8_t h(uint8_t x, uint8_t n) { return x >> n; }\n";
  for (const bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    const std::string text = suite::codegen(src, optimize);
    CHECK_FALSE(suite::contains(text, "JSR   asl"));
    CHECK_FALSE(suite::contains(text, "JSR   asr"));
    CHECK_FALSE(suite::contains(text, "JSR   lsr"));
    CHECK(suite::contains(text, "DEX"));
  }
}

TEST_CASE("narrow_byte_range: a shift of a promoted byte is logical") {
  // `(style >> 5)` inside a product had called `asr16`.
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint16_t f(uint8_t p, uint8_t s) "
                                            "{ return p * (((s >> 5) & 3) + 1); }\n",
                                            true),
                             "f");
  CHECK(suite::count(b, "LSR\n") == 5);
  CHECK(suite::count(b, "JSR") == 1);
  CHECK(suite::contains(b, "JSR   umul8x8"));
}

TEST_CASE("narrow_byte_range: a product of two bytes calls umul8x8") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint16_t f(uint8_t a, uint8_t b) { return a * b; }\n",
                                            true),
                             "f");
  CHECK(suite::contains(b, "JSR   umul8x8"));
  CHECK_FALSE(suite::contains(b, "mul16"));
}

TEST_CASE("narrow_byte_range: a product of an extended constant stays as it is") {
  // Rewritten around a new extend, the multiply would come back on each
  // round of the fixed point with the constant one extend further away,
  // and the fixed point would reach its cap without folding `40 * 31`.
  const std::string uint_symbol =
      "{\"object\": \"passes.type_checking.Symbol\", \"fields\": {\"type\": {\"asdl\": "
      "\"c99_ast\", \"dump\": \"UInt\\n\"}, \"attrs\": {\"object\": "
      "\"passes.type_checking.LocalAttr\", \"fields\": {\"register\": false, \"was_bool\": "
      "false}}}}";
  const std::string function =
      "Function(\"f\" true [] [\n"
      "  ZeroExtend(Constant(ConstUChar(40)) Var(\"%1.1\"))\n"
      "  Binary(Multiply Var(\"%1.1\") Constant(ConstUInt(31)) Var(\"%2.1\"))\n"
      "  Ret(Var(\"%2.1\"))\n"
      "])\n";
  c6502::testing::check_stage_case(
      "tac_narrow_byte_range",
      "{\"args\": [], \"kwargs\": {\"symbols\": {\"object\": \"passes.type_checking.SymbolTable\", "
      "\"fields\": {\"_table\": {\"dict\": [[\"%1.1\", " +
          uint_symbol + "], [\"%2.1\", " + uint_symbol +
          "]]}}}, \"ssa_dsts\": {\"set\": [\"%1.1\", \"%2.1\"]}}}",
      function, function, "");
}

// The shape of buy_weapon in examples/ultima1/twn_buy.c. The tests
// bound `key - 'A'` from 1 to 15, so the difference is a byte and the
// load is `(stock),Y` with no high byte computed.
TEST_CASE("narrow_byte_range: a difference the jumps bound from below is a byte") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint8_t f(const uint8_t *stock, uint8_t key) {\n"
                                            "    if (key < 'B' || key >= 'Q') return 0;\n"
                                            "    return stock[key - 'A'];\n"
                                            "}\n",
                                            true),
                             "f");
  CHECK(suite::contains(b, "SBC   #$41"));
  CHECK_FALSE(suite::contains(b, "SBC   #$00"));
  CHECK(suite::contains(b, "),Y"));
}

TEST_CASE("narrow_byte_range: a compare of two values below 256 is a byte compare") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint8_t f(uint16_t v) { return (v >> 8) < 2 ? 1 : 0; }\n",
                                            true),
                             "f");
  CHECK(suite::contains(b, "CPX   #$02"));
  CHECK_FALSE(suite::contains(b, "SBC"));
}

// The outer test puts `x` below 10, so the inner one is never true.
TEST_CASE("narrow_byte_range: a compare the jumps decide is folded") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint8_t f(uint8_t x) {\n"
                                            "    if (x < 10) {\n"
                                            "        if (x >= 20) return 1;\n"
                                            "        return 2;\n"
                                            "    }\n"
                                            "    return 3;\n"
                                            "}\n",
                                            true),
                             "f");
  CHECK(suite::contains(b, "CMP   #$0A"));
  CHECK_FALSE(suite::contains(b, "#$14"));
  CHECK_FALSE(suite::contains(b, "#$01"));
}

// `i - 1` lies from 0 to 126 once `i <= 0` is ruled out, and `s` from 0
// to 99 once `u >= 100` is, so each indexes the pointer through Y.
TEST_CASE("narrow_byte_range: a signed byte proven nonnegative indexes through Y") {
  const std::string text = suite::codegen(
      "#include <stdint.h>\n"
      "uint8_t at(const uint8_t *p, int8_t i) { if (i < 0) return 0; return p[i]; }\n"
      "uint8_t before(const uint8_t *p, int8_t i) { if (i <= 0) return 0; return p[i - 1]; }\n"
      "uint8_t conv(const uint8_t *p, uint8_t u) {\n"
      "    if (u >= 100) return 0;\n"
      "    int8_t s = (int8_t)u;\n"
      "    return p[s];\n"
      "}\n",
      true);
  for (const char* fn : {"at", "before", "conv"}) {
    CAPTURE(fn);
    const std::string b = body(text, fn);
    CHECK(suite::contains(b, "),Y"));
    CHECK_FALSE(suite::contains(b, "#$FF"));
    CHECK_FALSE(suite::contains(b, "ADC"));
  }
}

TEST_CASE("narrow_byte_range: a product of a word and a byte calls mul16") {
  const std::string b = body(suite::codegen("#include <stdint.h>\n"
                                            "uint16_t f(uint16_t a, uint8_t b) { return a * b; }\n",
                                            true),
                             "f");
  CHECK(suite::contains(b, "mul16"));
}
