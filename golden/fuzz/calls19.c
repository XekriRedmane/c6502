struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned char g0 = 130;
unsigned int g1 = 100;
unsigned long g2 = 135;
int tbox = 9;
unsigned char tcount;
signed char (*gp)(unsigned int, unsigned char, unsigned int, unsigned char, unsigned char);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
static signed char f2(unsigned int p0, unsigned char p1, unsigned int p2, unsigned char p3, unsigned char py) {
    unsigned _BitInt(56) l0 = ((((p3) / ((g0) | 1))) + (((g1) == (g0))));
    unsigned _BitInt(56) l1 = ((((g2) + (2))) == (g2));
    unsigned char l2 = ((((g0) == (l0))) == (((p3) / ((g2) | 1))));
    unsigned char l3 = ((((p1) >= (p2))) | (p1));
    l0 += py + (7);
    return ((((int)(l3))) >> ((l3) & 7));
}
signed char tail_g(void) { return gp((unsigned int)244, (unsigned char)298, (unsigned int)165, (unsigned char)293, (unsigned char)287); }
signed char tail_p(signed char (*f)(unsigned int, unsigned char, unsigned int, unsigned char, unsigned char)) { return f((unsigned int)244, (unsigned char)298, (unsigned int)165, (unsigned char)293, (unsigned char)287); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
struct s5 f1(unsigned char p0, unsigned long p1) {
    unsigned long l0 = ((((unsigned char)(p1))) % ((g2) | 1));
    l0 += rec(3, (int)(((l0) && (g0))));
    struct s5 r;
    r.a = (long)(g1);
    r.b = (unsigned char)(p0);
    r.c = (int)(g2);
    return r;
}
bool f0(void) {
    signed char l0 = ((1) < (((g1) < (g2))));
    unsigned long l1 = 100;
    unsigned char l2 = ((((1) == (g2))) - (((g2) <= (g1))));
    int l3 = l1;
    __c6502_php(); __c6502_sei();
    for (int it = 0; it < 3; it++) { struct s5 t0 = f1(g0, ((l2) ^ (g2))); l0 += ((long)t0.a + (long)t0.b + (long)t0.c) + it; }
    __c6502_plp();
    g1 += l0;
    signed char (*fp)(unsigned int, unsigned char, unsigned int, unsigned char, unsigned char) = f2;
    l0 ^= fp(2, l1, ((g0) % ((g2) | 1)), ((l0) == (0)), ((255) >= (l2)));
    l3 += rec(3, (int)(l0));
    return ((l1) / ((g1) | 1));
}
int main(void) {
    gp = f2;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0();
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    r ^= (long)tail_g() ^ (long)tail_p(f2) ^ tcount;
    return (int)(r ^ (r >> 16));
}
