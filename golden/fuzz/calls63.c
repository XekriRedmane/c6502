struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 64;
unsigned _BitInt(55) g1 = 168;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
int rec(int d, int x) { if (d <= 0) return x & 255; return rec(d - 1, (x * 3 + d) & 1023) + 1; }
[[c6502::return_bool_in_carry]] bool f5(unsigned long p0, unsigned char p1, register signed char p2, int p3, unsigned char py, const char *ps [[c6502::inline_arg(text)]]) {
    int l0 = p3;
    int l1 = (~((p3) <= (l0)));
    long l2 = 0;
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (((p3) + (l0)));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    l0 += ssum("\x7F\x05x", (unsigned char)(g0)) ^ sfwd((unsigned char)((!p3)), "\x7F\x05x");
    return ((l0) > (((unsigned _BitInt(55))(ry))));
}
[[c6502::preserves_y]] struct s4 f4(int * pp, unsigned int p0, register unsigned char p1, signed char p2, bool pc [[c6502::in_carry]]) {
    long l0 = 32767;
    unsigned char l1 = ((((g1) - (g0))) <= (((g0) == (l0))));
    unsigned char l2 = g1;
    unsigned long l3 = 255;
    *pp += (int)(((g0) << ((0) & 7)));
    l0 += pc ? (g1) : 1;
    l0 += ssum("", (unsigned char)(((g1) && (p1)))) ^ sfwd((unsigned char)((~g0)), "\x7F\x05x");
    __c6502_php(); __c6502_sei();
    if (f5(((p0) <= (p1)), (-l0), 0, l1, p0, "HELLO")) l1 += 3; else l1 ^= 5;
    __c6502_plp();
    return (struct s4){(unsigned char)((((((*pp)) == ((*pp)))) && (p0))), (int)(((((l1) >= (1))) != (l1)))};
}
static bool f3(unsigned _BitInt(51) p0) {
    long l0 = ((unsigned _BitInt(55))(((p0) != (p0))));
    unsigned _BitInt(55) l1 = ((((g0) * (g1))) >= ((!g0)));
    unsigned _BitInt(51) l2 = 100;
    l2 += ssum("ab cd ef gh", (unsigned char)(l0)) ^ sfwd((unsigned char)(((1) ^ (l0))), "ab cd ef gh");
    l2 += rec(3, (int)((!l0)));
    return (!((l1) / ((g1) | 1)));
}
signed char f2(void) {
    unsigned long l0 = ((((g0) && (g1))) >= (g1));
    unsigned _BitInt(51) l1 = ((unsigned _BitInt(51))(((g1) || (g0))));
    unsigned char l2 = g0;
    register unsigned char ry = (unsigned char)(l0);
    l0 ^= f5(((unsigned _BitInt(51))(l0)), ((l0) / ((ry) | 1)), ((g0) >= (g1)), ((0) >= (ry)), g0, "");
    int box4 = (int)(l0);
    for (int it = 0; it < 3; it++) { struct s4 t0 = f4(&box4, l1, (~2), ((l1) && (g0)), false); l2 += ((long)t0.a + (long)t0.b) + it; }
    l2 += box4;
    return l1;
}
bool f1(signed char p0, unsigned int p1, int p2, unsigned long p3, int * pp) {
    unsigned _BitInt(51) l0 = p1;
    signed char l1 = ((g1) >= (((2) / ((p1) | 1))));
    *pp += (int)(((p2) < (7)));
    __c6502_php(); __c6502_sei();
    if (f5(((3) << ((g0) & 7)), ((g0) == (p2)), ((p3) || (p3)), (*pp), ((p1) == (p3)), "HELLO")) l0 += 3; else l0 ^= 5;
    __c6502_plp();
    l1 += rec(3, (int)(((l0) / ((g1) | 1))));
    return ((p3) | (p2));
}
static unsigned char f0(int * pp, long p0, const char *ps [[c6502::inline_arg(text)]]) {
    unsigned int l0 = ((((g0) <= (p0))) >= (((g0) & (g0))));
    signed char l1 = g1;
    long l2 = ((((p0) - (g1))) || (((l1) ^ (p0))));
    *pp += (int)(((g0) != (g1)));
    return ((((g0) <= (g0))) << ((((g1) < (0))) & 7));
}
int main(void) {
    int mbox = 5;
    long r = (long)f0(&mbox, 170, "");
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
