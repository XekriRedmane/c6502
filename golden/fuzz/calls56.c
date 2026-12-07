struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 196;
_BitInt(48) g1 = 181;
int ssum(const char *s [[c6502::inline_string]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_string]]) {
    g0 += k;
    return ssum(s, k);
}
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
struct s3 f2(signed char p0, int p1, _BitInt(48) p2, unsigned char py) {
    unsigned char l0 = ((g1) && (((p0) + (p0))));
    unsigned char l1 = ((((g0) - (l0))) >> ((((l0) | (p0))) & 7));
    l0 += py + (((7) - (g1)));
    return (struct s3){(int)(p0)};
}
unsigned int f1(void) {
    signed char l0 = ((((g1) ^ (g1))) % ((((g1) >= (g0))) | 1));
    int l1 = ((((g0) != (l0))) << ((g0) & 7));
    struct s3 (*fp)(signed char, int, _BitInt(48), unsigned char) = f2;
    struct s3 t0 = fp(((g0) ^ (255)), l0, g0, ((l1) && (l1)));
    l0 ^= ((long)t0.a);
    l0 += rec(3, (int)(l0));
    return 1;
}
unsigned char f0(const char *ps [[c6502::inline_string]], int * pp, long p0, unsigned int p1) {
    unsigned char l0 = 32767;
    long l1 = ((((32767) ^ (g1))) >> ((((g1) <= (100))) & 7));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((100) || (p1)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return ((((l0) - (g1))) / (((!l1)) | 1));
}
int main(void) {
    int mbox = 5;
    long r = (long)f0("\xC1\xFF", &mbox, 130, 26);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
