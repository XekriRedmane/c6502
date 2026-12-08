struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
int g0 = 68;
unsigned char g1 = 47;
unsigned long g2 = 1;
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
unsigned int f5(void) {
    signed char l0 = ((((2) && (g0))) >= (g0));
    register unsigned char ry = (unsigned char)(l0);
    return ry;
}
[[c6502::return_bool_in_carry]] bool f4(bool pc [[c6502::in_carry]]) {
    unsigned char l0 = ((g2) / (((-g2)) | 1));
    unsigned long l1 = ((g2) == (((g0) > (1))));
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (((3) * (ry))) : 7;
    return 0;
}
signed char f3(bool pc [[c6502::in_carry]], int * pp) {
    long l0 = ((g1) || (((g2) <= (g0))));
    unsigned int l1 = ((l0) > (((long)(g2))));
    unsigned char l2 = ((((g1) / ((g1) | 1))) >> ((((unsigned int)(g1))) & 7));
    long l3 = g2;
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)((!l1));
    l0 += pc ? (l1) : 6;
    for (int it = 0; it < 3; it++) l0 += (f5()) + it;
    g2 += l0;
    return ((((l1) > (ry))) % (((*pp)) | 1));
}
struct s4 f2(int * pp, unsigned long p0, unsigned int p1, unsigned char p2, unsigned char py) {
    unsigned long l0 = (~((g0) || (g1)));
    signed char l1 = p2;
    *pp += (int)(((l0) || (p1)));
    l0 += py + ((~l1));
    l1 += rec(3, (int)(p2));
    struct s4 r;
    r.a = (unsigned char)(l1);
    r.b = (int)(p1);
    return r;
}
struct s5 f1(void) {
    unsigned int l0 = ((((unsigned char)(g1))) - (((g1) * (0))));
    l0 ^= f5();
    g0 += l0;
    l0 += rec(3, (int)(((g2) + (l0))));
    return (struct s5){(long)(((unsigned int)(l0))), (unsigned char)(((unsigned long)(((int)(g1))))), (int)(((1000) > (7)))};
}
[[c6502::return_bool_in_carry]] static bool f0(const char *ps [[c6502::inline_arg(text)]]) {
    unsigned int l0 = ((g0) - ((-1)));
    signed char l1 = g0;
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return ((((g1) | (l1))) + (l1));
}
int main(void) {
    long r = (long)f0("\xC1\xFF");
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
