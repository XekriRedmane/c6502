// Tests of where the scope of a `for` statement ends when another `for`
// follows it. The lexer has read that `for`, and pushed its scope, by
// the time the first statement ends.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {

TEST_CASE("for scope: the names of a loop end with it when another loop follows") {
  CHECK(both_paths(R"(typedef int T;
int main(void) {
    int n = 0;
    for (enum { A = 2 } i = A; i < 3; ++i) ++n;
    for (enum { A = 3 } i = A; i < 5; ++i) ++n;
    for (int T = 0; T < 2; ++T)
        for (int k = 0; k < 2; ++k) ++n;
    for (T i = 0; i < (T)2; ++i) ++n;
    enum { A = 100 };
    T x = A;
    return x + n;
}
)") == PipelineReturns{109, 109});
}

TEST_CASE("for scope: a loop's constant isn't declared in the loop after it") {
  CHECK(compile_error(Stage::kResolve, R"(int main(void) {
    for (enum { A = 2 } i = A; i < 3; ++i) ;
    for (int i = A; i < 3; ++i) ;
    return 0;
}
)").message == "undeclared identifier 'A'");
}

TEST_CASE("for scope: each loop's struct is its own in a constant expression") {
  CHECK(both_paths(R"(struct s { char c[4]; };
int main(void) {
    int n = 0;
    for (int i = 0; i < 1; ++i) { struct s { char c[2]; }; enum { N = sizeof(struct s) }; n += N; }
    for (int i = 0; i < 1; ++i) { enum { N = sizeof(struct s) }; n += 10 * N; }
    return n;
}
)") == PipelineReturns{42, 42});
}

}  // namespace c6502::suite
