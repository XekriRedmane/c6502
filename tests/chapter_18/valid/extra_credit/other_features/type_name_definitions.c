/* Every place a type name can appear, with a struct or union defined in
 * it. The members are chars, so the sizes are the same on any target. */
typedef struct outer { char a[2]; } outer_t;
struct s { char a[4]; };

/* At file scope. */
int file_size = sizeof(struct f1 { char c[3]; });
struct f1 file_obj = {{1, 2, 3}};
static_assert(sizeof(struct f2 { char c[5]; }) == 5);
struct f2 file_two;
char file_array[sizeof(struct f3 { char c[6]; }) + sizeof(struct f3)];
typeof(struct f4 { char c[7]; }) file_typeof, *file_ptr = &file_typeof;
struct f4 file_four;
enum { FILE_E = sizeof(union f5 { char c; char d[8]; }) };
union f5 file_five;
constexpr int file_k = sizeof(struct f6 { char c[9]; });
struct f6 file_six;
int *file_lit = (int[sizeof(struct f7 { char c[2]; })]){5, 6};
struct f7 file_seven;
struct f8 { char c[2]; } *file_eight = &(struct f8){{7, 8}};
struct f9 *file_nine = (struct f9 { char c[3]; } *)0;
char file_nine_size[sizeof *file_nine];
int file_list[] = {sizeof(struct f10 { char c[4]; }), sizeof(struct f10)};
struct f10 file_ten;
alignas(struct f11 { char c; }) char file_aligned = 3;
struct f11 file_eleven;

int places_file(void) {
    if (file_size != 3 || file_obj.c[2] != 3 || sizeof file_two != 5) return 1;
    if (sizeof file_array != 12 || sizeof file_four != 7) return 2;
    if (file_ptr != &file_typeof || sizeof *file_ptr != 7) return 3;
    if (FILE_E != 8 || sizeof file_five != 8) return 4;
    if (file_k != 9 || sizeof file_six != 9) return 5;
    if (file_lit[1] != 6 || sizeof file_seven != 2) return 6;
    if (sizeof file_nine_size != 3) return 7;
    if (file_list[0] != 4 || file_list[1] != 4 || sizeof file_ten != 4) return 8;
    if (file_aligned != 3 || sizeof file_eleven != 1) return 9;
    return 0;
}

/* The tag takes effect at its place in the expression. */
int order(void) {
    int n = sizeof(struct s) + 10 * sizeof(struct s { char c; }) + 100 * sizeof(struct s);
    struct s x;
    if (n != 114) return 1;
    if (sizeof x != 1) return 2;
    {
        int m = sizeof(struct s) + 10 * sizeof(struct s { char c[3]; }) + 100 * sizeof(struct s);
        if (m != 331) return 3;
    }
    if (sizeof(struct s) != 1) return 4;
    return 0;
}

int order_in_declaration(void) {
    struct s before, between[sizeof(struct s { char c; })];
    struct s after;
    if (sizeof before != 4 || sizeof between != 4 || sizeof after != 1) return 1;
    return 0;
}

int order_with_typedef(void) {
    outer_t t = {{1, 2}};
    int n = sizeof(struct outer { char c[7]; });
    outer_t u = t;
    struct outer v;
    if (n != 7 || sizeof u != 2 || u.a[1] != 2 || sizeof v != 7) return 1;
    typeof(t) w = u;
    if (sizeof w != 2 || w.a[0] != 1) return 2;
    enum { N = sizeof(outer_t), M = sizeof(struct outer), P = sizeof t };
    if (N != 2 || M != 7 || P != 2) return 3;
    return 0;
}

int casts_and_literals(void) {
    char raw[2] = {5, 6};
    int sum = ((struct q { char a, b; } *)raw)->b;
    struct q *p = (struct q *)raw;
    if (sum != 6 || p->a != 5) return 1;
    struct q r = (struct q){3, 4};
    if (r.a + r.b != 7) return 2;
    int t = (struct pt { char x, y; }){1, 2}.y + (struct pt){3, 4}.x;
    if (t != 5) return 3;
    struct pt *lp = &(struct pt){.y = 9};
    if (lp->x != 0 || lp->y != 9) return 4;
    t = (union w { char lo, hi; }){.hi = 8}.lo;
    union w uw = {4};
    if (t != 8) return 5;
    if (uw.hi != 4) return 6;
    return 0;
}

