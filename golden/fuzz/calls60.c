struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 39;
int g1 = 58;
int ssum(const char *s [[c6502::inline_arg(text)]], unsigned char k) {
    int t = k;
    while (*s) t = t * 3 + (unsigned char)*s++;
    return t;
}
int sfwd(unsigned char k, const char *s [[c6502::inline_arg(text)]]) {
    g0 += k;
    return ssum(s, k);
}
[[c6502::preserves_x, c6502::preserves_y]] unsigned long f4(long p0) {
    signed char l0 = (~((p0) && (p0)));
    unsigned int l1 = ((unsigned char)(((signed char)(p0))));
    unsigned int l2 = ((((g0) == (g1))) % ((((l0) && (g1))) | 1));
    register unsigned char ry = (unsigned char)(l0);
    return ((l1) | (((long)(0))));
}
[[c6502::preserves_y]] union u2 f3(unsigned char p0, unsigned char py) {
    int l0 = ((p0) + (((unsigned char)(g1))));
    int l1 = ((((g0) && (g0))) && (((2) | (1000))));
    l0 += py + ((!g0));
    union u2 r;
    r.a = (int)(((p0) ^ (p0)));
    return r;
}
bool f2(void) {
    unsigned int l0 = g1;
    long l1 = ((g1) <= (((g1) - (l0))));
    for (int it = 0; it < 3; it++) l1 += (f4(((g0) & (g1)))) + it;
    g1 += l1;
    return g1;
}
signed char f1(bool pc [[c6502::in_carry]], register unsigned char p0) {
    int l0 = (~((g1) >= (g1)));
    unsigned char l1 = p0;
    long l2 = g0;
    unsigned char l3 = ((((l1) != (l2))) / ((((g0) + (p0))) | 1));
    l0 += pc ? (((l1) + (l2))) : 8;
    l0 += ssum("A", (unsigned char)(((int)(g0)))) ^ sfwd((unsigned char)(((p0) || (g0))), "ab cd ef gh");
    for (int it = 0; it < 3; it++) { union u2 t0 = f3(((l1) <= (g0)), l0); l0 += ((long)t0.a + (long)t0.b) + it; }
    g0 += l0;
    l3 ^= f4(l0);
    return ((((32767) >= (l3))) - (((int)(l2))));
}
[[c6502::preserves_y]] struct s4 f0(unsigned char py) {
    signed char l0 = ((((g0) && (g0))) - (g1));
    signed char l1 = 100;
    unsigned long l2 = (!1);
    long l3 = ((((1) | (l1))) - (l0));
    l0 += py + (((l0) || (l3)));
    if (f2()) l0 += 3; else l0 ^= 5;
    g1 += l0;
    struct s4 r;
    r.a = (unsigned char)(l2);
    r.b = (int)(((((g1) ^ (l3))) >= (g1)));
    return r;
}
int main(void) {
    struct s4 m = f0(226);
    long r = ((long)m.a + (long)m.b);
    r ^= (long)g0 ^ (long)g1;
    return (int)(r ^ (r >> 16));
}
