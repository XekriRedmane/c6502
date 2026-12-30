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

TEST_CASE("arrays of unknown size: a pointer to one converts to and from a pointer to a sized one") {
  CHECK(both_paths(R"(
int a[3] = {5, 6, 7}, m[2][3] = {{1, 2, 3}, {4, 5, 6}};
struct holder {int (*all)[]; const char *(*names)[2];};
int second(int (*q)[]) { return (*q)[1]; }
int last(int (*q)[3]) { return (*q)[2]; }
int (*pick(int c))[] { return c ? &a : &m[1]; }
int (*(*choose)(int))[3] = pick;
const char *names[] = {"ab", "cd"};
int main(void) {
    int (*r)[] = &a;
    int (*s)[3] = r;
    int (**pp)[] = &s;
    struct holder h = {.all = s, .names = &names};
    if (r != s || *pp != &a) return 1;
    if (sizeof *(1 ? r : s) != 6 || sizeof *(0 ? s : r) != 6) return 2;
    if ((*h.names)[1][0] != 'c') return 3;
    return second(s) * 1000 + last(r) * 100 + (*choose(0))[0] * 10 + (*h.all)[0] + last(pick(0));
}
)") == PipelineReturns{6751, 6751});
}

TEST_CASE("arrays of unknown size: later code uses the size that any declaration gives") {
  CHECK(both_paths(R"(
extern int (*p)[];
extern int (*p)[3];
extern int (*p)[];
int step(int (*q)[], int k);
int step(int (*const q)[3], int k);
int (*next(int (*q)[3]))[];
int (*next(int (*q)[]))[3];
int m[2][3] = {{1, 2, 3}, {4, 5, 6}};
int (*p)[] = m;
int main(void) {
    int (*q)[3] = p + 1;
    return (*q)[0] * 100 + sizeof *p * 10 + (next(p) + 1 == q) + step(p, 2);
}
int step(int (*q)[], int k) { return (*q)[k]; }
int (*next(int (*q)[]))[] { return q; }
)") == PipelineReturns{464, 464});
}

TEST_CASE("arrays of unknown size: the elements and any two known sizes have to agree") {
  for (const char* use : {"long (*r)[] = &a;", "unsigned (*r)[] = &a;", "int (*r)[4] = &a;",
                          "int (*r)[][3] = &a;", "int (**r)[] = &a;"}) {
    CHECK(message("int a[3]; void f(void) { " + std::string(use) + " }")
              .starts_with("cannot implicitly convert"));
  }
  CHECK(message("extern int (*p)[]; extern long (*p)[3];").starts_with("incompatible redeclaration"));
  CHECK(message("extern int (*p)[]; extern int (*p)[3]; extern int (*p)[4];")
            .starts_with("incompatible redeclaration"));
  CHECK(message("int f(int (*)[]); int f(int (*)[3]); int f(int (*)[4]);")
            .starts_with("incompatible redeclaration"));
}

TEST_CASE("incomplete structs: arithmetic on a pointer to one is rejected") {
  const std::string on = " is not defined on a pointer to the incomplete type 'struct s' (C99 "
                         "§6.5.6)";
  CHECK(message("struct s *r; void f(void) { r++; }") == "increment/decrement" + on);
  CHECK(message("struct s *r; void f(void) { --r; }") == "increment/decrement" + on);
  CHECK(message("struct s *r; struct s *f(void) { return &r[1]; }") == "subscript" + on);
}

}  // namespace c6502::suite
