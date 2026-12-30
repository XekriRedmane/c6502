// Tests of a `for` whose first clause declares a typedef name, a
// function, or a `static` or `extern` object, which C23 §6.8.6 permits.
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

void compiles(const std::string& source) {
  const Compiled c = compile(Stage::kCodegen, source);
  CHECK_MESSAGE(!c.error.has_value(), (c.error ? c.error->message : "") << "\n" << source);
}

}  // namespace

TEST_CASE("for declarations: a typedef is in scope to the end of the loop") {
  CHECK(both_paths(R"(typedef int T;
int main(void) {
    int n = 0;
    for (typedef char T, *P; n < 4; n += sizeof(T)) { T c[3]; P p = c; n += sizeof c - (p != c); }
    for (typedef struct s {char c[5];} S; n < 9; n += sizeof(struct s)) { S x; n += sizeof x - 5; }
    return n * 10 + sizeof(T);
}
)") == PipelineReturns{92, 92});
}

TEST_CASE("for declarations: the name after the loop isn't the loop's typedef name") {
  CHECK(both_paths(R"(
int main(void) {
    int T = 5, n = 0;
    for (typedef int T; n < 3; n++) ;
    T += n;
    for (typedef char T; ; ) for (typedef long T; ; ) { n += sizeof(T); goto out; }
out:
    for (typedef int T; n < 9; n++) for (typedef int U; ; ) break;
    T += n;
    if (T) for (typedef int T; ; ) break; else T = 0;
    typedef int U;
    { for (int U = 1; U; U--) for (typedef char U; ; ) { n += sizeof(U); break; } U v = n; T += v; }
    return T;
}
)") == PipelineReturns{27, 27});
}

TEST_CASE("for declarations: a static object keeps its value between runs of the loop") {
  CHECK(both_paths(R"(
int next(void) { for (static int i = 5; ; ) return i++; }
int main(void) {
    int n = next() + next();
    for (static unsigned char k = 0, *p = &k; k < 3; ++*p) n += k;
    for (int j = 0; j < 2; j++) for (static int m = 0; m < 4; m++) ++n;
    for (static const char s[] = "abc"; n < 100; n *= 2) n += s[1] - s[0];
    return n;
}
)") == PipelineReturns{158, 158});
}

TEST_CASE("for declarations: extern objects and functions") {
  CHECK(both_paths(R"(
int g = 4;
int twice(int x) { return 2 * x; }
int main(void) {
    int n = 0, g = 100, twice = 1;
    for (extern int g; g; g--) n += g;
    for (int twice(int), i = twice(3); i; i--) n += twice(i);
    return n + g + twice;
}
)") == PipelineReturns{153, 153});
}

TEST_CASE("for declarations: labels, `goto`, `continue`, `break`, and `else` around the loop") {
  CHECK(both_paths(R"(
int main(void) {
    int n = 0;
    switch (2) {
        case 1: n = 100;
        case 2: for (static int i = 0; ; i++) { n++; if (i < 3) continue; break; }
        default: n += 10;
    }
again:
    for (static int i = 0; i < 3; i++) { if (i == 1) { i = 2; goto again; } n++; }
    if (n == 16) for (static int i = 7; i; i = 0) n += i; else n = 0;
    return n;
}
)") == PipelineReturns{23, 23});
}

TEST_CASE("for declarations: an attribute before the loop applies to it") {
  compiles(R"(void f(void) { [[c6502::keep]] for (static unsigned char i = 0; i < 9; i++) ; })");
  CHECK(message(R"(void f(void) { [[c6502::keep]] { for (static char i = 0; i < 9; i++) ; } })") ==
        "`c6502::keep` goes before a `for` statement; saw it on a block");
  CHECK(message(R"(void f(void) {
    [[c6502::save_hardware_stack]] for (static char i = 0; i < 9; i++) ;
})") == "`[[c6502::save_hardware_stack]]` goes before an expression statement, a `return` "
        "statement, or a declaration, so that it covers only the calls in that one; saw it on a "
        "`for` statement");
}

TEST_CASE("for declarations: errors") {
  CHECK(message("int f(void) { for (static int i = 0; i < 3; i++) ; return i; }") ==
        "undeclared identifier 'i'");
  CHECK(message("int f(int n) { for (static int i = n; i < 3; i++) ; }") != "");
  CHECK(message("int f(void) { for (static int i, i; ; ) ; }") != "");
  CHECK(message("int f(void) { for (int g(void) { return 1; } ; ; ) ; }") != "");
  CHECK(message("int f(void) { for (static int g(void); ; ) ; }") != "");
  CHECK(message("int g(void); int f(void) { for (long g(void); ; ) ; }") != "");
  CHECK(message("int f(void) { for (extern int i = 0; i < 3; i++) ; }") != "");
  CHECK(message("int f(void) { for (typedef int T; ; ) break; T x; }") != "");
  CHECK(message("int f(void) { for (typedef int T = 3; ; ) break; }") ==
        "typedef 'T' can't have an initializer");
}

}  // namespace c6502::suite
