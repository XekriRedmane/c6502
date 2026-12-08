struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 179;
signed char g1 = 45;
unsigned int g2 = 57;
int tbox = 9;
unsigned char tcount;
int (*gp)(void);
typedef void (*tail_fn)(void);
tail_fn gv [[c6502::zeropage]];
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
int rec(int d, int x) {
    unsigned char a = (unsigned char)(x * 7);
    long b = (long)x * 3;
    if (d <= 0) return x & 255;
    [[c6502::save_hardware_stack]] int r = rec(d - 1, (x * 3 + d) & 1023);
    return (r + a + (int)(b & 15)) & 1023;
}
static int f5(void) {
    unsigned char l0 = ((((g2) + (g0))) || (g2));
    long l1 = 3;
    return ((g0) >> ((((l0) + (g1))) & 7));
}
int tail_g(void) { return gp(); }
int tail_p(int (*f)(void)) { return f(); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
[[c6502::preserves_y]] struct s1 f4(signed char p0, unsigned long p1, unsigned char py) {
    int l0 = p1;
    l0 += py + (((p0) % ((p0) | 1)));
    int (*fp)() = f5;
    l0 ^= fp();
    return (struct s1){(unsigned char)(g0)};
}
[[c6502::return_bool_in_carry]] static bool f3(unsigned char p0, signed char p1, long p2, signed char p3) {
    long l0 = ((((p3) >> ((p3) & 7))) * (((p2) % ((p1) | 1))));
    int (*fp)() = f5;
    l0 ^= fp();
    g1 += l0;
    for (int it = 0; it < 3; it++) { struct s1 t0 = f4(2, g1, ((g0) * (p2))); l0 += ((long)t0.a) + it; }
    g1 += l0;
    return g2;
}
unsigned int f2(int p0, signed char p1) {
    unsigned int l0 = g2;
    int l1 = ((((1) <= (255))) & (((l0) ^ (p1))));
    l1 += ssum("ab cd ef gh", (unsigned char)(p1)) ^ sfwd((unsigned char)(((l0) >> ((l0) & 7))), "\xC1\xFF");
    int (*fp)() = f5;
    l0 ^= fp();
    g1 += l0;
    for (int it = 0; it < 3; it++) { struct s1 t1 = f4(g2, p0, ((3) - (l0))); l0 += ((long)t1.a) + it; }
    g2 += l0;
    l0 += rec(3, (int)(((l1) * (l0))));
    return ((((0) / ((p1) | 1))) || (p1));
}
long f1(unsigned long p0, unsigned long p1) {
    unsigned char l0 = ((g0) >> ((p1) & 7));
    register unsigned char ry = (unsigned char)(l0);
    return ((((g1) != (1000))) == (g2));
}
[[c6502::return_bool_in_carry]] static bool f0(int * pp, unsigned char py, bool pc [[c6502::in_carry]]) {
    unsigned int l0 = (~((g0) & (g2)));
    signed char l1 = ((((l0) || (g1))) != (((g2) == (g2))));
    signed char l2 = ((int)(l1));
    unsigned long l3 = g0;
    *pp += (int)(((l0) << ((l0) & 7)));
    l0 += py + (l1);
    l0 += pc ? (((l1) > (g2))) : 5;
    l0 += ssum("\x7F\x05x", (unsigned char)((((*pp)) != (l1)))) ^ sfwd((unsigned char)(l3), "\x7F\x05x");
    return g0;
}
int main(void) {
    gp = f5;
    gv = bump_v;
    tail_v();
    tail_v();
    int mbox = 5;
    long r = (long)f0(&mbox, 69, true);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    r ^= (long)tail_g() ^ (long)tail_p(f5) ^ tcount;
    return (int)(r ^ (r >> 16));
}
