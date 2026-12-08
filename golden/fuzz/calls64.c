unsigned _BitInt(7) g0 = 137;
int tbox = 9;
unsigned char tcount;
unsigned long (*gp)(int *, long, unsigned long, unsigned _BitInt(19), int, unsigned char);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
unsigned long f5(int * pp, long p0, unsigned long p1, unsigned _BitInt(19) p2, int p3, unsigned char py) {
    unsigned int l0 = ((7) - (((p1) >> ((p1) & 7))));
    int l1 = g0;
    *pp += (int)(p2);
    l0 += py + (((1000) * (3)));
    return (((((*pp)) - (p0))) < (((p2) && (1))));
}
unsigned long tail_g(void) { return gp(&tbox, (long)257, (unsigned long)84, (unsigned _BitInt(19))8, (int)172, (unsigned char)180); }
unsigned long tail_p(unsigned long (*f)(int *, long, unsigned long, unsigned _BitInt(19), int, unsigned char)) { return f(&tbox, (long)257, (unsigned long)84, (unsigned _BitInt(19))8, (int)172, (unsigned char)180); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
static unsigned _BitInt(19) f4(register unsigned int p0, long p1, int p2, unsigned char py) {
    unsigned _BitInt(7) l0 = ((((int)(p2))) < (((p1) * (g0))));
    long l1 = p2;
    l0 += py + (((1000) > (1000)));
    return l1;
}
signed char f3(long p0, unsigned int p1, unsigned int p2, bool pc [[c6502::in_carry]], unsigned char p3) {
    unsigned char l0 = g0;
    l0 += pc ? (g0) : 9;
    return (-((p1) / ((100) | 1)));
}
signed char f2(int * pp, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    unsigned long l0 = g0;
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(g0);
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return l0;
}
static unsigned _BitInt(7) f1(bool pc [[c6502::in_carry]], unsigned int p0, signed char p1, unsigned char p2) {
    unsigned _BitInt(7) l0 = ((((p1) << ((p2) & 7))) < (((g0) + (p1))));
    unsigned long l1 = ((7) == (((7) << ((255) & 7))));
    unsigned long l2 = g0;
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (((unsigned _BitInt(7))(ry))) : 5;
    return ((((int)(p0))) && (((p0) && (l0))));
}
[[c6502::return_bool_in_carry]] [[c6502::preserves_x, c6502::preserves_y]] bool f0(bool pc [[c6502::in_carry]], register int p0, int * pp) {
    unsigned int l0 = ((((p0) % ((32767) | 1))) << ((((p0) ^ (g0))) & 7));
    int l1 = ((((g0) != (p0))) == (((g0) || (l0))));
    *pp += (int)(((l0) + (p0)));
    l0 += pc ? (p0) : 4;
    return l1;
}
int main(void) {
    gp = f5;
    gv = bump_v;
    tail_v();
    tail_v();
    int mbox = 5;
    long r = (long)f0(false, 265, &mbox);
    r ^= (long)g0;
    r ^= (long)tail_g() ^ (long)tail_p(f5) ^ tcount;
    return (int)(r ^ (r >> 16));
}
