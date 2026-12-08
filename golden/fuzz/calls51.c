struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
long g0 = 41;
unsigned char g1 = 59;
long g2 = 65;
int tbox = 9;
unsigned char tcount;
signed char (*gp)(unsigned long, unsigned char, int, unsigned char);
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
[[c6502::preserves_x, c6502::preserves_y]] signed char f3(unsigned long p0, unsigned char p1, int p2, unsigned char py) {
    signed char l0 = ((((1) + (g0))) > (((100) & (g1))));
    unsigned int l1 = ((((signed char)(g1))) || (((g1) >> ((l0) & 7))));
    unsigned int l2 = ((int)(((long)(l0))));
    unsigned char l3 = ((((g2) == (l2))) >= (((7) || (p2))));
    l0 += py + (((signed char)(p0)));
    return ((0) && ((!p1)));
}
signed char tail_g(void) { return gp((unsigned long)297, (unsigned char)36, (int)206, (unsigned char)117); }
signed char tail_p(signed char (*f)(unsigned long, unsigned char, int, unsigned char)) { return f((unsigned long)297, (unsigned char)36, (int)206, (unsigned char)117); }
void bump_v(void) { tcount += 7; }
void tail_v(void) { gv(); }
struct s4 f2(void) {
    long l0 = ((((g2) <= (g2))) || (((g1) < (g2))));
    unsigned int l1 = ((((g1) >= (g1))) - (g2));
    long l2 = 0;
    l2 += ssum("\x7F\x05x", (unsigned char)(l0)) ^ sfwd((unsigned char)(((g0) >= (l2))), "A");
    signed char (*fp)(unsigned long, unsigned char, int, unsigned char) = f3;
    l2 ^= fp(l1, ((g1) * (g2)), ((g0) & (l0)), ((l2) == (l1)));
    return (struct s4){(unsigned char)(((((unsigned char)(l2))) >= (((g1) || (l1))))), (int)(((((l0) % ((g0) | 1))) + (((l0) != (l0)))))};
}
[[c6502::preserves_y]] unsigned int f1(unsigned int p0, unsigned long p1) {
    signed char l0 = ((1) % ((p1) | 1));
    unsigned long l1 = 3;
    unsigned int l2 = ((((p0) | (g2))) ^ (g2));
    signed char l3 = 1;
    return ((l0) % ((((l3) / ((7) | 1))) | 1));
}
[[c6502::return_bool_in_carry]] bool f0(long p0, unsigned long p1, int p2, long p3, unsigned char py) {
    unsigned char l0 = p2;
    l0 += py + (((p0) > (p0)));
    l0 ^= f1(g2, g2);
    g0 += l0;
    signed char (*fp)(unsigned long, unsigned char, int, unsigned char) = f3;
    for (int it = 0; it < 3; it++) l0 += (fp(g1, g2, ((g1) >= (p1)), g1)) + it;
    g0 += l0;
    return ((int)(((l0) >= (p1))));
}
int main(void) {
    gp = f3;
    gv = bump_v;
    tail_v();
    tail_v();
    long r = (long)f0(256, 62, 13, 90, 174);
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    r ^= (long)tail_g() ^ (long)tail_p(f3) ^ tcount;
    return (int)(r ^ (r >> 16));
}
