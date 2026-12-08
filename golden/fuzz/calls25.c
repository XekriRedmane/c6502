struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned char g0 = 78;
int tbox = 9;
unsigned char tcount;
int (*gp)(int, unsigned char, unsigned long, int *, unsigned char);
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
static int f5(int p0, unsigned char p1, unsigned long p2, int * pp, unsigned char py) {
    unsigned int l0 = ((((p1) <= (g0))) % ((((p1) * (p2))) | 1));
    signed char l1 = p1;
    unsigned char l2 = ((((l0) == (l0))) > (((g0) <= (g0))));
    long l3 = (!((3) << ((p1) & 7)));
    *pp += (int)(0);
    l0 += py + (((p0) >= (3)));
    return 0;
}
int tail_g(void) { return gp((int)147, (unsigned char)296, (unsigned long)222, &tbox, (unsigned char)31); }
int tail_p(int (*f)(int, unsigned char, unsigned long, int *, unsigned char)) { return f((int)147, (unsigned char)296, (unsigned long)222, &tbox, (unsigned char)31); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
struct s3 f4(signed char p0, unsigned long p1, unsigned long p2, signed char p3) {
    unsigned char l0 = ((signed char)(((p1) << ((p1) & 7))));
    long l1 = g0;
    unsigned long l2 = ((p0) * ((-p2)));
    l1 += ssum("", (unsigned char)(((7) >> ((3) & 7)))) ^ sfwd((unsigned char)(((p0) <= (p3))), "\xC1\xFF");
    int box5 = (int)(l0);
    int (*fp)(int, unsigned char, unsigned long, int *, unsigned char) = f5;
    l0 ^= fp(((g0) >> ((l0) & 7)), p2, g0, &box5, ((p2) & (p1)));
    l0 += box5;
    g0 += l0;
    struct s3 r;
    r.a = (int)(((l0) > (((unsigned char)(g0)))));
    return r;
}
[[c6502::preserves_y]] long f3(unsigned char p0, long p1, unsigned char py) {
    signed char l0 = p0;
    long l1 = ((long)((~g0)));
    signed char l2 = p0;
    signed char l3 = ((l2) & (((1) != (p0))));
    l0 += py + (l3);
    int box5 = (int)(l0);
    int (*fp)(int, unsigned char, unsigned long, int *, unsigned char) = f5;
    l0 ^= fp(((2) || (g0)), 7, ((3) <= (l1)), &box5, ((l2) && (l3)));
    l0 += box5;
    g0 += l0;
    return ((((l0) * (p1))) >= (((g0) & (p1))));
}
signed char f2(unsigned long p0, unsigned long p1, bool pc [[c6502::in_carry]], unsigned char p2, long p3, const char *ps [[c6502::inline_arg(text)]]) {
    unsigned int l0 = ((g0) != (((p0) > (3))));
    unsigned long l1 = p0;
    signed char l2 = (((~p0)) == (((0) != (p3))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (((100) && (l2))) : 5;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return ((((p3) / ((p0) | 1))) / ((p1) | 1));
}
unsigned int f1(void) {
    signed char l0 = (((!g0)) && (((signed char)(g0))));
    int l1 = (((-l0)) || (l0));
    int l2 = ((((32767) & (g0))) < (l1));
    l2 += ssum("HELLO", (unsigned char)(g0)) ^ sfwd((unsigned char)(((unsigned long)(32767))), "\x7F\x05x");
    __c6502_php(); __c6502_sei();
    l2 ^= f3(((l1) << ((l1) & 7)), ((l2) > (l0)), l1);
    __c6502_plp();
    g0 += l2;
    int box5 = (int)(l0);
    int (*fp)(int, unsigned char, unsigned long, int *, unsigned char) = f5;
    for (int it = 0; it < 3; it++) l2 += (fp(((l1) > (l2)), ((g0) - (g0)), ((l0) + (2)), &box5, l1)) + it;
    l2 += box5;
    return ((unsigned char)(((100) - (l1))));
}
static int f0(unsigned char py) {
    unsigned int l0 = ((((g0) == (g0))) << ((((g0) & (g0))) & 7));
    l0 += py + (((g0) < (g0)));
    l0 += ssum("HELLO", (unsigned char)(((unsigned long)(3)))) ^ sfwd((unsigned char)(l0), "");
    l0 ^= f3(l0, ((g0) / ((g0) | 1)), ((g0) * (7)));
    l0 ^= f2(((unsigned int)(g0)), l0, (((g0) != (l0))) > 90, ((3) || (g0)), g0, "\xC1\xFF");
    return ((((l0) + (l0))) / ((((g0) + (3))) | 1));
}
int main(void) {
    gp = f5;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0(233);
    r ^= (long)g0;
    r ^= (long)tail_g() ^ (long)tail_p(f5) ^ tcount;
    return (int)(r ^ (r >> 16));
}
