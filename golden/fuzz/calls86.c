struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned long g0 = 190;
signed char g1 = 196;
unsigned char g2 = 181;
static struct s5 f2(unsigned _BitInt(17) p0) {
    _BitInt(58) l0 = 100;
    unsigned _BitInt(17) l1 = ((p0) >= (((g1) >= (g2))));
    long l2 = g2;
    return (struct s5){(long)(((((int)(p0))) ^ (g2))), (unsigned char)(p0), (int)(((((g1) ^ (g1))) == (((l2) << ((255) & 7)))))};
}
unsigned char f1(int * pp, _BitInt(58) p0, signed char p1, unsigned int p2, bool pc [[c6502::in_carry]]) {
    signed char l0 = ((_BitInt(58))(((p2) <= (p2))));
    *pp += (int)(((g2) & (g1)));
    l0 += pc ? (l0) : 5;
    for (int it = 0; it < 3; it++) { struct s5 t0 = f2(((unsigned char)(7))); l0 += ((long)t0.a + (long)t0.b + (long)t0.c) + it; }
    g1 += l0;
    return ((l0) + (((p1) >= (p1))));
}
[[c6502::preserves_x]] bool f0(void) {
    signed char l0 = ((((3) % ((7) | 1))) & (((g0) > (g2))));
    unsigned long l1 = 32767;
    signed char l2 = g2;
    for (int it = 0; it < 3; it++) { struct s5 t1 = f2(((g1) * (g2))); l0 += ((long)t1.a + (long)t1.b + (long)t1.c) + it; }
    return (!l1);
}
int main(void) {
    long r = (long)f0();
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
