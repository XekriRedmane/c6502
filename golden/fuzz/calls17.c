struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned long g0 = 74;
int g1 = 196;
struct s2 f5(int * pp, unsigned _BitInt(25) p0, register int p1, unsigned _BitInt(59) p2, unsigned long p3, const char *ps [[c6502::inline_arg(text)]]) {
    long l0 = g0;
    *pp += (int)(((p2) / ((p2) | 1)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    struct s2 r;
    r.a = (unsigned char)(((g1) - ((*pp))));
    r.b = (signed char)((((((*pp)) << ((p3) & 7))) && (((g1) % ((p3) | 1)))));
    return r;
}
[[c6502::return_bool_in_carry]] bool f4(const char *ps [[c6502::inline_arg(text)]]) {
    long l0 = g1;
    signed char l1 = ((l0) || (((2) - (g0))));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    int box5 = (int)(l0);
    l0 ^= (f5(&box5, ((g1) >> ((1) & 7)), ((g0) ^ (g1)), ((l0) <= (l1)), ((l1) | (l1)), "HELLO")).a;
    l0 += box5;
    return ((((g0) & (100))) >= (((l0) >> ((g1) & 7))));
}
static struct s2 f3(unsigned int p0 [[c6502::inline_arg(self_contained)]]) {
    unsigned char l0 = ((((g0) % ((g1) | 1))) < (((g0) == (p0))));
    struct s2 r;
    r.a = (unsigned char)(p0);
    r.b = (signed char)(p0);
    return r;
}
unsigned _BitInt(59) f2(register signed char p0, int * pp, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    long l0 = ((0) - (((0) >= (1))));
    signed char l1 = g1;
    unsigned long l2 = ((((p0) * (g1))) % ((((g1) < (p0))) | 1));
    unsigned int l3 = ((((l0) != (g0))) == (((2) >= (p0))));
    *pp += (int)(((g0) & (g0)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l2 ^= f4("HELLO");
    int box5 = (int)(l0);
    __c6502_php(); __c6502_sei();
    struct s2 t1 = f5(&box5, 1, (~l0), ((g1) != (l0)), p0, "");
    l0 ^= ((long)t1.a + (long)t1.b);
    l0 += box5;
    __c6502_plp();
    g0 += l0;
    return ((1) < (1000));
}
static bool f1(unsigned _BitInt(59) p0, long p1 [[c6502::inline_arg(self_contained)]], unsigned long p2, unsigned char py) {
    int l0 = ((((p1) ^ (p2))) >= (p2));
    unsigned _BitInt(59) l1 = g0;
    l0 += py + (((255) >= (l1)));
    __c6502_php(); __c6502_sei();
    if (f4("")) l0 += 3; else l0 ^= 5;
    __c6502_plp();
    return 0;
}
long f0(unsigned char py, bool pc [[c6502::in_carry]]) {
    unsigned _BitInt(25) l0 = ((((g0) | (g0))) ^ (g0));
    unsigned _BitInt(59) l1 = g1;
    int l2 = ((((l1) <= (g1))) & (((3) | (l1))));
    l0 += py + (((l0) <= (l1)));
    l0 += pc ? (((g0) * (0))) : 5;
    return ((((2) != (l0))) - (g1));
}
int main(void) {
    long r = (long)f0(252, false);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