int inferred(void) {
    auto a = (struct ia { char x, y; }){1, 2};
    struct ia b = a;
    if (b.y != 2) return 1;
    typeof(struct ib { char x[3]; }) c = {{4, 5, 6}};
    struct ib d = c;
    if (d.x[2] != 6) return 2;
    typeof_unqual(const struct ic { char x; }) e = {1};
    e.x = 9;
    if (e.x + (int)sizeof(struct ic) != 10) return 3;
    typeof((struct id { char x; }){1}.x) f = 7;
    struct id g = {f};
    if (g.x != 7) return 4;
    typedef typeof(struct ie { char x[5]; }) ie_t;
    ie_t h;
    struct ie i;
    if (sizeof h != 5 || sizeof i != 5) return 5;
    return 0;
}

int folds(int k) {
    static_assert(sizeof(struct g1 { char c[2]; }) == 2, "g1");
    struct g1 a;
    char arr[sizeof(struct g2 { char c[3]; })];
    struct g2 b;
    enum { X = sizeof(struct g3 { char c[4]; }), Y = sizeof(struct g3) + X };
    struct g3 c;
    static int st = sizeof(struct g4 { char c[5]; });
    struct g4 d;
    constexpr int ck = sizeof(struct g5 { char c[6]; });
    struct g5 e;
    int des[8] = {[sizeof(struct g6 { char c[7]; })] = 1};
    struct g6 f;
    alignas(alignof(struct g7 { char c[8]; })) char al = 0;
    struct g7 g;
    unsigned _BitInt(sizeof(struct g8 { char c[9]; })) bits = 1;
    struct g8 h;
    enum ft : typeof((struct g9 { unsigned char c; }){1}.c) { FT = 1 };
    struct g9 i;
    if (sizeof a != 2 || sizeof arr != 3 || sizeof b != 3) return 1;
    if (X != 4 || Y != 8 || sizeof c != 4) return 2;
    if (st != 5 || sizeof d != 5 || ck != 6 || sizeof e != 6) return 3;
    if (des[7] != 1 || sizeof f != 7) return 4;
    if (al != 0 || sizeof g != 8 || bits != 1 || sizeof h != 9) return 5;
    if (FT != 1 || sizeof i != 1) return 6;
    switch (k) {
        case sizeof(struct g10 { char c[10]; }):
            return sizeof(struct g10) == 10 ? 0 : 7;
        case 11:
            return 8;
    }
    return 9;
}

/* The statements that are blocks have scopes of their own. */
int statements(int k) {
    int n = 0;
    if (sizeof(struct s { char c[1]; }) == 1)
        n = sizeof(struct s);
    else
        n = 100 + sizeof(struct s);
    if (n != 1 || sizeof(struct s) != 4) return 1;
    if (k)
        n = sizeof(struct s { char c[2]; }) + sizeof(struct s);
    else
        n = sizeof(struct s);
    if (n != 4 || sizeof(struct s) != 4) return 2;
    if (!k)
        n = sizeof(struct s { char c[2]; }) + sizeof(struct s);
    else
        n = sizeof(struct s);
    if (n != 4) return 3;
    n = 0;
    while (n < (int)sizeof(struct s { char c[3]; })) n += sizeof(struct s) - 2;
    if (n != 3 || sizeof(struct s) != 4) return 4;
    do
        n += sizeof(struct s { char c[5]; });
    while (n < (int)(sizeof(struct s) + sizeof(struct s { char c[6]; }) + sizeof(struct s)));
    if (n != 18 || sizeof(struct s) != 4) return 5;
    for (int i = sizeof(struct s { char c[2]; }); i < 2 + (int)sizeof(struct s);
         i += sizeof(struct s) - 1) {
        struct s in;
        n = sizeof in;
        struct s { char c[9]; } deeper;
        n += sizeof deeper;
    }
    if (n != 11 || sizeof(struct s) != 4) return 6;
    for (n = 0; n < (int)sizeof(struct s { char c[4]; }) + 1; n += sizeof(struct s))
        k += sizeof(struct s { char c[7]; });
    if (n != 8 || k != 14 || sizeof(struct s) != 4) return 7;
    switch (sizeof(struct s { char c[8]; })) {
        case 8:
            n = sizeof(struct s);
            break;
        default:
            n = 0;
    }
    if (n != 8 || sizeof(struct s) != 4) return 8;
    for (struct late *q = 0; !q && sizeof(struct late { char c[3]; }) == 3;) {
        struct late have = {{1, 2, 3}};
        q = &have;
        n = q->c[2];
        break;
    }
    struct late { char c; };
    if (n != 3 || sizeof(struct late) != 1) return 9;
    return 0;
}

int labels(int k) {
    int n = 0;
again:
    n += sizeof(struct lab { char c[3]; });
    struct lab x;
    if (n < 7) goto again;
    if (n != 9 || sizeof x != 3) return 1;
    if (k) goto out;
    return 2;
out:
    return (int)sizeof(struct lab2 { char c[2]; }) - 2;
}

