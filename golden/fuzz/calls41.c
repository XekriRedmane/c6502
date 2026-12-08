struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 42;
unsigned _BitInt(42) g1 = 147;
int tbox = 9;
unsigned char tcount;
int (*gp)(signed char, unsigned char);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
[[c6502::preserves_y]] int f5(signed char p0, unsigned char py) {
    unsigned int l0 = g0;
    unsigned _BitInt(42) l1 = ((((g1) - (p0))) * (((1) >= (2))));
    unsigned _BitInt(42) l2 = ((unsigned char)(((l0) == (l0))));
    long l3 = ((l2) | (((g1) * (l2))));
    l0 += py + (((long)(g0)));
    return ((g0) % ((l1) | 1));
}
int tail_g(void) { return gp((signed char)106, (unsigned char)137); }
int tail_p(int (*f)(signed char, unsigned char)) { return f((signed char)106, (unsigned char)137); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
[[c6502::preserves_y]] struct s2 f4(int * pp, signed char p0) {
    unsigned long l0 = g1;
    unsigned char l1 = ((((l0) > (7))) % ((g0) | 1));
    int l2 = ((((unsigned int)(g1))) ^ (((7) <= (g1))));
    unsigned char l3 = ((((l2) && (1))) != (((l0) != (g0))));
    *pp += (int)(((l3) + (32767)));
    int (*fp)(signed char, unsigned char) = f5;
    __c6502_php(); __c6502_sei();
    l3 ^= fp((((*pp)) & (l2)), g1);
    __c6502_plp();
    g1 += l3;
    return (struct s2){(unsigned char)(l3), (signed char)(g1)};
}
static signed char f3(long p0, unsigned int p1, unsigned char p2, unsigned char py) {
    unsigned int l0 = ((p1) * (((g1) != (p1))));
    l0 += py + (((p0) / ((g0) | 1)));
    int (*fp)(signed char, unsigned char) = f5;
    l0 ^= fp(((p1) == (p0)), p1);
    g1 += l0;
    int box4 = (int)(l0);
    __c6502_php(); __c6502_sei();
    for (int it = 0; it < 3; it++) { struct s2 t0 = f4(&box4, ((100) > (l0))); l0 += ((long)t0.a + (long)t0.b) + it; }
    l0 += box4;
    __c6502_plp();
    g1 += l0;
    return p2;
}
bool f2(unsigned char py) {
    unsigned char l0 = g1;
    unsigned long l1 = ((unsigned char)(l0));
    l0 += py + (((l1) % ((g0) | 1)));
    int box4 = (int)(l0);
    l0 ^= (f4(&box4, ((7) > (l0)))).a;
    l0 += box4;
    return ((((l0) ^ (g1))) < (((unsigned int)(g0))));
}
static bool f1(int * pp, unsigned long p0, const char *ps [[c6502::inline_arg(text)]]) {
    long l0 = 7;
    long l1 = 7;
    int l2 = ((((unsigned long)(g0))) | (((1000) - (g0))));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((unsigned char)(l2)));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return ((((g0) * ((*pp)))) << ((((1) * (0))) & 7));
}
[[c6502::preserves_y]] bool f0(signed char p0, unsigned int p1, signed char p2) {
    unsigned _BitInt(42) l0 = ((p0) | (((g1) != (p2))));
    unsigned long l1 = ((32767) & (p1));
    long l2 = ((((p0) * (1))) % ((((l1) & (l1))) | 1));
    long l3 = p0;
    int (*fp)(signed char, unsigned char) = f5;
    for (int it = 0; it < 3; it++) l1 += (fp(((unsigned long)(p1)), ((l0) >= (p1)))) + it;
    return ((p2) >> ((((l3) | (l2))) & 7));
}
int main(void) {
    gp = f5;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0(42, 178, 260);
    r ^= (long)g0 ^ (long)g1;
    r ^= (long)tail_g() ^ (long)tail_p(f5) ^ tcount;
    return (int)(r ^ (r >> 16));
}
