// Checks which `static` functions `drop_dead_functions` leaves out of
// the `-S -O` text of a program.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

namespace {

std::string optimized(const std::string& source, bool inline_calls = true) {
  suite::Options options;
  options.optimize = true;
  options.inline_calls = inline_calls;
  return suite::codegen(source, options);
}

bool defines(const std::string& text, const std::string& name) {
  return suite::contains(text, "\n" + name + ":");
}

}  // namespace

TEST_CASE("dead_functions: a static function that nothing calls is dropped") {
  const std::string text = optimized(R"(
#include <stdint.h>
static uint8_t unused(uint8_t x) { return x + 1; }
uint8_t f(uint8_t x) { return x * 3; }
)");
  CHECK_FALSE(defines(text, "unused"));
  CHECK_FALSE(suite::contains(text, "unused"));
  CHECK(defines(text, "f"));
}

TEST_CASE("dead_functions: a dropped zp_abi function leaves no record in the link metadata") {
  // An `ext` record for `step` would make the linker compare its
  // parameters with those of another unit's `step`.
  const std::string text = optimized(R"(
#include <stdint.h>
uint8_t g;
[[c6502::zp_abi]] static void step(uint8_t a, uint8_t b) { g = a + b; }
void f(void) { g = 5; }
)");
  CHECK_FALSE(defines(text, "step"));
  CHECK_FALSE(suite::contains(text, "step"));
}

TEST_CASE("dead_functions: a function called only from dropped functions is dropped too") {
  // `leaf` is called only by `middle`, which nothing calls, and `even`
  // and `odd` call only each other. Inlining is off, so that only
  // `drop_dead_functions` can remove them.
  const std::string text = optimized(R"(
#include <stdint.h>
uint8_t g;
static void leaf(void) { g = 1; }
static void middle(void) { leaf(); g += 2; }
static uint8_t odd(uint8_t n);
static uint8_t even(uint8_t n) { return n == 0 ? 1 : odd(n - 1); }
static uint8_t odd(uint8_t n) { return n == 0 ? 0 : even(n - 1); }
void f(void) { g = 5; }
)", /*inline_calls=*/false);
  CHECK_FALSE(defines(text, "leaf"));
  CHECK_FALSE(defines(text, "middle"));
  CHECK_FALSE(defines(text, "even"));
  CHECK_FALSE(defines(text, "odd"));
  CHECK(defines(text, "f"));
}

TEST_CASE("dead_functions: a called static function and its callees are kept") {
  const std::string text = optimized(R"(
#include <stdint.h>
uint8_t g;
static void leaf(void) { g = 1; }
static void middle(void) { leaf(); g += 2; }
void f(void) { middle(); }
)", /*inline_calls=*/false);
  CHECK(defines(text, "leaf"));
  CHECK(defines(text, "middle"));
}

TEST_CASE("dead_functions: a static function whose address is taken is kept") {
  // Neither `by_pointer` nor `by_table` is called directly, but a call
  // through `hook` or `table` reaches them. `callee` is kept because
  // `by_table` calls it.
  const std::string text = optimized(R"(
#include <stdint.h>
uint8_t g;
static void callee(void) { g = 3; }
static void by_pointer(void) { g = 1; }
static void by_table(void) { callee(); g += 2; }
void (*hook)(void);
static void (*const table[])(void) = {by_table};
void f(uint8_t i) { hook = by_pointer; table[i](); }
)", /*inline_calls=*/false);
  CHECK(defines(text, "by_pointer"));
  CHECK(defines(text, "by_table"));
  CHECK(defines(text, "callee"));
}

TEST_CASE("dead_functions: a static function in a named section is kept") {
  // A linker script can place a section at an address that the hardware
  // or a loader jumps to, with no call in the unit.
  const std::string text = optimized(R"(
#include <stdint.h>
uint8_t g;
[[c6502::section(".text.boot")]] static void boot(void) { g = 1; }
void f(void) { g = 2; }
)");
  CHECK(defines(text, "boot"));
}
