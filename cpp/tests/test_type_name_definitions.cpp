// Tests of a struct or union defined in a type name, as in `sizeof(struct
// s {int x;})` (C23 §6.7.3.2, §6.7.8). The chapter program
// other_features/type_name_definitions.c runs one in every place a type
// name can appear, and these cases cover the scope of its tag, the
// errors, and the sizes and alignments that depend on the target.
#include <string>
#include <vector>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

void returns(const std::string& source, int value) {
  INFO(source);
  CHECK(both_paths(source) == PipelineReturns{value, value});
}

void compiles(const std::string& source) {
  const Compiled c = compile(Stage::kCodegen, source);
  CHECK_MESSAGE(!c.error.has_value(), (c.error ? c.error->message : "") << "\n" << source);
}

std::string message(const std::string& source) {
  INFO(source);
  return compile_error(Stage::kCodegen, source).message;
}

// The message for the use of `struct s` where no definition is visible.
bool incomplete(const std::string& source) {
  const std::string text = message(source);
  INFO(text);
  return text.find("incomplete type 'struct s'") != std::string::npos;
}

}  // namespace

TEST_CASE("type name definitions: the tag's scope begins at its place in the expression") {
  returns(R"(struct s { int a, b; };
int main(void) {
    int n = sizeof(struct s) + 10 * sizeof(struct s { char c; }) + 100 * sizeof(struct s);
    struct s after;
    return n + 1000 * sizeof after;
}
)",
          1114);
  // Two declarators of one declaration, with the definition between them.
  returns(R"(struct s { int a, b; };
int main(void) {
    struct s x, y[sizeof(struct s { char c; })];
    return sizeof x * 100 + sizeof y * 10 + sizeof(struct s);
}
)",
          441);
}

TEST_CASE("type name definitions: alignof") {
  compiles(R"(static_assert(alignof(struct { char c; alignas(4) int n; }) == 4);
static_assert(alignof(struct { char c; int n; }) == 1);
static_assert(alignof(union u { char c; alignas(8) char d; }) == alignof(union u));
alignas(struct a { alignas(16) char c; }) char object;
static_assert(sizeof(struct a) == 16);
)");
}

TEST_CASE("type name definitions: every constant expression at file scope") {
  compiles(R"(static_assert(sizeof(struct a { char c[3]; }) == 3 && sizeof(struct a) == 3);
char array[sizeof(struct b { char c[3]; })];
static_assert(sizeof array == 3 && sizeof(struct b) == 3);
enum { E = sizeof(struct c { char c[3]; }), F = E + sizeof(struct c) };
static_assert(E == 3 && F == 6);
int initialized = sizeof(struct d { char c[3]; });
int list[] = {[sizeof(struct e { char c[3]; })] = 1, sizeof(struct e)};
static_assert(sizeof list == 10);
constexpr int k = sizeof(struct f { char c[3]; });
static_assert(k == 3 && sizeof(struct f) == 3);
unsigned _BitInt(sizeof(struct g { char c[3]; })) bits;
struct h { char c[sizeof(struct i { char c[3]; })]; struct i d; };
static_assert(sizeof(struct h) == 6);
typedef char t[sizeof(struct j { char c[3]; })];
static_assert(sizeof(t) == 3 && sizeof(struct j) == 3);
extern typeof(struct l { char c[3]; }) object;
static_assert(sizeof object == sizeof(struct l));
int function(char p[sizeof(struct m { char c[3]; })], char (*q)[sizeof(struct m)]);
int definition(typeof(struct n { char c[3]; }) *p) {
    static_assert(sizeof *p == 3 && sizeof(struct n) == 3);
    return p->c[sizeof(struct n) - 1];
}
)");
}

TEST_CASE("type name definitions: a compound literal with a storage class") {
  returns(R"(int *counter(void) {
    struct s { int *p; };
    return ((static struct t { int n; }){5}).n ? &(static struct t){7}.n : 0;
}
int main(void) {
    ++*counter();
    ++*counter();
    constexpr int k = (constexpr struct c { int m, n; }){3, 4}.n;
    static_assert(sizeof(struct c) == 4);
    return *counter() * 10 + k;
}
)",
          94);
}

TEST_CASE("type name definitions: inline functions, labels, and goto") {
  returns(R"(static inline int f(char k) { return (struct s { char a, b; }){k, 2}.a + sizeof(struct s); }
inline int g(int k) {
    int n = 0;
again:
    n += sizeof(struct s { char c[3]; });
    if (n < k) goto again;
    return n + sizeof(struct s);
}
extern inline int g(int k);
int main(void) { return f(1) * 100 + f(2) * 10 + g(7); }
)",
          352);
}

