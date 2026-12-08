struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 62;
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
union u2 f2(unsigned _BitInt(43) p0, bool pc [[c6502::in_carry]], const char *ps [[c6502::inline_arg(text)]]) {
    signed char l0 = ((((g0) - (p0))) == (((3) << ((255) & 7))));
    unsigned long l1 = l0;
    long l2 = ((g0) < (g0));
    l0 += pc ? (((l0) > (3))) : 2;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    union u2 r;
    r.a = (int)(((l0) | (100)));
    return r;
}
static signed char f1(unsigned int p0, unsigned _BitInt(43) p1, unsigned int p2, unsigned _BitInt(25) p3) {
    unsigned _BitInt(43) l0 = ((g0) && (((g0) % ((p1) | 1))));
    unsigned _BitInt(25) l1 = p0;
    int l2 = ((((long)(p3))) < (((l0) << ((g0) & 7))));
    unsigned char l3 = p0;
    __c6502_php(); __c6502_sei();
    union u2 t0 = f2(((l3) / ((l3) | 1)), true, "\xC1\xFF");
    l2 ^= ((long)t0.a + (long)t0.b);
    __c6502_plp();
    l1 += rec(3, (int)(l3));
    return ((((p1) ^ (7))) * (1));
}
bool f0(unsigned _BitInt(43) p0, signed char p1, signed char p2, unsigned char p3, int * pp, unsigned char py) {
    unsigned char l0 = ((g0) >= (g0));
    unsigned int l1 = ((((l0) && (p3))) + (((p0) ^ (p1))));
    unsigned char l2 = ((unsigned char)(p2));
    unsigned int l3 = p2;
    *pp += (int)(((p3) | (l1)));
    l0 += py + (((unsigned _BitInt(43))(255)));
    l0 += rec(3, (int)(l1));
    return ((p1) ^ (p1));
}
int main(void) {
    int mbox = 5;
    long r = (long)f0(98, 97, 274, 229, &mbox, 53);
    r ^= (long)g0;
    return (int)(r ^ (r >> 16));
}
