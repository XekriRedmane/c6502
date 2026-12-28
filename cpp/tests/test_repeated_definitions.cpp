// Tests of a struct, union, or enum defined more than once in one scope
// with the same members, which C23 allows (§6.7.3.4p1, §6.2.7p1).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

void compiles(const std::string& source) {
  const Compiled c = compile(Stage::kCodegen, source);
  CHECK_MESSAGE(!c.error.has_value(), (c.error ? c.error->message : "") << "\n" << source);
}

std::string message(const std::string& source) {
  INFO(source);
  return compile_error(Stage::kCodegen, source).message;
}

}  // namespace

TEST_CASE("repeated definitions: each one defines the same type") {
  CHECK(both_paths(R"(
struct s { int a; struct s *next; } first = {1, 0};
typedef struct s { int a; struct s *next; } T;
struct s { int a; struct s *next; } second = {2, &first};
union u { int n; char c[2]; };
enum e { A, B = 5, C };
enum e { C = 6, B = 5, A = 0 };
enum f : unsigned char { D = 7 };
enum f : unsigned char { D = 7 };
union u { int n; char c[2]; } x = {B};
int main(void) {
    struct s { char c; } inner = {3};
    T *p = &second;
    struct s { char c; } *q = &inner;
    enum f d = D;
    return p->a * 100 + p->next->a * 10 + q->c + x.c[0] + C + d + sizeof(struct s);
}
)") == PipelineReturns{232, 232});
}

TEST_CASE("repeated definitions: the same definition in another scope makes another type") {
  // Neither `struct s` hides the other, so both have the same name in the
  // AST until identifier resolution.
  compiles("int f(void) { struct s {int a;} x = {1}; return x.a; }\n"
           "int g(void) { static_assert(sizeof(struct s {int a;}) == 2); struct s x = {1};\n"
           "              return x.a; }\n");
}

TEST_CASE("repeated definitions: the members have to be the same") {
  const std::string redefined = "redefinition of 'struct s'";
  compiles("struct s {int a;}; typedef int I; struct s {I a;} x;\n");
  compiles("struct s {struct t {int a;} m;}; struct s {struct t {int a;} m;}; struct t x;\n");
  compiles("struct s {alignas(4) int a;}; struct s {alignas(long) alignas(4) int a;} x;\n");
  CHECK(message("struct s {int a;}; struct s {long a;};\n") == redefined);
  CHECK(message("struct s {int a;}; struct s {int b;};\n") == redefined);
  CHECK(message("struct s {int a;}; struct s {const int a;};\n") == redefined);
  CHECK(message("struct s {int a;}; struct s {int a, b;};\n") == redefined);
  CHECK(message("struct s {int a, b;}; struct s {int b, a;};\n") == redefined);
  CHECK(message("struct s {alignas(4) int a;}; struct s {int a;};\n") == redefined);
  CHECK(message("union s {int a; char b;}; union s {char b; int a;};\n") ==
        "redefinition of 'union s'");
  CHECK(message("struct s {int a;}; union s {int a;};\n") ==
        "redeclaration of 'struct s' as a union");
  // Each untagged definition makes a type of its own.
  CHECK(message("struct s {struct {int a;} m;}; struct s {struct {int a;} m;};\n") == redefined);
}

TEST_CASE("repeated definitions: an anonymous member is compared by its members") {
  compiles("struct s {struct {int a; union {int b; char c;};}; int d;};\n"
           "struct s {struct {int a; union {int b; char c;};}; int d;} x = {1, 2, 3};\n"
           "int f(void) { return x.a + x.c + x.d; }\n");
  const std::string redefined = "redefinition of 'struct s'";
  CHECK(message("struct s {struct {int a;};}; struct s {struct {int b;};};\n") == redefined);
  CHECK(message("struct s {struct {int a;};}; struct s {union {int a;};};\n") == redefined);
  CHECK(message("struct s {struct {int a;};}; struct s {const struct {int a;};};\n") == redefined);
  CHECK(message("struct s {struct {int a;};}; struct s {int a;};\n") == redefined);
}

TEST_CASE("repeated definitions: an enum") {
  const std::string twice =
      "enum 'e' is defined twice in this scope, which takes the same constants with the same "
      "values both times (C23 §6.7.3.4p1), and ";
  const std::string inside = "enum 'e' is defined inside its own definition (C23 §6.7.3.4p1)";
  compiles("enum e {A = 1, B = A + 1}; enum e {A = 1, B = A + 1} x = B;\n");
  compiles("enum e : char; enum e : char {A}; enum e : char; enum e : char {A} x = A;\n");
  compiles("int f(enum e {A} x) { enum e {A} y = x; return y; }\n");
  compiles("enum e {A}; int f(void) { enum e {A = 3, B} y = B; return y; }\n");
  CHECK(message("enum e {A, B}; enum e {A};\n") == twice + "'B' is only in the first");
  CHECK(message("enum e {A}; enum e {A, B};\n") == twice + "'B' is only in the second");
  CHECK(message("enum e {A, B}; enum e {A, B = 2};\n") ==
        twice + "'B' is 1 in the first and 2 in the second");
  CHECK(message("enum e {A}; int B; enum e {A, B};\n") == twice + "'B' is only in the second");
  const std::string again =
      "'A' is declared again in the same scope, and one of the declarations is an enumeration "
      "constant";
  CHECK(message("enum e {A}; enum e {A, A = 0};\n") == again);
  CHECK(message("enum e {A}; enum g {A};\n") == again);
  CHECK(message("enum e {A}; enum {A};\n") == again);
  CHECK(message("enum e {A}; enum e : int {A};\n") ==
        "enum 'e' was defined without a fixed underlying type, so it can't be declared again "
        "with one (C23 §6.7.3.3)");
  CHECK(message("enum e : int {A}; enum e {A};\n") ==
        "enum 'e' was declared with the fixed underlying type `int`, so its definition must give "
        "that type too, as in `enum e : int { ... }` (C23 §6.7.3.3)");
  CHECK(message("enum e {A = sizeof(enum e {B = 4})};\n") == inside);
  CHECK(message("enum e : int {A = sizeof(enum e : int {B = 4})};\n") == inside);
  CHECK(message("enum e {A = 2}; enum e {A = sizeof(enum e {A = 2})};\n") == inside);
}

}  // namespace c6502::suite
