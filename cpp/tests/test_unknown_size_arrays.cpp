// Tests of pointers to arrays of unknown size and to incomplete structs.
// An array type of unknown size is compatible with an array type of any
// size when their element types are compatible (C23 §6.7.7.3p6), and so
// identically qualified pointers to the two are compatible too (C23
// §6.7.7.2p2). A pointer to an incomplete type can't be added to,
// subtracted from (C23 §6.5.7p2, p3), or subscripted (C23 §6.5.3.2p1).
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

std::string message(const std::string& source) {
  const Compiled c = compile(Stage::kCodegen, source);
  CHECK_MESSAGE(c.error.has_value(), source);
  return c.error ? c.error->message : "";
}

}  // namespace

TEST_CASE("arrays of unknown size: arithmetic on a pointer to one is rejected") {
  const std::string on = " is not defined on a pointer to an array of unknown size, "
                         "int (*)[] (C23 §6.5.7)";
  const std::string r = "extern int a[]; int (*r)[] = &a; ";
  CHECK(message(r + "void f(void) { r + 1; }") == "binary '+'" + on);
  CHECK(message(r + "int f(void) { return r - r; }") == "binary '-'" + on);
  CHECK(message(r + "void f(void) { r += 1; }") == "compound +/-" + on);
  CHECK(message(r + "void f(void) { ++r; }") == "increment/decrement" + on);
  CHECK(message(r + "void f(void) { r--; }") == "increment/decrement" + on);
  CHECK(message(r + "int f(int i) { return r[i][0]; }") == "subscript" + on);
}

TEST_CASE("arrays of unknown size: a comparison, an element, and a copy need no size") {
  CHECK(both_paths(R"(
extern int b[];
int (*r)[] = &b;
int *first(void) { return *r; }
int main(void) {
    int (*s)[] = r;
    if (s != r || s < r || !s || &b != s) return 1;
    return (*s)[1] * 10 + first()[2];
}
int b[3] = {1, 2, 3};
)") == PipelineReturns{23, 23});
}

TEST_CASE("incomplete structs: arithmetic on a pointer to one is rejected") {
  const std::string on = " is not defined on a pointer to the incomplete type 'struct s' (C99 "
                         "§6.5.6)";
  CHECK(message("struct s *r; void f(void) { r++; }") == "increment/decrement" + on);
  CHECK(message("struct s *r; void f(void) { --r; }") == "increment/decrement" + on);
  CHECK(message("struct s *r; struct s *f(void) { return &r[1]; }") == "subscript" + on);
}

}  // namespace c6502::suite
