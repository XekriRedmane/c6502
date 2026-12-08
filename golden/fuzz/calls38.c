struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned long g0 = 26;
signed char g1 = 93;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
struct s4 f5(signed char p0, unsigned long p1, int * pp, unsigned char py) {
    unsigned long l0 = ((((p0) ^ (g1))) <= (((g0) ^ (0))));
    unsigned char l1 = ((p0) - (((p1) | (7))));
    *pp += (int)(((p0) | (l0)));
    l0 += py + (((g1) % ((0) | 1)));
    l0 += ssum("\xC1\xFF", (unsigned char)(((l0) * ((*pp))))) ^ sfwd((unsigned char)(g1), "\x7F\x05x");
    return (struct s4){(unsigned char)(p1), (int)(255)};
}
[[c6502::return_bool_in_carry]] bool f4(unsigned long p0, long p1, long p2, signed char p3, int * pp, unsigned char py) {
    long l0 = ((p0) >= (((g1) << ((p3) & 7))));
    *pp += (int)(((p1) / ((g1) | 1)));
    l0 += py + (((p3) / ((l0) | 1)));
    l0 += ssum("\x7F\x05x", (unsigned char)(p1)) ^ sfwd((unsigned char)(p1), "A");
    int box5 = (int)(l0);
    struct s4 (*fp)(signed char, unsigned long, int *, unsigned char) = f5;
    __c6502_php(); __c6502_sei();
    struct s4 t0 = fp(((p2) | (p3)), ((int)(p1)), &box5, p1);
    l0 ^= ((long)t0.a + (long)t0.b);
    l0 += box5;
    __c6502_plp();
    g1 += l0;
    return ((((p1) < (g0))) && ((!0)));
}
static bool f3(long p0 [[c6502::inline_arg]], register unsigned char p1, register signed char p2) {
    unsigned long l0 = ((((g1) > (p1))) << (((~7)) & 7));
    unsigned char l1 = ((((7) && (2))) && (p1));
    int l2 = 1;
    register unsigned char ry = (unsigned char)(l0);
    return 0;
}
[[c6502::return_bool_in_carry]] bool f2(unsigned char p0, long p1, signed char p2) {
    long l0 = ((((255) & (p1))) >> ((((255) & (p0))) & 7));
    l0 += ssum("\xC1\xFF", (unsigned char)(((2) >> ((p0) & 7)))) ^ sfwd((unsigned char)(g0), "\x7F\x05x");
    if (f3(587749, ((int)(l0)), g0)) l0 += 3; else l0 ^= 5;
    int box5 = (int)(l0);
    struct s4 (*fp)(signed char, unsigned long, int *, unsigned char) = f5;
    l0 ^= (fp(((p2) - (g1)), p0, &box5, ((g1) >= (p0)))).a;
    l0 += box5;
    return ((p1) + (((g0) * (l0))));
}
[[c6502::preserves_y]] int f1(long p0, unsigned long p1, unsigned char py) {
    int l0 = (((~g0)) / ((((g0) ^ (g0))) | 1));
    l0 += py + (((7) * (g1)));
    l0 += ssum("HELLO", (unsigned char)(p0)) ^ sfwd((unsigned char)(((p1) > (g0))), "A");
    __c6502_php(); __c6502_sei();
    l0 ^= f2(p1, g0, p1);
    __c6502_plp();
    return ((((p0) >= (g0))) & (((3) == (g0))));
}
[[c6502::preserves_y]] struct s5 f0(long p0) {
    unsigned int l0 = ((g0) & (((p0) + (g1))));
    __c6502_php(); __c6502_sei();
    if (f3(176733, ((p0) / ((g0) | 1)), ((32767) - (l0)))) l0 += 3; else l0 ^= 5;
    __c6502_plp();
    g1 += l0;
    struct s5 r;
    r.a = (long)(((signed char)((~g1))));
    r.b = (unsigned char)(g0);
    r.c = (int)(((((l0) | (l0))) && (((255) ^ (g0)))));
    return r;
}
int main(void) {
    struct s5 m = f0(288);
    long r = ((long)m.a + (long)m.b + (long)m.c);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
