// Tests of two structs or unions from different scopes that have the same
// tag and members, which are compatible types (C23 §6.2.7p1).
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

void rejects(const std::string& source) {
  const Compiled c = compile(Stage::kCodegen, source);
  CHECK_MESSAGE(c.error.has_value(), source);
}

// Returns a program that defines `outer` at file scope and `inner` in the
// body of `f`, and whose `f` assigns a pointer to each of the two types
// to a pointer to the other.
std::string assigns(const std::string& outer, const std::string& inner) {
  return outer + "; struct s *g; void f(struct s *a) { " + inner + " *b = a; g = b; }\n";
}

}  // namespace

TEST_CASE("compatible structs: a prototype and a definition that each define the struct") {
  CHECK(both_paths(R"(
int sum(struct s {int a; long b;} *p, struct s v);
struct s make(int a);
struct s {int a; long b;};
int sum(struct s {int a; long b;} *p, struct s v) { return p->a + (int)p->b + v.a; }
struct s make(int a) { struct s r = {a, 7}; return r; }
int main(void) {
    struct s x = make(5);
    return sum(&x, x) * 10 + (int)make(3).b + make(4).a;
}
)") == PipelineReturns{181, 181});
}

TEST_CASE("compatible structs: assignment, initialization, `?:`, comparison, and return") {
  CHECK(both_paths(R"(
struct s {char c[3]; struct {int x; union {int y; char z;};}; struct s *next;} g = {"ab", 1, 2, &g};
typedef struct s T;
T swap(T *p, int k) {
    struct s {char c[3]; struct {int x; union {int y; char z;};}; struct s *next;} v = *p, w = {"xy", 5, 6, p};
    struct {struct s in[2];} box = {v, w};
    T out = k ? v : w;
    T *q = k ? &v : p;
    if (q != &v && p == q) out.x += 100;
    v = g;
    *p = w;
    out.y += box.in[1].x + (p->next == &g) + (int)(&w + 1 - &w);
    return k == 2 ? v : out;
}
int main(void) {
    T r = swap(&g, 1), t = swap(&g, 0);
    return r.x * 1000 + r.y * 100 + t.x + t.y + g.c[1] - 'y';
}
)") == PipelineReturns{2018, 2018});
}

TEST_CASE("compatible structs: a declaration in a block of a function or object") {
  CHECK(both_paths(R"(
void set(void) {
    struct s {int a; char b;};
    extern struct s *find(int);
    extern struct s table[];
    find(1)->a = 40;
    table[0].b = 2;
}
struct s {int a; char b;};
extern struct s table[2];
struct s *find(int);
int main(void) { set(); return find(1)->a + table[0].b; }
struct s table[2];
struct s *find(int i) { return &table[i]; }
)") == PipelineReturns{42, 42});
}

TEST_CASE("compatible structs: an expression initializes a whole member or element") {
  CHECK(both_paths(R"(
struct s {char m[2]; int k;} g = {"a", 3};
int sum(struct s *p) {
    struct s {char m[2]; int k;} x = {"b", 4};
    struct s all[] = {*p, x, 'c', 0, 5, g};
    static_assert(sizeof all == 4 * sizeof(struct s));
    struct {char c; struct s in;} y = {1, *p};
    return all[0].k * 1000 + all[1].k * 100 + all[2].k * 10 + all[3].k + y.in.k + y.c;
}
int main(void) { return sum(&g); }
)") == PipelineReturns{3457, 3457});
}

TEST_CASE("compatible structs: a constant expression and a `typeof`") {
  compiles("int f(struct s {int a;} *p); struct s {int a;} v;\n"
           "typeof(f(&v)) x; static_assert(sizeof(f(&v)) == 2);\n"
           "constexpr struct s k = {3};\n"
           "int g(void) { struct s {int a;}; constexpr struct s m = k; auto z = f(&m == &k ? &v : 0);\n"
           "  static const struct s n = k; static_assert(m.a == 3); return n.a + z; }\n");
}

TEST_CASE("compatible structs: types that point to each other") {
  const std::string pair = "struct t {struct s *back; int k;}; struct s {struct t *to; int (*f)(struct t);};";
  compiles(pair + " struct s *g; void f(struct s *a) { struct t; " + pair + " struct s *b = a; g = b; }\n");
  rejects(pair + " struct s *g; void f(struct s *a) { struct t; struct t {struct s *back; long k;}; "
          "struct s {struct t *to; int (*f)(struct t);}; struct s *b = a; g = b; }\n");
}

TEST_CASE("compatible structs: a type is compatible once both are complete") {
  const std::string start = "struct s {int a;} v; void f(void) { struct s; struct s *p; ";
  compiles(start + "struct s {int a;}; p = &v; }\n");
  rejects(start + "p = &v; struct s {int a;}; }\n");
  rejects(start + "p = &v; }\n");
  // The structs that the members point to have to be complete too.
  const std::string member = "struct t {int a;}; struct s {struct t *m;} v; "
                             "void f(void) { struct t; struct s {struct t *m;} *p; ";
  compiles(member + "struct t {int a;}; p = &v; }\n");
  rejects(member + "p = &v; struct t {int a;}; }\n");
}

TEST_CASE("compatible structs: the tags and the members have to be the same") {
  compiles(assigns("struct s {int a, b;}", "struct s {int a; int b;}"));
  compiles(assigns("struct s {alignas(4) int a;}", "struct s {alignas(long) alignas(4) int a;}"));
  compiles(assigns("struct s {const struct {int a;}; int b[2];}",
                   "struct s {const struct {int a;}; int b[2];}"));
  rejects(assigns("struct s {int a;}", "struct t {int a;}"));
  rejects(assigns("struct s {int a;}", "struct {int a;}"));
  rejects(assigns("struct s {int a;}", "union s {int a;}"));
  rejects(assigns("struct s {int a;}", "struct s {unsigned a;}"));
  rejects(assigns("struct s {int a;}", "struct s {const int a;}"));
  rejects(assigns("struct s {int a;}", "struct s {int b;}"));
  rejects(assigns("struct s {int a;}", "struct s {int a, b;}"));
  rejects(assigns("struct s {int a, b;}", "struct s {int b, a;}"));
  rejects(assigns("struct s {int a[2];}", "struct s {int a[3];}"));
  rejects(assigns("struct s {alignas(4) int a;}", "struct s {int a;}"));
  rejects(assigns("struct s {alignas(1) int a;}", "struct s {int a;}"));
  rejects(assigns("struct s {struct {int a;};}", "struct s {const struct {int a;};}"));
  rejects(assigns("struct s {struct {int a;};}", "struct s {struct {long a;};}"));
  rejects(assigns("struct s {struct {int a;};}", "struct s {int a;}"));
  rejects(assigns("struct s {int (*f)(int);}", "struct s {int (*f)(int, int);}"));
  // Each untagged definition makes a type of its own.
  rejects(assigns("struct s {struct {int a;} m;}", "struct s {struct {int a;} m;}"));
}

TEST_CASE("compatible structs: a struct without a definition in one scope") {
  rejects("struct s {int a;} v; int f(struct s *p); int g(void) { struct s; int f(struct s *); "
          "return 0; }\n");
}

}  // namespace c6502::suite
