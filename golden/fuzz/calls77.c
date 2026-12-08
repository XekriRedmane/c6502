struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned char g0 = 61;
unsigned char g1 = 29;
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
static union u2 f4(int * pp, const char *ps [[c6502::inline_arg(text)]]) {
    int l0 = (((~0)) <= (((g0) % ((g1) | 1))));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((unsigned int)(l0)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    union u2 r;
    r.a = (int)(1000);
    return r;
}
long f3(bool pc [[c6502::in_carry]], long p0, register unsigned int p1, int * pp) {
    unsigned long l0 = (!((unsigned int)(g0)));
    signed char l1 = p0;
    unsigned long l2 = g1;
    signed char l3 = ((3) & (p0));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(3);
    l0 += pc ? (p1) : 4;
    int box4 = (int)(l0);
    union u2 t0 = f4(&box4, "\x7F\x05x");
    l3 ^= ((long)t0.a + (long)t0.b);
    l3 += box4;
    return ((((1000) || (l0))) + (g1));
}
[[c6502::preserves_x]] static unsigned char f2(int * pp, unsigned int p0, unsigned char p1, int p2, int p3) {
    signed char l0 = p0;
    signed char l1 = (-p3);
    signed char l2 = ((((l0) << ((l0) & 7))) && (1));
    int l3 = ((l1) <= (((l0) << ((l0) & 7))));
    *pp += (int)(((7) / ((7) | 1)));
    int box4 = (int)(l0);
    for (int it = 0; it < 3; it++) { union u2 t1 = f4(&box4, "ab cd ef gh"); l1 += ((long)t1.a + (long)t1.b) + it; }
    l1 += box4;
    int box3 = (int)(l0);
    l1 ^= f3((((p2) <= (l0))) > 18, ((32767) - (l3)), ((1) << ((p2) & 7)), &box3);
    l1 += box3;
    g1 += l1;
    l0 += rec(3, (int)((((*pp)) - (p0))));
    return ((((p1) - (p1))) << (((!7)) & 7));
}
[[c6502::preserves_y]] struct s5 f1(signed char p0, int p1, signed char p2, unsigned int p3, int * pp, unsigned char py) {
    long l0 = ((long)(255));
    unsigned long l1 = p1;
    *pp += (int)(((l1) >= (l1)));
    l0 += py + (p3);
    l1 += rec(3, (int)(((l0) >> ((p3) & 7))));
    struct s5 r;
    r.a = (long)(((((g1) << ((p3) & 7))) >> ((((p2) == (32767))) & 7)));
    r.b = (unsigned char)(((int)(((p2) << ((l1) & 7)))));
    r.c = (int)((*pp));
    return r;
}
[[c6502::preserves_x]] static bool f0(unsigned char p0) {
    unsigned int l0 = 1000;
    long l1 = ((g1) || (((l0) == (p0))));
    int l2 = ((((255) + (g1))) <= (((l1) * (0))));
    int box1 = (int)(l0);
    struct s5 t2 = f1(((l1) > (1)), (-g0), g1, ((unsigned char)(7)), &box1, 255);
    l0 ^= ((long)t2.a + (long)t2.b + (long)t2.c);
    l0 += box1;
    int box4 = (int)(l0);
    union u2 t3 = f4(&box4, "");
    l1 ^= ((long)t3.a + (long)t3.b);
    l1 += box4;
    l1 += rec(3, (int)(l1));
    return 1000;
}
int main(void) {
    long r = (long)f0(54);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
