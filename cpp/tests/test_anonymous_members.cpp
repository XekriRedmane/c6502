// Tests of anonymous struct and union members, as in `struct {int kind;
// union {int i; char c[2];};}` (C23 §6.7.3.2), whose members are used as
// members of the struct or union around them.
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

// A struct whose anonymous members nest three levels deep.
const std::string kDeep = R"(#include <stddef.h>
struct deep {
    char tag;
    union {
        int whole;
        struct { char lo, hi; };
        struct { char pad[3]; union { long wide; char bytes[4]; }; };
    };
    struct { struct { int x, y; } point; int *p; };
    int last;
};
)";

}  // namespace

TEST_CASE("anonymous members: sizes and offsets") {
  compiles(kDeep + R"(static_assert(sizeof(struct deep) == 16);
static_assert(sizeof((struct deep *)0)->bytes == 4 && sizeof(((struct deep){}).point) == 4);
size_t offsets[] = {offsetof(struct deep, whole), offsetof(struct deep, hi),
                    offsetof(struct deep, wide), offsetof(struct deep, bytes[2]),
                    offsetof(struct deep, point.y), offsetof(struct deep, last)};
extern struct deep d;
typeof(d.wide) wide;
static_assert(sizeof wide == 4);
struct aligned { char c; alignas(8) struct { char a; alignas(4) char b; }; char e; };
static_assert(alignof(struct aligned) == 8 && sizeof(struct aligned) == 24);
)");
  returns(kDeep + R"(int main(void) {
    static const size_t at[] = {offsetof(struct deep, whole), offsetof(struct deep, hi),
                                offsetof(struct deep, wide), offsetof(struct deep, point.y),
                                offsetof(struct deep, p), offsetof(struct deep, last)};
    return at[0] == 1 && at[1] == 2 && at[2] == 4 && at[3] == 10 && at[4] == 12 && at[5] == 14;
}
)",
          1);
}

TEST_CASE("anonymous members: reads and writes through . and ->") {
  returns(kDeep + R"(static struct deep file;
static struct deep make(int n) {
    struct deep d = {};
    d.whole = n;
    d.last = 5;
    return d;
}
static int sum(struct deep *d, const struct deep *c) {
    d->lo += 1;
    d->hi++;
    ++d->point.x;
    d->p = &d->point.y;
    *d->p = c->whole;
    int *q = &d->last;
    *q -= 2;
    return d->whole + d->point.x + d->point.y + c->last;
}
int main(void) {
    struct deep a = make(0x0102), b[2];
    file.wide = 0x01020304;
    if (file.bytes[0] != 4 || file.bytes[3] != 1) return 1;
    if (a.lo != 2 || a.hi != 1 || make(0x0506).hi != 5) return 2;
    b[1] = a;
    if (sum(&b[1], &a) != 0x0203 + 1 + 0x0102 + 5) return 3;
    if (b[1].last != 3 || (&b[1])->p != &b[1].point.y) return 4;
    (b + 1)->bytes[2] = 9;
    return b[1].bytes[2] == 9 && sizeof b[0].pad == 3 ? 42 : 5;
}
)",
          42);
}

TEST_CASE("anonymous members: initializers") {
  returns(R"(struct s { int kind; union { int i; char c[2]; }; struct { int x, y; }; int end; };
struct s positional = {1, {2}, {3, 4}, 5};
struct s designated = {.end = 5, .y = 4, .c = {2, 0}, .kind = 1, .x = 3};
struct s inner = {.kind = 1, .c[1] = 7, .c[0] = 2};
union u { unsigned word; struct { unsigned char lo, hi; }; };
union u halves = {.lo = 0x34, .hi = 0x12};
struct s list[] = {[1].x = 6, [1].y = 7};
static int same(const struct s *a, const struct s *b) {
    return a->kind == b->kind && a->i == b->i && a->x == b->x && a->y == b->y && a->end == b->end;
}
int main(void) {
    struct s a = {1, {2}, {3, 4}, 5}, b = {.x = 3, .y = 4, .i = 2, .kind = 1, .end = 5};
    int n = 3;
    struct s c = {.x = n, .y = n + 1, .i = n - 1, .kind = 1, .end = n + 2};
    if (!same(&positional, &designated) || !same(&a, &b) || !same(&a, &positional)) return 1;
    if (!same(&c, &a)) return 2;
    if (inner.i != 0x0702 || inner.x || inner.y || inner.end) return 3;
    if (halves.word != 0x1234 || ((union u){.hi = 1, .lo = 2}).word != 0x0102) return 4;
    if (sizeof list / sizeof list[0] != 2 || list[1].x != 6 || list[1].y != 7) return 5;
    return list[1].kind == 0 && list[0].y == 0 ? 42 : 6;
}
)",
          42);
}

