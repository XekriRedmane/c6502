// Tests of the order in which a function returns its bytes in A, X, and
// Y (src/passes/return_order.h): the orders tried, the functions that
// may change theirs, the search, and the code on both sides of a call.
#include <algorithm>
#include <string>
#include <vector>

#include "c99_ast.h"
#include "compile_case.h"
#include "doctest.h"
#include "passes/return_order.h"

namespace c6502::suite {
namespace {

using passes::ReturnOrderCandidate;
using tac_to_asm::ReturnOrders;

// `cell_rand` gets its third byte back from `cell_type` in A, and
// `spawn` tests that byte and passes the first two on to `put`, whose
// declaration under -O takes them in X and Y.
std::string cell_program(const std::string& linkage) {
  return "#include <stdint.h>\n"
         "struct cell { uint8_t x, y; };\n"
         "struct coded { struct cell at; uint8_t code; };\n"
         "uint8_t rnd(void);\n"
         "uint8_t cell_type(uint8_t x, uint8_t y);\n"
         "void put(uint8_t code, uint8_t x, uint8_t y);\n" +
         linkage +
         "struct coded cell_rand(void) {\n"
         "    uint8_t y = rnd() & 0x0F;\n"
         "    uint8_t x = rnd() & 0x0F;\n"
         "    return (struct coded){{x, y}, cell_type(x, y)};\n"
         "}\n"
         "void spawn(uint8_t want) {\n"
         "    for (uint8_t n = 0; n < 20; ++n) {\n"
         "        struct coded c = cell_rand();\n"
         "        if (c.code == want) { put(want + 1, c.at.x, c.at.y); return; }\n"
         "    }\n"
         "}\n";
}

std::vector<std::string> names(const std::vector<ReturnOrderCandidate>& candidates) {
  std::vector<std::string> out;
  for (const auto& c : candidates) {
    out.push_back(c.name + "/" + std::to_string(c.bytes));
  }
  return out;
}

TEST_CASE("return_order: the orders of 2 and 3 bytes, the default first") {
  CHECK(passes::return_orders_of(2) == std::vector<std::string>{"AX", "XA"});
  CHECK(passes::return_orders_of(3) ==
        std::vector<std::string>{"AXY", "AYX", "XAY", "XYA", "YAX", "YXA"});
}

TEST_CASE("return_order: only functions of this unit's own calls are candidates") {
  // `ext` has external linkage, `taken`'s address is taken, `one`
  // returns a byte, `flag` returns in the carry, and `wide` returns 4
  // bytes in HARGS.
  Options o;
  o.optimize = true;
  o.inline_calls = false;
  const Tac t = tac_program(
      "struct s3 { unsigned char a, b, c; };\n"
      "struct s2 { unsigned char a, b; };\n"
      "unsigned char g;\n"
      "static struct s3 three(void) { return (struct s3){g, 2, 3}; }\n"
      "static struct s2 two(void) { return (struct s2){g, 2}; }\n"
      "static int num(void) { return g * 300; }\n"
      "struct s2 ext(void) { return (struct s2){g, 1}; }\n"
      "static int taken(void) { return g + 1000; }\n"
      "static unsigned char one(void) { return g + 1; }\n"
      "struct r { unsigned char v; bool ok; };\n"
      "[[c6502::return_bool_in_carry]] static struct r flag(void) { return (struct r){g, g > 3}; }\n"
      "static long wide(void) { return g * 70000L; }\n"
      "int (*fp)(void) = taken;\n"
      "int main(void) {\n"
      "    struct s3 a = three(); struct s2 b = two(); struct s2 e = ext();\n"
      "    return a.c + b.b + e.b + num() + one() + flag().v + (int)wide() + fp();\n"
      "}\n",
      o);
  CHECK(names(passes::return_order_candidates(t.program, c99_ast::Program{}, t.symbols,
                                              &t.types)) ==
        std::vector<std::string>{"three/3", "two/2", "num/2"});
}

TEST_CASE("return_order: a function that returns a candidate's result joins its group") {
  Options o;
  o.optimize = true;
  o.inline_calls = false;
  const Tac t = tac_program(
      "unsigned char g;\n"
      "static int base(void) { return g * 300; }\n"
      "static int again(void) { return base(); }\n"
      "static int other(void) { return g * 7; }\n"
      "static int sum(void) { return base() + other(); }\n"
      "int main(void) { return again() + sum(); }\n",
      o);
  const auto candidates =
      passes::return_order_candidates(t.program, c99_ast::Program{}, t.symbols, &t.types);
  CHECK(passes::return_order_groups(t.program, candidates) ==
        std::vector<std::vector<std::string>>{{"base", "again"}});
}

TEST_CASE("return_order: the search keeps a change only when the unit gets smaller") {
  const std::vector<ReturnOrderCandidate> candidates{{.name = "f", .bytes = 3},
                                                     {.name = "g", .bytes = 2},
                                                     {.name = "h", .bytes = 2}};
  // f is smallest with "YAX", g gains nothing from "XA", and h gains from
  // "XA" only together with g, its group.
  const passes::MeasureOrders measure = [](const ReturnOrders& orders) {
    long size = 100;
    const std::string* f = orders.find("f");
    if (f != nullptr) {
      size -= *f == "YAX" ? 5 : 1;
    }
    const std::string* g = orders.find("g");
    const std::string* h = orders.find("h");
    if (g != nullptr && h != nullptr) {
      size -= 3;
    } else if (h != nullptr) {
      size += 2;
    }
    return size;
  };
  CHECK(passes::choose_return_orders(candidates, {}, measure) ==
        ReturnOrders{{"f", "YAX"}});
  CHECK(passes::choose_return_orders(candidates, {{"g", "h"}}, measure) ==
        ReturnOrders{{"g", "XA"}, {"h", "XA"}, {"f", "YAX"}});
}

TEST_CASE("return_order: a static function returns the bytes in the order its callers use") {
  // `cell_type`'s result stays in A, x and y go to X and Y, and `spawn`
  // passes them to `put` without moving them.
  const std::string text = codegen(cell_program("static "), true);
  const std::vector<std::string> callee = function_body(text, "cell_rand");
  REQUIRE(callee.size() >= 4);
  CHECK(std::vector<std::string>(callee.end() - 4, callee.end()) ==
        std::vector<std::string>{"JSR cell_type", "LDX __local_cell_rand__compound_literal_0",
                                 "LDY __local_cell_rand__compound_literal_1", "RTS"});
  const std::vector<std::string> caller = function_body(text, "spawn");
  const auto call = std::find(caller.begin(), caller.end(), "JSR cell_rand");
  REQUIRE(call != caller.end());
  CHECK(*(call + 1) == "CMP __local_spawn__want");
  CHECK(std::find(caller.begin(), caller.end(), "JMP put") != caller.end());
  for (const std::string& line : caller) {
    CHECK_FALSE(contains(line, "TAY"));
    CHECK_FALSE(contains(line, "TXA"));
  }
}

TEST_CASE("return_order: a function with external linkage keeps the field order") {
  const std::string text = codegen(cell_program(""), true);
  const std::vector<std::string> callee = function_body(text, "cell_rand");
  const auto call = std::find(callee.begin(), callee.end(), "JSR cell_type");
  REQUIRE(call != callee.end());
  CHECK(*(call + 1) == "TAY");
}

TEST_CASE("return_order: a static function whose address is taken keeps the field order") {
  const std::string text =
      codegen(cell_program("static ") + "struct coded (*fp)(void) = cell_rand;\n", true);
  const std::vector<std::string> callee = function_body(text, "cell_rand");
  const auto call = std::find(callee.begin(), callee.end(), "JSR cell_type");
  REQUIRE(call != callee.end());
  CHECK(*(call + 1) == "TAY");
}

}  // namespace
}  // namespace c6502::suite
