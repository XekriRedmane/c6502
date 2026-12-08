struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
_BitInt(49) g0 = 147;
signed char g1 = 52;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
struct s1 f2(void) {
    long l0 = ((g1) == (g0));
    unsigned _BitInt(53) l1 = g0;
    unsigned int l2 = ((((l1) < (g0))) - ((-l1)));
    signed char l3 = ((((2) % ((l0) | 1))) == (g0));
    register unsigned char ry = (unsigned char)(l0);
    struct s1 r;
    r.a = (unsigned char)(((((l0) & (l2))) & (((l3) & (ry)))));
    return r;
}
bool f1(const char *ps [[c6502::inline_arg(text, self_contained)]], int * pp) {
    unsigned long l0 = ((((unsigned char)(3))) <= (g0));
    _BitInt(49) l1 = ((((l0) != (g0))) != (((l0) <= (l0))));
    int l2 = ((unsigned char)(((1000) > (g0))));
    int l3 = l1;
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((100) == (ry)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l2 += ssum("HELLO", (unsigned char)(((l3) > (l0)))) ^ sfwd((unsigned char)(((l3) && (l2))), "HELLO");
    struct s1 t0 = f2();
    l3 ^= ((long)t0.a);
    return ((((signed char)((*pp)))) || (((l1) - (g1))));
}
static union u2 f0(const char *ps [[c6502::inline_arg(text)]], signed char p0) {
    long l0 = g0;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l0 ^= (f2()).a;
    g0 += l0;
    int box1 = (int)(l0);
    for (int it = 0; it < 3; it++) l0 += (f1("HELLO", &box1)) + it;
    l0 += box1;
    g1 += l0;
    union u2 r;
    r.a = (int)(((((l0) << ((g0) & 7))) >= ((-p0))));
    return r;
}
int main(void) {
    union u2 m = f0("ab cd ef gh", 209);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
