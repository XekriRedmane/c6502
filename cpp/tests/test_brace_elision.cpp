// Tests of braced initializers that leave out the braces of an inner
// array, struct, or union (C23 §6.7.11p21), as in `int a[2][2] = {1, 2,
// 3, 4};`. They include lists with items after a designator that names
// something inside an inner object, as in `{.a.y = 4, 5}`, and lists where
// an expression of struct type initializes an inner struct.
#include <string>

#include "compile_case.h"
#include "doctest.h"
#include "sim_case.h"

namespace c6502::suite {
namespace {

void returns_zero(const std::string& source) {
  INFO(source);
  CHECK(both_paths(source) == PipelineReturns{0, 0});
}

std::string message(const std::string& source) {
  INFO(source);
  return compile_error(Stage::kCodegen, source).message;
}

void message_has(const std::string& source, const std::string& part) {
  const std::string got = message(source);
  CHECK_MESSAGE(got.find(part) != std::string::npos, got);
}

const std::string kTypes = R"(
struct p { int x, y; };
struct value { int kind; union { int i; char c[2]; }; int last; };
struct o { struct p a; char n[4]; struct p b; const char *s; };
union u { struct p p; char c; };
struct p pair(int a) { struct p r = {a, a + 1}; return r; }
int fail;
void eq(int a, int b, int n) { if (a != b && !fail) fail = n; }
)";

}  // namespace

TEST_CASE("brace elision: a static object takes a flat list") {
  returns_zero(kTypes + R"(
int g[2][3] = {1, 2, 3, 4, 5, 6};
int part[2][2] = {{1}, 2};
struct value v = {1, 5, 9};
const struct o c = {1, 2, "abc", 3, 4, "hi"};
union u u = {1, 2};
int main(void) {
    eq(g[0][2], 3, 1); eq(g[1][2], 6, 2);
    eq(part[0][1], 0, 3); eq(part[1][0], 2, 4); eq(part[1][1], 0, 5);
    eq(v.kind, 1, 6); eq(v.i, 5, 7); eq(v.last, 9, 8);
    eq(c.a.y, 2, 9); eq(c.n[2], 'c', 10); eq(c.b.y, 4, 11); eq(c.s[1], 'i', 12);
    eq(u.p.y, 2, 13);
    return fail;
}
)");
}

TEST_CASE("brace elision: an automatic object takes a flat list") {
  returns_zero(kTypes + R"(
int f(int k) {
    int a[2][2] = {k, 2, k + 2};
    struct value v = {1, k, 9};
    struct o s = {k, 2, 'x', 'y', 0, 0, 3, k, "tail"};
    eq(a[0][0], 7, 1); eq(a[1][0], 9, 2); eq(a[1][1], 0, 3);
    eq(v.i, 7, 4); eq(v.last, 9, 5);
    eq(s.a.x, 7, 6); eq(s.n[1], 'y', 7); eq(s.b.y, 7, 8); eq(s.s[3], 'l', 9);
    return fail;
}
int main(void) {
    for (int i[1][2] = {4, 5}; i[0][0] == 4; ++i[0][0]) { eq(i[0][1], 5, 10); }
    return f(7);
}
)");
}

TEST_CASE("brace elision: a compound literal takes a flat list") {
  returns_zero(kTypes + R"(
int sum(int (*a)[2]) { return a[0][0] + a[0][1] + a[1][0] + a[1][1]; }
_Static_assert(sizeof (int[][2]){1, 2, 3} == 8);
int main(void) { return sum((int[][2]){1, 2, 3, 4}) - 10; }
)");
}

TEST_CASE("brace elision: the items after a designator continue inside what it names") {
  returns_zero(kTypes + R"(
struct value v = {.i = 5, 7};
struct p g[2][2] = {[0][1].y = 5, 6, 7, [1][1] = {8}};
int main(void) {
    struct o s = {.a.y = 4, "xyz", .b = 5, 6};
    eq(v.kind, 0, 1); eq(v.i, 5, 2); eq(v.last, 7, 3);
    eq(g[0][1].x, 0, 4); eq(g[0][1].y, 5, 5); eq(g[1][0].x, 6, 6); eq(g[1][0].y, 7, 7);
    eq(g[1][1].x, 8, 8);
    eq(s.a.x, 0, 9); eq(s.a.y, 4, 10); eq(s.n[2], 'z', 11); eq(s.b.x, 5, 12); eq(s.b.y, 6, 13);
    return fail;
}
)");
}

