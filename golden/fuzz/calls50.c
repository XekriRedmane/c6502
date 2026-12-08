struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
int g0 = 163;
unsigned char g1 = 177;
[[c6502::preserves_x]] static bool f5(unsigned int p0, unsigned long p1, bool pc [[c6502::in_carry]]) {
    unsigned int l0 = ((p1) != (g1));
    unsigned long l1 = ((p0) * (((100) - (l0))));
    l0 += pc ? (((unsigned int)(p0))) : 0;
    return ((((g1) / ((g1) | 1))) >> ((((g1) + (l0))) & 7));
}
static signed char f4(int * pp, register int p0, unsigned long p1, unsigned long p2, unsigned int p3 [[c6502::inline_arg]]) {
    long l0 = ((((p0) & (p0))) >> ((0) & 7));
    unsigned long l1 = ((p1) >= (((g0) <= (p3))));
    int l2 = ((g1) <= (((l1) < (p1))));
    *pp += (int)(p1);
    l1 ^= f5(p1, ((g0) ^ ((*pp))), true);
    return ((((unsigned char)(p2))) + (l0));
}
[[c6502::preserves_y]] struct s5 f3(long p0, bool pc [[c6502::in_carry]], unsigned int p1, unsigned long p2, signed char p3) {
    unsigned char l0 = ((((32767) & (p0))) | (g0));
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (((p2) < (32767))) : 7;
    l0 ^= f5(ry, ((1) > (p0)), false);
    int box4 = (int)(l0);
    l0 ^= f4(&box4, ry, p3, 0, g1);
    l0 += box4;
    g1 += l0;
    return (struct s5){(long)(((((ry) / ((p1) | 1))) <= (((p0) && (g0))))), (unsigned char)(((l0) >> ((((unsigned long)(7))) & 7))), (int)(g1)};
}
unsigned char f2(bool pc [[c6502::in_carry]], unsigned char py) {
    long l0 = g0;
    unsigned int l1 = ((((g1) * (1))) >= (((100) >= (l0))));
    unsigned int l2 = ((l0) > (((l0) && (g1))));
    signed char l3 = ((32767) == (((l2) >> ((1000) & 7))));
    l0 += py + (l2);
    l0 += pc ? (((2) + (g1))) : 7;
    int box4 = (int)(l0);
    for (int it = 0; it < 3; it++) l1 += (f4(&box4, ((l1) == (255)), ((l0) >= (l2)), ((g0) == (l0)), l1)) + it;
    l1 += box4;
    g1 += l1;
    return ((int)(((g0) - (l0))));
}
[[c6502::preserves_x]] unsigned char f1(bool pc [[c6502::in_carry]], register signed char p0, int p1) {
    signed char l0 = (((~2)) >> (((-2)) & 7));
    signed char l1 = ((unsigned long)(((g1) & (p0))));
    unsigned char l2 = ((((l1) != (g1))) ^ (((l1) > (g1))));
    unsigned long l3 = ((((p1) || (p1))) && (((7) <= (l1))));
    l0 += pc ? (((g1) >= (g1))) : 7;
    l2 ^= (f3(p1, (((l1) << ((p1) & 7))) > 17, (-p0), p1, ((l0) || (p0)))).a;
    __c6502_php(); __c6502_sei();
    l2 ^= f2((((0) && (p1))) > 95, ((100) + (l0)));
    __c6502_plp();
    return ((unsigned int)(((p0) >= (l0))));
}
signed char f0(int p0, register unsigned char p1, unsigned long p2, long p3, int * pp, const char *ps [[c6502::inline_arg(text)]]) {
    signed char l0 = ((((g0) / ((p3) | 1))) > (((p3) - (1000))));
    unsigned char l1 = (!((100) == (p3)));
    unsigned int l2 = (~((p1) | (l1)));
    long l3 = ((((1) & (l0))) || (l0));
    *pp += (int)(((p2) == (g1)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return ((unsigned char)(((g0) < (p2))));
}
int main(void) {
    int mbox = 5;
    long r = (long)f0(294, 228, 71, 157, &mbox, "HELLO");
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
