struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 115;
long g1 = 150;
unsigned char g2 = 47;
static signed char f5(int * pp, const char *ps [[c6502::inline_arg(text)]]) {
    long l0 = ((((g1) / ((g2) | 1))) | (((g0) | (0))));
    signed char l1 = ((((int)(g2))) / ((l0) | 1));
    unsigned char l2 = g0;
    unsigned int l3 = ((((l2) <= (l0))) + (g1));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((g0) / ((l3) | 1)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return ry;
}
[[c6502::preserves_y]] long f4(void) {
    signed char l0 = ((g0) > (g0));
    int l1 = (-((l0) >> ((g1) & 7)));
    long l2 = l1;
    register unsigned char ry = (unsigned char)(l0);
    int box5 = (int)(l0);
    __c6502_php(); __c6502_sei();
    l1 ^= f5(&box5, "ab cd ef gh");
    l1 += box5;
    __c6502_plp();
    return (!3);
}
unsigned int f3(const char *ps [[c6502::inline_arg(text)]], unsigned long p0, unsigned long p1, long p2) {
    int l0 = ((((1) || (g0))) * (((p1) + (3))));
    int l1 = ((g1) && ((~g0)));
    long l2 = ((((g1) * (0))) % ((((p1) - (g2))) | 1));
    int l3 = ((((p0) <= (0))) / ((((unsigned long)(p1))) | 1));
    int box5 = (int)(l0);
    l3 ^= f5(&box5, "");
    l3 += box5;
    g2 += l3;
    return ((((l2) * (l3))) + (((l1) << ((l1) & 7))));
}
static struct s4 f2(unsigned char py, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    int l0 = g2;
    unsigned char l1 = ((((l0) >= (g1))) % ((((g1) | (g2))) | 1));
    unsigned char l2 = ((((7) == (1))) == (((255) < (l0))));
    l0 += py + (((g2) > (g1)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    struct s4 r;
    r.a = (unsigned char)(((((g2) + (l1))) / ((((g2) - (g1))) | 1)));
    r.b = (int)(((((100) | (1000))) <= (g2)));
    return r;
}
[[c6502::return_bool_in_carry]] bool f1(void) {
    signed char l0 = ((((g0) & (7))) || (((g0) > (g1))));
    unsigned long l1 = (((-3)) || (((l0) <= (g0))));
    long l2 = ((((g1) | (g0))) >> ((g0) & 7));
    long l3 = ((g0) << ((((unsigned int)(l1))) & 7));
    int box5 = (int)(l0);
    for (int it = 0; it < 3; it++) l0 += (f5(&box5, "")) + it;
    l0 += box5;
    struct s4 t0 = f2(l0, "HELLO");
    l3 ^= ((long)t0.a + (long)t0.b);
    g1 += l3;
    return ((((32767) != (1000))) & (((l0) || (g2))));
}
[[c6502::preserves_y]] struct s5 f0(bool pc [[c6502::in_carry]], signed char p0) {
    int l0 = ((((g0) << ((32767) & 7))) - (((p0) || (p0))));
    long l1 = (((-g0)) % ((((255) != (g2))) | 1));
    int l2 = ((((g0) << ((p0) & 7))) - (p0));
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (p0) : 9;
    for (int it = 0; it < 3; it++) l0 += (f4()) + it;
    g2 += l0;
    struct s5 r;
    r.a = (long)(((g0) & (((l2) && (l2)))));
    r.b = (unsigned char)(((((ry) != (g2))) > (((signed char)(l0)))));
    r.c = (int)(((l0) | (g0)));
    return r;
}
int main(void) {
    struct s5 m = f0(true, 275);
    long r = ((long)m.a + (long)m.b + (long)m.c);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