TEST_CASE("brace elision: a later item replaces only the subobject it initializes") {
  returns_zero(kTypes + R"(
struct p g[2] = {[0] = {1, 2}, [0].x = 3, 4, 5};
struct p h[2] = {1, 2, 3, 4, [0] = 9};
int main(void) {
    eq(g[0].x, 3, 1); eq(g[0].y, 4, 2); eq(g[1].x, 5, 3); eq(g[1].y, 0, 4);
    eq(h[0].x, 9, 5); eq(h[0].y, 2, 6); eq(h[1].y, 4, 7);
    return fail;
}
)");
}

TEST_CASE("brace elision: an array of unknown size counts whole elements") {
  returns_zero(kTypes + R"(
constexpr struct p kp = {8, 9};
int h[][2] = {1, 2, 3, 4, 5};
struct p ps[] = {1, 2, 3, 4, {5}, 6, 7};
struct p mixed[] = {kp, 1, 2, kp, 3};
char names[][4] = {"ab", "cd", 'x', 'y'};
struct p at[] = {[3].x = 1, 2, 3};
_Static_assert(sizeof h == 12);
_Static_assert(sizeof ps == 16);
_Static_assert(sizeof mixed == 16);
_Static_assert(sizeof names == 12);
_Static_assert(sizeof at == 20);
int main(void) {
    struct p d = {1, 2};
    struct p e[] = {d, d.x, 2, (d.y = 6, d), 5};
    static_assert(sizeof e == 16);
    eq(h[2][0], 5, 1); eq(h[2][1], 0, 2); eq(ps[2].y, 0, 3); eq(ps[3].y, 7, 4);
    eq(mixed[2].y, 9, 5); eq(mixed[3].x, 3, 6); eq(names[2][1], 'y', 7); eq(at[4].x, 3, 8);
    eq(e[1].x, 1, 9); eq(e[1].y, 2, 10); eq(e[2].y, 6, 11); eq(e[3].x, 5, 12);
    return fail;
}
)");
}

TEST_CASE("brace elision: an expression initializes a struct in a list") {
  returns_zero(kTypes + R"(
constexpr struct p kp = {8, 9};
struct o k = {kp, "zz", kp, "yo"};
struct w { struct value v; struct p p; };
struct p ps[2] = {1, 2, 3, 4};
struct p *next(void) { return &ps[1]; }
struct p (*fp)(int) = pair;
int f(int a, struct p *q, struct w w) {
    struct { struct p m[9]; int end; } all = {
        *q, q[1], *(1 + q), pair(a), fp(a), w.p, *next(), a ? *q : q[1], (struct p){5, 6}, 77};
    eq(all.m[0].y, 2, 1); eq(all.m[1].x, 3, 2); eq(all.m[2].y, 4, 3); eq(all.m[3].y, a + 1, 4);
    eq(all.m[4].x, a, 5); eq(all.m[5].x, 21, 6); eq(all.m[6].x, 3, 7); eq(all.m[7].x, 1, 8);
    eq(all.m[8].y, 6, 9); eq(all.end, 77, 10);
    return fail;
}
int main(void) {
    eq(k.a.y, 9, 11); eq(k.b.x, 8, 12); eq(k.n[1], 'z', 13);
    struct value v = {1, 2, 3};
    struct w w = {v, 21, 22};
    eq(w.v.last, 3, 14); eq(w.p.y, 22, 15);
    return f(10, ps, w);
}
)");
}

TEST_CASE("brace elision: a large struct in a list is copied whole") {
  returns_zero(kTypes + R"(
struct big { char b[300]; int t; };
struct big from = {.b[299] = 7, 21};
int main(void) {
    static struct { int k; struct big g; int e; } s = {1, .g.t = 5, 6};
    eq(s.e, 6, 1); eq(s.g.t, 5, 2); eq(from.t, 21, 3); eq(from.b[299], 7, 4);
    return fail;
}
)");
}

TEST_CASE("brace elision: a pointer to the object itself") {
  returns_zero(R"(
struct link { struct { struct link *next, *prev; } l; char *at; char buf[2]; };
struct link head = {&head, &head, head.buf};
int main(void) { return head.l.next != &head || head.l.prev != &head || head.at != head.buf; }
)");
}

TEST_CASE("brace elision: errors") {
  message_has("int a[2][2] = {1, 2, 3, 4, 5};", "too many initializers for array `a`");
  message_has("struct s {struct {int x;} a; int b;} v = {1, 2, 3};",
              "too many initializers for struct `v`");
  message_has("struct a {int x;}; struct b {int y;}; struct a v; "
              "int main(void) {struct {struct b m;} w = {v}; return 0;}",
              "Structure");
  message_has("struct a {int x;}; struct a v; struct {struct a m;} w = {v};",
              "must be a constant expression");
}

}  // namespace c6502::suite
