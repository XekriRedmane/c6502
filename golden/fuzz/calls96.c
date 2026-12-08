struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned _BitInt(34) g0 = 52;
unsigned char g1 = 87;
static unsigned int f4(register unsigned char p0, int p1, bool pc [[c6502::in_carry]], const char *ps [[c6502::inline_arg(text)]]) {
    unsigned _BitInt(34) l0 = ((((g1) ^ (100))) ^ (2));
    int l1 = p1;
    int l2 = ((int)(((p1) > (0))));
    l0 += pc ? (l2) : 4;
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return p1;
}
bool f3(unsigned long p0, register signed char p1, int p2, register signed char p3, int * pp, unsigned char py) {
    unsigned long l0 = 1;
    unsigned long l1 = 3;
    *pp += (int)(2);
    l0 += py + (l1);
    l1 ^= f4(((0) < (l1)), ((unsigned char)(l0)), true, "\xC1\xFF");
    return ((unsigned int)(2));
}
bool f2(const char *ps [[c6502::inline_arg(text)]], int * pp, _BitInt(9) p0, _BitInt(9) p1, register _BitInt(9) p2, bool pc [[c6502::in_carry]], unsigned long p3, unsigned char py) {
    unsigned long l0 = p2;
    *pp += (int)(((g0) || (p2)));
    l0 += py + ((((*pp)) > (p2)));
    l0 += pc ? (((1000) && ((*pp)))) : 5;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l0 ^= f4((-p1), (((*pp)) % ((255) | 1)), (p2) > 28, "ab cd ef gh");
    return ((((long)(g0))) >= (((p3) << ((p3) & 7))));
}
[[c6502::return_bool_in_carry]] [[c6502::preserves_x, c6502::preserves_y]] static bool f1(unsigned long p0, unsigned long p1, bool pc [[c6502::in_carry]]) {
    int l0 = (((~p0)) > (3));
    unsigned _BitInt(34) l1 = p1;
    unsigned _BitInt(34) l2 = l0;
    l0 += pc ? (((g0) >> ((l0) & 7))) : 5;
    int box2 = (int)(l0);
    l2 ^= f2("ab cd ef gh", &box2, p1, ((100) && (255)), l1, false, ((1000) < (l0)), ((g1) != (g0)));
    l2 += box2;
    return ((g0) < (((1) && (2))));
}
static struct s4 f0(unsigned _BitInt(34) p0, unsigned char py, const char *ps [[c6502::inline_arg(text)]]) {
    int l0 = ((((p0) >> ((g0) & 7))) <= (g1));
    l0 += py + (((g1) >> ((g1) & 7)));
    l0 ^= f4(((g0) | (p0)), p0, (((g0) << ((l0) & 7))) > 58, "\xC1\xFF");
    g0 += l0;
    int box2 = (int)(l0);
    l0 ^= f2("\xC1\xFF", &box2, g0, ((g1) - (p0)), ((7) || (p0)), true, ((g0) & (g1)), l0);
    l0 += box2;
    g0 += l0;
    return (struct s4){(unsigned char)(((((l0) != (g0))) || (((p0) / ((l0) | 1))))), (int)(((((_BitInt(9))(g1))) & (((100) >> ((p0) & 7)))))};
}
int main(void) {
    struct s4 m = f0(191, 259, "\xC1\xFF");
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