TEST_CASE("type name definitions: the tag ends with the scope it's in") {
  for (const std::string body : {
           "{ k = sizeof(struct s {char c;}); } struct s x; return k;",
           "if (sizeof(struct s {char c;})) ; return sizeof(struct s);",
           "if (k) k = sizeof(struct s {char c;}); return sizeof(struct s);",
           "if (k) k = sizeof(struct s {char c;}); else k = sizeof(struct s); return k;",
           "if (k) ; else k = sizeof(struct s {char c;}); return sizeof(struct s);",
           "while (k < (int)sizeof(struct s {char c;})) ++k; return sizeof(struct s);",
           "while (k) k -= sizeof(struct s {char c;}); return sizeof(struct s);",
           "do ; while (k < (int)sizeof(struct s {char c;})); return sizeof(struct s);",
           "do k += sizeof(struct s {char c;}); while (sizeof(struct s) == 1); return k;",
           "for (k = sizeof(struct s {char c;}); ; ) break; return sizeof(struct s);",
           "for (; ; k = sizeof(struct s {char c;})) break; return sizeof(struct s);",
           "for (;;) k = sizeof(struct s {char c;}); return sizeof(struct s);",
           "switch (sizeof(struct s {char c;})) { case 1: k = 2; } return sizeof(struct s);",
       }) {
    CHECK(incomplete("int f(int k) { " + body + " }\n"));
  }
  CHECK(incomplete("int f(char a[sizeof(struct s {char c;})]);\nstruct s x;\n"));
  CHECK(incomplete("int f(char a[sizeof(struct s {char c;})]) { return 0; }\nstruct s x;\n"));
}

TEST_CASE("type name definitions: a parameter list's tag is the function body's too") {
  returns(R"(int f(char a[sizeof(struct s { char c[3]; })]) {
    typedef struct s T;
    struct s;
    T x = {{1, 2, 3}};
    struct s *p = &x;
    { struct s { char c; } y = {4}; return sizeof x * 100 + p->c[2] * 10 + y.c; }
}
int main(void) { return f(0); }
)",
          334);
  CHECK(message("int f(char a[sizeof(struct s {char c;})]) { struct s {int n;}; return 0; }\n") ==
        "redefinition of 'struct s'");
  CHECK(message("int f(char a[sizeof(struct s {char c;})]) { union s; return 0; }\n") ==
        "redeclaration of 'union s' as a struct");
}

TEST_CASE("type name definitions: a definition completes a type declared before it") {
  returns(R"(struct s;
extern struct s object;
int n = sizeof(struct s { char c[3]; });
struct s object = {{1, 2, 3}};
int main(void) {
    struct t *p = 0;
    int m = sizeof(struct t { char c[4]; });
    return n * 100 + sizeof *p * 10 + object.c[m - 2];
}
)",
          343);
}

TEST_CASE("type name definitions: each untagged definition makes a type of its own") {
  CHECK(message("int f(void) { struct {char c;} *p = (struct {char c;} *)0; return !p; }\n")
            .find("cannot implicitly convert Pointer") == 0);
}

TEST_CASE("type name definitions: the errors are those of a declaration") {
  struct Row {
    std::string before;
    std::string specifier;
    std::string text;
  };
  const std::vector<Row> rows = {
      {"struct s {int a;};", "struct s {char c;}", "redefinition of 'struct s'"},
      {"struct s;", "union s {char c;}", "redeclaration of 'struct s' as a union"},
      {"enum s {A};", "struct s {char c;}",
       "'s' is an enum tag in this scope, so it can't be a struct tag too"},
      {"", "struct s {char c; int c;}", "duplicate member 'c' in struct/union 's'"},
      {"", "struct s {struct s x;}",
       "member 'x' of struct/union 's' recursively contains the same struct/union type (use a "
       "pointer instead)"},
      {"", "struct s {struct t x;}",
       "member 'x' of struct/union 's': incomplete type 'struct t' (C99 §6.7.2.1.8 — type must be "
       "complete)"},
      {"", "struct s {void v;}", "member 'v' of struct/union 's' cannot have void type"},
      {"", "struct s {int v(void);}", "struct/union member 'v' cannot have function type"},
      {"struct a {alignas(4) char c;};", "struct s {alignas(2) struct a x;}",
       "member 'x' of struct/union 's' has the alignment specifier 2, which is weaker than the "
       "alignment 4 of its type (C23 §6.7.6p5)"},
      {"", "struct s {struct t {char c;} x;}",
       "nested struct/union definition inside a member isn't supported — declare the inner type "
       "at outer scope first"},
  };
  for (const Row& row : rows) {
    CHECK(message(row.before + " " + row.specifier + ";\n") == row.text);
    // A static initializer, and a constant expression, which the parser
    // folds.
    CHECK(message(row.before + " int n = sizeof(" + row.specifier + ");\n") == row.text);
    CHECK(message(row.before + " static_assert(sizeof(" + row.specifier + ") == 1);\n") ==
          row.text);
  }
  CHECK(message("int f(void) { struct s {int a;}; return sizeof(struct s {char c;}); }\n") ==
        "redefinition of 'struct s'");
  CHECK(message("int f(void) { return sizeof(struct s {struct s x[2];}); }\n") ==
        "member 'x' of struct/union 's' recursively contains the same struct/union type (use a "
        "pointer instead)");
  CHECK(message("int n = sizeof(struct s {char c;}); enum s {A};\n") ==
        "'s' is a struct or union tag in this scope, so it can't be an enum tag too");
  CHECK(message("int f(void) { return sizeof(struct s {char c;}) + sizeof(struct s {char c;}); }\n")
        == "redefinition of 'struct s'");
}

TEST_CASE("type name definitions: a member's and a parameter's own type take none") {
  CHECK(message("int n = sizeof(int (*)(struct t {char c;} x));\n") ==
        "struct/union definition isn't permitted in a parameter declaration");
  CHECK(message("int f(void) { for (struct s {int a;} x; ; ) ; }\n") ==
        "struct/union definition isn't permitted in a for-loop initializer");
}

}  // namespace c6502::suite
