// Tests of an initializer of part of a subobject that a string or an
// expression of struct or union type initialized before it in the same
// list (C23 §6.7.11p20).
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

TEST_CASE("struct updates: the rest of the struct keeps the expression's value") {
  // The initializer of the object in `first` is that of example 12 in C23
  // §6.7.11p37.
  CHECK(both_paths(R"(
struct T {int k; int l;};
struct S {int i; struct T t; int j;};
struct T x = {.l = 43, .k = 42};
int same(const struct S *s, int i, int k, int l, int j) {
    return s->i == i && s->t.k == k && s->t.l == l && s->j == j;
}
int first(void) { struct S l = {1, .t = x, .t.l = 41}; return same(&l, 1, 42, 41, 0); }
int items_after(void) { struct S m = {.t = x, .t.k = 5, 6, 7}; return same(&m, 0, 5, 6, 7); }
int again(void) {
    struct S n = {.t.l = 9, .t = x, .t.k = 1, .t = {.l = 3}, .t.k = 2};
    return same(&n, 0, 2, 3, 0);
}
int array(void) {
    struct T a[4] = {[0] = x, x, [2].k = 8, [0].l = 1, [1].k = 9};
    int n = 0;
    for (int i = 0; i < 4; i++) n = 3 * n + a[i].k + 2 * a[i].l;
    return n;
}
int main(void) {
    if (!first()) return 1;
    if (!items_after()) return 2;
    if (!again()) return 3;
    if (array() != 27 * 44 + 9 * 95 + 3 * 8) return 4;
    return ((struct S){.t = x, .t.l = x.k + 1}).t.l + ((struct S){.t = x, .t.l = 0}).t.k;
}
)") == PipelineReturns{85, 85});
}

TEST_CASE("struct updates: an expression nested in another") {
  CHECK(both_paths(R"(
struct A {char c[3]; struct {int x; union {int y; char z;};}; const char *s;};
struct B {char n; struct A a[2]; struct A b;};
struct A p = {"ab", 1, 2, "p"}, q = {"cd", 3, 4, "q"};
struct B r = {5, {{"ef", 6, 7, "r"}, {"gh", 8, 9, "s"}}, {"ij", 10, 11, "t"}};
struct W {struct B b; int n;};
int same(const struct A *a, char c, int x, int y, char s) {
    return a->c[1] == c && a->x == x && a->y == y && a->s[0] == s;
}
int check_w(const struct W *w) {
    return w->b.n == 5 && same(&w->b.a[0], 'f', 6, 7, 'r') && same(&w->b.a[1], 'x', 1, 20, 'p') &&
           same(&w->b.b, 'j', 30, 77, 'u') && w->n == 13;
}
int check_v(const struct W *v) {
    return v->b.n == 0 && same(&v->b.a[0], 'z', 1, 2, 'p') && same(&v->b.a[1], 'd', 40, 4, 'v') &&
           same(&v->b.b, 'd', 3, 1, 'q') && v->n == 0;
}
int make_w(void) {
    struct W w = {.b = r, .b.a[1] = p, .b.a[1].c[1] = 'x', .b.a[1].y = 20, .b.b.x = 30, 77, "u", 13};
    return check_w(&w);
}
int make_v(void) {
    struct W v = {{.a = {p, q}, .a[1].s = "v", .a[0].c = "yz"}, .b.a[1].x = 40, .b.b = q, .b.b.z = 1};
    return check_v(&v);
}
int main(void) { return make_w() + 2 * make_v(); }
)") == PipelineReturns{3, 3});
}

TEST_CASE("struct updates: the expression is evaluated once") {
  CHECK(both_paths(R"(
struct T {int k; int l; char c[2];};
int calls;
struct T next(void) { ++calls; return (struct T){calls, 10 * calls, {1, 2}}; }
int main(void) {
    struct {struct T t, u;} s = {.t = next(), .t.l = 7, .u = next(), .u.c[1] = 5, .u.k = 4};
    if (calls != 2 || s.t.l != 7 || s.u.k != 4 || s.u.c[1] != 5 || s.u.c[0] != 1) return 0;
    struct T *p = &s.u;
    struct {struct T t;} v = {.t = *p++, .t.k = 50, .t.l = 60, .t.c = {3}};
    return v.t.k + v.t.l + v.t.c[0] + v.t.c[1] + (int)(p - &s.u) + s.t.k * 10 + s.t.l;
}
)") == PipelineReturns{131, 131});
}

TEST_CASE("struct updates: a union keeps the bytes that the update leaves") {
  CHECK(both_paths(R"(
union U {long l; struct {char a, b;} s; char c[4];};
struct V {union U u; int n;};
int main(void) {
    union U x = {.l = 0x04030201};
    struct V v = {.u = x, .u.s.b = 9, 5};
    struct V w = {.u = x, .u.c[3] = 7, .u.s.a = 8};
    return v.u.l == 0x04030901 && v.n == 5 && w.u.l == 0x04030208;
}
)") == PipelineReturns{1, 1});
}

TEST_CASE("struct updates: constants and static objects") {
  CHECK(both_paths(R"(
struct T {int k; char c[3]; union {int y; char z[2];}; const char *s;};
constexpr struct T x = {1, "ab", .z = {3, 4}, nullptr};
struct {struct T t[2]; int n;} g = {{x, x}, .t[1].k = 5, .t[1].c[1] = 'q', .t[0].z[0] = 6, .t[0].s = "g"};
constexpr struct {struct T t;} y = {.t = x, .t.k = 40, .t.y = 300};
constexpr int k = y.t.k;
int main(void) {
    static struct {struct T t; int n;} h = {.t = y.t, .t.c = "z", .n = 8};
    static_assert(y.t.k == 40 && y.t.y == 300);
    if (g.t[0].k != 1 || g.t[1].k != 5 || g.t[1].c[0] != 'a' || g.t[1].c[1] != 'q') return 1;
    if (g.t[0].z[0] != 6 || g.t[0].z[1] != 4 || g.t[1].z[0] != 3 || g.t[0].s[0] != 'g') return 2;
    if (g.t[1].s || g.n) return 3;
    if (h.t.k != 40 || h.t.c[0] != 'z' || h.t.c[1] || h.t.y != 300 || h.t.s) return 4;
    return h.n + k;
}
)") == PipelineReturns{48, 48});
}

TEST_CASE("struct updates: a struct that a loop copies, and a volatile one") {
  CHECK(both_paths(R"(
struct T {char c[60]; int n;};
struct T x;
int main(void) {
    for (int i = 0; i < 60; i++) x.c[i] = i;
    x.n = 1000;
    struct {char a; struct T t; char b;} v = {1, .t = x, .t.c[59] = 0, .t.c[0] = 100, .b = 2};
    int n = v.a + v.b;
    for (int i = 0; i < 60; i++) n += v.t.c[i];
    volatile struct {struct {int p, q;} u;} w = {.u = {3, 4}, .u.q = 5};
    return n + v.t.n + w.u.p + w.u.q;
}
)") == PipelineReturns{2822, 2822});
}

TEST_CASE("struct updates: a string keeps its other characters") {
  CHECK(both_paths(R"(
struct S {char s[4]; unsigned char u[3]; signed char t[2][3];};
struct S g = {.s = "abc", .s[1] = 'x', .u = "\xFF\x01", .u[1] = 7, .t = {"de", "fgh"}, .t[1][2] = 'i'};
int same(const struct S *v, const char *bytes) {
    for (int i = 0; i < sizeof(struct S); i++) if (((const char *)v)[i] != bytes[i]) return 0;
    return 1;
}
int automatic(void) {
    struct S v = {.s = {"abc"}, .s[1] = 'x', .u = "\xFF\x01", .u[1] = 7, .t[1] = "fgh", .t[1][2] = 'i'};
    return same(&v, "axc\0\xFF\7\0\0\0\0fgi");
}
int main(void) { return same(&g, "axc\0\xFF\7\0de\0fgi") + 2 * automatic(); }
)") == PipelineReturns{3, 3});
  CHECK(message("struct {char s[2];} v = {.s = \"abc\", .s[1] = 'x'};") ==
        "the string that initializes `v.s` has 3 characters, and the array has 2 elements (C23 "
        "§6.7.11p3)");
}

TEST_CASE("struct updates: errors") {
  const std::string head = "struct T {int k, l;} x, f(void); struct S {struct T t;}; int g(void);\n";
  // The whole subobject is initialized again, so the call is overridden.
  CHECK(message(head + "void h(void) { struct S s = {.t = f(), .t.l = 1, .t = x}; }")
            .find("overrides the initializer of `s.t`, which has side effects") != std::string::npos);
  CHECK(message(head + "void h(void) { struct S s = {.t = x, .t.l = g(), .t.l = 1}; }")
            .find("overrides the initializer of `s.t.l`, which has side effects") !=
        std::string::npos);
  CHECK(message(head + "struct S s = {.t = x, .t.l = 1};").find("must be a constant expression") !=
        std::string::npos);
  CHECK(message(head + "struct S s = {.t = (constexpr struct T){1, 2}, .t.l = g()};") != "");
  CHECK(message(head + "void h(void) { struct S s = {.t = x, .t.l = x}; }") != "");
  CHECK(message(head + "void h(void) { struct S s = {.t = x, .t.m = 1}; }") != "");
  CHECK(message(head + "void h(void) { struct S s = {.t = x, .t.l = {1, 2}}; }") ==
        "too many initializers for member 'l' of 's.t': 2 given, and a scalar's braces hold one "
        "expression (C23 §6.7.11p12)");
  CHECK(message("struct T {unsigned char k, l;}; constexpr struct T x = {1, 2};\n"
                "constexpr struct {struct T t;} y = {.t = x, .t.l = 256};")
            .find("can't hold exactly") != std::string::npos);
  CHECK(message("union U {int a; struct {char b, c;} s;}; constexpr union U x = {1};\n"
                "struct {union U u;} y = {.u = x, .u.s.c = 1};") ==
        "the initializer of a static object sets part of member 's' of a union, and the constant "
        "that initializes the whole union before that sets another member. c6502 doesn't work out "
        "the rest of the member from the bytes of the other one, so initialize the whole member "
        "instead");
}

}  // namespace c6502::suite
