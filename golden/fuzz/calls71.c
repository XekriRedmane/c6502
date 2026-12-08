struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
signed char g0 = 67;
int g1 = 193;
unsigned int g2 = 67;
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
int f4(const char *ps [[c6502::inline_arg(text)]], unsigned long p0) {
    unsigned int l0 = ((((p0) + (g1))) < (g2));
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    l0 += rec(3, (int)(((p0) ^ (g2))));
    return g0;
}
struct s4 f3(const char *ps [[c6502::inline_arg(text)]], unsigned char p0, bool pc [[c6502::in_carry]], signed char p1, unsigned int p2, unsigned char py) {
    long l0 = ((((1000) | (g0))) >= (((g2) - (0))));
    unsigned _BitInt(35) l1 = g1;
    int l2 = ((((g1) >> ((g1) & 7))) >= (((p0) < (255))));
    long l3 = ((((g1) >= (l1))) * (((p2) - (p2))));
    l0 += py + (((g2) & (g2)));
    l0 += pc ? (g2) : 1;
    for (const char *q = ps; *q; q++) l0 += (unsigned char)*q;
    return (struct s4){(unsigned char)((((~0)) % ((p2) | 1))), (int)((((-p1)) && (((l1) / ((l3) | 1)))))};
}
bool f2(unsigned int p0, register int p1, unsigned long p2) {
    unsigned _BitInt(59) l0 = ((unsigned long)(((g2) || (7))));
    l0 += ssum("\x7F\x05x", (unsigned char)(2)) ^ sfwd((unsigned char)(p2), "ab cd ef gh");
    return ((((32767) * (l0))) >> ((l0) & 7));
}
int f1(void) {
    long l0 = ((g0) | (((g1) == (32767))));
    l0 += ssum("\x7F\x05x", (unsigned char)(l0)) ^ sfwd((unsigned char)(((l0) < (g1))), "HELLO");
    l0 += rec(3, (int)((!l0)));
    return ((((l0) << ((7) & 7))) | (((signed char)(g0))));
}
[[c6502::return_bool_in_carry]] bool f0(signed char p0, unsigned long p1, bool pc [[c6502::in_carry]], unsigned _BitInt(59) p2, register int p3, unsigned char py) {
    unsigned char l0 = (!p1);
    unsigned int l1 = ((((p0) - (g2))) != (((g0) == (p3))));
    long l2 = p3;
    int l3 = g0;
    register unsigned char ry = (unsigned char)(l0);
    l0 += py + (100);
    l0 += pc ? (((p2) > (g0))) : 2;
    l2 += rec(3, (int)(((l3) * (l0))));
    return ((g1) - (((l3) >> ((7) & 7))));
}
int main(void) {
    long r = (long)f0(130, 3, false, 140, 141, 206);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
