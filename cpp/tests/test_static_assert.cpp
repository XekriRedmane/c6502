// Tests of C23's static assertions (§6.7.11) at file scope, in a block,
// and as a member declaration (§6.7.2.1), with both the `static_assert`
// and the `_Static_assert` spelling.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

TEST_CASE("static_assert: true assertions leave the program as it was") {
  const auto value = suite::run_program(R"(#include <stdint.h>
static_assert(sizeof(int) == 2);
static_assert(sizeof(long) == 4, "long is " "four bytes");
_Static_assert(1, "C11 spelling");
struct s {
    char a[3];
    static_assert(sizeof(char) == 1, "a member declaration");
    int b;
};
static_assert(sizeof(struct s) == 5);
constexpr int K = 7;
enum { E = K + 1 };
struct s g;
static_assert(sizeof g == 5 && E == 8);
int main(void) {
    static_assert(K == 7, "in a block");
    uint8_t x = 3;
    static_assert(sizeof x == 1);
    for (int i = 0; i < 2; i++) {
        _Static_assert(E > K);
        x++;
    }
    return x == 5 ? 0 : 1;
}
)");
  REQUIRE(value.has_value());
  CHECK(static_cast<long long>(*value) == 0);
}

TEST_CASE("static_assert: a false assertion shows its message") {
  const suite::Error e = suite::compile_error(suite::Stage::kParse,
                                              "int x;\nstatic_assert(sizeof(int) == 4, \"int is \" \"32 bits\\n\");\n");
  CHECK(e.type == "ParserError");
  CHECK(e.message == "static assertion failed: \"int is 32 bits\\n\"");
}

TEST_CASE("static_assert: a false assertion without a message") {
  const suite::Error e =
      suite::compile_error(suite::Stage::kParse, "struct t { int a; _Static_assert(0); };\n");
  CHECK(e.message == "static assertion failed");
}

TEST_CASE("static_assert: a false assertion in a block") {
  const suite::Error e = suite::compile_error(
      suite::Stage::kParse, "int f(void) {\n    static_assert(1 > 2, \"no\");\n    return 0;\n}\n");
  CHECK(e.message == "static assertion failed: \"no\"");
}

TEST_CASE("static_assert: the condition must be an integer constant expression") {
  const suite::Error e = suite::compile_error(suite::Stage::kParse, "int n;\nstatic_assert(n);\n");
  CHECK(e.type == "ParserError");
  CHECK(e.message ==
        "the condition of `static_assert` must be an integer constant expression (C23 §6.7.11p2): "
        "'n' is an object, and c6502 takes an object in an integer constant expression only in "
        "the operand of `sizeof`, or as a `constexpr` object of arithmetic type");
}

TEST_CASE("static_assert: the message must be a string literal") {
  const suite::Error e = suite::compile_error(suite::Stage::kParse, "static_assert(1, 2);\n");
  CHECK(e.type == "UnexpectedToken");
}

TEST_CASE("static_assert: attributes can't come before it") {
  const suite::Error e =
      suite::compile_error(suite::Stage::kParse, "[[maybe_unused]] static_assert(1);\n");
  CHECK(e.message ==
        "line 1, column 18: `static_assert` begins a declaration of its own, which takes no "
        "attributes (C23 §6.7.11)");
}

TEST_CASE("static_assert: C23 makes it a keyword") {
  const suite::Error e = suite::compile_error(suite::Stage::kParse, "int static_assert = 1;\n");
  CHECK(e.message.find("`static_assert` is a keyword in C23") != std::string::npos);
}

TEST_CASE("static_assert: the last item of a block sees the block's names") {
  const auto value = suite::run_program(R"(struct s { char c[4]; };
char object[4];
int main(void) {
    { struct s { char c; }; static_assert(sizeof(struct s) == 1); }
    { char object[3]; static_assert(sizeof object == 3); }
    { constexpr int k = 3; static_assert(k == 3); }
    { enum { E = 3 }; static_assert(E == 3); }
    return 5;
}
)");
  REQUIRE(value.has_value());
  CHECK(static_cast<long long>(*value) == 5);
  for (const std::string block : {
           "struct s { char c; }; static_assert(sizeof(struct s) == 4);",
           "char object[3]; static_assert(sizeof object == 4);",
       }) {
    const suite::Error e = suite::compile_error(
        suite::Stage::kParse,
        "struct s { char c[4]; };\nchar object[4];\nint main(void) { " + block + " }\n");
    CHECK(e.message == "static assertion failed");
  }
}
