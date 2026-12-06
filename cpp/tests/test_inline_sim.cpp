// The function specifier `inline` (C23 §6.7.5). A `static inline`
// function is an ordinary static function. A function with external
// linkage whose file-scope declarations all have `inline` and none has
// `extern` has an inline definition, which the parser makes the static
// function `@inline.f` (parser::kInlinePrefix), and the direct calls of
// `f` go to `@inline.f`. With `extern` on any of the declarations, the
// definition is the external one.
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"
#include "sim_helpers.h"

namespace c6502::suite {
namespace {

const std::string kProgram = R"c(
#include <stdint.h>

static inline uint8_t twice(uint8_t x) { return x * 2; }

// The definition of `add3` is an inline definition. Every call in this
// unit uses it, so the program needs no external definition of `add3`.
inline uint8_t add3(uint8_t x);
uint8_t use_before(uint8_t x) { return add3(x) + 1; }
inline uint8_t add3(uint8_t x) { return x + 3; }

// `extern` on one declaration makes the definition external.
inline uint8_t sub1(uint8_t x) { return x - 1; }
extern uint8_t sub1(uint8_t x);

// A const object with static storage may be in an inline definition.
inline uint8_t table_at(uint8_t i) {
    static const uint8_t t[3] = { 10, 20, 30 };
    return t[i];
}

int main(void) {
    if (twice(21) != 42) return 1;
    if (use_before(4) != 8 || add3(10) != 13) return 2;
    uint8_t (*p)(uint8_t) = sub1;
    if (sub1(5) != 4 || p(9) != 8) return 3;
    if (table_at(2) != 30) return 4;
    return 0;
}
)c";

TEST_CASE("inline: static, inline, and extern inline functions run in both pipelines") {
  for (bool optimize : {false, true}) {
    INFO("optimize=" << optimize);
    auto result = build_sim(kProgram, optimize).run();
    CHECK_FALSE(result.timed_out);
    CHECK(result.return_int_signed() == 0);
  }
}

// An inline definition provides no external definition, so the unit
// defines no global `f`. Its calls go to `@inline.f`, and `&f` names the
// external `f`, which another unit defines.
TEST_CASE("inline: an inline definition isn't an external definition") {
  const std::string text = codegen(R"c(
inline int f(int x) { return x + 1; }
int g(int x) { return f(x); }
int (*h(void))(int) { return f; }
)c");
  CHECK(contains(text, "JSR   @inline.f"));
  CHECK_FALSE(search(R"(\n\s+GLOBAL\s+f\b)", text));
  CHECK(search(R"(#<f\b)", text));
  const std::string external = codegen(R"c(
inline int f(int x) { return x + 1; }
extern int f(int);
int g(int x) { return f(x); }
)c");
  CHECK(contains(external, "JSR   f"));
  CHECK_FALSE(contains(external, "@inline.f"));
}

TEST_CASE("inline: the constraints of C23 6.7.5 are errors") {
  struct Case {
    std::string source;
    std::string message;
  };
  const std::vector<Case> cases = {
      {"inline int x;",
       "`inline` can't go on object `x`, since a function specifier goes only on the "
       "declaration of a function (C23 §6.7.5p2)"},
      {"void f(inline int a);",
       "`inline` can't go on parameter 'a', since a function specifier goes only on the "
       "declaration of a function (C23 §6.7.5p2)"},
      {"typedef inline int F(void);",
       "`inline` can't go on a typedef declaration, since a function specifier goes only on "
       "the declaration of a function (C23 §6.7.5p2)"},
      {"inline int f(void); int g(void) { return f(); }",
       "function 'f' is declared `inline` and has external linkage, so it has to be defined in "
       "this translation unit (C23 §6.7.5p7)"},
      {"inline int main(void) { return 0; }",
       "`main` can't be declared `inline`, since the startup code calls it (C23 §6.7.5p4)"},
      {"static int s; inline int f(void) { return s; }",
       "the inline definition of 'f' refers to 's', which has internal linkage; declare the "
       "function `static inline`, or `extern inline` in one unit (C23 §6.7.5p3)"},
      {"static int h(void) { return 1; } inline int f(void) { return h(); }",
       "the inline definition of 'f' refers to 'h', which has internal linkage; declare the "
       "function `static inline`, or `extern inline` in one unit (C23 §6.7.5p3)"},
      {"inline int f(void) { static int c; return c++; }",
       "the inline definition of 'f' defines object 'c' with static storage that isn't const; "
       "declare the function `static inline`, or `extern inline` in one unit (C23 §6.7.5p3)"},
  };
  for (const Case& c : cases) {
    INFO("source=" << c.source);
    const Error e = compile_error(Stage::kTac, c.source);
    CHECK(e.message == c.message);
  }
  // The constraints of §6.7.5p3 don't apply to a function with internal
  // linkage, or to one whose definition is external, and `inline` may
  // appear more than once.
  for (const std::string& source :
       {std::string("static int s; static inline int f(void) { return s; }"),
        std::string("static int s; inline int f(void) { return s; } extern int f(void);"),
        std::string("inline int f(void) { static int c; return c++; } extern int f(void);"),
        std::string("inline inline int f(void) { return 1; } int f(void);")}) {
    INFO("source=" << source);
    CHECK_NOTHROW(run_source(Stage::kTac, source));
  }
}

}  // namespace
}  // namespace c6502::suite
