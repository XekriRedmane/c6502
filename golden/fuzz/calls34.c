struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
signed char g0 = 58;
signed char g1 = 99;
unsigned long g2 = 16;
int tbox = 9;
unsigned char tcount;
int (*gp)(_BitInt(12), _BitInt(12), unsigned int, unsigned int);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
[[c6502::preserves_y]] int f4(_BitInt(12) p0, _BitInt(12) p1, unsigned int p2, unsigned int p3) {
    unsigned _BitInt(18) l0 = ((int)(((p3) << ((p3) & 7))));
    unsigned int l1 = g0;
    unsigned char l2 = ((((32767) == (100))) >= (g1));
    return ((((g0) << ((l2) & 7))) == (((p1) || (p1))));
}
int tail_g(void) { return gp((_BitInt(12))29, (_BitInt(12))34, (unsigned int)198, (unsigned int)67); }
int tail_p(int (*f)(_BitInt(12), _BitInt(12), unsigned int, unsigned int)) { return f((_BitInt(12))29, (_BitInt(12))34, (unsigned int)198, (unsigned int)67); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
struct s4 f3(unsigned _BitInt(18) p0) {
    long l0 = ((((g1) % ((g2) | 1))) % ((g0) | 1));
    long l1 = ((((32767) >= (0))) && (((g0) <= (g2))));
    struct s4 r;
    r.a = (unsigned char)(((((7) || (g1))) >> (((!l1)) & 7)));
    r.b = (int)(((p0) ^ ((-g2))));
    return r;
}
[[c6502::preserves_y]] struct s3 f2(int p0, long p1, long p2) {
    signed char l0 = ((((g1) / ((100) | 1))) < (((p2) - (p2))));
    long l1 = ((((_BitInt(12))(g1))) == (((l0) & (0))));
    _BitInt(12) l2 = g1;
    struct s3 r;
    r.a = (int)(32767);
    return r;
}
int f1(const char *ps [[c6502::inline_arg(text)]], unsigned char p0, signed char p1, unsigned long p2, long p3, unsigned char py) {
    unsigned int l0 = (-((p1) ^ (g0)));
    signed char l1 = g1;
    long l2 = (((~1000)) - (((g1) * (p3))));
    l0 += py + (g0);
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    l0 += ssum("\x7F\x05x", (unsigned char)(((l2) ^ (3)))) ^ sfwd((unsigned char)(((long)(p3))), "\xC1\xFF");
    return l0;
}
struct s4 f0(int p0, register unsigned char p1, bool pc [[c6502::in_carry]], long p2, unsigned long p3, unsigned char py, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    unsigned _BitInt(18) l0 = 2;
    unsigned char l1 = (~((p2) / ((255) | 1)));
    l0 += py + (((1) <= (p2)));
    l0 += pc ? (p1) : 3;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    for (int it = 0; it < 3; it++) { struct s3 t0 = f2(((p1) / ((p3) | 1)), ((1) + (g0)), p0); l1 += ((long)t0.a) + it; }
    return (struct s4){(unsigned char)(p2), (int)(((((p1) || (p3))) & (((l1) / ((g1) | 1)))))};
}
int main(void) {
    gp = f4;
    gv = bump_v;
    tail_v();
    tail_v();
    struct s4 m = f0(273, 104, true, 74, 264, 223, "\x7F\x05x");
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    r ^= (long)tail_g() ^ (long)tail_p(f4) ^ tcount;
    return (int)(r ^ (r >> 16));
}