/* A parameter list has a scope, which goes on in the body. */
int param_size(char a[sizeof(struct pa { char c[3]; })], char (*b)[sizeof(struct pa)]) {
    struct pa x = {{a[0], a[1], a[2]}};
    typeof(*b) y = {4, 5, 6};
    return sizeof *b * 10 + sizeof x + sizeof y + x.c[2];
}
int param_typeof(typeof(struct pb { char x, y; }) *p) {
    struct pb *q = p;
    typeof(p) r = q;
    return r->x + q->y;
}
int proto(char a[sizeof(struct s { char c; })], char (*b)[sizeof(struct s)]);
struct pa { char other[5]; };
int params(void) {
    char a[3] = {1, 2, 3};
    int n = param_size(a, &a);
    if (n != 39) return n;
    if (param_typeof((void *)a) != 3) return 2;
    if (sizeof(struct pa) != 5 || sizeof(struct s) != 4) return 3;
    return 0;
}

/* Definitions in type names in the members of another definition. */
struct nest {
    char a[sizeof(struct na { char c[3]; })];
    struct na b;
    static_assert(sizeof(struct nb { struct na x; char d; }) == 4);
    struct nb c;
};
int nested(void) {
    struct na x = {{1, 2, 3}};
    struct nest y;
    y.b = x;
    if (sizeof y != 10 || y.b.c[2] != 3) return 1;
    int n = sizeof(struct nc { char a[sizeof(struct nd { char c[2]; })]; struct nd e; });
    struct nc z;
    struct nd w;
    if (n != 4 || sizeof z != 4 || sizeof w != 2) return 2;
    n = sizeof(struct s { char a[sizeof(struct s *) ? 5 : 1]; struct s *p; } *) == sizeof(char *);
    if (!n || sizeof(((struct s *)0)->a) != 5 || sizeof *((struct s *)0)->p != sizeof(struct s))
        return 3;
    struct ne { char c[2]; } v[sizeof(struct nf { struct ne x; char d; })];
    struct nf u;
    if (sizeof v != 6 || sizeof u != 3) return 4;
    return 0;
}

int enumerators(void) {
    int n = sizeof(struct en { enum col : char { RED = 3, BLUE } c; char d; });
    struct en x = {BLUE, 1};
    enum col y = RED;
    if (n != 2 || x.c != 4 || y != 3) return 1;
    int l[2] = {sizeof(enum : char { LA = 7 }), LA};
    if (l[0] != 1 || l[1] != 7 || LA != 7) return 2;
    return 0;
}

int completes(void) {
    struct inc;
    struct inc *p = 0;
    int n = sizeof(struct inc { char c[6]; });
    if (n != 6 || sizeof *p != 6) return 1;
    struct inc2 *q = (struct inc2 { char c[4]; } *)0;
    if (sizeof *q != 4) return 2;
    return 0;
}

static inline int inlined(char k) {
    return (struct il { char a, b; }){k, 2}.a + sizeof(struct il);
}

int untagged(void) {
    int n = sizeof(struct { char c[2]; }) + sizeof(union { char c; char d[3]; });
    char *p = (char *)&(struct { char a, b; }){4, 5};
    if (n != 5 || p[1] != 5) return 1;
    return 0;
}

int evaluated;
int bump(void) { return ++evaluated; }
int unevaluated(void) {
    int n = sizeof((struct ue { char a, b; }){bump(), 2});
    struct ue x;
    if (n != 2 || evaluated || sizeof x != 2) return 1;
    n = 1 ? 2 : sizeof(struct uf { char c[4]; });
    struct uf y;
    return sizeof y - 2 * n;
}

int main(void) {
    int r;
    if ((r = places_file())) return 10 + r;
    if ((r = order())) return 20 + r;
    if ((r = order_in_declaration())) return 30 + r;
    if ((r = order_with_typedef())) return 40 + r;
    if ((r = casts_and_literals())) return 50 + r;
    if ((r = inferred())) return 60 + r;
    if ((r = folds(10))) return 70 + r;
    if ((r = statements(0))) return 80 + r;
    if ((r = labels(1))) return 90 + r;
    if ((r = params())) return 100 + r;
    if ((r = nested())) return 110 + r;
    if ((r = enumerators())) return 120 + r;
    if ((r = completes())) return 130 + r;
    if (inlined(5) != 7) return 140;
    if ((r = untagged())) return 150 + r;
    if ((r = unevaluated())) return 160 + r;
    return 0;
}
