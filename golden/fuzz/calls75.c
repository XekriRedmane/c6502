struct s1 { unsigned char a; };
struct s2 { unsigned char a; signed char b; };
struct s3 { int a; };
union u2 { int a; unsigned char b; };
struct s4 { unsigned char a; int b; };
struct s5 { long a; unsigned char b; int c; };
unsigned int g0 = 116;
signed char g1 = 186;
long g2 = 172;
struct s1 f5(int * pp, unsigned int p0, long p1) {
    int l0 = p1;
    unsigned int l1 = ((((1000) & (g2))) < (((g1) || (g0))));
    unsigned char l2 = ((((g0) && (g2))) || (((g1) && (p0))));
    unsigned int l3 = ((((2) <= (0))) && (((g1) % ((g1) | 1))));
    *pp += (int)(l2);
    struct s1 r;
    r.a = (unsigned char)(((((l0) > (1))) != (g2)));
    return r;
}
[[c6502::preserves_x, c6502::preserves_y]] long f4(int * pp, unsigned long p0, unsigned int p1, unsigned long p2, unsigned char p3) {
    unsigned char l0 = (!((0) && (100)));
    unsigned int l1 = 100;
    unsigned char l2 = ((((p3) - (g0))) < (p3));
    unsigned char l3 = ((g1) | (((l1) > (p0))));
    register unsigned char ry = (unsigned char)(l0);
    *pp += (int)(((255) != (g0)));
    int box5 = (int)(l0);
    for (int it = 0; it < 3; it++) { struct s1 t0 = f5(&box5, ((ry) > (p2)), ((7) && (l3))); l3 += ((long)t0.a) + it; }
    l3 += box5;
    return ((l1) % ((p2) | 1));
}
unsigned int f3(void) {
    unsigned int l0 = ((g1) >= (g2));
    int box5 = (int)(l0);
    struct s1 t1 = f5(&box5, ((long)(g1)), ((g0) || (g0)));
    l0 ^= ((long)t1.a);
    l0 += box5;
    return ((((g1) & (g2))) / ((g1) | 1));
}
[[c6502::return_bool_in_carry]] bool f2(const char *ps [[c6502::inline_arg(text)]], long p0, unsigned long p1) {
    unsigned long l0 = ((((p0) <= (g0))) > (7));
    long l1 = ((unsigned int)(l0));
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    int box4 = (int)(l0);
    l0 ^= f4(&box4, 2, ((255) && (l0)), p1, ((int)(g0)));
    l0 += box4;
    g1 += l0;
    return ((unsigned char)(((p1) & (100))));
}
[[c6502::return_bool_in_carry]] bool f1(int p0, register unsigned int p1) {
    int l0 = 32767;
    unsigned char l1 = ((((g1) + (g1))) % ((((p0) | (g1))) | 1));
    int l2 = 32767;
    register unsigned char ry = (unsigned char)(l0);
    return g1;
}
unsigned long f0(bool pc [[c6502::in_carry]], signed char p0, unsigned long p1, const char *ps [[c6502::inline_arg(text, self_contained)]]) {
    long l0 = ((((g2) + (1))) | (((p1) << ((p1) & 7))));
    unsigned long l1 = ((((p0) % ((g0) | 1))) <= (l0));
    signed char l2 = g1;
    long l3 = 1;
    register unsigned char ry = (unsigned char)(l0);
    l0 += pc ? (((g1) ^ (l1))) : 8;
    for (; *ps; ++ps) l0 += (unsigned char)*ps;
    return ((((l2) != (g1))) % ((g2) | 1));
}
int main(void) {
    long r = (long)f0(false, 34, 145, "A");
    r ^= (long)g0 ^ (long)g1 ^ (long)g2;
    return (int)(r ^ (r >> 16));
}
