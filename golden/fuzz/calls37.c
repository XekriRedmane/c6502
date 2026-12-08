struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned long g0 = 191;
unsigned long g1 = 131;
signed char g2 = 161;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
[[c6502::return_bool_in_carry]] static bool f2(int p0, unsigned long p1, unsigned char py, const char *ps [[c6502::inline_arg(text)]]) {
    long l0 = ((long)(((g2) > (g0))));
    unsigned char l1 = ((unsigned long)(7));
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (((signed char)(g2)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    l0 += ssum("A", (unsigned char)(((g1) >= (l1)))) ^ sfwd((unsigned char)(((g0) > (p0))), "\xC1\xFF");
    return ((g1) + (((p0) || (p1))));
}
static unsigned int f1(register unsigned char p0, register signed char p1, signed char p2 [[c6502::inline_arg]], unsigned char py) {
    unsigned long l0 = p0;
    unsigned char l1 = g1;
    unsigned long l2 = l1;
    signed char l3 = ((p2) ^ (((0) - (p1))));
    l0 += py + (((l2) << ((g1) & 7)));
    l0 += ssum("A", (unsigned char)((!p1))) ^ sfwd((unsigned char)(((0) != (p1))), "A");
    if (f2(((g1) == (g0)), ((l2) - (l3)), (-g1), "HELLO")) l1 += 3; else l1 ^= 5;
    return ((((7) ^ (l1))) > (((g0) / ((100) | 1))));
}
static struct s4 f0(long p0, int p1, unsigned int p2 [[c6502::inline_arg]], unsigned char py) {
    long l0 = ((((g2) % ((g0) | 1))) & (((g0) != (p0))));
    unsigned char l1 = (((-p2)) << ((1) & 7));
    unsigned int l2 = p1;
    int l3 = ((1000) <= (((unsigned char)(g1))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + ((!p1));
    for (int it = 0; it < 3; it++) l2 += (f1(((unsigned char)(7)), ((l2) * (g0)), 63, ((0) & (p2)))) + it;
    g0 += l2;
    for (int it = 0; it < 3; it++) l1 += (f2(((l1) % ((p2) | 1)), ((1000) + (p1)), p1, "HELLO")) + it;
    struct s4 r;
    r.a = (unsigned char)(((3) <= (((l0) != (l3)))));
    r.b = (int)(p0);
    return r;
}
int main(void) {
    struct s4 m = f0(261, 300, 261, 127);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
