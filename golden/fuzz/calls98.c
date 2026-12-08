struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
signed char g0 = 90;
_BitInt(44) g1 = 15;
unsigned _BitInt(56) g2 = 72;
[[c6502::return_bool_in_carry]] bool f4(register int p0, unsigned int p1, const char *ps [[c6502::inline_arg(text)]]) {
    int l0 = ((((g2) || (p0))) << ((p1) & 7));
    register unsigned char ry = (unsigned char)(l0);
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return ((unsigned long)(((g0) << ((g1) & 7))));
}
[[c6502::preserves_x, c6502::preserves_y]] static unsigned _BitInt(56) f3(int p0 [[c6502::inline_arg]]) {
    unsigned long l0 = ((unsigned char)(((255) >= (3))));
    return ((((g0) == (1000))) >= (g2));
}
[[c6502::return_bool_in_carry]] bool f2(const char *ps [[c6502::inline_arg(text)]], long p0, unsigned long p1, signed char p2, unsigned char py) {
    _BitInt(44) l0 = 0;
    int l1 = ((g0) && (((g1) != (p2))));
    unsigned long l2 = ((((g0) < (p0))) & (((signed char)(p1))));
    unsigned long l3 = ((p0) == (g0));
    l0 += py + (((p0) << ((7) & 7)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l3 ^= f3(((p0) % ((p2) | 1)));
    return ((l0) < (((l1) % ((p0) | 1))));
}
[[c6502::preserves_x]] unsigned long f1(void) {
    unsigned long l0 = 0;
    _BitInt(44) l1 = ((((l0) / ((g2) | 1))) % (((!g0)) | 1));
    unsigned long l2 = l1;
    unsigned int l3 = ((l0) >= (l1));
    return ((g0) >= (g0));
}
[[c6502::preserves_y]] struct s3 f0(register unsigned int p0, bool pc [[c6502::in_carry]], _BitInt(44) p1, signed char p2, unsigned char py) {
    long l0 = g0;
    unsigned int l1 = g1;
    unsigned long l2 = ((((p0) - (g2))) * (l1));
    int l3 = ((((l2) < (g0))) <= (((unsigned long)(l0))));
    l0 += py + ((-l3));
    l0 += pc ? (l2) : 7;
    l3 ^= f2("\xC1\xFF", ((3) - (l1)), ((g0) % ((p0) | 1)), ((3) | (l3)), ((g2) >> ((l3) & 7)));
    l0 ^= f1();
    g1 += l0;
    struct s3 r;
    r.a = (int)(((((3) << ((p2) & 7))) == (((g1) && (3)))));
    return r;
}
int main(void) {
    struct s3 m = f0(264, true, 32, 280, 185);
    long r = ((long)m.a);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
