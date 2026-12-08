struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned long g0 = 117;
unsigned int g1 = 34;
int rec(int d, int x) {
    unsigned char a = (unsigned char)(x * 7);
    long b = (long)x * 3;
    if (d <= 0) return x & 255;
    [[c6502::save_hardware_stack]] int r = rec(d - 1, (x * 3 + d) & 1023);
    return (r + a + (int)(b & 15)) & 1023;
}
int f2(unsigned int p0, signed char p1, signed char p2, int * pp) {
    unsigned long l0 = (-((p0) >> ((p0) & 7)));
    long l1 = ((g1) << ((((g0) >= (g0))) & 7));
    long l2 = ((((l0) & (p0))) - (((signed char)(l1))));
    unsigned long l3 = ((0) * (((p1) >> ((1000) & 7))));
    *pp += (int)(p2);
    return ((((l3) - ((*pp)))) ^ (l1));
}
union u2 f1(unsigned long p0, register signed char p1, bool pc [[c6502::in_carry]], long p2) {
    unsigned int l0 = g1;
    unsigned long l1 = ((((long)(g1))) != (p0));
    l0 += pc ? (((l0) * (l0))) : 4;
    union u2 r;
    r.a = (int)(((int)(g0)));
    return r;
}
unsigned long f0(const char *ps [[c6502::inline_arg(text)]], register unsigned char p0, unsigned long p1, unsigned long p2, unsigned int p3) {
    int l0 = g0;
    int l1 = (((~p1)) == (((p0) % ((l0) | 1))));
    unsigned long l2 = ((((l0) >> ((p1) & 7))) - ((!l1)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    for (int it = 0; it < 3; it++) { union u2 t0 = f1(p1, ((unsigned int)(l2)), (((p1) < (p0))) > 44, ((g0) == (l0))); l1 += ((long)t0.a + (long)t0.b) + it; }
    g0 += l1;
    l2 += rec(3, (int)(((p2) ^ (p1))));
    return ((((32767) & (p3))) < (((255) == (255))));
}
int main(void) {
    long r = (long)f0("\xC1\xFF", 60, 97, 66, 166);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
