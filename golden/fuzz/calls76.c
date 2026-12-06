struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
_BitInt(49) g0 = 51;
long g1 = 13;
struct s4 f4(void) {
    signed char l0 = 1000;
    return (struct s4){(unsigned char)(((((g1) != (g0))) & (((l0) || (g0))))), (int)(((unsigned long)(((1) * (g1)))))};
}
static _BitInt(49) f3(unsigned long p0, unsigned char py) {
    int l0 = ((g1) != (((g1) - (g1))));
    l0 += py + (g0);
    struct s4 (*fp)() = f4;
    struct s4 t0 = fp();
    l0 ^= ((long)t0.a + (long)t0.b);
    g1 += l0;
    return ((((100) / ((100) | 1))) * (p0));
}
bool f2(void) {
    _BitInt(49) l0 = ((((g0) ^ (g0))) && (((g1) & (g1))));
    long l1 = ((((unsigned _BitInt(18))(l0))) != (((g0) == (g1))));
    unsigned char l2 = 7;
    l2 ^= f3(32767, (!g1));
    g1 += l2;
    struct s4 (*fp)() = f4;
    l2 ^= (fp()).a;
    return (((!100)) / ((0) | 1));
}
long f1(unsigned long p0, unsigned char py) {
    unsigned char l0 = ((((unsigned int)(g0))) % ((((p0) > (p0))) | 1));
    unsigned _BitInt(18) l1 = ((((l0) || (g0))) && (((g1) == (p0))));
    int l2 = ((((int)(g0))) == (((g0) >> ((g1) & 7))));
    _BitInt(49) l3 = ((((7) * (l2))) * (((g1) - (p0))));
    l0 += py + (((l2) - (7)));
    l0 ^= f3(1, g0);
    g0 += l0;
    if (f2()) l3 += 3; else l3 ^= 5;
    g0 += l3;
    return (((!1000)) || (((l1) > (l3))));
}
struct s3 f0(unsigned _BitInt(18) p0, unsigned int p1, register unsigned char p2, const char *ps [[c6502::inline_string]]) {
    unsigned long l0 = ((((2) % ((g1) | 1))) < (((p1) & (p1))));
    unsigned char l1 = ((g0) ^ (((unsigned long)(l0))));
    unsigned char l2 = ((((p2) == (l1))) || ((~255)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    struct s3 r;
    r.a = (int)(p0);
    return r;
}
int main(void) {
    struct s3 m = f0(296, 268, 88, "\xC1\xFF");
    long r = ((long)m.a);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
