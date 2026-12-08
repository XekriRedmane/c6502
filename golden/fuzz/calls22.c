struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
signed char g0 = 156;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
static unsigned char f3(signed char p0, unsigned long p1, unsigned long p2, long p3, int * pp, unsigned char py) {
    unsigned _BitInt(30) l0 = p0;
    unsigned _BitInt(30) l1 = ((((p1) <= (p2))) >= (((g0) && (l0))));
    *pp += (int)(100);
    l0 += py + (((p2) != (p0)));
    return p0;
}
[[c6502::preserves_y]] union u2 f2(signed char p0, long p1, long p2, unsigned _BitInt(30) p3, int * pp) {
    unsigned int l0 = ((unsigned _BitInt(8))(((p2) | (p2))));
    signed char l1 = l0;
    *pp += (int)(((p1) % ((l1) | 1)));
    int box3 = (int)(l0);
    unsigned char (*fp)(signed char, unsigned long, unsigned long, long, int *, unsigned char) = f3;
    l0 ^= fp(((1000) >> ((p2) & 7)), ((p1) / ((l0) | 1)), ((0) * (l0)), ((l1) - (p2)), &box3, l0);
    l0 += box3;
    g0 += l0;
    union u2 r;
    r.a = (int)(((((unsigned _BitInt(8))(p1))) | (((p2) - (l1)))));
    return r;
}
[[c6502::preserves_y]] signed char f1(int p0, unsigned _BitInt(30) p1) {
    unsigned _BitInt(8) l0 = ((int)(((p0) & (p0))));
    unsigned long l1 = g0;
    int box3 = (int)(l0);
    unsigned char (*fp)(signed char, unsigned long, unsigned long, long, int *, unsigned char) = f3;
    l0 ^= fp(p0, p1, ((3) % ((l0) | 1)), ((0) / ((l1) | 1)), &box3, ((g0) && (l0)));
    l0 += box3;
    return ((7) > (p1));
}
[[c6502::preserves_x]] unsigned char f0(unsigned char p0, unsigned int p1) {
    unsigned _BitInt(8) l0 = ((p0) ^ (((p0) < (p1))));
    signed char l1 = ((p0) * (((p0) / ((1) | 1))));
    int l2 = g0;
    unsigned _BitInt(30) l3 = ((((l2) && (p1))) >> ((((p1) < (p0))) & 7));
    l1 ^= f1(((l0) & (2)), ((l3) || (p1)));
    int box3 = (int)(l0);
    unsigned char (*fp)(signed char, unsigned long, unsigned long, long, int *, unsigned char) = f3;
    l1 ^= fp(((unsigned int)(32767)), 7, ((p1) || (1)), ((p0) <= (p1)), &box3, p1);
    l1 += box3;
    return ((l3) % ((((l2) / ((p0) | 1))) | 1));
}
int main(void) {
    long r = (long)f0(232, 40);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
