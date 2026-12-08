struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 65;
signed char g1 = 77;
int rec(int d, int x) {
    unsigned char a = (unsigned char)(x * 7);
    long b = (long)x * 3;
    if (d <= 0) return x & 255;
    [[c6502::save_hardware_stack]] int r = rec(d - 1, (x * 3 + d) & 1023);
    return (r + a + (int)(b & 15)) & 1023;
}
[[c6502::preserves_y]] static union u2 f4(int * pp, signed char p0, long p1, unsigned int p2) {
    long l0 = ((((p0) >= (g1))) % ((g0) | 1));
    long l1 = ((int)(((p0) && (g1))));
    int l2 = ((((signed char)(1))) << ((((p2) < (p1))) & 7));
    *pp += (int)(((g0) + (p2)));
    return (union u2){(int)(((((p1) % ((1) | 1))) <= (((l2) << ((255) & 7)))))};
}
unsigned long f3(unsigned char p0) {
    unsigned int l0 = p0;
    signed char l1 = ((((l0) <= (3))) ^ (((l0) - (l0))));
    long l2 = p0;
    signed char l3 = ((((32767) - (255))) ^ (((l2) <= (0))));
    int box4 = (int)(l0);
    union u2 (*fp)(int *, signed char, long, unsigned int) = f4;
    __c6502_php(); __c6502_sei();
    l0 ^= (fp(&box4, ((int)(l2)), l0, ((unsigned long)(g0)))).b;
    l0 += box4;
    __c6502_plp();
    return ((l2) * (g0));
}
long f2(const char *ps [[c6502::inline_arg(text)]], int * pp) {
    unsigned char l0 = ((((g0) <= (g1))) - (((g0) || (g0))));
    *pp += (int)(g1);
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return ((((g0) % ((100) | 1))) == (((g1) && ((*pp)))));
}
signed char f1(int * pp, unsigned long p0, unsigned long p1) {
    signed char l0 = ((((p1) % ((g1) | 1))) - (((g0) > (p0))));
    *pp += (int)(g1);
    int box2 = (int)(l0);
    l0 ^= f2("ab cd ef gh", &box2);
    l0 += box2;
    g1 += l0;
    int box4 = (int)(l0);
    union u2 (*fp)(int *, signed char, long, unsigned int) = f4;
    l0 ^= (fp(&box4, ((p1) >> ((p0) & 7)), ((l0) & (l0)), ((p1) <= (1)))).b;
    l0 += box4;
    l0 += rec(3, (int)(g1));
    return ((((l0) <= ((*pp)))) << ((p0) & 7));
}
struct s5 f0(const char *ps [[c6502::inline_arg(text)]], bool pc [[c6502::in_carry]]) {
    int l0 = g0;
    l0 += pc ? (((g1) % ((g1) | 1))) : 5;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    int box2 = (int)(l0);
    l0 ^= f2("ab cd ef gh", &box2);
    l0 += box2;
    g0 += l0;
    l0 += rec(3, (int)(g1));
    struct s5 r;
    r.a = (long)(g1);
    r.b = (unsigned char)(((unsigned int)(((g0) >= (g0)))));
    r.c = (int)(((((g1) & (l0))) & (((int)(g1)))));
    return r;
}
int main(void) {
    struct s5 m = f0("\xC1\xFF", false);
    long r = ((long)m.a + (long)m.b + (long)m.c);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
