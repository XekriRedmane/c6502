struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 182;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
signed char f4(register unsigned int p0, unsigned char py) {
    unsigned long l0 = p0;
    unsigned char l1 = ((((g0) != (l0))) >= (((g0) < (l0))));
    signed char l2 = ((((l1) % ((l0) | 1))) % ((((g0) ^ (2))) | 1));
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (g0);
    return ((((l2) >= (255))) + (((l1) / ((p0) | 1))));
}
struct s1 f3(register unsigned char p0, unsigned int p1, register unsigned char p2, signed char p3, int * pp, unsigned char py, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    int l0 = ((((1000) * (p3))) - (((g0) > (p1))));
    unsigned int l1 = ((p2) / ((((l0) < (p3))) | 1));
    unsigned long l2 = p1;
    *pp += (int)((-l0));
    l0 += py + (l2);
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    for (int it = 0; it < 3; it++) l2 += (f4(((0) <= (p1)), ((100) >= (7)))) + it;
    g0 += l2;
    struct s1 r;
    r.a = (unsigned char)((!((unsigned int)((*pp)))));
    return r;
}
unsigned long f2(unsigned char p0, unsigned char py) {
    unsigned int l0 = ((((g0) / ((g0) | 1))) < (p0));
    unsigned int l1 = l0;
    unsigned char l2 = g0;
    long l3 = ((((long)(g0))) <= (((p0) ^ (g0))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (((l2) / ((ry) | 1)));
    l1 += ssum("\x7F\x05x", (unsigned char)(((l3) & (0)))) ^ sfwd((unsigned char)(l2), "A");
    l0 ^= f4(((ry) >> ((p0) & 7)), ((3) << ((l2) & 7)));
    return l0;
}
union u2 f1(bool pc [[c6502::in_carry]], unsigned long p0, int * pp, unsigned char py) {
    long l0 = ((((g0) | (g0))) & ((-p0)));
    *pp += (int)(((p0) != (g0)));
    l0 += py + (g0);
    l0 += pc ? (((l0) >> ((g0) & 7))) : 3;
    l0 += ssum("", (unsigned char)((*pp))) ^ sfwd((unsigned char)((-l0)), "");
    union u2 r;
    r.a = (int)(((((p0) >> ((1) & 7))) < (((l0) << ((2) & 7)))));
    return r;
}
static union u2 f0(bool pc [[c6502::in_carry]], unsigned long p0, unsigned char py) {
    long l0 = ((p0) >= (100));
    long l1 = 7;
    l0 += py + (((0) | (p0)));
    l0 += pc ? (1) : 3;
    l0 += ssum("A", (unsigned char)(1000)) ^ sfwd((unsigned char)(l1), "A");
    int box3 = (int)(l0);
    l0 ^= (f3(l0, ((long)(g0)), ((l0) > (l0)), l1, &box3, (~g0), "A")).a;
    l0 += box3;
    g0 += l0;
    union u2 r;
    r.a = (int)(((l1) + (l1)));
    return r;
}
int main(void) {
    union u2 m = f0(true, 189, 71);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