TEST_CASE("anonymous members: address constants, typeof, and temporaries") {
  returns(R"(#include <stddef.h>
#include <stdint.h>
struct v {
    uint8_t kind;
    union { uint16_t word; struct { uint8_t lo, hi; }; uint8_t *p; };
    static_assert(1);
};
struct v g = {.kind = 1, .word = 0x1234};
uint8_t *hi = &g.hi;
struct v *gp = &g;
uint8_t arr[sizeof g.word + offsetof(struct v, hi)];
typedef struct { struct { struct v m[2]; }; int z; } T;
T t = {.m[1].lo = 7, .m[1].hi = 8, .z = 3};
constexpr union { uint16_t w; struct { uint8_t a, b; }; } u = {.b = 5, .a = 6};
static int f(const struct v x, int n[sizeof(struct { union { int q; long r; }; })]) {
    return x.hi + (n == 0);
}
static uint8_t swap(volatile struct v *p) {
    uint8_t t = p->lo;
    p->lo = p->hi;
    p->hi = t;
    return p->lo;
}
int main(void) {
    typeof(gp->lo) k = u.b;
    static_assert(sizeof(typeof(g.lo)) == 1 && sizeof arr == 4 && u.a == 6);
    auto w = gp->word;
    for (struct v *q = t.m; q < t.m + 2; ++q) k += q->hi, q->lo ^= 1;
    if (k != 13 || t.m[1].lo != 6 || w != 0x1234 || *hi != 0x12) return 1;
    if (f(g, 0) != 0x13 || swap(&g) != 0x12 || g.word != 0x3412) return 2;
    (g.kind ? &g : gp)->lo = 9;
    return (k ? g : t.m[0]).lo + (&(struct v){.hi = 30})->hi + ((struct v){.word = 0x0300}).hi;
}
)",
          42);
}

TEST_CASE("anonymous members: a constexpr object's members") {
  returns(R"(struct s { int kind; union { int i; char c[2]; }; struct { int x, y; }; };
constexpr struct s k = {1, {2}, {.y = 4, .x = 3}};
int main(void) {
    constexpr int sum = k.i * 100 + k.x * 10 + k.y;
    switch (k.y) { case k.x + 1: return sum; }
    return 0;
}
)",
          234);
}

TEST_CASE("anonymous members: qualifiers and hidden tags") {
  compiles(R"(struct s { const struct { int a; }; volatile union { int b; }; int c; };
void f(struct s *s) { s->b = s->a; s->c = s->a; }
)");
  for (const std::string source :
       {"struct s { const struct { int a; }; };\nvoid f(struct s *s) { s->a = 1; }\n",
        "struct s { struct { int a; }; };\nvoid f(const struct s *s) { s->a = 1; }\n"}) {
    CHECK(message(source).find("cannot assign to const-qualified lvalue") == 0);
  }
  // The inner `struct s` hides the outer one, which has other members.
  returns(R"(struct s { char c; struct { char a, b; }; };
int main(void) {
    struct s outer = {1, {2, 3}};
    {
        struct s { struct { int c; union { struct s *next; int a; }; }; } inner = {{4, {}}};
        inner.next = &inner;
        return inner.next->c * 100 + outer.a * 10 + outer.b;
    }
}
)",
          423);
}

TEST_CASE("anonymous members: the errors") {
  struct Row {
    std::string source;
    std::string text;
  };
  const std::vector<Row> rows = {
      {"struct s { int x; struct { int x; }; };",
       "duplicate member 'x' in struct/union 's'"},
      {"struct s { union { int x; }; struct { char c; union { int x; }; }; };",
       "duplicate member 'x' in struct/union 's'"},
      {"struct s { struct t { int x; }; int y; };",
       "`struct t` has no member name after it, and only a struct or union without a tag, as in "
       "`struct {int x;};`, is an anonymous member. Name the member or remove the tag (C23 "
       "§6.7.3.2p2)"},
      {"union t { int x; }; struct s { const union t; int y; };",
       "`union t` has no member name after it, and only a struct or union without a tag, as in "
       "`union {int x;};`, is an anonymous member. Name the member or remove the tag (C23 "
       "§6.7.3.2p2)"},
      {"struct s { struct { int x; }; } v; int f(void) { return v.y; }",
       "member access '.y': 'struct s' has no member named 'y'"},
      {"struct s { struct { int x; }; }; int f(struct s *p) { return p->y; }",
       "member access '->y': 'struct s' has no member named 'y'"},
      {"struct s { struct { int x; }; } v = {.y = 1};",
       "the designator `.y` names no member of `v`, which has type `struct s` (C23 §6.7.11p7)"},
      {"struct s { struct { int x, y; }; } v = {.x = 1, 2};",
       "in the initializer of `v`, the item after `.x = ...` has no designator, and c6502 needs "
       "one there, since `.x` is in an anonymous struct or union. Name the member it "
       "initializes, as in `.x = ...`"},
      {"struct s { struct { int x, y; }; } v = {1, 2};",
       "too many initializers for struct 'v': 2 given, struct has 1 member"},
  };
  for (const Row& row : rows) {
    CHECK(message(row.source + "\n") == row.text);
  }
  const std::string unnamed =
      "a declaration in a struct or union has no member name. Only an anonymous struct or union, "
      "as in `union {int x; char c[2];};`, goes without one (C23 §6.7.3.2p2)";
  for (const std::string member :
       {"int;", "const unsigned int;", "enum {A, B};", "T;", "typeof(struct {int x;});"}) {
    CHECK(message("typedef struct { int x; } T; struct s { int y; " + member + " };\n") == unnamed);
  }
  CHECK(message("struct s { struct { int x, y; }; int z; } v = {1, 2};\n")
            .find("expected nested initializer (`{...}`) for member '<anonymous>' of 'v'") == 0);
}

}  // namespace c6502::suite
