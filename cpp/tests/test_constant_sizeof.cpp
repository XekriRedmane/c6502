// `sizeof` of a structure, and of an object, in integer constant
// expressions: the array sizes, enumeration values, `constexpr`
// initializers, and `_BitInt` widths the parser folds, and the static
// initializers and `case` labels the type checker folds.
#include <string>

#include "compile_case.h"
#include "doctest.h"

namespace suite = c6502::suite;

TEST_CASE("constant sizeof: the program returns 0 on the TAC interpreter") {
  const auto value = suite::run_program(R"(#include <stddef.h>
struct s { char a[3]; };
struct big { long x[10]; };
char ok[sizeof(struct s)];
enum { E = sizeof(struct s) + 1 };
constexpr int K = sizeof(struct s) * 2;
char ek[E + K];
struct s g;
char og[sizeof g + sizeof(struct s *)];
struct m { char a[3]; int b; };
char off[offsetof(struct m, b)];
_BitInt(sizeof(struct s) * 4) bi;

int inner(void) {
    // The inner `struct s` hides the outer one only in this block.
    struct s { long x[4]; };
    char b[sizeof(struct s)];
    struct s v;
    char c[sizeof v];
    return sizeof b + sizeof c;
}

// The block of `inner` has ended, so this is the outer `struct s`.
char after[sizeof(struct s)];
static int init = sizeof(struct big) + 1;

int label(int v) {
    switch (v) {
    case sizeof(struct s):
        return 1;
    }
    return 0;
}

int main(void) {
    if (sizeof ok != 3) return 1;
    if (E != 4 || K != 6) return 2;
    if (sizeof ek != 10) return 3;
    if (sizeof og != 5) return 4;
    if (sizeof off != 3) return 5;
    if (sizeof bi != 2) return 6;
    if (inner() != 32) return 7;
    if (sizeof after != 3) return 8;
    if (init != 41) return 9;
    if (label(3) != 1 || label(4) != 0) return 10;
    return 0;
}
)");
  REQUIRE(value.has_value());
  CHECK(static_cast<long long>(*value) == 0);
}

TEST_CASE("constant sizeof: an object whose struct tag an inner declaration hides is an error") {
  const suite::Error e = suite::compile_error(suite::Stage::kParse, R"(struct s { char a[3]; } g;
int f(void) {
    struct s { long x; };
    char b[sizeof g];
    return sizeof b;
}
)");
  CHECK(e.message.find("`sizeof` of 'g' would name the struct or union 's'") != std::string::npos);
}

TEST_CASE("constant sizeof: an object outside sizeof is still not a constant") {
  const suite::Error e = suite::compile_error(suite::Stage::kParse, "int n;\nchar a[sizeof n + n];\n");
  CHECK(e.message.find("array size must be an integer constant expression") != std::string::npos);
}
