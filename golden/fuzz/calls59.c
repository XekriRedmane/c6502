struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned _BitInt(38) g0 = 5;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
long f3(int * pp) {
    int l0 = ((unsigned long)(g0));
    _BitInt(5) l1 = ((l0) || (((l0) != (g0))));
    unsigned int l2 = l1;
    *pp += (int)(((l1) > (g0)));
    l1 += ssum("", (unsigned char)(((g0) >= (g0)))) ^ sfwd((unsigned char)(((l1) ^ (l2))), "A");
    return ((((g0) ^ (g0))) < (((long)(l0))));
}
int f2(unsigned char p0, unsigned char p1, unsigned long p2, signed char p3, unsigned char py) {
    unsigned long l0 = (~p0);
    int l1 = (((~l0)) - (((p0) ^ (0))));
    unsigned long l2 = ((((unsigned int)(l1))) % ((p2) | 1));
    l0 += py + (((l2) | (g0)));
    int box3 = (int)(l0);
    long (*fp)(int *) = f3;
    l1 ^= fp(&box3);
    l1 += box3;
    g0 += l1;
    return ((((g0) & (p3))) == (((p2) + (l2))));
}
long f1(unsigned long p0, unsigned char py) {
    int l0 = g0;
    int l1 = ((((p0) && (2))) != (((p0) + (g0))));
    long l2 = p0;
    unsigned int l3 = (~((unsigned int)(255)));
    l0 += py + (((l2) != (l0)));
    int box3 = (int)(l0);
    long (*fp)(int *) = f3;
    l3 ^= fp(&box3);
    l3 += box3;
    g0 += l3;
    return ((l1) | (p0));
}
[[c6502::preserves_y]] union u2 f0(signed char p0, unsigned _BitInt(38) p1, _BitInt(5) p2, unsigned _BitInt(38) p3) {
    unsigned int l0 = ((((p0) * (p1))) && (((g0) || (32767))));
    unsigned _BitInt(38) l1 = p0;
    _BitInt(5) l2 = ((((l1) && (32767))) + (((p1) * (l0))));
    l0 ^= f2(p2, ((0) >= (g0)), ((p0) > (2)), l2, ((3) & (1)));
    g0 += l0;
    l1 ^= f1(255, ((p0) % ((g0) | 1)));
    return (union u2){(int)(((255) + (p0)))};
}
int main(void) {
    union u2 m = f0(84, 267, 128, 89);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
