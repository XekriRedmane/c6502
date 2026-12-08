signed char g0 = 150;
long g1 = 58;
int tbox = 9;
unsigned char tcount;
unsigned char (*gp)(int, long, int, unsigned long);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
unsigned char f2(int p0, long p1, int p2, unsigned long p3) {
    unsigned char l0 = ((((p3) == (g0))) <= (((p2) == (100))));
    unsigned char l1 = ((((g0) < (g1))) > (p0));
    long l2 = p2;
    return ((((p0) >> ((p2) & 7))) ^ (((32767) | (p0))));
}
unsigned char tail_g(void) { return gp((int)66, (long)136, (int)190, (unsigned long)12); }
unsigned char tail_p(unsigned char (*f)(int, long, int, unsigned long)) { return f((int)66, (long)136, (int)190, (unsigned long)12); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
int f1(unsigned char py) {
    signed char l0 = g0;
    unsigned char l1 = ((((g1) <= (g0))) < (((g0) <= (g0))));
    int l2 = ((((g1) >> ((l1) & 7))) < (g0));
    l0 += py + (((7) < (l0)));
    unsigned char (*fp)(int, long, int, unsigned long) = f2;
    __c6502_php(); __c6502_sei();
    for (int it = 0; it < 3; it++) l2 += (fp(((255) && (g0)), ((unsigned long)(l0)), ((1) | (l2)), 2)) + it;
    __c6502_plp();
    return ((l2) >= (g0));
}
long f0(int * pp) {
    unsigned char l0 = g1;
    int l1 = (~((g1) * (g1)));
    *pp += (int)(((l1) && (l1)));
    unsigned char (*fp)(int, long, int, unsigned long) = f2;
    __c6502_php(); __c6502_sei();
    for (int it = 0; it < 3; it++) l0 += (fp(((g0) % ((255) | 1)), l1, 1, (*pp))) + it;
    __c6502_plp();
    return (*pp);
}
int main(void) {
    gp = f2;
    gv = bump_v;
    tail_v();
    tail_v();
    int mbox = 5;
    long r = (long)f0(&mbox);
    r ^= (long)g0 ^ (long)g1;
    r ^= (long)tail_g() ^ (long)tail_p(f2) ^ tcount;
    return (int)(r ^ (r >> 16));
}
