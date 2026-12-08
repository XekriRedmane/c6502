struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
int g0 = 176;
unsigned long g1 = 166;
long g2 = 7;
[[c6502::preserves_y]] static unsigned int f4(register unsigned char p0, int * pp, unsigned char py) {
    unsigned int l0 = g0;
    unsigned char l1 = l0;
    *pp += (int)(((g1) < (1000)));
    l0 += py + ((((*pp)) || (100)));
    return g0;
}
static struct s1 f3(register unsigned char p0, signed char p1 [[c6502::inline_arg]], register unsigned char p2) {
    unsigned int l0 = p2;
    unsigned int l1 = ((signed char)(p1));
    unsigned char l2 = ((((l1) >> ((g2) & 7))) | (1));
    int box4 = (int)(l0);
    l0 ^= f4(((l2) >> ((g2) & 7)), &box4, ((p2) >> ((0) & 7)));
    l0 += box4;
    return (struct s1){(unsigned char)(((((l2) ^ (0))) < (((l0) != (p0)))))};
}
signed char f2(unsigned char p0, register signed char p1, unsigned long p2 [[c6502::inline_arg]], unsigned char p3) {
    unsigned long l0 = ((p0) != (((g0) == (32767))));
    unsigned long l1 = ((p2) & (32767));
    int box4 = (int)(l0);
    for (int it = 0; it < 3; it++) l1 += (f4(((g0) && (l1)), &box4, 0)) + it;
    l1 += box4;
    struct s1 t0 = f3(((g0) != (g0)), 7, ((p0) < (g0)));
    l1 ^= ((long)t0.a);
    return ((((g2) == (p2))) != (((l1) > (3))));
}
static struct s3 f1(register unsigned int p0, bool pc [[c6502::in_carry]], unsigned char p1) {
    unsigned long l0 = ((((g1) << ((g2) & 7))) & (((long)(g1))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? ((~0)) : 7;
    int box4 = (int)(l0);
    __c6502_php(); __c6502_sei();
    for (int it = 0; it < 3; it++) l0 += (f4(((g1) - (2)), &box4, ((100) * (1)))) + it;
    l0 += box4;
    __c6502_plp();
    struct s3 r;
    r.a = (int)(((((p0) > (p1))) >= (g0)));
    return r;
}
struct s3 f0(unsigned char py, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    unsigned long l0 = ((g0) >> ((g2) & 7));
    l0 += py + (((l0) < (g0)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    struct s3 r;
    r.a = (int)(((((g1) != (l0))) / ((((g2) <= (0))) | 1)));
    return r;
}
int main(void) {
    struct s3 m = f0(72, "HELLO");
    long r = ((long)m.a);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
