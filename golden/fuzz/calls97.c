struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
int g0 = 13;
long g1 = 5;
struct s5 f3(unsigned char p0, unsigned char py) {
    long l0 = p0;
    unsigned char l1 = 2;
    long l2 = ((((p0) != (2))) + (l0));
    l0 += py + (((int)(100)));
    struct s5 r;
    r.a = (long)(((long)(((0) - (p0)))));
    r.b = (unsigned char)(((g0) % ((l1) | 1)));
    r.c = (int)(((((l1) <= (p0))) >> ((((l1) - (g0))) & 7)));
    return r;
}
[[c6502::return_bool_in_carry]] bool f2(const char *ps [[c6502::inline_arg(text, self_contained)]], bool pc [[c6502::in_carry]], int p0, unsigned char py) {
    long l0 = ((g1) < (((p0) & (3))));
    int l1 = p0;
    l0 += py + (((1000) % ((255) | 1)));
    l0 += pc ? (l0) : 1;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return p0;
}
[[c6502::return_bool_in_carry]] static bool f1(const char *ps [[c6502::inline_arg(text, self_contained)]], unsigned long p0, signed char p1, bool pc [[c6502::in_carry]], register int p2, int * pp) {
    long l0 = g1;
    signed char l1 = g0;
    unsigned char l2 = (((-l1)) * (((p1) & (g0))));
    *pp += (int)(((3) + (0)));
    l0 += pc ? (((7) | (l2))) : 6;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return ((((l2) - (p1))) % ((((p1) >= (p2))) | 1));
}
[[c6502::return_bool_in_carry]] bool f0(int p0, signed char p1, int * pp, unsigned char py, const char *ps [[c6502::inline_arg(text)]]) {
    long l0 = p0;
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(p0);
    l0 += py + (((p1) + (p1)));
    return ((ry) >> ((((l0) == ((*pp)))) & 7));
}
int main(void) {
    int mbox = 5;
    long r = (long)f0(216, 196, &mbox, 90, "A");
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
