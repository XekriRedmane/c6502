struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
signed char g0 = 184;
unsigned int g1 = 122;
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
static struct s2 f3(signed char p0, long p1) {
    int l0 = ((((g0) ^ (p1))) || (((p0) && (g0))));
    return (struct s2){(unsigned char)(((p0) || (((g0) < (g1))))), (signed char)(l0)};
}
[[c6502::preserves_x]] static signed char f2(int p0, unsigned char p1, int * pp) {
    int l0 = p1;
    int l1 = ((p1) * (g0));
    *pp += (int)(((g0) < (g0)));
    struct s2 (*fp)(signed char, long) = f3;
    for (int it = 0; it < 3; it++) { struct s2 t0 = fp((((*pp)) * ((*pp))), g1); l1 += ((long)t0.a + (long)t0.b) + it; }
    g0 += l1;
    return ((int)((*pp)));
}
int f1(signed char p0) {
    long l0 = 255;
    unsigned char l1 = g0;
    long l2 = (~g0);
    struct s2 (*fp)(signed char, long) = f3;
    for (int it = 0; it < 3; it++) { struct s2 t1 = fp((!l0), ((l0) >= (g0))); l1 += ((long)t1.a + (long)t1.b) + it; }
    return ((g0) / ((((g1) < (p0))) | 1));
}
[[c6502::preserves_y]] struct s5 f0(int p0, signed char p1, unsigned char p2, long p3 [[c6502::inline_arg(self_contained)]]) {
    unsigned int l0 = ((((2) != (g1))) < (((32767) << ((g1) & 7))));
    struct s5 r;
    r.a = (long)(((int)(((p0) % ((g0) | 1)))));
    r.b = (unsigned char)(p0);
    r.c = (int)(p2);
    return r;
}
int main(void) {
    struct s5 m = f0(30, 85, 237, 291);
    long r = ((long)m.a + (long)m.b + (long)m.c);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
