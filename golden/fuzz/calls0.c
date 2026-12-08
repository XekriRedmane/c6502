struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
signed char g0 = 66;
unsigned _BitInt(32) g1 = 103;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
[[c6502::preserves_y]] struct s4 f5(unsigned char py) {
    long l0 = ((((g1) < (g1))) * (((g0) != (g1))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (0);
    l0 += ssum("ab cd ef gh", (unsigned char)(((unsigned _BitInt(32))(l0)))) ^ sfwd((unsigned char)(((g1) << ((0) & 7))), "\xC1\xFF");
    return (struct s4){(unsigned char)(((((32767) && (l0))) > (((255) != (ry))))), (int)(g0)};
}
struct s4 f4(const char *ps [[c6502::inline_arg(text)]]) {
    unsigned long l0 = ((((g1) > (g0))) || (((1) - (g0))));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    for (int it = 0; it < 3; it++) { struct s4 t0 = f5(((l0) + (g0))); l0 += ((long)t0.a + (long)t0.b) + it; }
    return (struct s4){(unsigned char)(((((0) & (g0))) >= (((g0) || (0))))), (int)(((((signed char)(g0))) >= (((0) >> ((g0) & 7)))))};
}
bool f3(const char *ps [[c6502::inline_arg(text, self_contained)]], unsigned _BitInt(32) p0, unsigned _BitInt(32) p1, long p2, signed char p3, unsigned char py) {
    unsigned char l0 = p2;
    unsigned _BitInt(32) l1 = p0;
    unsigned char l2 = ((1000) & (((p3) & (0))));
    l0 += py + (((signed char)(p3)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    for (int it = 0; it < 3; it++) { struct s4 t1 = f5(((p3) != (g0))); l1 += ((long)t1.a + (long)t1.b) + it; }
    return ((int)(((7) << ((l0) & 7))));
}
struct s5 f2(unsigned char p0, unsigned long p1, unsigned _BitInt(32) p2) {
    unsigned _BitInt(32) l0 = ((p1) >> ((((p2) % ((g1) | 1))) & 7));
    return (struct s5){(long)(((p2) <= (g0))), (unsigned char)(l0), (int)(l0)};
}
unsigned char f1(long p0, int p1, long p2, unsigned char p3) {
    signed char l0 = ((((p3) & (g1))) >> ((((0) < (1000))) & 7));
    unsigned _BitInt(32) l1 = 255;
    unsigned int l2 = ((((p0) < (l0))) && (p0));
    unsigned char l3 = p3;
    return 1;
}
[[c6502::preserves_y]] bool f0(unsigned int p0, int p1 [[c6502::inline_arg(self_contained)]]) {
    signed char l0 = p0;
    l0 ^= f1(g0, p0, g0, ((0) == (1000)));
    l0 ^= (f4("\x7F\x05x")).a;
    g0 += l0;
    return g0;
}
int main(void) {
    long r = (long)f0(47, 173);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
