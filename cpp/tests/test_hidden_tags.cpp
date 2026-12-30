// Tests of types that name a struct or union tag where an inner
// declaration hides it (C23 §6.2.1p4), which a typedef, `typeof`, a
// member's type, and an expression's type can do.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

void returns(const std::string& source, int value) {
  INFO(source);
  CHECK(both_paths(source) == PipelineReturns{value, value});
}

}  // namespace

TEST_CASE("hidden tags: a typedef names the outer struct") {
  returns(R"(struct s { char a, b; };
typedef struct s T;
int main(void) {
    struct s { char c; T *p; T whole; };
    T t = {5, 6};
    struct s x = {.p = &t};
    x.whole = t;
    return sizeof(T) * 100 + sizeof(struct s) * 10 + x.p->b + x.whole.a;
}
)",
          261);
}

TEST_CASE("hidden tags: typeof and auto name the outer struct") {
  returns(R"(struct s { char a, b; } g = {3, 4};
struct s f(void) { return g; }
int main(void) {
    struct s { char c[5]; };
    typeof(g) x = g;
    auto y = f();
    typeof(f) *p = f;
    return sizeof x * 100 + sizeof y * 10 + sizeof(struct s) + x.a + p().b;
}
)",
          232);
}

TEST_CASE("hidden tags: a constant expression takes the hidden struct's size") {
  returns(R"(struct s { char a, b; };
struct has { struct s x; char c; };
struct points { struct s *p; };
struct s g;
int main(void) {
    struct s { char c[7]; };
    enum {
        MEMBER = sizeof(struct has),
        POINTEE = sizeof(*((struct points *)0)->p),
        OBJECT = sizeof g,
        INNER = sizeof(struct s)
    };
    static_assert(alignof(struct has) == 1);
    return MEMBER * 1000 + POINTEE * 100 + OBJECT * 10 + INNER;
}
)",
          3227);
}

TEST_CASE("hidden tags: a tag is hidden from just after the inner one") {
  returns(R"(struct s { char a, b; };
int main(void) {
    struct s { struct s *next; char c[4]; };
    struct s x = {&x, {1, 2, 3, 4}};
    return sizeof *x.next * 10 + x.next->c[3];
}
)",
          64);
}

TEST_CASE("hidden tags: a declaration alone hides the outer tag") {
  returns(R"(struct s { char a, b; } g;
int main(void) {
    struct s;
    struct s *p = 0;
    struct s { char c[3]; } x;
    p = &x;
    return sizeof *p * 10 + sizeof g;
}
)",
          32);
}

TEST_CASE("hidden tags: the inner struct isn't the outer one") {
  const Error e = compile_error(Stage::kCodegen, R"(struct s { char a, b; } g;
int main(void) { struct s { char a, c; } x; x = g; return x.a; }
)");
  CHECK(e.type == "TypeCheckError");
}

TEST_CASE("hidden tags: a parser's message gives the tag its source name") {
  const Error e = compile_error(Stage::kParse, R"(struct s { char a, b; };
int main(void) { struct s; return sizeof(char[sizeof(struct s)]); }
)");
  CHECK(e.message.find("incomplete type 'struct s'") != std::string::npos);
}

}  // namespace c6502::suite
