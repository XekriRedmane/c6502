signed char g0 = 35;
signed char g1 = 153;
int tbox = 9;
unsigned char tcount;
unsigned long (*gp)(int, unsigned _BitInt(17), long, int, int *);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
unsigned long f3(int p0, unsigned _BitInt(17) p1, long p2, int p3, int * pp) {
    unsigned int l0 = ((p0) && (((unsigned int)(p3))));
    _BitInt(9) l1 = ((g1) | (((g0) == (1000))));
    unsigned long l2 = 32767;
    *pp += (int)(p1);
    l0 += rec(3, (int)(((3) + (l1))));
    return ((((3) > (p0))) - (((g0) != (l0))));
}
unsigned long tail_g(void) { return gp((int)177, (unsigned _BitInt(17))138, (long)200, (int)80, &tbox); }
unsigned long tail_p(unsigned long (*f)(int, unsigned _BitInt(17), long, int, int *)) { return f((int)177, (unsigned _BitInt(17))138, (long)200, (int)80, &tbox); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
unsigned _BitInt(17) f2(const char *ps [[c6502::inline_arg(text)]], int * pp, int p0, int p1) {
    _BitInt(9) l0 = p1;
    long l1 = p1;
    unsigned long l2 = (-p0);
    unsigned _BitInt(17) l3 = ((((l2) * (p1))) % ((l2) | 1));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((p1) || (l3)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return (((((*pp)) != (l1))) + (p1));
}
[[c6502::preserves_y]] unsigned int f1(void) {
    unsigned long l0 = ((((g1) % ((7) | 1))) || (g0));
    unsigned _BitInt(17) l1 = ((l0) | (((l0) >> ((g0) & 7))));
    int box2 = (int)(l0);
    l1 ^= f2("A", &box2, ((l1) | (g0)), l1);
    l1 += box2;
    return ((((3) ^ (g1))) && (g1));
}
[[c6502::preserves_y]] unsigned int f0(void) {
    unsigned char l0 = g0;
    unsigned int l1 = g0;
    long l2 = ((((l0) - (l0))) | (((g0) | (l0))));
    long l3 = g1;
    int box3 = (int)(l0);
    unsigned long (*fp)(int, unsigned _BitInt(17), long, int, int *) = f3;
    __c6502_php(); __c6502_sei();
    l0 ^= fp(((long)(g0)), ((l2) >= (g0)), 3, l0, &box3);
    l0 += box3;
    __c6502_plp();
    int box2 = (int)(l0);
    l3 ^= f2("", &box2, ((l1) >> ((g1) & 7)), l3);
    l3 += box2;
    g0 += l3;
    l1 += rec(3, (int)(((7) || (l2))));
    return ((((3) / ((l2) | 1))) <= (l3));
}
int main(void) {
    gp = f3;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0();
    r ^= (long)g0 ^ (long)g1;
    r ^= (long)tail_g() ^ (long)tail_p(f3) ^ tcount;
    return (int)(r ^ (r >> 16));
}
