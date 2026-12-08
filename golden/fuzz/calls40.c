struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
signed char g0 = 62;
long g1 = 170;
unsigned int g2 = 32;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
signed char f5(unsigned long p0, unsigned int p1) {
    unsigned char l0 = ((g1) == (100));
    l0 += ssum("\x7F\x05x", (unsigned char)(((p1) >= (l0)))) ^ sfwd((unsigned char)(((p0) ^ (l0))), "ab cd ef gh");
    return g2;
}
struct s2 f4(unsigned char p0, unsigned char py) {
    unsigned char l0 = ((((1000) | (g2))) & (((g0) | (1000))));
    int l1 = ((2) | (((unsigned int)(l0))));
    l0 += py + (((g2) & (255)));
    signed char (*fp)(unsigned long, unsigned int) = f5;
    l0 ^= fp(((g1) <= (p0)), ((long)(g0)));
    g2 += l0;
    return (struct s2){(unsigned char)(((((32767) << ((g2) & 7))) >> ((((g0) > (p0))) & 7))), (signed char)(((signed char)(((g2) > (7)))))};
}
static unsigned long f3(bool pc [[c6502::in_carry]]) {
    signed char l0 = ((((int)(g0))) >= (((g2) < (g0))));
    l0 += pc ? (((g1) % ((l0) | 1))) : 8;
    return ((l0) || (((g1) < (l0))));
}
bool f2(int * pp) {
    _BitInt(16) l0 = g1;
    int l1 = ((((g0) / ((g2) | 1))) > (255));
    signed char l2 = g0;
    int l3 = l1;
    *pp += (int)(l0);
    l0 += ssum("\xC1\xFF", (unsigned char)(g1)) ^ sfwd((unsigned char)(((l0) << ((l0) & 7))), "HELLO");
    signed char (*fp)(unsigned long, unsigned int) = f5;
    for (int it = 0; it < 3; it++) l3 += (fp(((signed char)(l1)), g2)) + it;
    return ((_BitInt(16))((((*pp)) >> ((g1) & 7))));
}
static struct s3 f1(void) {
    unsigned int l0 = ((((g0) * (g0))) != ((!g2)));
    long l1 = ((((l0) * (g2))) < (((g2) | (255))));
    unsigned long l2 = (((-255)) % ((((unsigned int)(g2))) | 1));
    unsigned long l3 = (~((l0) | (l2)));
    l1 += ssum("", (unsigned char)(((g2) <= (l1)))) ^ sfwd((unsigned char)(l3), "A");
    signed char (*fp)(unsigned long, unsigned int) = f5;
    l1 ^= fp(((g2) & (1000)), 1000);
    g2 += l1;
    int box2 = (int)(l0);
    l3 ^= f2(&box2);
    l3 += box2;
    return (struct s3){(int)(((((int)(0))) << ((g1) & 7)))};
}
[[c6502::return_bool_in_carry]] bool f0(unsigned char py) {
    unsigned _BitInt(26) l0 = ((unsigned char)(((g1) / ((g1) | 1))));
    l0 += py + (((l0) & (g2)));
    for (int it = 0; it < 3; it++) { struct s3 t0 = f1(); l0 += ((long)t0.a) + it; }
    g1 += l0;
    for (int it = 0; it < 3; it++) { struct s2 t1 = f4(((g1) || (g1)), g0); l0 += ((long)t1.a + (long)t1.b) + it; }
    return ((((g1) & (g2))) | (((g2) ^ (l0))));
}
int main(void) {
    long r = (long)f0(15);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
