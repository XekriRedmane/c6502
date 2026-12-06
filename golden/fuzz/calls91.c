struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
int g0 = 175;
int g1 = 102;
unsigned _BitInt(19) g2 = 200;
int ssum(const char *s [[c6502::inline_string]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_string]]) {
    g0 += k;
    return ssum(s, k);
}
struct s5 f2(long p0, unsigned _BitInt(21) p1, unsigned long p2) {
    unsigned long l0 = ((((g1) <= (0))) && (((g1) >> ((g2) & 7))));
    unsigned long l1 = ((((p2) | (g1))) >> ((((g1) && (g2))) & 7));
    unsigned int l2 = ((p0) & (32767));
    signed char l3 = ((g1) ^ (l0));
    register unsigned char ry = (unsigned char)(l0);
    struct s5 r;
    r.a = (long)(((((l2) & (7))) >= (l3)));
    r.b = (unsigned char)(((((g1) + (ry))) * (l1)));
    r.c = (int)(100);
    return r;
}
struct s2 f1(unsigned int p0, unsigned int p1, unsigned _BitInt(21) p2) {
    unsigned _BitInt(21) l0 = ((((p1) & (g1))) & (((unsigned char)(g0))));
    unsigned int l1 = ((((7) ^ (p0))) < ((-p1)));
    signed char l2 = 1;
    unsigned long l3 = (-((p1) < (p0)));
    l2 ^= (f2(3, ((p2) + (p1)), ((p1) > (g2)))).b;
    g2 += l2;
    return (struct s2){(unsigned char)(((((7) && (3))) == (((p2) == (p2))))), (signed char)(((((p2) / ((g2) | 1))) | (((2) != (l2)))))};
}
union u2 f0(const char *ps [[c6502::inline_string]], register unsigned int p0) {
    signed char l0 = ((int)(((g0) % ((3) | 1))));
    unsigned char l1 = ((((unsigned _BitInt(21))(g0))) == (((p0) && (p0))));
    unsigned char l2 = ((l0) * (((32767) != (g1))));
    unsigned char l3 = ((g1) == (((1) == (g2))));
    register unsigned char ry = (unsigned char)(l0);
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    l2 += ssum("ab cd ef gh", (unsigned char)(255)) ^ sfwd((unsigned char)((!l3)), "\x7F\x05x");
    union u2 r;
    r.a = (int)(((((l3) / ((l3) | 1))) || (((ry) ^ (l0)))));
    return r;
}
int main(void) {
    union u2 m = f0("", 293);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
