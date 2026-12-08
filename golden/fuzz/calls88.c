struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned long g0 = 47;
[[c6502::return_bool_in_carry]] static bool f5(_BitInt(45) p0, register signed char p1, _BitInt(45) p2, _BitInt(46) p3, const char *ps [[c6502::inline_arg(text)]]) {
    unsigned int l0 = ((p2) < (((p1) && (p3))));
    _BitInt(46) l1 = ((((100) ^ (p2))) % ((((p2) >> ((p0) & 7))) | 1));
    signed char l2 = ((((p0) % ((p3) | 1))) != (((int)(32767))));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return ((((1000) - (p0))) && ((~p2)));
}
[[c6502::preserves_y]] unsigned int f4(unsigned int p0, unsigned int p1, int p2, unsigned char py, bool pc [[c6502::in_carry]]) {
    unsigned int l0 = ((((255) <= (g0))) | (((100) >> ((p1) & 7))));
    unsigned long l1 = ((((l0) + (3))) == ((!p0)));
    _BitInt(46) l2 = ((((l1) >> ((p1) & 7))) && (l1));
    signed char l3 = p1;
    l0 += py + (l2);
    l0 += pc ? (((l2) == (l1))) : 7;
    for (int it = 0; it < 3; it++) l0 += (f5(((l0) <= (3)), ((g0) <= (p1)), p2, ((l2) >= (l3)), "\x7F\x05x")) + it;
    g0 += l0;
    return ((((1) | (l3))) + (((g0) <= (p2))));
}
unsigned long f3(int * pp, unsigned char py) {
    unsigned int l0 = (!g0);
    long l1 = ((((l0) >> ((l0) & 7))) > (((l0) == (l0))));
    int l2 = ((l1) & (((g0) > (l0))));
    _BitInt(45) l3 = l1;
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((l2) > (l1)));
    l0 += py + (l3);
    for (int it = 0; it < 3; it++) l3 += (f5(g0, l3, ((l3) ^ (ry)), l2, "A")) + it;
    g0 += l3;
    l1 ^= f4(l2, (!3), (*pp), 7, false);
    g0 += l1;
    return ((((255) < (l3))) >= (((ry) && (g0))));
}
static unsigned long f2(register int p0, long p1, int p2, int * pp, const char *ps [[c6502::inline_arg(text)]]) {
    unsigned long l0 = p2;
    _BitInt(46) l1 = ((p2) & (((l0) << ((g0) & 7))));
    long l2 = ((((g0) ^ (p1))) == (((100) ^ (p0))));
    signed char l3 = ((((p1) / ((p0) | 1))) % ((p2) | 1));
    *pp += (int)(p0);
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return ((((p0) || (l0))) && ((*pp)));
}
static struct s3 f1(register int p0) {
    long l0 = ((((g0) || (p0))) || (((p0) < (g0))));
    int box3 = (int)(l0);
    l0 ^= f3(&box3, p0);
    l0 += box3;
    g0 += l0;
    return (struct s3){(int)(((g0) << ((((32767) || (g0))) & 7)))};
}
signed char f0(_BitInt(45) p0, int p1, int * pp, const char *ps [[c6502::inline_arg(text)]]) {
    unsigned int l0 = ((g0) && ((-p0)));
    *pp += (int)(p1);
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    int box3 = (int)(l0);
    l0 ^= f3(&box3, g0);
    l0 += box3;
    g0 += l0;
    return ((((1) == ((*pp)))) < (((p1) != (p0))));
}
int main(void) {
    int mbox = 5;
    long r = (long)f0(140, 174, &mbox, "A");
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
